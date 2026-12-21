# 46a. Banyak request dan client yang di-test

Bab 46 mengirim satu request setiap kali, dengan lima langkah yang sama setiap kali: buat request, kirim, tutup body, periksa
status, decode. Halaman ini mengirim banyak request sekaligus dengan goroutine, menyatukan kelima langkah itu ke dalam tipe
client, dan men-test client itu terhadap fake server, jadi test-nya tidak butuh server sungguhan.

Contoh-contohnya memakai API item dari Bab 45a, seperti sebelumnya. Jalankan server itu di terminalnya sendiri kalau belum
berjalan:

```bash
cd exercises/45/03-items-api
go run .
```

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

Tanpa argumen, program ini memeriksa lima URL di komputermu sendiri:

```bash
go run exercises/46/04-check-urls.go
```

Waktunya berbeda di setiap kali jalan, dan di komputermu bisa jauh lebih lama.

Output:

    200 OK           http://localhost:8080/api/items (2ms)
    200 OK           http://localhost:8080/api/items/1 (2ms)
    404 Not Found    http://localhost:8080/api/items/999 (2ms)
    404 Not Found    http://localhost:8080/nothing (2ms)
    FAILED http://localhost:9999/
           Get "http://localhost:9999/": dial tcp [::1]:9999: connectex: No connection could be made because the target machine actively refused it.
    All done in 2.03s

Tidak ada yang mendengarkan di port 9999, jadi request itu gagal. Di Windows, koneksi yang ditolak bisa butuh sekitar dua
detik sampai dilaporkan, dan seluruh program berjalan kira-kira selama satu request lambat itu, bukan jumlah dari kelimanya. Di
Ubuntu, error-nya diakhiri `connect: connection refused` dan langsung kembali, jadi program selesai dalam beberapa milidetik.
Kalau dijalankan satu per satu, URL-URL yang lambat akan terus bertambah waktunya.

Kamu juga bisa memberikan URL-mu sendiri, seperti `https://go.dev`, kalau sedang online. Program yang memeriksa ratusan URL
sebaiknya tidak memulai ratusan request sekaligus: pakai worker pool dari Bab 38 untuk membatasi berapa banyak yang berjalan
pada saat yang sama.

## Tipe client

Fungsi-fungsi di Bab 46 mengulang langkah yang sama, dengan alamat server dan client yang diberikan setiap kali.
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

Satu method, `do`, memuat kelima langkah dari Bab 46 sekali saja. Method ini menerima method dan path, input yang dikirim sebagai JSON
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
`signal.NotifyContext`, seperti di Bab 39a, jadi Ctrl+C membatalkan request yang masih menunggu. Jalankan dari foldernya:

```bash
cd exercises/46/05-items-client
go run . list
```

Output:

      1  Rice                   2
      2  Green tea              1
      4  Soap                   3

```bash
go run . delete 9
```

Output:

    Error: delete item 9: the server replied 404: no item has the id 9
    exit status 1

```bash
go run . add Milk
```

Output:

    Usage:
      go run . [-server URL] list
      go run . [-server URL] add NAME QUANTITY
      go run . [-server URL] delete ID
      -server string
            address of the items server (default "http://localhost:8080")
    exit status 2

Pesan dari server sendiri sampai ke pengguna, dibungkus dengan keterangan tentang apa yang sedang dilakukan client.

## Men-test client dengan httptest.NewServer

Untuk men-test client, kamu butuh server, dan server yang asli bukan pilihan yang bagus: datanya berubah-ubah, dan mungkin saja
server itu tidak sedang berjalan. Bab 45b memakai `httptest.NewRecorder` untuk men-test handler tanpa jaringan. Untuk client,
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
context dari Bab 39a ketika waktunya habis, jadi `errors.Is` menemukannya menembus semua lapisan pembungkus.

Jalankan test dari folder itu. Server dari Bab 45a tidak perlu berjalan:

```bash
go test -v
```

Setiap test lolos. `TestTimeout` butuh sekitar setengah detik, bukan 50 milidetik: `server.Close` menunggu handler yang sedang
tidur selesai sebelum kembali.

::: try-this
Di `exercises/46/05-items-client/client_test.go`, buat fake server di `TestAddSendsJSON` menjawab dengan `http.StatusOK`,
bukan `http.StatusCreated`, lalu jalankan test-nya. Apa kata pesan kegagalannya? Lalu, di `client.go`, ubah pemeriksaan di `do`
dari `response.StatusCode != want` menjadi `response.StatusCode < 200 || response.StatusCode > 299`, dan jalankan lagi. Mana
yang lebih baik: client yang ketat atau yang longgar? Kembalikan keduanya.
:::

## PR

Starter PR ada di `exercises/46/homework/`. Masing-masing bisa langsung dijalankan dan menampilkan pengganti. Soal 1 dan
tantangannya memakai API item dari Bab 45a. Soal 2 berbicara dengan server quote dari PR 45a: hentikan dulu server item dengan
Ctrl+C, karena keduanya memakai port 8080, lalu jalankan `exercises/45/homework/solutions/01-quotes-api.go` di terminal lain.

::: homework
### Soal 1 — Banyak pencarian sekaligus

Buka `exercises/46/homework/03-many-searches.go`. Tulis `searchURL` dengan `url.Values`, seperti di Bab 46, dan `countMatches`, yang mengembalikan
berapa banyak item yang ditemukan sebuah pencarian. Lalu ubah loop di `main` supaya kelima pencarian berjalan pada saat
yang sama, masing-masing satu goroutine.

### Soal 2 — Tipe client untuk API quote

Buka `exercises/46/homework/05-quote-client-type.go`. Tipe `quoteClient` dan `newQuoteClient` sudah ditulis untukmu.
Tulis satu method, `getJSON`, yang mengirim `GET` untuk sebuah path, memeriksa status 200, dan men-decode jawabannya. Lalu
tulis `List` dan `Get` dengan method itu, masing-masing beberapa baris. `main` sudah selesai: dia mencetak berapa banyak quote
yang ada, lalu meminta quote 2 dan quote 9.

### Tantangan — Satu item, di-test

Buka folder `exercises/46/homework/04-get-item`, salinan client dari halaman ini. Tambahkan method `Get` ke client, perintah
`get ID` yang mencetak baris seperti `4: Soap, quantity 3`, dan dua test dengan `httptest.NewServer`: satu di mana fake server mengirim
sebuah item, dan satu di mana fake server menjawab 404 dengan pesan error.
:::

Buntu atau sudah selesai? Buka [halaman solusi PR](46a-tested-client-solutions.html).

Itulah akhir Bab 46. Bab berikutnya adalah [Bab 47 — Logging dan pengaturan](47-logging-config-shipping.html).
