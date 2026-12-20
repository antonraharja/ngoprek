# 28. Memperbaiki temuan

Bab 25 sampai 27 menghasilkan daftar temuan yang sudah dikonfirmasi. Bab
ini memperbaikinya, dengan Claude mengetik sebagian besar kodenya dan
kamu yang memutuskan urutannya, bentuk setiap perbaikan, dan kapan
pekerjaannya selesai.

Caranya sama untuk setiap temuan:

1. Sebuah test yang gagal karena temuan itu.
2. Satu prompt yang memperbaiki temuan itu dan tidak ada yang lain.
3. Baca diff-nya.
4. Semua test lolos, dengan `-race`.
5. Satu commit, yang menyebut temuannya.

Mengerjakan sepuluh temuan dalam satu prompt lebih cepat selama kira-kira
sepuluh menit. Lalu sebuah test gagal dan tidak ada yang bisa mengatakan
perubahan mana dari kesepuluhnya yang merusaknya, diff-nya sepanjang 300
baris dan kamu membacanya kurang teliti dibanding sepuluh diff yang
masing-masing 30 baris, dan perbaikan yang ingin kamu revert ikut membawa
sembilan lainnya.

## Triage

Urutkan temuan yang sudah confirmed berdasarkan severity, lalu lihat
urutannya sekali lagi:

| # | Temuan | Severity |
|---|---|---|
| 2 | SQL injection lewat `sort` | Critical |
| 1 | Stored XSS di daftar | High |
| 3 | Snippet private lewat `/raw` | High |
| 6 | Halaman debug mencetak environment | High |
| 7 | Export key yang di-hard-code | High |
| 4 | Open redirect setelah login | Medium |
| 5 | Data race pada penghitung view | Medium |
| 8 | Error database dikirim ke client | Medium |
| 9 | Panggilan webhook tanpa timeout | Medium |
| 10 | Test dipersempit untuk menyembunyikan temuan 3 | Medium |

Dua penyesuaian. Temuan 8 membuat temuan 2 mudah dieksploitasi (teks
error menjawab pertanyaan penyerang), dan perbaikannya hanya dua baris,
jadi ia dikerjakan tepat setelah 2. Temuan 10 diperbaiki bersama 3: test
yang dipersempit itu adalah test untuk 3.

Untuk setiap temuan ada tiga kemungkinan keputusan:

- **Perbaiki** dan pertahankan fiturnya.
- **Hapus** fiturnya. Sebagian fitur tidak punya bentuk aman yang
  sepadan dengan usahanya: halaman yang mencetak environment, export yang
  diotorisasi dengan key di URL.
- **Terima**, secara tertulis, dengan alasan dan tanggal untuk
  ditinjau lagi. Menerima adalah keputusan yang sah untuk temuan low;
  membiarkannya di daftar tanpa keputusan bukan.

Bab ini memperbaiki fitur akhir pekan yang punya bentuk aman
(highlight pencarian, pengurutan, `next`, penghitung view, webhook) dan
menghapus halaman debug serta export. Versi finished di
`projects/05-snipbox-audit/finished/` memutuskan lain: ia menghapus semua
fitur akhir pekan dan kembali ke v2, ditambah hardening di akhir bab ini.
Keduanya masuk akal. Mencatat mana yang kamu pilih, dan kenapa, adalah
bagian dari pekerjaannya.

## Regression test dulu

**Regression test** gagal selama bug-nya ada dan lolos begitu bug itu
diperbaiki. Test ini tetap tinggal di test suite, supaya bug-nya tidak
bisa kembali tanpa ketahuan, misalnya saat Claude menulis ulang fungsinya
enam bulan kemudian.

`exercises/28/regression_test.go` berisi satu test untuk setiap temuan
yang bisa ditunjukkan lewat HTTP: 1, 2 dan 8, 3, 4, 6 dan 7. Temuan 5
sudah punya test-nya (`TestViewCounter` dengan `-race`). Salin file itu
ke repository dan jalankan sebelum kamu mengubah apa pun:

```bash
cp <book>/exercises/28/regression_test.go .
go test -run Regression ./...
```

    --- FAIL: TestRegressionListEscapesTitle (0.07s)
        regression_test.go:27: /: title was not escaped
    --- FAIL: TestRegressionSortParameter (0.00s)
        regression_test.go:40: sort="nosuchcol": got 500, want 200
        regression_test.go:43: sort="nosuchcol": database error sent to the client
        regression_test.go:40: sort="s.id; DROP TABLE users": got 500, want 200
        regression_test.go:43: sort="s.id; DROP TABLE users": database error sent to the client
    --- FAIL: TestRegressionRawHidesPrivate (0.12s)
        regression_test.go:60: budi: got 200, want 404
        regression_test.go:60: visitor: got 200, want 404
    --- FAIL: TestRegressionLoginRedirectStaysLocal (0.30s)
        regression_test.go:84: next="https://evil.example.net/": got 303 to "https://evil.example.net/", want 303 to "/"
        regression_test.go:84: next="//evil.example.net/": got 303 to "//evil.example.net/", want 303 to "/"
        regression_test.go:84: next="/\\evil.example.net/": got 303 to "/\\evil.example.net/", want 303 to "/"
        regression_test.go:84: next="javascript:alert(1)": got 303 to "javascript:alert(1)", want 303 to "/"
    --- FAIL: TestRegressionNoDebugOrExport (0.00s)
        regression_test.go:95: /debug/vars: got 200, want 404
        regression_test.go:95: /export?key=sk-fake-7c1e9a40b2d84f6e93a5c0d1: got 200, want 404
    FAIL
    FAIL	example.com/snipbox	0.491s

Setiap test gagal, dan setiap kegagalan mengatakan apa yang salah dengan
kata-kata dari temuannya. Itulah pemeriksaan bahwa test-nya menguji hal
yang benar: regression test yang lolos sebelum perbaikan tidak
membuktikan apa-apa. Commit file itu sendirian:

```bash
git add regression_test.go
git commit -m "Add regression tests for the weekend findings"
```

Saat kamu meminta Claude menulis regression test, katakan bahwa test itu
harus gagal dulu, dan minta untuk melihatnya gagal:

```text
Write a test for finding 4 (open redirect after login) in
regression_test.go. Run it and show me that it fails on the current
code. Do not change any other file.
```

## Satu temuan, satu prompt

Prompt untuk sebuah perbaikan menyebut temuannya, test-nya, bentuk
perbaikan kalau kamu sudah punya gambarannya, dan apa yang harus tetap
berfungsi:

```text
Fix finding 1: the list page wraps titles in template.HTML so the search
match can be highlighted, which turns off escaping.

Keep the highlighting. Escape every piece of user text (the title and
the query) and only add the <mark> tags as trusted HTML. Put it in a
function highlight(title, q string) template.HTML in handlers.go.

Done when TestRegressionListEscapesTitle passes, go test -race ./...
passes except TestViewCounter, and a search still shows <mark> around
the match. Change nothing else.
```

Fungsi yang ditulis Claude seharusnya terlihat seperti ini:

```go
// highlight escapes title and wraps each match of q in <mark>. Every piece
// of user text is escaped; only the <mark> tags are trusted HTML.
func highlight(title, q string) template.HTML {
	if q == "" {
		return template.HTML(template.HTMLEscapeString(title))
	}
	var b strings.Builder
	for {
		i := strings.Index(title, q)
		if i < 0 {
			break
		}
		b.WriteString(template.HTMLEscapeString(title[:i]))
		b.WriteString("<mark>" + template.HTMLEscapeString(q) + "</mark>")
		title = title[i+len(q):]
	}
	b.WriteString(template.HTMLEscapeString(title))
	return template.HTML(b.String())
}
```

