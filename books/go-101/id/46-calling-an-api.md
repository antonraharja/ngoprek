# 46. Memanggil API

Bab sebelumnya membangun server yang berbicara dengan JSON, dan kamu berbicara dengannya lewat `curl.exe`. Bab ini menulis
sisi lainnya dengan Go: program yang mengirim request, membaca jawabannya, dan tetap bisa mengatasi keadaan ketika ada yang
salah. Server-nya lambat, server-nya mati, server-nya menolak. Client yang baik menangani ketiganya.

Setiap contoh berbicara dengan API item dari Bab 45, jadi jalankan server itu lebih dulu, di terminalnya sendiri, dan biarkan
tetap berjalan:

    cd exercises/45/03-items-api
    go run .

Lalu buka terminal kedua, yang dimulai di `go-work`, dan jalankan contoh-contohnya di sana. Output di bawah ini menganggap
masih ada dua item yang tersisa di akhir Bab 45: Rice, dengan ID 1, dan Green tea, dengan ID 2. Kalau kamu menambah lebih
banyak, kamu akan melihat lebih banyak.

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
   body-nya `nil`. Context-nya adalah context dari Bab 39: batalkan, dan request-nya berhenti. `context.Background()` adalah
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
Server di Bab 45 ketat dengan `DisallowUnknownFields`, karena kesalahan orang asing di sana akan masuk ke datanya. Jadilah ketat
dalam apa yang kamu terima sebagai server, dan longgar dalam apa yang kamu baca sebagai client.

Hentikan server dengan Ctrl+C, lalu jalankan programnya lagi. Di Windows kamu mendapat sesuatu seperti ini:

    Error: list items: Get "http://localhost:8080/api/items": dial tcp [::1]:8080: connectex: No connection could be made because the target machine actively refused it.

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

    go run exercises/46/02-search.go green tea
    Asking for http://localhost:8080/api/items?q=green+tea
    2: Green tea

Di dalam query, spasi ditulis sebagai `+`. Server mengubahnya kembali menjadi spasi, menemukan item-nya, dan program mencetak
ID dan namanya. Pencarian yang tidak menemukan apa-apa mencetak `Nothing found.`, karena server mengirim `[]`.

::: try-this
Jalankan `exercises/46/02-search.go` dengan kata-kata `salt & pepper`, di dalam tanda kutip ganda supaya PowerShell
meneruskannya apa adanya. Lihat alamat yang dicetaknya: `&` berubah menjadi apa? Lalu ubah `searchURL` supaya membangun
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
  `curl.exe -H` di Bab 45.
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

`error` adalah interface dengan satu method, `Error() string`. Seperti interface mana pun dari Bab 29, interface ini dipenuhi
oleh tipe apa saja yang punya method itu, jadi `*apiError` adalah sebuah error, dan dia membawa status sebagai angka. Tidak
setiap jawaban error berupa JSON: 405 dari router di Bab 45 berupa teks biasa. Dalam kasus itu `Decode` gagal, dan
`readAPIError` beralih ke **`http.StatusText`**, yang memberikan teks standar untuk sebuah status, seperti
`Method Not Allowed`.

`addItem` membungkus `*apiError` dengan `%w`, supaya `main` bisa menemukannya lagi dengan `errors.As`, dari Bab 45, dan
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

    go run exercises/46/03-add-item.go -name Soap -quantity 3
    Added Soap (quantity 3) with id 4.

    go run exercises/46/03-add-item.go -quantity 3
    The server did not accept the item: the name is empty
    exit status 1

    go run exercises/46/03-add-item.go -name Salt -quantity 5000
    The server did not accept the item: the quantity must be from 1 to 1000
    exit status 1

Soap mendapat ID 4, karena 3 sudah dipakai di Bab 45 dan tidak pernah dibagikan lagi. Client tidak memeriksa nama atau
jumlahnya sendiri. Server tetap memeriksanya, dan client meneruskan pesannya. Memeriksa di kedua tempat berarti harus menjaga
dua salinan aturan supaya selalu sama.

## Banyak request sekaligus

Sebuah request menghabiskan hampir seluruh waktunya untuk menunggu jaringan. Menunggu adalah hal yang dikuasai goroutine,
seperti yang ditunjukkan Bagian 8. Ini `exercises/46/04-check-urls.go`, yang meminta beberapa URL pada saat yang sama dan
melaporkan hasil masing-masing:

```go
func check(client *http.Client, url string) result {
	start := time.Now()

	response, err := client.Get(url)
	if err != nil {
		return result{url: url, err: err, elapsed: time.Since(start)}
	}
	defer response.Body.Close()

	return result{url: url, status: response.Status, elapsed: time.Since(start)}
}
```

`client.Get(url)` adalah jalan pintas untuk `GET` tanpa context, yang memakai client *milikmu* beserta timeout-nya. `main`
menjalankan satu goroutine per URL dengan `wg.Go`, dari Bab 36. Setiap goroutine hanya menulis ke tempatnya sendiri di slice
`results`, jadi tidak butuh mutex, dan hasilnya keluar sesuai urutan URL, tidak peduli mana yang selesai lebih dulu:

```go
client := &http.Client{Timeout: 5 * time.Second}
results := make([]result, len(urls))

start := time.Now()
var wg sync.WaitGroup
for i, url := range urls {
	wg.Go(func() {
		// Each goroutine writes only its own place in the slice.
		results[i] = check(client, url)
	})
}
wg.Wait()
```

Tanpa argumen, program ini memeriksa lima URL di komputermu sendiri. Output-nya terlihat seperti ini, dengan waktu yang
berbeda di setiap kali jalan:

    200 OK           http://localhost:8080/api/items (2ms)
    200 OK           http://localhost:8080/api/items/1 (2ms)
    404 Not Found    http://localhost:8080/api/items/999 (2ms)
    404 Not Found    http://localhost:8080/nothing (2ms)
    FAILED http://localhost:9999/
           Get "http://localhost:9999/": dial tcp [::1]:9999: connectex: No connection could be made because the target machine actively refused it.
    All done in 2.03s

Tidak ada yang mendengarkan di port 9999, jadi request itu gagal. Di Windows, koneksi yang ditolak bisa butuh sekitar dua
detik sampai dilaporkan, dan seluruh program berjalan kira-kira selama satu request lambat itu, bukan jumlah dari kelimanya.
Kalau dijalankan satu per satu, URL-URL yang lambat akan terus bertambah waktunya.

Kamu juga bisa memberikan URL-mu sendiri, seperti `https://go.dev`, kalau sedang online. Program yang memeriksa ratusan URL
sebaiknya tidak memulai ratusan request sekaligus: pakai worker pool dari Bab 38 untuk membatasi berapa banyak yang berjalan
pada saat yang sama.

## Tipe client

Fungsi-fungsi sejauh ini mengulang langkah yang sama, dengan alamat server dan client yang diberikan setiap kali.
`exercises/46/05-items-client/` adalah folder dengan `go.mod` sendiri, dan menyatukan semuanya ke dalam satu tipe, di
`client.go`:

```go
// apiClient talks to the items server at baseURL.
type apiClient struct {
	baseURL    string
	httpClient *http.Client
}

func newAPIClient(baseURL string) *apiClient {
	return &apiClient{
		baseURL:    strings.TrimSuffix(baseURL, "/"),
		httpClient: &http.Client{Timeout: 10 * time.Second},
	}
}
```

Satu method, `do`, memuat kelima langkah itu sekali saja. Method ini menerima method dan path, input yang dikirim sebagai JSON
(atau `nil` kalau tidak ada), status yang diharapkan, dan pointer untuk tempat men-decode jawabannya (atau `nil`):

```go
func (c *apiClient) do(ctx context.Context, method string, path string, input any, want int, output any) error {
	var body io.Reader
	if input != nil {
		data, err := json.Marshal(input)
		if err != nil {
			return err
		}
		body = bytes.NewReader(data)
	}

	request, err := http.NewRequestWithContext(ctx, method, c.baseURL+path, body)
	if err != nil {
		return err
	}
	if input != nil {
		request.Header.Set("Content-Type", "application/json")
	}

	response, err := c.httpClient.Do(request)
	if err != nil {
		return err
	}
	defer response.Body.Close()

	if response.StatusCode != want {
		var reply errorReply
		err := json.NewDecoder(response.Body).Decode(&reply)
		if err != nil || reply.Error == "" {
			return &apiError{Status: response.StatusCode, Message: http.StatusText(response.StatusCode)}
		}
		return &apiError{Status: response.StatusCode, Message: reply.Error}
	}

	if output != nil {
		err = json.NewDecoder(response.Body).Decode(output)
		if err != nil {
			return fmt.Errorf("the reply is not valid JSON: %w", err)
		}
	}
	return nil
}
```

