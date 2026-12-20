# 16. Fitur pertama

Skeleton sudah bisa start dan menjawab `/healthz`. Bab ini menambahkan hal
pertama yang bisa dilakukan pengguna: menulis snippet, menyimpannya,
melihatnya, dan menemukannya di daftar. Satu fitur itu melintasi setiap
lapisan app: tabel dan query di `store.go`, route dan handler, template
HTML, stylesheet, dan directive `embed` yang memasukkan template ke dalam
binary.

Melintasi semua lapisan itulah yang membuat fitur pertama menjadi latihan
prompt yang baik. Kamu bisa memintanya dalam satu prompt, atau satu prompt
per lapisan. Keduanya berhasil. Hasil diff-nya berbeda, dan perbedaan
itulah isi bab ini.

## Apa yang diminta spec

Dari `spec.md`, bagian-bagian yang termasuk fitur ini:

- `GET /`: 50 snippet terbaru, yang terbaru di atas, judul dan waktu
  dibuat; "No snippets." kalau belum ada.
- `GET /snippets/new`: form dengan judul, body, dan tombol Save.
- `POST /snippets`: judul 1 sampai 100 karakter setelah spasi dipangkas,
  body 1 sampai 20000 karakter dan tidak hanya whitespace. Input yang
  tidak valid dijawab 422 dengan form-nya, satu pesan per masalah, nilai
  yang diisi tetap ada. Input valid disimpan dan dijawab dengan 303 ke
  `/snippets/{id}`.
- `GET /snippets/{id}`: judul, waktu, body di dalam `<pre><code>`,
  di-escape. 404 untuk id yang bukan bilangan bulat positif atau tidak
  ada.

Pencarian di halaman depan dan tampilan raw adalah langkah terpisah, di
[Bab 19](19-small-steps.html) dan [Bab 18](18-tests.html). Bab ini
sengaja meninggalkannya, dan prompt-nya menyebutkan itu.

## Pilihan 1: satu prompt untuk fiturnya

```text
Implement creating, viewing and listing snippets as described in
spec.md: GET /, GET /snippets/new, POST /snippets and
GET /snippets/{id}. Leave out search (the q parameter) and the raw
view for now. Templates in templates/, embedded; a small stylesheet
in static/. Done when go vet ./... passes and the flow works with curl.
```

Ini prompt yang baik untuk developer yang sudah pernah melakukannya dan
ingin hasilnya cepat. Claude akan merencanakan fungsi store, handler, dan
template bersama-sama, dan potongan-potongannya akan pas. Harganya adalah
ukuran diff: di repository referensi, fitur ini sekitar 330 baris di
sepuluh file. Kamu akan membaca semuanya sebelum commit, dan membaca 330
baris kode yang tidak kamu tulis dalam sekali duduk adalah saat review
mulai ceroboh.

## Pilihan 2: satu prompt per lapisan

Fitur yang sama dalam tiga prompt, masing-masing di-review dan diperiksa
sebelum yang berikutnya:

```text
In store.go, add the Snippet type and three methods for the spec's
snippets table:
- CreateSnippet(title, body string) (int64, error), created = now in
  UTC in the spec's format;
- Snippet(id int64) (Snippet, error), returning ErrNotFound for a
  missing id;
- ListSnippets(limit int) ([]Snippet, error), newest first.
No handlers yet. Done when go vet ./... passes.
```

```text
Add the handlers and routes for GET /, GET /snippets/new,
POST /snippets and GET /snippets/{id}, using the store methods.
Validation and status codes exactly as in spec.md. Render HTML with
html/template from templates/*.html, embedded with embed, with one
base layout. Put shared rendering and error helpers in app.go.
```

```text
Add static/style.css, embedded and served under /static/, and link it
from the base template. Plain CSS, readable without it, no web fonts,
no CDN.
```

Setiap diff cukup kecil untuk dibaca dalam beberapa menit, dan setiap
langkah punya pemeriksaannya sendiri: setelah yang pertama, kodenya bisa
di-compile; setelah yang kedua, `curl` bisa membuat dan melihat snippet;
setelah yang ketiga, halamannya terlihat seperti halaman.

