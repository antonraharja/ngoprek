# 46a. Banyak request dan client yang di-test — Solusi PR

Solusinya ada di `exercises/46/homework/solutions/`. Soal 1 dan 2 berupa file tunggal, dijalankan dari folder `Go`-mu, dan
masing-masing butuh server yang berjalan di terminal lain, seperti yang disebutkan soalnya. Tantangannya berupa folder:
`cd` ke foldernya, lalu pakai `go run .` (dengan server berjalan) atau `go test -v` (tanpa server).

## Soal 1 — Banyak pencarian sekaligus

**Soal.** Bangun URL pencarian dengan aman, hitung hasilnya, dan jalankan pencarian-pencarian itu pada saat yang sama.

**Cara berpikir.** Tiga pekerjaan terpisah. `searchURL` adalah fungsi dari Bab 46, tanpa perubahan. `countMatches` adalah
`GET` yang men-decode daftar dan mengembalikan panjangnya. Untuk goroutine-nya, ikuti `04-check-urls.go`: beri setiap pencarian
tempatnya sendiri di `counts` dan di `errs`, supaya tidak ada dua goroutine yang menulis ke variabel yang sama, dan tidak butuh
mutex. Sejak Go 1.22, setiap putaran loop punya `i` dan `word` sendiri, jadi setiap goroutine melihat nilai yang benar.

Jalankan server item dari Bab 45a lebih dulu, di terminal lain.

**Solusi yang dikerjakan.**

```go
func searchURL(server string, words string) (string, error) {
	u, err := url.Parse(server)
	if err != nil {
		return "", fmt.Errorf("the server address %q is not valid: %w", server, err)
	}
	u = u.JoinPath("api", "items")

	query := url.Values{}
	query.Set("q", words)
	u.RawQuery = query.Encode()

	return u.String(), nil
}

func countMatches(ctx context.Context, client *http.Client, address string) (int, error) {
	request, err := http.NewRequestWithContext(ctx, "GET", address, nil)
	if err != nil {
		return 0, err
	}

	response, err := client.Do(request)
	if err != nil {
		return 0, err
	}
	defer response.Body.Close()

	if response.StatusCode != http.StatusOK {
		return 0, fmt.Errorf("the server replied %s", response.Status)
	}

	var items []item
	err = json.NewDecoder(response.Body).Decode(&items)
	if err != nil {
		return 0, err
	}
	return len(items), nil
}
```

Dan di `main`, menggantikan loop yang menjalankan pencarian satu per satu:

```go
var wg sync.WaitGroup
for i, word := range words {
	wg.Go(func() {
		// Each goroutine writes only its own place in the slices.
		counts[i], errs[i] = searchOne(ctx, client, *server, word)
	})
}
wg.Wait()
```

Dengan item-item dari Bab 46, yaitu Rice, Green tea, dan Soap:

```bash
go run exercises/46/homework/solutions/03-many-searches.go
```

Output:

    "rice"          1 found
    "tea"           1 found
    "green tea"     1 found
    "salt & pepper" 0 found
    "SOAP"          1 found

`SOAP` menemukan `Soap` karena server mengubah kedua sisinya menjadi huruf kecil. Hasilnya keluar sesuai urutan kata-katanya,
tidak peduli pencarian mana yang selesai lebih dulu.

**Kesalahan umum.**

- Membangun alamat dengan `server + "/api/items?q=" + words`. Di `salt & pepper`, `&` memulai parameter query baru, jadi
  server hanya mencari `salt `, dan spasi sebenarnya sama sekali tidak boleh ada di dalam URL.
- Memakai `append` dari goroutine-goroutine untuk mengumpulkan hasil. Itu race pada slice bersama dari Bab 38, dan
  `go run -race` melaporkannya (di Windows hanya dengan compiler C, seperti yang dijelaskan Bab 38).
- Lupa `wg.Wait()`. `main` mencetak sebelum pencarian selesai, jadi sebagian besar hitungan menunjukkan 0, dan pendeteksi race
  melaporkan data race.

## Soal 2 — Tipe client untuk API quote

**Soal.** Tulis tipe client kecil untuk server quote, dengan satu method yang memuat langkah-langkahnya dan dua method yang
memakainya.