`body` dideklarasikan sebagai `io.Reader` dan dibiarkan `nil` ketika tidak ada input, supaya `GET` tidak mengirim body.
Setiap method publik sekarang hanya beberapa baris, dan hanya mengatakan apa yang khusus darinya:

```go
// List returns every item.
func (c *apiClient) List(ctx context.Context) ([]item, error) {
	var items []item
	err := c.do(ctx, "GET", "/api/items", nil, http.StatusOK, &items)
	if err != nil {
		return nil, fmt.Errorf("list items: %w", err)
	}
	return items, nil
}

// Delete removes the item with this ID.
func (c *apiClient) Delete(ctx context.Context, id int) error {
	path := fmt.Sprintf("/api/items/%d", id)
	err := c.do(ctx, "DELETE", path, nil, http.StatusNoContent, nil)
	if err != nil {
		return fmt.Errorf("delete item %d: %w", id, err)
	}
	return nil
}
```

`Add` sama saja, dengan `"POST"`, sebuah `itemInput`, dan `http.StatusCreated`. `main.go` mengubah client ini menjadi alat
command line dengan tiga perintah, `list`, `add`, dan `delete`, dengan gaya Bab 32. Context-nya berasal dari
`signal.NotifyContext`, seperti di Bab 39, jadi Ctrl+C membatalkan request yang masih menunggu. Jalankan dari foldernya:

    cd exercises/46/05-items-client
    go run . list
      1  Rice                   2
      2  Green tea              1
      4  Soap                   3

    go run . delete 9
    Error: delete item 9: the server replied 404: no item has the id 9
    exit status 1

    go run . add Milk
    Usage:
      go run . [-server URL] list
      go run . [-server URL] add NAME QUANTITY
      go run . [-server URL] delete ID
      -server string
            address of the items server (default "http://localhost:8080")
    exit status 2

Pesan dari server sendiri sampai ke pengguna, dibungkus dengan keterangan tentang apa yang sedang dilakukan client.

## Mengetes client dengan httptest.NewServer

Untuk mengetes client, kamu butuh server, dan server yang asli bukan pilihan yang bagus: datanya berubah-ubah, dan mungkin saja
server itu tidak sedang berjalan. Bab 45 memakai `httptest.NewRecorder` untuk mengetes handler tanpa jaringan. Untuk client,
**`httptest.NewServer`** melakukan kebalikannya: fungsi ini menjalankan server sungguhan, di port yang kosong di komputermu
sendiri, dengan handler yang kamu tulis di dalam test. Ini sebagian dari `exercises/46/05-items-client/client_test.go`:

```go
func TestList(t *testing.T) {
	server := httptest.NewServer(http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		if r.Method != "GET" || r.URL.Path != "/api/items" {
			t.Errorf("got %s %s, want GET /api/items", r.Method, r.URL.Path)
		}
		w.Header().Set("Content-Type", "application/json")
		fmt.Fprintln(w, `[{"id": 1, "name": "Rice", "quantity": 2}, {"id": 4, "name": "Tea", "quantity": 1}]`)
	}))
	defer server.Close()

	items, err := newAPIClient(server.URL).List(context.Background())
	if err != nil {
		t.Fatalf("List: %v", err)
	}
	want := []item{{ID: 1, Name: "Rice", Quantity: 2}, {ID: 4, Name: "Tea", Quantity: 1}}
	if len(items) != len(want) {
		t.Fatalf("got %d items, want %d", len(items), len(want))
	}
	for i := range want {
		if items[i] != want[i] {
			t.Errorf("item %d = %+v, want %+v", i, items[i], want[i])
		}
	}
}
```

- **`http.HandlerFunc(...)`** mengubah function literal menjadi handler. Fake server ini punya satu handler untuk setiap
  path, dan handler itu memeriksa bahwa client meminta method dan path yang benar.
- **`server.URL`** adalah alamat fake server, seperti `http://127.0.0.1:52817`. Port-nya berbeda setiap kali, dan itulah
  sebabnya client menerima alamatnya sebagai parameter, bukannya menulis `localhost:8080` langsung di dalamnya.
- **`defer server.Close()`** menghentikan server di akhir test.

