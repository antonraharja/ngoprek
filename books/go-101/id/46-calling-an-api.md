# 46. Memanggil API

Bab sebelumnya membangun server yang berbicara dengan JSON, dan kamu berbicara dengannya lewat curl. Bab ini menulis
sisi lainnya dengan Go: program yang mengirim request, membaca jawabannya, dan tetap bisa mengatasi keadaan ketika ada yang
salah. Server-nya lambat, server-nya mati, server-nya menolak. Client yang baik menangani ketiganya.
Halaman ini mengirim satu request setiap kali: sebuah daftar, pencarian dengan URL yang aman, dan
item baru sebagai JSON, dengan pesan error dari server yang diteruskan. Bab 46a mengirim banyak
request sekaligus, menyatukan langkah-langkahnya ke dalam tipe client, dan men-test-nya dengan
fake server.

Setiap contoh berbicara dengan API item dari Bab 45a, jadi jalankan server itu lebih dulu, di terminalnya sendiri, dan biarkan
tetap berjalan:

```bash
cd exercises/45/03-items-api
go run .
```

Lalu buka terminal kedua, yang dimulai di folder `Go`-mu, dan jalankan contoh-contohnya di sana. Output di bawah ini menganggap
masih ada dua item yang tersisa di akhir Bab 45a: Rice, dengan ID 1, dan Green tea, dengan ID 2. Kalau kamu menambah lebih
banyak, misalnya milk dari Coba ini di Bab 45a, kamu akan melihat lebih banyak, dan item baru mendapat ID yang lebih tinggi
daripada yang ditunjukkan di sini.

## Client dengan timeout

Package `net/http` punya client selain server. **`http.Client`** adalah struct, dan ada satu pengaturan yang lebih penting
daripada yang lain:

```go
client := &http.Client{Timeout: 10 * time.Second}
```

`Timeout` adalah waktu paling lama yang boleh dipakai satu request, dari saat dikirim sampai selesai membaca akhir jawabannya.
Kalau server butuh waktu lebih lama, request-nya gagal dengan error.

Ada juga client siap pakai, `http.DefaultClient`, dan jalan pintas seperti `http.Get(url)` yang memakainya. `Timeout`-nya 0,
yang berarti **tidak ada batas sama sekali**. Server yang menerima koneksi lalu tidak pernah menjawab akan membuat programmu
menunggu selamanya. Jadi buat client-mu sendiri dengan timeout, sekali saja, dan pakai untuk setiap request. Satu client boleh
dipakai oleh banyak goroutine pada saat yang sama.

## Meminta daftar

Ini `exercises/46/01-list-items.go`:

```go
// item has only the fields this program uses. The server also sends "id",
// and the decoder skips it.
type item struct {
	Name     string `json:"name"`
	Quantity int    `json:"quantity"`
}

func listItems(ctx context.Context, client *http.Client, server string) ([]item, error) {
	request, err := http.NewRequestWithContext(ctx, "GET", server+"/api/items", nil)
	if err != nil {
		return nil, fmt.Errorf("list items: %w", err)
	}

	response, err := client.Do(request)
	if err != nil {
		return nil, fmt.Errorf("list items: %w", err)
	}
	defer response.Body.Close()

	if response.StatusCode != http.StatusOK {
		return nil, fmt.Errorf("list items: the server replied %s", response.Status)
	}

	var items []item
	err = json.NewDecoder(response.Body).Decode(&items)
	if err != nil {
		return nil, fmt.Errorf("list items: %w", err)
	}
	return items, nil
}
```

`main` membaca flag `-server`, seperti di Bab 32, membuat client, dan mencetak item-itemnya:

```go
client := &http.Client{Timeout: 10 * time.Second}

items, err := listItems(context.Background(), client, *server)
if err != nil {
	fmt.Fprintln(os.Stderr, "Error:", err)
	os.Exit(1)
}

fmt.Println("Items:", len(items))
for _, it := range items {
	fmt.Printf("  %-12s %3d\n", it.Name, it.Quantity)
}
```

