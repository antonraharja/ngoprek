# 46. Memanggil API — Solusi PR

Solusinya ada di `exercises/46/homework/solutions/`. Soal 1 sampai 3 berupa file tunggal, dijalankan dari `go-work`, dan
masing-masing butuh server yang berjalan di terminal lain, seperti yang disebutkan soalnya. Tantangannya berupa folder:
`cd` ke foldernya, lalu pakai `go run .` (dengan server berjalan) atau `go test -v` (tanpa server).

## Soal 1 — Client untuk API quote

**Soal.** Minta satu quote ke server quote, lalu decode.

**Cara berpikir.** Ini `listItems` dari bab tadi dengan path yang berbeda dan tipe yang berbeda: buat request, kirim, tutup
body, periksa status, decode. Path-nya memuat ID, jadi bangun dengan `fmt.Sprintf`. ID adalah angka, jadi tidak pernah perlu
di-escape. Setiap error dibungkus dengan `get quote N`, supaya pengguna tahu request mana yang gagal.

Jalankan server-nya lebih dulu, di terminal lain:

    go run exercises/45/homework/solutions/01-quotes-api.go

**Solusi yang dikerjakan.**

```go
func getQuote(ctx context.Context, client *http.Client, server string, id int) (quote, error) {
	address := fmt.Sprintf("%s/api/quotes/%d", server, id)
	request, err := http.NewRequestWithContext(ctx, "GET", address, nil)
	if err != nil {
		return quote{}, fmt.Errorf("get quote %d: %w", id, err)
	}

	response, err := client.Do(request)
	if err != nil {
		return quote{}, fmt.Errorf("get quote %d: %w", id, err)
	}
	defer response.Body.Close()

	if response.StatusCode != http.StatusOK {
		return quote{}, fmt.Errorf("get quote %d: the server replied %s", id, response.Status)
	}

	var q quote
	err = json.NewDecoder(response.Body).Decode(&q)
	if err != nil {
		return quote{}, fmt.Errorf("get quote %d: %w", id, err)
	}
	return q, nil
}
```

Dua kali jalan:

    go run exercises/46/homework/solutions/01-quote-client.go -id 2
    "Errors are values."
      - Rob Pike

    go run exercises/46/homework/solutions/01-quote-client.go -id 9
    Error: get quote 9: the server replied 404 Not Found
    exit status 1

**Kesalahan umum.**

- Tidak memeriksa status. Untuk `-id 9`, server mengirim `{"error": "..."}`, yang ter-decode menjadi `quote` tanpa error,
  karena client mengabaikan field yang tidak dikenal. Program mencetak quote kosong, `""`, dan mengaku berhasil.
- Menaruh `defer response.Body.Close()` sebelum pemeriksaan error. Ketika `client.Do` gagal, `response` bernilai `nil`, dan
  program crash ketika pemanggilan yang di-`defer` itu dijalankan.
- Memakai `http.Get`, yang tidak punya timeout. Di sini memang berjalan, tetapi `main` membuat client dengan timeout karena ada
  alasannya.

## Soal 2 — Client suhu

**Soal.** Kirim suhu sebagai JSON dengan `POST`, lalu baca jawabannya atau pesan error dari server.

**Cara berpikir.** Ini `addItem` dari bab tadi: marshal request-nya, bungkus byte-nya dengan `bytes.NewReader`, atur
`Content-Type`, kirim. Status yang diharapkan adalah 200, karena tidak ada yang dibuat. Untuk status lainnya, decode
`errorReply` dari body, dan beralih ke baris status ketika body-nya bukan JSON yang diharapkan, seperti yang dilakukan
`readAPIError`. `convertRequest` milik client memakai `float64` biasa. Pointer itu urusan server, karena server harus bisa
membedakan "tidak ada" dari `0`. Client selalu mengirim nilai.

Jalankan server-nya lebih dulu, di terminal lain:

    go run exercises/45/homework/solutions/02-convert-api.go

