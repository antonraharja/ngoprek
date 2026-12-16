# 21. Refactoring — Solusi PR

File solusi ada di `exercises/21/homework/solutions/`.

## Soal 1 — Tambal jaringnya

**Cara berpikir.** Fungsi dengan 0.0% tidak dijalankan test mana pun.
Fungsi yang tercakup sebagian adalah pertanyaan kedua: cabang mana yang
belum tercakup, dan apakah refactor menyentuhnya?

**Solusi yang dikerjakan.** Tiga fungsi menunjukkan 0.0%: `healthz`,
`newSnippetForm` dan `Ping` (yang dipanggil `healthz`). Test yang perlu
diminta:

- `GET /healthz` mengembalikan 200, content type
  `text/plain; charset=utf-8`, dan body `ok` diikuti newline.
- `GET /snippets/new` mengembalikan 200 dan halaman dengan form yang
  mengirim ke `/snippets` dan punya field bernama `title` dan `body`.

Sebuah prompt:

```text
Add tests to handlers_test.go for the current behavior of:
- GET /healthz: status 200, Content-Type text/plain; charset=utf-8,
  body "ok\n"
- GET /snippets/new: status 200, the page has a form with
  action="/snippets" and inputs named title and body

Use the existing helpers newTestServer and get. Do not change any
non-test file. If the current behavior differs from what I listed,
keep the test matching the current behavior and tell me.
```

**Kesalahan umum.** Meminta "lebih banyak test" tanpa daftar. Jawabannya
biasanya banyak test untuk kode yang sudah tercakup, karena itulah kode
yang mudah di-test.

## Soal 2 — Dua refactor, dua commit

**Cara berpikir.** Urutannya tidak penting, pemisahannya yang penting.
Setiap langkah mendapat tiga pemeriksaan yang sama.

**Solusi yang dikerjakan.** Langkah-langkah referensi buku ini, di
repository yang dibuat dari `exercises/21/before/`:

```bash
git diff --stat                    # after the first refactor
```

Output:

     store.go | 42 +++++++++++++++++++++---------------------
     1 file changed, 21 insertions(+), 21 deletions(-)

```bash
git diff --stat                    # after the second refactor
```

Output:

     handlers.go | 29 ++++++++++++++---------------
     1 file changed, 14 insertions(+), 15 deletions(-)

`git diff --stat -- '*_test.go'` tidak mencetak apa pun di kedua kali, dan
`go test -count=1 ./...` lulus setelah setiap langkah. Log-nya:

```bash
git log --oneline
```

Output:

    5cb5dc2 Extract snippetFromURL from viewSnippet and rawSnippet
    daef4ce Extract scanSnippet from Snippet and ListSnippets
    53192e1 Snipbox before refactoring

Hasil referensinya identik dengan `projects/03-snipbox-v1/finished/`.
Hasilmu, yang ditulis Claude, akan berbeda di nama, komentar, atau urutan
fungsi. Kelompokkan setiap perbedaan dari `diff -r` ke salah satu dari dua
kelompok:

- **Bentuk**: nama helper yang berbeda, komentar yang berbeda, fungsi
  ditempatkan di bagian lain file. Tidak masalah.
- **Perilaku**: status code yang berbeda (misalnya 400 alih-alih 404 untuk
  `/snippets/abc`), pesan error yang berbeda, error yang tidak lagi
  di-wrap. Tidak boleh dalam refactor. Test `TestViewNotFound` memeriksa
  404 untuk `/snippets/abc` dan `/snippets/0`, jadi perubahan di sana akan
  membuat run gagal; perubahan pesan error tidak.

`exercises/21/snapshot-pages.sh` menemukan perbedaan perilaku yang tidak
diperiksa test.

## Soal 3 — Pisahkan validasinya

**Cara berpikir.** Refactor ini menambahkan fungsi baru dan file test baru.
Test yang sudah ada harus tetap seperti semula: test itu memeriksa handler
dari luar, dan handler harus berperilaku sama.

**Solusi yang dikerjakan.** Sebuah prompt:

```text
Refactor createSnippet in handlers.go: move the title and body checks
into a function validateSnippet(title, body string) []string that returns
one message per problem, or nil. The title passed in is already trimmed,
as now. createSnippet calls it and behaves exactly as before.

Add validate_test.go with a table test for validateSnippet: valid input,
empty title, blank body, both wrong, title at and over the limit using
a multi-byte character, body over the limit.

Do not change handlers_test.go or store_test.go. Run go vet and go test.
```

Hasilnya ada di `exercises/21/homework/solutions/handlers.go` dan
`exercises/21/homework/solutions/validate_test.go`. `createSnippet` menjadi
lebih pendek:

```go
	title := strings.TrimSpace(r.PostForm.Get("title"))
	body := r.PostForm.Get("body")

	if problems := validateSnippet(title, body); len(problems) > 0 {
		a.render(w, r, http.StatusUnprocessableEntity, "new.html", map[string]any{
			"Problems": problems, "Title": title, "Body": body,
		})
		return
	}
```

Setelah disalin ke v1, kedua file lulus:

```bash
go test -count=1 ./...
```

Output:

    ok  	example.com/snipbox	0.008s

Test-nya memakai `é`, yang berukuran dua byte di UTF-8, jadi judul berisi
100 karakter `é` berukuran 200 byte. Test ini gagal kalau batasnya suatu
saat dihitung dalam byte alih-alih karakter.

**Kesalahan umum.** Membiarkan fungsi baru juga memangkas spasi judul. Itu
terlihat tidak berbahaya, tetapi handler sudah memangkasnya dan mengirim
judul yang sudah dipangkas kembali ke form; memangkas di dua tempat adalah
cara keduanya menjadi tidak sinkron di kemudian hari.

## Tantangan — Refactor yang bukan refactor

**Cara berpikir.** Seperti apa response HTTP kalau error terjadi di tengah
penulisannya?

**Solusi yang dikerjakan.** `render` di Snipbox mengeksekusi template ke
`bytes.Buffer`. Hanya kalau itu berhasil, barulah status dan body ditulis.
Kalau template gagal (field yang tidak ada, fungsi yang mengembalikan
error), belum ada yang terkirim, jadi `serverError` masih bisa mengirim 500
yang bersih.

Kalau ditulis langsung ke `ResponseWriter`, template mengirim status 200 dan
bagian pertama halaman sebelum error terjadi. Status tidak bisa diubah
setelah itu. `http.Error` lalu menulis "Internal Server Error" setelah
setengah halaman itu, dan Go mencatat "superfluous response.WriteHeader
call" di log. Browser menampilkan halaman rusak dengan status 200, dan
pemeriksaan monitoring yang melihat status code tidak melihat ada yang
salah.

Test-nya tetap lulus karena tidak ada yang membuat template gagal.
Pelajarannya: "lebih sederhana" adalah klaim tentang kode, bukan tentang
perilaku. Buffer itu ada karena suatu alasan, dan komentar di atas `render`
mengatakannya; review yang membaca komentar itu akan menangkap
perubahannya.