Output:

    Items: 2
      Rice           2
      Green tea      1

`listItems` punya lima langkah, dan setiap fungsi client di bab ini mengikutinya:

1. **Buat request-nya.** `http.NewRequestWithContext` menerima context, method, URL, dan body. `GET` tidak punya body, jadi
   body-nya `nil`. Context-nya adalah context dari Bab 39a: batalkan, dan request-nya berhenti. `context.Background()` adalah
   context yang tidak pernah dibatalkan, jadi di sini hanya timeout milik client yang berlaku.
2. **Kirim.** `client.Do(request)` mengirim request dan menunggu jawabannya. Fungsi ini mengembalikan error hanya ketika sama
   sekali tidak ada jawaban: server-nya mati, alamatnya salah, atau waktunya habis.
3. **Tutup body-nya.** `response.Body` adalah reader, seperti `r.Body` di server. Body itu menahan sebuah koneksi jaringan
   tetap terbuka sampai ditutup. `defer response.Body.Close()` ditulis tepat setelah pemeriksaan error, seperti
   `defer f.Close()` di Bab 31.
4. **Periksa status.** 404 atau 500 *bukan* error bagi `client.Do`: server-nya memang menjawab. Hanya kamu yang tahu status
   mana yang kamu harapkan. `response.Status` adalah baris status lengkap, seperti `404 Not Found`, dan `response.StatusCode`
   adalah angkanya.
5. **Decode.** `json.NewDecoder(response.Body).Decode(&items)` membaca JSON langsung dari body.

`item` di sini tidak punya field `ID`, tetapi server tetap mengirim `"id"`. Decoder melewati field yang tidak punya tempat, dan
memang itulah yang sebaiknya dilakukan client: server bisa saja menambah field nanti, dan client lama sebaiknya tetap berjalan.
Server di Bab 45a ketat dengan `DisallowUnknownFields`, karena kesalahan orang asing di sana akan masuk ke datanya. Jadilah ketat
dalam apa yang kamu terima sebagai server, dan longgar dalam apa yang kamu baca sebagai client.

Hentikan server dengan Ctrl+C, lalu jalankan programnya lagi:

```bash
go run exercises/46/01-list-items.go
```

Di Windows kamu mendapat sesuatu seperti ini.

Output:

    Error: list items: Get "http://localhost:8080/api/items": dial tcp [::1]:8080: connectex: No connection could be made because the target machine actively refused it.
    exit status 1

Di Ubuntu, akhir baris pertamanya berbeda.

Output:

    Error: list items: Get "http://localhost:8080/api/items": dial tcp 127.0.0.1:8080: connect: connection refused
    exit status 1

Error-nya menyebut langkahnya (`list items`), method dan URL-nya, dan apa yang salah: tidak ada yang mendengarkan di port itu.
Alamat persis di bagian tengahnya bisa berbeda. Jalankan server-nya lagi sebelum lanjut.

::: warn
Melupakan `defer response.Body.Close()` tidak memberikan error, dan program pendek seperti ini tetap berjalan. Program yang
membuat banyak request pelan-pelan kehabisan koneksi dan memori, lalu gagal dengan cara-cara yang aneh. Tutup setiap body,
bahkan ketika kamu tidak membacanya.
:::

## Membangun URL dengan aman

Server-nya bisa mencari: `/api/items?q=tea`. Menempelkan kata pencarian ke URL dengan `+` langsung rusak begitu kata-katanya
mengandung spasi, `&`, atau `#`, karena karakter-karakter itu punya arti di dalam URL. Package **`net/url`** membangun URL
dengan benar. Ini `exercises/46/02-search.go`:

```go
// searchURL returns server + /api/items?q=search, with the search encoded.
func searchURL(server string, search string) (string, error) {
	u, err := url.Parse(server)
	if err != nil {
		return "", fmt.Errorf("the server address %q is not valid: %w", server, err)
	}
	u = u.JoinPath("api", "items")

	query := url.Values{}
	query.Set("q", search)
	u.RawQuery = query.Encode()

	return u.String(), nil
}
```