Tidak ada pilihan yang paling benar. Satu prompt cocok untuk fitur yang
bisa kamu tulis sendiri tanpa berpikir, di kode yang kamu kenal. Prompt
berlapis cocok untuk fitur yang setiap keputusannya ingin kamu lihat:
pertama kali tabel dibuat, template pertama, apa pun soal keamanan. Untuk
Snipbox, pilihan kedua adalah kebiasaan yang lebih baik, karena keputusan
yang diambil di sini (cara error ditangani, cara template di-render) akan
ditiru setiap fitur berikutnya.

::: try-this
Sebelum mengirim prompt berlapis pertama, minta Claude di plan mode untuk
*signature saja* dari method store, handler, dan nama template untuk
seluruh fitur. Sepuluh baris plan menunjukkan apakah ketiga lapisan akan
pas satu sama lain, sebelum satu pun ada.
:::

## Membaca diff store

Lapisan store, seperti yang ditulis di repository referensi:

```go
// CreateSnippet stores a snippet and returns its id.
func (s *Store) CreateSnippet(title, body string) (int64, error) {
	res, err := s.db.Exec(`INSERT INTO snippets (title, body, created) VALUES (?, ?, ?)`,
		title, body, time.Now().UTC().Format(timeFormat))
	if err != nil {
		return 0, fmt.Errorf("insert snippet: %w", err)
	}
	return res.LastInsertId()
}

// Snippet returns one snippet.
func (s *Store) Snippet(id int64) (Snippet, error) {
	row := s.db.QueryRow(`SELECT id, title, body, created FROM snippets WHERE id = ?`, id)
	sn, err := scanSnippet(row)
	if errors.Is(err, sql.ErrNoRows) {
		return Snippet{}, ErrNotFound
	}
	return sn, err
}
```

Yang diperiksa di lapisan data, setiap kali:

- **Parameter.** Nilai sampai ke SQL lewat `?`, tidak pernah lewat
  penyusunan string. `CLAUDE.md` menyebutkannya, dan di sinilah hal itu
  diperiksa.
- **Urutan kolom.** `SELECT id, title, body, created` harus cocok dengan
  urutan argumen `Scan` di `scanSnippet`. Compiler tidak bisa
  memeriksanya, dan ketidakcocokan tidak selalu menjadi error: dua kolom
  teks dengan urutan salah memberi data yang tertukar, diam-diam.
  [Bab 17](17-running-and-debugging.html) punya versi di mana hal ini
  salah.
- **Error dengan context.** `fmt.Errorf("insert snippet: %w", err)`
  menambahkan apa yang sedang dikerjakan dan mempertahankan error aslinya
  untuk `errors.Is`.
- **Tidak ditemukan bukan kegagalan.** `sql.ErrNoRows` menjadi
  `ErrNotFound` milik store sendiri, jadi handler bisa menjawab 404 tanpa
  perlu tahu soal `database/sql`.
- **Waktu.** Waktu disimpan dalam UTC dengan format teks dari spec, dan
  di-parse kembali dengan layout yang sama di `scanSnippet`.

## Membaca diff handler

Handler untuk `POST /snippets`:

```go
func (a *app) createSnippet(w http.ResponseWriter, r *http.Request) {
	if err := r.ParseForm(); err != nil {
		http.Error(w, "Bad Request", http.StatusBadRequest)
		return
	}
	title := strings.TrimSpace(r.PostForm.Get("title"))
	body := r.PostForm.Get("body")

	var problems []string
	if title == "" || utf8.RuneCountInString(title) > maxTitle {
		problems = append(problems, fmt.Sprintf("Title must be 1 to %d characters.", maxTitle))
	}
	if strings.TrimSpace(body) == "" || utf8.RuneCountInString(body) > maxBody {
		problems = append(problems, fmt.Sprintf("Body must be 1 to %d characters.", maxBody))
	}
	if len(problems) > 0 {
		a.render(w, r, http.StatusUnprocessableEntity, "new.html", map[string]any{
			"Problems": problems, "Title": title, "Body": body,
		})
		return
	}

	id, err := a.store.CreateSnippet(title, body)
	if err != nil {
		a.serverError(w, r, err)
		return
	}
	http.Redirect(w, r, fmt.Sprintf("/snippets/%d", id), http.StatusSeeOther)
}
```