Fake server juga bisa sengaja berbuat salah, sesuatu yang sulit diatur dengan server sungguhan. `TestErrorReplies` adalah
tabel jawaban error: error JSON dengan 400, satu lagi dengan 404, dan teks biasa dengan 500. Masing-masing harus kembali sebagai
`*apiError` dengan status dan pesan yang benar. `TestBadJSONReply` mengirim HTML di tempat yang seharusnya JSON. Dan
`TestTimeout` membuat server lebih lambat daripada waktu yang mau ditunggu client:

```go
func TestTimeout(t *testing.T) {
	server := httptest.NewServer(http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		time.Sleep(500 * time.Millisecond)
		fmt.Fprintln(w, "[]")
	}))
	defer server.Close()

	client := newAPIClient(server.URL)
	client.httpClient.Timeout = 50 * time.Millisecond

	_, err := client.List(context.Background())
	if !errors.Is(err, context.DeadlineExceeded) {
		t.Errorf("error = %v, want a timeout", err)
	}
}
```

Test ini ada di package yang sama, jadi bisa mengubah field `httpClient` yang tidak diekspor dan memendekkan timeout-nya menjadi
50 milidetik. Error timeout dari `http.Client` cocok dengan `context.DeadlineExceeded`, error yang sama dengan yang diberikan
context dari Bab 39 ketika waktunya habis, jadi `errors.Is` menemukannya menembus semua lapisan pembungkus.

Jalankan test dari folder itu. Server dari Bab 45 tidak perlu berjalan:

    go test -v

Setiap test lolos. `TestTimeout` butuh sekitar setengah detik, bukan 50 milidetik: `server.Close` menunggu handler yang sedang
tidur selesai sebelum kembali.

::: try-this
Di `exercises/46/05-items-client/client_test.go`, buat fake server di `TestAddSendsJSON` menjawab dengan `http.StatusOK`,
bukan `http.StatusCreated`, lalu jalankan test-nya. Apa kata pesan kegagalannya? Lalu, di `client.go`, ubah pemeriksaan di `do`
dari `response.StatusCode != want` menjadi `response.StatusCode < 200 || response.StatusCode > 299`, dan jalankan lagi. Mana
yang lebih baik: client yang ketat atau yang longgar? Kembalikan keduanya.
:::

## PR

Starter PR ada di `exercises/46/homework/`. Masing-masing bisa langsung dijalankan dan menampilkan pengganti. Soal 1 dan 2
berbicara dengan server PR-mu dari Bab 45: jalankan solusinya di `exercises/45/homework/solutions/` di terminal lain lebih
dulu. Soal 3 dan tantangannya memakai API item dari Bab 45.

::: homework
### Soal 1 — Client untuk API quote

Buka `exercises/46/homework/01-quote-client.go`. Tulis `getQuote`, yang meminta `GET /api/quotes/{id}` ke server quote dan
men-decode quote-nya. Status apa pun selain 200 adalah error yang menyebut status itu. `main` sudah selesai: dia membaca
`-id` dan mencetak quote-nya.

### Soal 2 — Client suhu

Buka `exercises/46/homework/02-convert-client.go`. Tulis `toFahrenheit`, yang mengirim `{"celsius": C}` ke `POST /api/convert`
dan mengembalikan nilai Fahrenheit-nya. Ketika statusnya bukan 200, kembalikan error dengan status dan pesan dari server.
`main` sudah selesai: dia mengonversi lima suhu, dan yang terakhir ditolak.

### Soal 3 — Banyak pencarian sekaligus

Buka `exercises/46/homework/03-many-searches.go`. Tulis `searchURL` dengan `url.Values`, dan `countMatches`, yang mengembalikan
berapa banyak item yang ditemukan sebuah pencarian. Lalu ubah loop di `main` supaya kelima pencarian berjalan pada saat
yang sama, masing-masing satu goroutine.

### Tantangan — Satu item, di-test

Buka folder `exercises/46/homework/04-get-item`, salinan client dari bab tadi. Tambahkan method `Get` ke client, perintah
`get ID` yang mencetak `4: Soap, quantity 3`, dan dua test dengan `httptest.NewServer`: satu di mana fake server mengirim
sebuah item, dan satu di mana fake server menjawab 404 dengan pesan error.
:::

Stuck atau sudah selesai? Buka [halaman solusi PR](46-calling-an-api-solutions.html).