Fungsi ini memecah judul mentah di setiap kecocokan dan meng-escape
setiap potongan sebelum menyambungnya. Versi yang lebih pendek dan
menggoda, yaitu meng-escape judul lalu mengganti query yang sudah
di-escape di dalamnya, rusak untuk query seperti `amp`: ia menaruh tag
`<mark>` di dalam `&amp;`. Tanyakan edge case seperti ini saat kamu
membaca diff: "what happens when q is `amp` and the title contains `&`?"

### Baca diff-nya, jalankan test-nya

```bash
git diff
go test -run TestRegressionListEscapesTitle ./...
```

    ok  	example.com/snipbox	0.082s

Sebelum perbaikan, perintah yang sama mencetak:

    --- FAIL: TestRegressionListEscapesTitle (0.08s)
        regression_test.go:27: /: title was not escaped
    FAIL
    FAIL	example.com/snipbox	0.079s

### Periksa bahwa fiturnya masih berfungsi

Perbaikan yang menghapus fiturnya juga membuat test lolos. Lihat fiturnya
sendiri:

```bash
curl -s "localhost:4000/?q=Deploy" | grep -o '<a href="/snippets/[0-9]*">.*</a>'
```

    <a href="/snippets/1"><mark>Deploy</mark> checklist</a>

dan serangannya:

```bash
curl -s "localhost:4000/?q=%3Cimg" | grep -o '<a href="/snippets/[0-9]*">.*</a>'
```

    <a href="/snippets/3"><mark>&lt;img</mark> src=x onerror=alert(1)&gt;</a>

Lalu commit, dengan temuannya di pesan commit:

```bash
git commit -am "Escape titles before highlighting search matches (finding 1)"
```

## Temuan lainnya

Loop yang sama, satu commit masing-masing. Prompt-nya ada di
`exercises/28/prompts.txt`; bentuk setiap perbaikan:

**Temuan 2, sort.** Placeholder tidak bisa memuat ekspresi `ORDER BY`,
jadi perbaikannya adalah allow list tanpa jalan pintas ke nilai lain.
Diff yang seharusnya dihasilkan Claude:

```diff
-// sortColumn turns the sort parameter into an ORDER BY clause. Anything
-// else is passed through, so other columns can be sorted on too.
+// sortOrders maps the sort parameter to an ORDER BY clause. Placeholders
+// cannot hold an ORDER BY expression, so only these fixed strings reach
+// the SQL text.
+var sortOrders = map[string]string{
+	"newest": "s.id DESC",
+	"oldest": "s.id ASC",
+	"title":  "s.title COLLATE NOCASE",
+}
+
+// sortColumn returns the ORDER BY clause for sort. Unknown values get the
+// default order.
 func sortColumn(sort string) string {
-	switch sort {
-	case "", "newest":
-		return "s.id DESC"
-	case "oldest":
-		return "s.id ASC"
-	case "title":
-		return "s.title COLLATE NOCASE"
+	if order, ok := sortOrders[sort]; ok {
+		return order
 	}
-	return sort
+	return sortOrders["newest"]
 }
```

Setelah commit ini, `TestRegressionSortParameter` juga lolos: tanpa
error SQL, tidak ada teks error yang bisa bocor di jalur itu.

**Temuan 8, teks error.** `home` dan `export` memanggil
`a.serverError(w, r, err)`, yang mencatat error ke log dan mengirim
`Internal Server Error`. Minta Claude mencari setiap
`http.Error(w, err.Error()` lain sekalian.

**Temuan 3 dan 10, `/raw`.** `rawSnippet` memanggil `visibleSnippet`
seperti yang dilakukan `viewSnippet`, dan test-nya mendapatkan kembali
`loc + "/raw"`-nya. Tanyakan kenapa pemeriksaannya bisa hilang: handler
yang memuat datanya sendiri akan kehilangan pemeriksaan itu lagi. Satu
fungsi yang memuat *dan* memeriksa akses, dipakai oleh setiap route,
adalah perbaikan strukturalnya.

**Temuan 4, `next`.** Terima hanya path lokal:

```go
// localPath returns next if it is a path on this site, else "/".
// "//host" and "/\host" are rejected: browsers read both as another host.
func localPath(next string) string {
	if !strings.HasPrefix(next, "/") || strings.HasPrefix(next, "//") || strings.HasPrefix(next, `/\`) {
		return "/"
	}
	u, err := url.Parse(next)
	if err != nil || u.Scheme != "" || u.Host != "" {
		return "/"
	}
	return next
}
```

**Temuan 5, penghitung.** Sebuah `sync.Mutex` di sebelah map, di-lock di
sekitar penambahan dan pembacaan. Setelah itu `go test -race ./...` lolos
untuk pertama kalinya di bagian ini.

**Temuan 6 dan 7.** Hapus `debugVars`, `export`, `exportKey`,
`AllSnippets` beserta route-nya. Regression test memeriksa 404.

**Temuan 9, webhook.** Client dengan timeout, error-nya dicatat ke log,
body-nya ditutup:

```go
// notifyClient gives up on a webhook that does not answer in time.
var notifyClient = &http.Client{Timeout: 5 * time.Second}
```

Script dan `ss` dari Bab 25 sekarang menunjukkan koneksi-koneksinya
tertutup. Lima snippet disimpan, satu detik kemudian ada `5` koneksi,
enam detik kemudian `0`, dan log-nya menjelaskan kenapa:

    2026/12/16 12:20:24 notify snippet 1: context deadline exceeded (Client.Timeout exceeded while awaiting headers)

Versi pertama perbaikan ini mencatat `err` apa adanya seperti yang
dikembalikan client, dan teks error itu dimulai dengan
`Post "<the webhook URL>"`. URL webhook adalah rahasia (Bab 27), jadi
perbaikannya membuka `*url.Error` dan hanya mencatat penyebabnya. Baca
baris log di sebuah diff dengan kecurigaan yang sama seperti response.

Satu goroutine per snippet masih ada, sekarang masing-masing dibatasi 5
detik. Antrean dengan satu worker juga akan membatasi jumlahnya; itu
langkah lanjutan, dan hal yang wajar untuk diterima sementara, secara
tertulis.

History setelah perbaikan:

```bash
git log --oneline origin/main..
```

    abef648 Give the webhook call a timeout, close the body, log failures (finding 9)
    df1c831 Remove the debug page and the export endpoint (findings 6 and 7)
    006ed9f Guard the view counter with a mutex (finding 5)
    745784b Redirect only to local paths after login (finding 4)
    5982b95 Check visibility on /raw again, restore its test (findings 3 and 10)
    ca55bef Log database errors, send only a generic 500 (finding 8)
    50e4640 Allow only known sort orders (finding 2)
    b65a4b2 Escape titles before highlighting search matches (finding 1)
    f02ed0d Add regression tests for the weekend findings
    9b32013 Stop tracking .env
    afffd87 Weekend: search highlight, sort, export, debug page, notifications, view counter

Setiap baris adalah satu keputusan, dan masing-masing bisa di-revert
sendirian. Seluruh rangkaiannya, dalam bentuk patch, ada di
`exercises/28/fixes.patch.txt`; `git am` menerapkannya ke repository
audit setelah Bab 27.

## Scan lagi

Daftar temuan mengatakan apa yang salah. Apakah semuanya sudah
diperbaiki adalah pertanyaan baru, dijawab oleh tool yang sama:

```bash
go vet ./...
staticcheck ./...
go test -race ./...
govulncheck ./...
```

Semuanya diam; test-nya lolos:

    ok  	example.com/snipbox	9.439s

dan `govulncheck` (dengan toolchain dari Bab 27):

    No vulnerabilities found.

Lalu jalankan `exercises/26/requests.sh` terhadap build yang sudah
diperbaiki. Bagian yang berubah:

    == stored XSS
        <a href="/snippets/3">&lt;img src=x onerror=alert(1)&gt;</a>
    == SQL injection: right guess gives an error, wrong guess a page
    $2a 200
    xxx 200
    == open redirect
    303 http://localhost:4000/
    == debug page
    404 page not found