Bandingkan dengan spec: judul dipangkas, body yang tidak hanya
whitespace, panjang dihitung dalam karakter (`utf8.RuneCountInString`,
bukan `len`, yang menghitung byte), 422 dengan nilai tetap ada, 303
setelah POST yang berhasil supaya reload halaman tidak mengirim form lagi.
Setiap `return` setelah response ditulis ada di tempatnya; `return` yang
hilang setelah `http.Error` adalah bug umum yang tidak ditangkap compiler.

`serverError` mencatat detailnya ke log dan hanya mengirim "Internal
Server Error" ke client, seperti yang diminta bagian Errors di spec.

## Template dan embed

Template-nya adalah file di `templates/`, tetapi binary tidak membacanya
dari disk. `app.go` meng-embed-nya:

```go
//go:embed templates/*.html
var templateFS embed.FS

//go:embed static
var staticFS embed.FS
```

Baris `//go:embed` adalah directive untuk compiler, bukan komentar: tanpa
spasi setelah `//`, tepat di atas variabel tingkat package. File-file itu
ada di dalam program setelah `go build`, jadi binary bisa disalin ke
server sendirian. Harganya: setelah mengedit template kamu harus me-restart
server (`CLAUDE.md` menyebutkannya, karena kalau tidak Claude akan heran
kenapa perubahannya tidak muncul).

`parsePages` mem-parse `base.html` bersama setiap template halaman, jadi
setiap halaman mengisi blok `title` dan `main` dari satu layout bersama.
`render` mengeksekusi halaman ke buffer dulu, dan baru menulis response
kalau template-nya berhasil. Alasannya mudah ditunjukkan. `render` yang
sama tetapi menulis langsung ke response, dengan salah ketik nama field
di `view.html`:

    HTTP/1.1 200 OK
    Content-Type: text/html; charset=utf-8
    ...
    <main>

    <h1>Internal Server Error

Status 200 sudah terkirim ketika template gagal, jadi browser mendapat
setengah halaman dengan teks error di tengahnya, dan log punya satu baris
tambahan:

    http: superfluous response.WriteHeader call from main.(*app).serverError (app.go:89)

Dengan buffer, kesalahan yang sama memberi 500 yang bersih. Kalau Claude
menulis renderer yang mengeksekusi langsung ke `w`, minta buffer.

Semua template memakai `html/template`, yang meng-escape nilai sesuai
tempat munculnya. `{{.Snippet.Body}}` di dalam `<pre><code>` mengubah `<`
menjadi `&lt;`. Tidak ada bagian fitur ini yang butuh `template.HTML`, dan
`CLAUDE.md` melarangnya untuk input pengguna.

## Memeriksa dengan curl

Claude sudah menjalankan pemeriksaan sebelum melapor. Jalankan punyamu
sendiri; hanya butuh semenit. Start server di satu terminal:

```bash
go run . -addr localhost:4000 -db snipbox.db
```

Di terminal lain, buat snippet:

```bash
curl -si -d 'title=Hello&body=fmt.Println("hello")' localhost:4000/snippets | head -4
```

    HTTP/1.1 303 See Other
    Location: /snippets/1
    Date: Wed, 16 Dec 2026 05:02:08 GMT
    Content-Length: 0

Lihat snippet itu, dan daftarnya:

```bash
curl -s localhost:4000/snippets/1 | sed -n '/<main>/,/<\/main>/p'
```

    <main>

    <h1>Hello</h1>
    <p class="meta">16 Dec 2026 05:02</p>
    <pre><code>fmt.Println(&#34;hello&#34;)</code></pre>

    </main>

Tanda kutip di body kembali sebagai `&#34;`: di-escape, sebagaimana
mestinya. Kasus error-nya:

```bash
curl -s -o /dev/null -w "%{http_code}\n" -d 'title=&body=x' localhost:4000/snippets
curl -s -o /dev/null -w "%{http_code}\n" localhost:4000/snippets/42
```

    422
    404

Dan isi database-nya:

```bash
sqlite3 -header -column snipbox.db 'SELECT * FROM snippets'
```

    id  title  body                  created
    --  -----  --------------------  -------------------
    1   Hello  fmt.Println("hello")  2026-12-16 05:02:08

Body yang tersimpan tidak di-escape. Escaping terjadi ketika halaman
di-render, bukan ketika data disimpan. Itu tempat yang benar: tampilan
raw di [Bab 18](18-tests.html) butuh body persis seperti yang ditulis.

Terakhir, buka `http://localhost:4000/` di browser dan pakai form-nya
sekali. Curl tidak memeriksa apakah form mengirim ke URL yang benar atau
apakah halamannya bisa dipakai.

## Membaca seluruh diff

Sebelum commit, gambaran umumnya:

```bash
git add -A
git diff --staged --stat
```

     app.go                  | 85 ++++++++++++++++++++++++++++++++++++++-----
     handlers.go             | 97 +++++++++++++++++++++++++++++++++++++++++++++++++
     main.go                 |  5 ++-
     static/style.css        | 25 +++++++++++++
     store.go                | 69 +++++++++++++++++++++++++++++++++++
     templates/base.html     | 22 +++++++++++
     templates/home.html     | 15 ++++++++
     templates/new.html      | 12 ++++++
     templates/notfound.html |  5 +++
     templates/view.html     |  6 +++
     10 files changed, 331 insertions(+), 10 deletions(-)

Daftar file adalah pemeriksaan pertama: setiap file termasuk fitur ini.
`main.go` berubah lima baris; lihat kenapa:

```bash
git diff --staged main.go
```

```diff
-	app := newApp(store)
+	app, err := newApp(store)
+	if err != nil {
+		log.Fatal(err)
+	}
```

`newApp` sekarang mem-parse template, yang bisa gagal, jadi ia
mengembalikan error. Perubahan di file yang tidak kamu duga tidak salah
dengan sendirinya; ia butuh alasan yang bisa kamu sebutkan.

Lalu commit, dengan pesan yang menyebut apa yang dilakukan fitur ini:

    Add creating, viewing and listing snippets

    Store: CreateSnippet, Snippet, ListSnippets. Handlers for /, /snippets/new,
    POST /snippets and /snippets/{id}, with templates embedded in the binary.
    Invalid input gives 422 with the form filled in again.

## PR (pekerjaan rumah)

File-nya ada di `exercises/16/homework/`.

::: homework
### Soal 1 — Tampilan raw

Tulis prompt untuk `GET /snippets/{id}/raw` seperti yang dijelaskan spec.
Jangan kirim dulu: [Bab 18](18-tests.html) membangunnya dengan test lebih
dulu.

### Soal 2 — Review sebuah diff

`exercises/16/homework/02-diff.txt` adalah versi lain dari perubahan
handler dan template fitur ini. Versi itu berjalan ketika kamu mencobanya
di browser. Temukan setidaknya empat masalah.

### Soal 3 — Acceptance criteria dengan curl

Tulis perintah `curl` yang memeriksa acceptance criteria 7, 8, dan 9 di
spec (judul kosong, batas panjang body, tag script di body), beserta
output yang seharusnya. Jalankan terhadap server-mu.

### Tantangan — Kenapa buffer

Ubah `render` di salinanmu supaya mengeksekusi template langsung ke `w`,
buat salah ketik nama field di `view.html`, lalu minta sebuah snippet.
Jelaskan setiap baris dari apa yang diterima client dan apa yang
ditampilkan log. Lalu batalkan kedua perubahan dengan Git.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](16-first-feature-solutions.html).