**Cara berpikir.** Ini `do` dari `05-items-client`, dibuat lebih kecil. Server quote hanya punya route `GET` dan tidak
mengirim body yang kamu butuhkan ketika ada error, jadi `getJSON` hanya menerima path dan tempat untuk men-decode. Method ini
membuat request dari `c.baseURL` dan path-nya, mengirimnya dengan `c.httpClient`, menutup body, memeriksa 200, lalu
men-decode. `output` bertipe `any`, jadi `List` memberikan pointer ke slice dan `Get` pointer ke satu quote, dan `Decode`
mengisi yang mana pun yang dia terima. Pembungkusan error, `list quotes` atau `get quote N`, tempatnya di `List` dan `Get`,
karena hanya merekalah yang tahu apa yang diminta pengguna.

Hentikan server item kalau masih berjalan, lalu jalankan server quote di terminal lain:

```bash
go run exercises/45/homework/solutions/01-quotes-api.go
```

**Solusi yang dikerjakan.**

```go
// getJSON sends a GET for path and decodes a 200 reply into output.
func (c *quoteClient) getJSON(ctx context.Context, path string, output any) error {
	request, err := http.NewRequestWithContext(ctx, "GET", c.baseURL+path, nil)
	if err != nil {
		return err
	}

	response, err := c.httpClient.Do(request)
	if err != nil {
		return err
	}
	defer response.Body.Close()

	if response.StatusCode != http.StatusOK {
		return fmt.Errorf("the server replied %s", response.Status)
	}

	err = json.NewDecoder(response.Body).Decode(output)
	if err != nil {
		return fmt.Errorf("the reply is not valid JSON: %w", err)
	}
	return nil
}

// List returns every quote.
func (c *quoteClient) List(ctx context.Context) ([]quote, error) {
	var quotes []quote
	err := c.getJSON(ctx, "/api/quotes", &quotes)
	if err != nil {
		return nil, fmt.Errorf("list quotes: %w", err)
	}
	return quotes, nil
}

// Get returns the quote with this ID.
func (c *quoteClient) Get(ctx context.Context, id int) (quote, error) {
	var q quote
	err := c.getJSON(ctx, fmt.Sprintf("/api/quotes/%d", id), &q)
	if err != nil {
		return quote{}, fmt.Errorf("get quote %d: %w", id, err)
	}
	return q, nil
}
```

```bash
go run exercises/46/homework/solutions/05-quote-client-type.go
```

Output:

    Quotes: 3
    2: "Errors are values." - Rob Pike
    Error: get quote 9: the server replied 404 Not Found

Quote 9 tidak ada, jadi `main` mencetak error-nya lalu lanjut.

**Kesalahan umum.**

- Memberikan `quotes`, bukan `&quotes`, ke `getJSON`. Kodenya bisa di-compile, karena nilai apa pun muat di `any`, tetapi
  `Decode` tidak bisa mengisi nilai yang bukan pointer, dan program berhenti dengan
  `list quotes: the reply is not valid JSON: json: Unmarshal(non-pointer []main.quote)`.
- Membuat `http.Client` baru di dalam `getJSON`. Ini berjalan, tetapi setiap request lalu punya client sendiri, dan timeout
  yang diatur di `newQuoteClient` bukan yang dipakai.
- Membungkus error di `getJSON` dengan `get quote`. `List` yang gagal lalu akan menyebut `get quote`, padahal bukan itu yang
  diminta pengguna.

## Tantangan — Satu item, di-test

**Soal.** Tambahkan `Get` ke client, perintah `get`, dan test terhadap fake server.

**Cara berpikir.** Dengan adanya `do`, `Get` adalah `List` dengan path yang memuat ID, seperti `Delete`, dan sebuah `item`
sebagai tempat men-decode. Perintah `get` meniru `delete`: periksa bahwa argumennya tepat satu, ubah menjadi angka, panggil
client. Untuk test-nya, tiru `TestList` dan `TestErrorReplies`. Fake server di `TestGet` memeriksa method dan path yang
dikirim kepadanya, supaya path yang salah di `Get` membuat test gagal. `TestGetNotFound` memeriksa bahwa pesan dari server
tetap utuh sampai masuk ke `*apiError`.