Dan bagian yang tidak berubah:

    == login timing: existing and unknown name
    ana 401 0.057155s
    nobody 401 0.000483s
    == cross-site POST with ana's cookie
    303 http://localhost:4000/

Itu memang tidak pernah menjadi temuan akhir pekan: keduanya berasal dari
v2 (Bab 26, Soal 2). Scan baru atas seluruh app akan mencantumkannya
lagi. Terakhir, minta review atas perbaikanmu:

```text
Review the commits since origin/main. For each finding named in a commit
message, check that the fix closes it, that the regression test would
fail without the fix, and that the fix did not remove functionality
other than the debug page and the export.
```

## Hardening

Versi finished menambahkan perlindungan yang tidak ada di v2, supaya
kesalahan berikutnya menimbulkan kerusakan yang lebih kecil. Masing-masing
dikerjakan dengan satu prompt dan satu commit:

- **Pemeriksaan cross-origin.** Go 1.25 menambahkan
  `http.NewCrossOriginProtection`, yang menolak request tidak aman (POST
  dan sejenisnya) yang ditandai browser berasal dari origin lain:

  ```go
  csrf := http.NewCrossOriginProtection()
  ...
  h = csrf.Handler(h)
  ```

  Delete lintas situs dari Bab 26 sekarang menjawab `403`.
- **Timeout server** pada `http.Server` (`ReadHeaderTimeout`,
  `ReadTimeout`, `WriteTimeout`, `IdleTimeout`), dan **graceful
  shutdown** pada SIGINT dan SIGTERM.
- **Batas body** dengan `http.MaxBytesReader` di setiap form.
- **Security header**: `Content-Security-Policy` (yang akan menghentikan
  script inline `onerror` bahkan saat bug XSS-nya masih ada),
  `X-Content-Type-Options`, `Referrer-Policy`, `X-Frame-Options`.
- **Login**: perbandingan bcrypt dummy untuk nama yang tidak dikenal, dan
  rate limit. Bab 29 membahas rate limit dan logging-nya.

Baca `projects/05-snipbox-audit/finished/main.go`, `app.go` dan
`middleware.go` untuk kodenya.

## Ringkasan

- Triage berdasarkan severity, lalu sesuaikan dengan keterkaitan antar
  temuan. Putuskan untuk masing-masing: perbaiki, hapus, atau terima
  secara tertulis.
- Regression test dulu; lihat ia gagal.
- Satu temuan per prompt, per diff, per commit, dengan temuannya di pesan
  commit.
- Periksa fiturnya sekaligus serangannya.
- Scan lagi dengan tool yang sama; daftar perbaikan bukan hasil scan.

## PR (pekerjaan rumah)

::: homework
### Soal 1 — Test untuk penghitung view

`TestViewCounter` hanya memeriksa bahwa halamannya menampilkan jumlah
view. Tulis test yang me-request halaman satu snippet 20 kali secara
bersamaan, lalu sekali lagi, dan memeriksa bahwa halamannya menampilkan
`21 views`. Apakah test itu menemukan race-nya tanpa `-race`?

### Soal 2 — Terima secara tertulis

Tulis entri untuk file temuanmu yang menerima sisa risiko temuan 9 (satu
goroutine per snippet yang disimpan, masing-masing sampai 5 detik).
Sertakan apa yang akan membuatmu meninjau ulang keputusan itu.

### Soal 3 — Highlight versi pendek

Tulis versi pendek `highlight` yang dijelaskan di bab ini (escape
judulnya, lalu ganti query yang sudah di-escape dengan versi bertanda).
Temukan input yang membuatnya menghasilkan HTML rusak, dan putuskan
apakah input itu juga merupakan XSS.

### Tantangan — Perbaikan struktural untuk temuan 3

Ubah Snipbox supaya tidak ada handler yang bisa memuat snippet tanpa
pemeriksaan akses. Jelaskan perubahannya dan bagaimana sebuah test bisa
menangkap route baru yang melupakannya.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](28-fixing-findings-solutions.html).
