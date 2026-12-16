# 29. Mencatat kejadian keamanan — Solusi PR

File-nya ada di `exercises/29/homework/solutions/`.

## Soal 1 — Pertanyaan untuk log

**Cara memikirkannya.** `jq` memilih entri dengan `select(...)` dan
mencetak field dengan `-r`. Menghitung paling mudah dengan shell:
`sort | uniq -c`.

**Contoh solusi.**

(a) Alamat dengan lebih dari tiga login gagal:

```bash
jq -r 'select(.event == "login_failed") | .ip' sample.log | sort | uniq -c | awk '$1 > 3'
```

          5 127.0.0.1

(b) Setiap event yang melibatkan `budi`:

```bash
jq -c 'select(.user == "budi") | {time: .time[11:19], event}' sample.log
```

    {"time":"12:21:14","event":"register"}
    {"time":"12:21:14","event":"private_snippet_denied"}
    {"time":"12:21:14","event":"private_snippet_denied"}
    {"time":"12:21:14","event":"delete_denied"}
    {"time":"12:21:14","event":"login_failed"}
    {"time":"12:21:14","event":"login_failed"}
    {"time":"12:21:14","event":"login_failed"}
    {"time":"12:21:14","event":"login_failed"}
    {"time":"12:21:14","event":"login_failed"}

Perhatikan apa yang tidak ada: entri `login_rate_limited` tidak punya
field `user` (limiter bertindak sebelum form dibaca), jadi entri itu
tidak cocok. Untuk melihatnya sebagai bagian dari cerita budi, kamu
menggabungkannya berdasarkan alamat dan waktu.

(c) Request per status code:

```bash
jq -r 'select(.msg == "request") | .status' sample.log | sort | uniq -c
```

          5 303
          5 401
          1 403
          3 404
          2 429

**Kesalahan umum.** `select(.user == "budi")` pada baris tanpa `user`
hasilnya false, bukan error. Query yang tidak menemukan apa-apa mungkin
adalah query pada nama field yang salah; periksa satu baris secara manual
(`head -3 sample.log | jq .`).

## Soal 2 — Review sebuah diff logging

**Cara memikirkannya.** Untuk setiap baris tanyakan: apakah baris itu
memuat rahasia atau data pribadi melebihi yang dibutuhkan, dan apakah
baris itu membantu menjawab "siapa melakukan apa, dari mana"?

**Contoh solusi.**

1. `a.logger.Debug("login attempt", "form", r.PostForm)`: **tolak.**
   Form-nya memuat password. Level debug tidak membantu: satu perubahan
   konfigurasi dan password itu masuk ke log production.
2. `login_failed` dengan `"reason", "no such user"`: **ubah.** Entri log
   boleh mengatakan lebih banyak daripada halamannya, jadi ini bukan
   kebocoran ke pengunjung. Tetapi v3 sudah mencatat `login_failed` untuk
   setiap kegagalan, jadi ini menulis entri kedua untuk percobaan yang
   sama, dan hitungan di Soal 1 akan menjadi dua kali lipat. Tambahkan
   alasannya sebagai field di satu entri yang sudah ada kalau kamu
   membutuhkannya.
3. `"session created", "token", token`: **tolak.** Token-nya adalah akses
   login. Catat `user_id` saja (atau event `login` yang sudah ada, yang
   sudah mencakupnya).
4. Log request dengan `"url", r.URL.String()`: **tolak** bagian ini.
   Query string bisa memuat kata pencarian dan, seperti yang ditunjukkan
   export akhir pekan, key. Pertahankan `r.URL.Path`.
5. `"cookie", r.Header.Get("Cookie")`: **tolak.** Itu session token lagi,
   untuk setiap request.
6. `"user_agent", r.UserAgent()`: **terima, kalau kamu membutuhkannya.**
   Ini membantu membedakan script dari browser saat ada insiden. Ini juga
   menambah data per baris; putuskan, dan catat keputusannya.

Lima dari enam baris akan membuat log-nya lebih buruk. Ini hasil biasa
dari prompt terbuka seperti "more logging": model menambahkan apa yang
ada di dekatnya. Test di `exercises/29/security_log_test.go` menangkap
1, 3 dan 5; review menangkap sisanya.

## Soal 3 — Uji entri rate limit

**Contoh solusi.** `exercises/29/homework/solutions/rate_limit_log_test.go`:

```go
func TestSecurityLogRateLimit(t *testing.T) {
	srv, logs := newLoggedServer(t)
	c := newClient(t, srv)
	form := url.Values{"name": {"budi"}, "password": {"wrong password"}}

	var codes []int
	for range 6 {
		code, _ := c.post("/login", form)
		codes = append(codes, code)
	}
	if codes[5] != http.StatusTooManyRequests {
		t.Fatalf("status codes %v, want the sixth to be 429", codes)
	}

	counts := map[string]int{}
	for _, e := range securityEvents(t, logs) {
		counts[e["event"].(string)]++
	}
	if counts["login_failed"] != 5 || counts["login_rate_limited"] != 1 {
		t.Errorf("got %v, want 5 login_failed and 1 login_rate_limited", counts)
	}
}
```

Dengan `security_log_test.go` di folder yang sama:

```bash
go test -race -run SecurityLogRateLimit -v ./...
```

    --- PASS: TestSecurityLogRateLimit (4.28s)
    ok  	example.com/snipbox	6.231s

Test ini butuh empat detik karena setiap login gagal menjalankan bcrypt;
test-nya memang lambat, seperti serangan yang digambarkannya.

## Tantangan — Sebuah alert

**Contoh solusi.**

```bash
tail -n 1000 snipbox.log \
  | jq -r 'select(.event == "login_failed") | .user' \
  | sort | uniq -c \
  | awk -v max=20 '$1 > max { print "WARNING: " $1 " failed logins for " $2 }'
```

Dijalankan dengan `max=3` pada `sample.log`:

    WARNING: 5 failed logins for budi

Jalankan setiap menit dari cron atau timer systemd, dan kirim output-nya
ke tempat yang dibaca seseorang.

Yang terlewat olehnya:

- **Penebakan lambat.** Dua puluh percobaan per menit ada di bawah
  ambang batas, begitu juga lima per menit dari masing-masing seratus
  alamat; 1000 baris terakhir mencakup rentang waktu yang berubah-ubah.
- **Banyak akun, satu password masing-masing** ("password spraying"):
  satu kegagalan per nama user tidak pernah mencapai ambang batas. Hitung
  per alamat juga.
- **Tebakan yang berhasil.** Alert-nya menghitung kegagalan; baris yang
  penting adalah `login` yang mengikutinya. Pemeriksaan untuk "`login`
  oleh user yang punya lebih dari N `login_failed` dalam 10 menit
  sebelumnya" menemukannya.
- **Log yang di-rotate atau dipotong**, dan apa pun saat log-nya tidak
  berada di tempat yang dicari perintah itu.

Alert adalah heuristik. Tetap saja jauh lebih baik daripada satu baris
saat start milik versi akhir pekan.