- **`url.Parse`** memecah alamat menjadi bagian-bagiannya, seperti host, path, dan query, lalu memberikan `*url.URL`.
- **`u.JoinPath("api", "items")`** menambah bagian ke path, dengan tepat satu `/` di antaranya, entah alamat server diakhiri
  `/` atau tidak.
- **`url.Values`** adalah map dari nama ke nilai, tipe yang sama dengan `r.URL.Query()` di server pada Bab 42. `Set`
  memasukkan satu nilai.
- **`query.Encode()`** mengubahnya menjadi teks query, dan meng-escape apa pun yang perlu di-escape.
- **`u.String()`** menyatukan lagi bagian-bagiannya menjadi satu alamat.

`main` menggabungkan kata-kata di command line dengan spasi lalu mencarinya:

```bash
go run exercises/46/02-search.go green tea
```

Output:

    Asking for http://localhost:8080/api/items?q=green+tea
    2: Green tea

Di dalam query, spasi ditulis sebagai `+`. Server mengubahnya kembali menjadi spasi, menemukan item-nya, dan program mencetak
ID dan namanya. Pencarian yang tidak menemukan apa-apa mencetak `Nothing found.`, karena server mengirim `[]`.

::: try-this
Jalankan `exercises/46/02-search.go` dengan kata-kata `salt & pepper`, di dalam tanda kutip ganda supaya terminal
meneruskannya apa adanya: di PowerShell dan di bash, `&` punya arti sendiri. Lihat alamat yang dicetaknya: `&` berubah menjadi apa? Lalu ubah `searchURL` supaya membangun
alamatnya hanya dengan `+`, dan jalankan lagi.
:::

## Mengirim JSON

Membuat item butuh `POST` dengan body JSON. Ini fungsi yang melakukan pekerjaannya di `exercises/46/03-add-item.go`:

```go
func addItem(ctx context.Context, client *http.Client, server string, input itemInput) (item, error) {
	body, err := json.Marshal(input)
	if err != nil {
		return item{}, fmt.Errorf("add item: %w", err)
	}

	request, err := http.NewRequestWithContext(ctx, "POST", server+"/api/items", bytes.NewReader(body))
	if err != nil {
		return item{}, fmt.Errorf("add item: %w", err)
	}
	request.Header.Set("Content-Type", "application/json")

	response, err := client.Do(request)
	if err != nil {
		return item{}, fmt.Errorf("add item: %w", err)
	}
	defer response.Body.Close()

	if response.StatusCode != http.StatusCreated {
		return item{}, fmt.Errorf("add item: %w", readAPIError(response))
	}

	var created item
	err = json.NewDecoder(response.Body).Decode(&created)
	if err != nil {
		return item{}, fmt.Errorf("add item: %w", err)
	}
	return created, nil
}
```

Lima langkahnya sama, dengan tiga perubahan:

- **Body-nya.** `json.Marshal` mengubah input menjadi byte. Body request harus berupa reader, dan **`bytes.NewReader`**
  membuatnya dari `[]byte`, seperti `strings.NewReader` membuatnya dari string.
- **Header-nya.** `request.Header.Set` mengatakan bahwa body-nya JSON. Ini `Content-Type` yang sama dengan yang dikirim
  `curl -H` di Bab 45a.
- **Status-nya.** Keberhasilan berarti 201 Created, bukan 200.

Ketika server menolak, dia mengirim `{"error": "..."}`. Pesan itu jauh lebih berguna daripada `400 Bad Request` saja, jadi
program membacanya ke dalam error dengan tipenya sendiri:

```go
// apiError is a reply from the server that was not a success.
type apiError struct {
	Status  int
	Message string
}

func (e *apiError) Error() string {
	return fmt.Sprintf("the server replied %d: %s", e.Status, e.Message)
}

// readAPIError turns an error response into an *apiError. If the body is not
// the JSON the server usually sends, the status text is used instead.
func readAPIError(response *http.Response) error {
	var reply errorReply
	err := json.NewDecoder(response.Body).Decode(&reply)
	if err != nil || reply.Error == "" {
		return &apiError{Status: response.StatusCode, Message: http.StatusText(response.StatusCode)}
	}
	return &apiError{Status: response.StatusCode, Message: reply.Error}
}
```