**Solusi yang dikerjakan.** Di `client.go`:

```go
// Get returns the item with this ID.
func (c *apiClient) Get(ctx context.Context, id int) (item, error) {
	var it item
	path := fmt.Sprintf("/api/items/%d", id)
	err := c.do(ctx, "GET", path, nil, http.StatusOK, &it)
	if err != nil {
		return item{}, fmt.Errorf("get item %d: %w", id, err)
	}
	return it, nil
}
```

Di `run`, di `main.go`:

```go
case "get":
	if len(args) != 2 {
		return errUsage
	}
	id, err := strconv.Atoi(args[1])
	if err != nil {
		return fmt.Errorf("the id %q is not a whole number", args[1])
	}
	it, err := client.Get(ctx, id)
	if err != nil {
		return err
	}
	fmt.Printf("%d: %s, quantity %d\n", it.ID, it.Name, it.Quantity)
	return nil
```

Di `client_test.go`:

```go
func TestGet(t *testing.T) {
	server := httptest.NewServer(http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		if r.Method != "GET" || r.URL.Path != "/api/items/4" {
			t.Errorf("got %s %s, want GET /api/items/4", r.Method, r.URL.Path)
		}
		w.Header().Set("Content-Type", "application/json")
		fmt.Fprintln(w, `{"id": 4, "name": "Soap", "quantity": 3}`)
	}))
	defer server.Close()

	got, err := newAPIClient(server.URL).Get(context.Background(), 4)
	if err != nil {
		t.Fatalf("Get: %v", err)
	}
	want := item{ID: 4, Name: "Soap", Quantity: 3}
	if got != want {
		t.Errorf("got %+v, want %+v", got, want)
	}
}

func TestGetNotFound(t *testing.T) {
	server := httptest.NewServer(http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		w.Header().Set("Content-Type", "application/json")
		w.WriteHeader(http.StatusNotFound)
		fmt.Fprintln(w, `{"error": "no item has the id 9"}`)
	}))
	defer server.Close()

	_, err := newAPIClient(server.URL).Get(context.Background(), 9)

	var replyErr *apiError
	if !errors.As(err, &replyErr) {
		t.Fatalf("error = %v, want an *apiError", err)
	}
	if replyErr.Status != http.StatusNotFound {
		t.Errorf("Status = %d, want %d", replyErr.Status, http.StatusNotFound)
	}
	want := "no item has the id 9"
	if replyErr.Message != want {
		t.Errorf("Message = %q, want %q", replyErr.Message, want)
	}
}
```

Dengan server Bab 45a yang sedang berjalan:

```bash
go run . get 4
```

Output:

    4: Soap, quantity 3

```bash
go run . get 9
```

Output:

    Error: get item 9: the server replied 404: no item has the id 9
    exit status 1

`go test -v` meloloskan semua test, baik server-nya berjalan maupun tidak.

**Kesalahan umum.**

- Di fake server, memanggil `w.WriteHeader` setelah `fmt.Fprintln`. Status-nya lalu sudah terlanjur 200, client men-decode
  JSON error itu sebagai item, dan `TestGetNotFound` gagal dengan `want an *apiError`. Header, lalu status, lalu body, seperti
  di Bab 41.
- Menulis `t.Fatalf` di dalam handler fake server. Handler itu berjalan di goroutine lain, dan `t.Fatalf` hanya boleh
  dipanggil dari goroutine milik test itu sendiri. Pakai `t.Errorf` di sana.

## Selesai?

Sekarang program-programmu bisa memanggil API: dengan timeout, URL yang aman, JSON ke dua arah, status yang diperiksa, pesan
server yang diteruskan, beberapa request sekaligus, dan test yang tidak butuh server sungguhan. Bab berikutnya, [Bab 47 —
Logging dan pengaturan](47-logging-config-shipping.html), menyiapkan program supaya siap dijalankan sungguhan: baris
log sebagai ganti `fmt.Println`, pengaturan dari luar kode, dan satu file program untuk diberikan ke orang lain.