**Solusi yang dikerjakan.**

```go
func toFahrenheit(ctx context.Context, client *http.Client, server string, celsius float64) (float64, error) {
	body, err := json.Marshal(convertRequest{Celsius: celsius})
	if err != nil {
		return 0, fmt.Errorf("convert: %w", err)
	}

	request, err := http.NewRequestWithContext(ctx, "POST", server+"/api/convert", bytes.NewReader(body))
	if err != nil {
		return 0, fmt.Errorf("convert: %w", err)
	}
	request.Header.Set("Content-Type", "application/json")

	response, err := client.Do(request)
	if err != nil {
		return 0, fmt.Errorf("convert: %w", err)
	}
	defer response.Body.Close()

	if response.StatusCode != http.StatusOK {
		var reply errorReply
		err := json.NewDecoder(response.Body).Decode(&reply)
		if err != nil || reply.Error == "" {
			return 0, fmt.Errorf("convert: the server replied %s", response.Status)
		}
		return 0, fmt.Errorf("convert: the server replied %d: %s", response.StatusCode, reply.Error)
	}

	var reply convertReply
	err = json.NewDecoder(response.Body).Decode(&reply)
	if err != nil {
		return 0, fmt.Errorf("convert: %w", err)
	}
	return reply.Fahrenheit, nil
}
```

Output:

     -40.0 C =  -40.0 F
       0.0 C =   32.0 F
      21.5 C =   70.7 F
     100.0 C =  212.0 F
    -300.0 C: convert: the server replied 400: celsius cannot be below -273.15

Pembulatan ke satu angka desimal dilakukan oleh server. Client hanya mencetak.

**Kesalahan umum.**

- Memberikan `body` itu sendiri ke `http.NewRequestWithContext`. `[]byte` bukan reader, dan Go berhenti dengan
  `cannot use body (variable of type []byte) as io.Reader value`.
- Lupa header `Content-Type`. Server ini tidak memeriksanya, jadi programnya tetap berjalan, tetapi server lain menolak body
  JSON tanpa header itu.
- Mengharapkan 201, seperti di bab tadi. Setiap konversi lalu terlihat seperti error, dengan pesan
  `the server replied 200 OK`.

## Soal 3 — Banyak pencarian sekaligus

**Soal.** Bangun URL pencarian dengan aman, hitung hasilnya, dan jalankan pencarian-pencarian itu pada saat yang sama.

**Cara berpikir.** Tiga pekerjaan terpisah. `searchURL` adalah fungsi dari bab tadi, tanpa perubahan. `countMatches` adalah
`GET` yang men-decode daftar dan mengembalikan panjangnya. Untuk goroutine-nya, ikuti `04-check-urls.go`: beri setiap pencarian
tempatnya sendiri di `counts` dan di `errs`, supaya tidak ada dua goroutine yang menulis ke variabel yang sama, dan tidak butuh
mutex. Sejak Go 1.22, setiap putaran loop punya `i` dan `word` sendiri, jadi setiap goroutine melihat nilai yang benar.

Jalankan server item dari Bab 45 lebih dulu, di terminal lain.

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

Dengan item-item dari bab tadi, yaitu Rice, Green tea, dan Soap, output-nya:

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
  `go run -race` melaporkannya.
- Lupa `wg.Wait()`. `main` mencetak sebelum pencarian selesai, jadi sebagian besar hitungan menunjukkan 0, dan pendeteksi race
  melaporkan data race.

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

Dengan server Bab 45 yang sedang berjalan:

    go run . get 4
    4: Soap, quantity 3

    go run . get 9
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
Logging, konfigurasi, dan release](47-logging-config-shipping.html), menyiapkan program supaya siap dijalankan sungguhan: baris
log sebagai ganti `fmt.Println`, pengaturan dari luar kode, dan `.exe` untuk diberikan ke orang lain.
