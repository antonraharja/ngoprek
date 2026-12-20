# 29. Mencatat kejadian keamanan

Perbaikan di Bab 28 menutup lubang-lubang yang sudah diketahui. Serangan
berikutnya akan mencoba hal lain, dan satu-satunya cara untuk melihatnya
adalah log. Saat versi akhir pekan diserang di Bab 26, log-nya hanya
berisi ini, untuk setiap request di bab itu:

    2026/12/16 12:02:35 listening on localhost:4000

Satu baris saat start, lalu tidak ada apa-apa. Lima puluh password salah
untuk `ana`, pembacaan snippet private-nya, pemeriksaan halaman debug:
tidak satu pun meninggalkan jejak. Tidak ada yang akan tahu itu terjadi,
atau kapan, atau dari mana.

Bab ini menambahkan log yang menjawab pertanyaan-pertanyaan itu, seperti
yang dimiliki versi finished (v3), dan membahas apa yang tidak boleh
pernah ada di dalamnya.

## Kejadian yang mana

**Kejadian keamanan** (security event) adalah apa pun yang mengubah siapa
boleh melakukan apa, atau yang menunjukkan seseorang mencoba melakukan
apa yang tidak boleh ia lakukan. Untuk Snipbox:

| Event | Level | Kapan | Field |
|---|---|---|---|
| `register` | INFO | sebuah akun dibuat | `user`, `ip` |
| `login` | INFO | login berhasil | `user`, `ip` |
| `login_failed` | WARN | nama atau password salah | `user` (seperti yang diketik), `ip` |
| `login_rate_limited` | WARN | terlalu banyak percobaan dari satu alamat | `ip` |
| `logout` | INFO | sebuah session diakhiri | `user`, `ip` |
| `cross_origin_rejected` | WARN | POST dari origin lain ditolak | `method`, `path`, `ip`, `origin`, `sec_fetch_site` |
| `private_snippet_denied` | WARN | seseorang meminta snippet private yang bukan miliknya | `snippet`, `user`, `ip` |
| `delete_denied` | WARN | seseorang mencoba menghapus snippet yang bukan miliknya | `snippet`, `user`, `ip` |

Keberhasilan juga ada di daftar. Login gagal yang diikuti login berhasil
dari alamat yang sama adalah baris yang memberitahumu bahwa sebuah
password berhasil ditebak. Penolakan berlevel WARN, supaya bisa dihitung
dan dibuatkan alert secara terpisah.

Setiap entri menjawab: apa yang terjadi, terhadap akun atau objek mana,
dari mana, dan kapan (logger menambahkan waktunya).

## Log terstruktur dengan log/slog

Versi akhir pekan memakai package `log`: baris-baris teks. Teks enak
dibaca tetapi buruk untuk dicari. v3 memakai `log/slog` dari standard
library dengan handler JSON-nya, dibuat sekali di `main`:

```go
logger := slog.New(slog.NewJSONHandler(os.Stdout, nil))
```

lalu diberikan ke app, yang mencatat pasangan key-value:

```go
a.logger.Warn("security", "event", "login_failed", "user", name, "ip", ip)
```

Setiap entri keamanan punya pesan `security` dan field `event`. Dengan
begitu "semua kejadian keamanan" cukup satu filter, dan "semua login
gagal" filter lain. Output-nya satu objek JSON per baris:

    {"time":"2026-12-16T12:21:14.525782337+07:00","level":"WARN","msg":"security","event":"login_failed","user":"budi","ip":"127.0.0.1"}

Menulis ke standard output, bukan ke file, menyerahkan pertanyaan ke
mana log-nya pergi kepada apa pun yang menjalankan program: terminal
sekarang, journal systemd atau container runtime di server (Bab 30).

Prompt untuk menambahkan ini ke app yang belum punya logging keamanan:

```text
Add security event logging with log/slog (JSON handler, standard output).
Create the logger in main and pass it to the app; do not use a global.

Log these events with the message "security" and a field "event":
register, login, login_failed, login_rate_limited, logout,
cross_origin_rejected, private_snippet_denied, delete_denied.
Fields: user (name, not id) where known, ip, and the snippet id for
snippet events. Successes at INFO, failures and denials at WARN.

Never log: passwords, session tokens or cookies, form bodies, query
strings, or error text that can contain a URL.

Add tests that a failed login writes a login_failed entry and that the
password does not appear in the log.
```

