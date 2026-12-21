# 46. Memanggil API — Solusi PR

Solusinya ada di `exercises/46/homework/solutions/`. Keduanya berupa file tunggal, dijalankan dari folder `Go`-mu, dan
masing-masing butuh server yang berjalan di terminal lain, seperti yang disebutkan soalnya.

## Soal 1 — Client untuk API quote

**Soal.** Minta satu quote ke server quote, lalu decode.

**Cara berpikir.** Ini `listItems` dari bab tadi dengan path yang berbeda dan tipe yang berbeda: buat request, kirim, tutup
body, periksa status, decode. Path-nya memuat ID, jadi bangun dengan `fmt.Sprintf`. ID adalah angka, jadi tidak pernah perlu
di-escape. Setiap error dibungkus dengan `get quote N`, supaya pengguna tahu request mana yang gagal.

Hentikan server item kalau masih berjalan, karena server ini memakai port yang sama, lalu jalankan server ini di terminal
lain:

```bash
go run exercises/45/homework/solutions/01-quotes-api.go
```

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

```bash
go run exercises/46/homework/solutions/01-quote-client.go -id 2
```

Output:

    "Errors are values."
      - Rob Pike

```bash
go run exercises/46/homework/solutions/01-quote-client.go -id 9
```

Output:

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

Hentikan server item kalau masih berjalan, karena server ini memakai port yang sama, lalu jalankan server ini di terminal
lain:

```bash
go run exercises/45/homework/solutions/02-convert-api.go
```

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

## Selesai?

Sekarang program-programmu bisa mengirim request dengan timeout, membangun URL dengan aman, mengirim dan membaca JSON,
memeriksa status, dan meneruskan pesan dari server. Bab 46 berlanjut di [46a. Banyak request dan client yang
di-test](46a-tested-client.html), yang mengirim beberapa request sekaligus dan men-test client tanpa server sungguhan.