`error` adalah interface dengan satu method, `Error() string`. Seperti interface mana pun dari Bab 29a, interface ini dipenuhi
oleh tipe apa saja yang punya method itu, jadi `*apiError` adalah sebuah error, dan dia membawa status sebagai angka. Tidak
setiap jawaban error berupa JSON: 405 dari router di Bab 45a berupa teks biasa. Dalam kasus itu `Decode` gagal, dan
`readAPIError` beralih ke **`http.StatusText`**, yang memberikan teks standar untuk sebuah status, seperti
`Method Not Allowed`.

`addItem` membungkus `*apiError` dengan `%w`, supaya `main` bisa menemukannya lagi dengan `errors.As`, dari Bab 33a, dan
memperlakukan penolakan secara berbeda dari kegagalan jaringan:

```go
created, err := addItem(context.Background(), client, *server, input)

var refused *apiError
if errors.As(err, &refused) && refused.Status == http.StatusBadRequest {
	fmt.Fprintln(os.Stderr, "The server did not accept the item:", refused.Message)
	os.Exit(1)
}
if err != nil {
	fmt.Fprintln(os.Stderr, "Error:", err)
	os.Exit(1)
}

fmt.Printf("Added %s (quantity %d) with id %d.\n", created.Name, created.Quantity, created.ID)
```

Tiga kali jalan, dua yang terakhir dengan input yang buruk. Tanpa `-name`, namanya kosong:

```bash
go run exercises/46/03-add-item.go -name Soap -quantity 3
```

Output:

    Added Soap (quantity 3) with id 4.

```bash
go run exercises/46/03-add-item.go -quantity 3
```

Output:

    The server did not accept the item: the name is empty
    exit status 1

```bash
go run exercises/46/03-add-item.go -name Salt -quantity 5000
```

Output:

    The server did not accept the item: the quantity must be from 1 to 1000
    exit status 1

Soap mendapat ID 4, karena 3 sudah dipakai di Bab 45a dan tidak pernah dibagikan lagi. Client tidak memeriksa nama atau
jumlahnya sendiri. Server tetap memeriksanya, dan client meneruskan pesannya. Memeriksa di kedua tempat berarti harus menjaga
dua salinan aturan supaya selalu sama.

## PR

Starter PR ada di `exercises/46/homework/`. Masing-masing bisa langsung dijalankan dan menampilkan pengganti. Kedua soal
berbicara dengan server PR-mu dari Bab 45a: jalankan solusinya di `exercises/45/homework/solutions/` di terminal lain lebih
dulu. Server-server itu juga memakai port 8080, jadi hentikan server item dengan Ctrl+C sebelum menjalankan salah satunya.

::: homework
### Soal 1 — Client untuk API quote

Buka `exercises/46/homework/01-quote-client.go`. Tulis `getQuote`, yang meminta `GET /api/quotes/{id}` ke server quote dan
men-decode quote-nya. Status apa pun selain 200 adalah error yang menyebut status itu. `main` sudah selesai: dia membaca
`-id` dan mencetak quote-nya.

### Soal 2 — Client suhu

Buka `exercises/46/homework/02-convert-client.go`. Tulis `toFahrenheit`, yang mengirim `{"celsius": C}` ke `POST /api/convert`
dan mengembalikan nilai Fahrenheit-nya. Ketika statusnya bukan 200, kembalikan error dengan status dan pesan dari server.
`main` sudah selesai: dia mengonversi lima suhu, dan yang terakhir ditolak.
:::

Buntu atau sudah selesai? Buka [halaman solusi PR](46-calling-an-api-solutions.html).

Bab ini berlanjut di [46a. Banyak request dan client yang di-test](46a-tested-client.html).