Sebutkan nama event-nya. Prompt yang hanya berbunyi "add logging for
security events" mendapat sekumpulan event yang masuk akal dari Claude,
tetapi berbeda setiap kali, dengan nama field yang berbeda pula, dan log
yang nama event-nya berubah antar release sulit dicari.

## Satu run, dan log-nya

Jalankan v3 dan peragakan sebuah insiden: `ana` dan `budi` register, ana
menyimpan snippet private, budi mencoba membaca dan menghapusnya, situs
lain mencoba membuat browser ana menghapusnya, ana logout lalu login
lagi, dan seseorang menebak password budi tujuh kali. Entri keamanannya,
berurutan:

    {"time":"2026-12-16T12:21:14.14510017+07:00","level":"INFO","msg":"security","event":"register","user":"ana","ip":"127.0.0.1"}
    {"time":"2026-12-16T12:21:14.252211085+07:00","level":"INFO","msg":"security","event":"register","user":"budi","ip":"127.0.0.1"}
    {"time":"2026-12-16T12:21:14.273795946+07:00","level":"WARN","msg":"security","event":"private_snippet_denied","snippet":1,"user":"budi","ip":"127.0.0.1"}
    {"time":"2026-12-16T12:21:14.28325509+07:00","level":"WARN","msg":"security","event":"private_snippet_denied","snippet":1,"user":"budi","ip":"127.0.0.1"}
    {"time":"2026-12-16T12:21:14.293778488+07:00","level":"WARN","msg":"security","event":"delete_denied","snippet":1,"user":"budi","ip":"127.0.0.1"}
    {"time":"2026-12-16T12:21:14.302177571+07:00","level":"WARN","msg":"security","event":"cross_origin_rejected","method":"POST","path":"/snippets/1/delete","ip":"127.0.0.1","origin":"https://evil.example.net","sec_fetch_site":"cross-site"}
    {"time":"2026-12-16T12:21:14.310849959+07:00","level":"INFO","msg":"security","event":"logout","user":"ana","ip":"127.0.0.1"}
    {"time":"2026-12-16T12:21:14.415917685+07:00","level":"INFO","msg":"security","event":"login","user":"ana","ip":"127.0.0.1"}
    {"time":"2026-12-16T12:21:14.525782337+07:00","level":"WARN","msg":"security","event":"login_failed","user":"budi","ip":"127.0.0.1"}
    ...
    {"time":"2026-12-16T12:21:14.861346287+07:00","level":"WARN","msg":"security","event":"login_failed","user":"budi","ip":"127.0.0.1"}
    {"time":"2026-12-16T12:21:14.869209876+07:00","level":"WARN","msg":"security","event":"login_rate_limited","ip":"127.0.0.1"}
    {"time":"2026-12-16T12:21:14.876699112+07:00","level":"WARN","msg":"security","event":"login_rate_limited","ip":"127.0.0.1"}

Log lengkapnya, dengan baris-baris request di antaranya, ada di
`exercises/29/sample.log`. Setiap alamat adalah `127.0.0.1` karena setiap
request datang dari mesin yang sama; di server, alamatnya berbeda-beda.

## Membaca log

`jq` membaca baris-baris JSON. Install dari package manager-mu
(`brew install jq`, `apt install jq`, `winget install jqlang.jq`).
Berapa banyak setiap event:

```bash
jq -r 'select(.msg == "security") | .event' sample.log | sort | uniq -c | sort -rn
```

          5 login_failed
          2 register
          2 private_snippet_denied
          2 login_rate_limited
          1 logout
          1 login
          1 delete_denied
          1 cross_origin_rejected

Semua warning sebagai tabel:

```bash
jq -r 'select(.msg == "security" and .level == "WARN") | [.time[11:19], .event, .user // "-", .ip] | @tsv' sample.log
```

    12:21:14	private_snippet_denied	budi	127.0.0.1
    12:21:14	private_snippet_denied	budi	127.0.0.1
    12:21:14	delete_denied	budi	127.0.0.1
    12:21:14	cross_origin_rejected	-	127.0.0.1
    12:21:14	login_failed	budi	127.0.0.1
    12:21:14	login_failed	budi	127.0.0.1
    12:21:14	login_failed	budi	127.0.0.1
    12:21:14	login_failed	budi	127.0.0.1
    12:21:14	login_failed	budi	127.0.0.1
    12:21:14	login_rate_limited	-	127.0.0.1
    12:21:14	login_rate_limited	-	127.0.0.1

`.user // "-"` mencetak `-` kalau field-nya tidak ada. Tanpa `jq`,
`grep` bisa dipakai pada nama field yang tetap:

```bash
grep -c '"event":"login_failed"' sample.log
```

    5

Ini juga pekerjaan yang cocok untuk Claude: tidak perlu menempelkan
apa-apa, tunjuk saja file-nya.

```text
Read sample.log. Summarise the security events: who did what, from
which addresses, in what order. Flag anything that looks like an attack,
and say which log lines support each conclusion.
```

"Which log lines support each conclusion" membuat ringkasannya bisa
diperiksa, dengan alasan yang sama seperti reproduksi di Bab 25.

::: try-this
Jalankan v3 dan request-request dari `exercises/26/requests.sh`
terhadapnya (script itu memakai `localhost:4000`). Lalu pakai `jq` untuk
menampilkan setiap kejadian keamanan yang disebabkan script itu.
Serangan mana dari script itu yang tidak meninggalkan entri keamanan,
dan kenapa itu bisa diterima?
:::

## Yang tidak boleh pernah ada di log

Log itu disalin: ke layanan log, ke backup, ke tiket, ke dalam prompt.
Apa pun yang ada di dalamnya punya pembaca sebanyak log itu sendiri.
Jadi:

- **Password**, termasuk yang salah. Password yang salah sering kali
  adalah password yang benar untuk akun lain, atau password user itu
  dengan salah ketik.
- **Session token dan cookie.** Token di log adalah akses login bagi
  siapa pun yang membaca log itu. v3 mencatat nama user, tidak pernah
  cookie-nya.
- **Body request dan form lengkap.** Isinya password dan body snippet,
  yang mungkin private.
- **Query string.** Log request v3 menulis `r.URL.Path`, bukan
  `r.URL.String()`. `/export?key=...` dari versi akhir pekan adalah
  contoh rahasia di dalam query string.
- **Teks error yang belum kamu baca.** Bab 28 menemukan bahwa error dari
  `http.Client` dimulai dengan URL request, dan URL webhook adalah
  rahasia.
- **Data pribadi melebihi yang dibutuhkan.** Nama user dan sebuah alamat
  sudah menjawab "siapa dan dari mana". Alamat email, user agent lengkap,
  dan lokasi biasanya tidak menambah apa-apa.

`exercises/29/security_log_test.go` mengubah dua aturan ini menjadi test.
Ia menjalankan app dengan log yang ditulis ke sebuah buffer, lalu
memeriksa bahwa login yang gagal menghasilkan entri `login_failed` untuk
user yang benar, dan bahwa password maupun session cookie tidak muncul
di mana pun di log:

```bash
go test -race -run SecurityLog -v ./...
```

    --- PASS: TestSecurityLogFailedLogin (2.09s)
    --- PASS: TestSecurityLogNoSessionToken (1.15s)
    ok  	example.com/snipbox	5.163s

Untuk memeriksa bahwa test-nya bisa gagal, tambahkan
`"password", password` ke baris `login_failed` lalu jalankan lagi:

    --- FAIL: TestSecurityLogFailedLogin (0.14s)
        security_log_test.go:82: the password is in the log
    FAIL

Lalu hapus lagi. Test yang menjaga aturan seperti ini lebih berharga
daripada aturan di `CLAUDE.md`: lain kali Claude menambahkan "more
logging to debug login problems", test-nya gagal.

::: note
Handler JSON juga melindungi dari **log injection**. Nama user yang
berisi newline dan entri palsu tetap berada di dalam satu nilai string
(`"user":"nobody\n{\"level\":...}"`); lihat Bab 26, Soal 3. Dengan
`log.Printf` dan format teks, input yang sama akan memulai baris baru.
:::

## Rate limit untuk login

Log yang menunjukkan seribu login gagal itu bagus; server yang
membiarkannya tidak. v3 membatasi percobaan login per alamat client:
lima per menit. Limiter-nya adalah map dari alamat ke sebuah penghitung
dan waktu reset, dijaga oleh mutex (`middleware.go`):

```go
func (l *limiter) allow(key string) bool {
	l.mu.Lock()
	defer l.mu.Unlock()
	now := time.Now()
	// Drop old buckets so the map does not grow without limit.
	for k, b := range l.seen {
		if now.After(b.reset) {
			delete(l.seen, k)
		}
	}
	b, ok := l.seen[key]
	if !ok {
		b = &bucket{reset: now.Add(l.window)}
		l.seen[key] = b
	}
	b.count++
	return b.count <= l.max
}
```

`login` menanyainya lebih dulu, dan menjawab `429 Too Many Requests`
dengan header `Retry-After` kalau alamat itu sudah melewati batas. Login
yang berhasil me-reset penghitung untuk alamat itu. Hasilnya, tujuh
password salah berturut-turut:

    401 401 401 401 401 429 429

Pilihan-pilihan yang perlu diketahui, dan disebutkan di prompt kalau kamu
menginginkannya berbeda:

- **Per alamat, bukan per akun.** Penyerang dengan banyak alamat lebih
  sedikit terhambat; batas per akun akan menghentikan itu, tetapi
  membiarkan siapa pun mengunci `ana` keluar dengan sengaja menebak
  password-nya secara asal. Keduanya punya harga.
- **Di memori.** Restart menghapusnya, dan dua salinan server akan
  masing-masing punya limiter sendiri. Untuk satu proses di satu server,
  itu cukup.
- **Alamat dari koneksi.** Di belakang reverse proxy, setiap request
  datang dari proxy, dan batasnya akan berlaku untuk semua user
  sekaligus. Bab 30 membahas cara membaca alamat client dari proxy, dan
  kenapa hanya dari proxy yang kamu percaya.
- **Loop pembersihan** menelusuri seluruh map di setiap percobaan. Dengan
  beberapa ratus alamat, itu tidak memakan biaya; di skala yang jauh
  lebih besar, pembersihan dengan timer lebih murah.

## Ringkasan

- Catat kejadian keamanan dengan nama dan field yang tetap: keberhasilan
  dan kegagalan, dari mana, oleh siapa.
- Pakai `log/slog` dengan handler JSON, supaya log bisa difilter dengan
  `jq` dan aman dari log injection.
- Jangan pernah mencatat password, token, cookie, body form, query
  string, atau teks error yang bisa memuat rahasia. Uji aturannya.
- Batasi laju login, catat pembatasannya, dan ketahui kompromi apa saja
  yang dibuat limiter-nya.

## PR (pekerjaan rumah)

File: `exercises/29/sample.log` dan `exercises/29/homework/`.

::: homework
### Soal 1 — Pertanyaan untuk log

Tulis perintah `jq` untuk `sample.log` yang menjawab: (a) alamat mana
yang punya lebih dari tiga login gagal; (b) setiap event yang melibatkan
`budi`, beserta waktunya; (c) berapa banyak request yang berakhir dengan
setiap status code.

### Soal 2 — Review sebuah diff logging

`exercises/29/homework/02-logging-diff.txt` adalah diff yang diusulkan
Claude setelah prompt "add more logging so we can debug login problems".
Untuk setiap baris yang ditambahkan, putuskan: terima, ubah, atau tolak,
dan kenapa.

### Soal 3 — Uji entri rate limit

Dengan helper di `exercises/29/security_log_test.go`, tulis test yang
mengirim enam login salah dan memeriksa bahwa yang keenam menjawab 429
dan bahwa log-nya punya lima entri `login_failed` dan satu
`login_rate_limited`.

### Tantangan — Sebuah alert

Tulis perintah shell, untuk dijalankan setiap menit, yang mencetak
peringatan kalau 1000 baris terakhir log memuat lebih dari 20 entri
`login_failed` untuk satu nama user. Lalu jelaskan apa yang akan
terlewat olehnya.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](29-logging-security-events-solutions.html).
