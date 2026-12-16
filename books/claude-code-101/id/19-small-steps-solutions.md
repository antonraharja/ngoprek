# 19. Langkah kecil dan commit — Solusi PR

File untuk soal-soal ini ada di `exercises/19/homework/`.

## Soal 1 — Pecah sebuah prompt

**Soal.** Pecah prompt fitur tag menjadi langkah-langkah yang
masing-masing berakhir dengan satu commit.

**Cara berpikir.** Cari lapisannya (schema, store, handler, template) dan
fitur-fitur terpisah yang tersembunyi di kalimatnya (memasukkan tag,
menampilkannya, memfilter, daftar tag). Urutkan langkahnya supaya app
berjalan dan test lolos setelah setiap langkah. Lalu periksa prompt-nya
terhadap spec: tag tidak ada di sana.

**Solusi yang dikerjakan.** Langkah 0 datang sebelum kode apa pun:

0. **Spec.** Tag adalah fitur baru. Tambahkan ke `spec.md` dulu: aturan
   untuk tag, di mana tag muncul, apa yang dilakukan `?tag=` bersama
   `?q=`, dan acceptance criteria baru. Pemeriksaan: spec menjawab setiap
   pertanyaan yang akan muncul dari langkah-langkah di bawah. Commit
   spec-nya sendirian.

Lalu, di branch `tags`:

1. **Schema dan store.** Tabel `snippet_tags`; `CreateSnippet` menerima
   tag; fungsi yang mengembalikan tag sebuah snippet. Test store.
   Pemeriksaan: `go test ./...`. App berperilaku seperti sebelumnya.
2. **Validasi dan form.** Parse dan validasi field tag (paling banyak 5,
   masing-masing 1 sampai 20 karakter dari `a-z`, `0-9`, `-`), 422 dengan
   pesan kalau tidak valid; simpan tag yang valid. Test handler untuk
   input valid dan tidak valid. Pemeriksaan: test, dan POST dengan `curl`
   yang membawa tag lalu `sqlite3` untuk melihat barisnya.
3. **Tampilkan tag di halaman snippet**, sebagai link ke `/?tag=<tag>`.
   Pemeriksaan: test handler, dan halamannya di browser.
4. **Filter berdasarkan tag di halaman depan**, digabung dengan `q`. Test
   store untuk kombinasinya, test handler untuk parameternya.
   Pemeriksaan: test, dan `curl "localhost:4000/?tag=go&q=http"`.
5. **Sepuluh tag yang paling sering dipakai di halaman depan.** Test
   store dengan jumlah yang diketahui, termasuk yang seri. Pemeriksaan:
   test, dan halamannya.

Lima commit ditambah spec, masing-masing bisa di-review dalam hitungan
menit. Langkah 3, 4, dan 5 saling independen setelah langkah 2, dan mana
pun di antaranya bisa ditunda ke versi berikutnya.

**Kesalahan umum.** "Tambahkan test untuk semuanya" sebagai langkah
terakhir. Setiap langkah membawa test-nya sendiri, supaya setiap commit
diketahui berjalan. Kesalahan lainnya adalah melewatkan spec: tanpa
langkah 0, Claude mengambil keputusan-keputusan yang masih terbuka
(apakah tag case-sensitive? apa yang dilakukan `?tag=` dengan tag yang
tidak dikenal?) diam-diam, di dalam langkah 2.

## Soal 2 — Pesan commit

**Solusi yang dikerjakan.** Pesan-pesan yang dipakai di repository
referensi, dengan body yang mungkin:

Diff 1:

    Add /snippets/{id}/raw as text/plain

    Returns the body exactly as stored, with the same 404 rules as the
    snippet page (shared lookup in snippetFromURL). Linked from the
    snippet page. Test written first.

Diff 2:

    Store: search title and body with LIKE, escaping % and _

    ListSnippets takes a query; an empty query lists as before. The
    pattern is passed as a parameter; escapeLike makes %, _ and \ in the
    query match themselves. The handler passes "" until the form exists.

Diff 3:

    Home page: search form with q

Diff ketiga tidak butuh body: subject-nya sudah mengatakannya, dan tidak
ada keputusan di dalamnya yang tidak bisa dilihat pembaca dalam delapan
baris.

**Kesalahan umum.** "Update handlers.go and home.html" (menyebut file,
tidak mengatakan apa-apa). "Add search" untuk diff 2 (diff itu tidak
menambahkan pencarian untuk pengguna; form-nya yang melakukannya). Body
yang menceritakan ulang diff baris demi baris. Body adalah untuk
*kenapa* dan *apa yang tidak*: placeholder `""` di diff 2 layak mendapat
satu kalimat, karena kalau tidak pembaca akan bertanya-tanya apakah itu
kesalahan.

## Soal 3 — Jalan kembali yang mana

**Solusi yang dikerjakan.**

1. **Dua prompt, empat file, belum di-commit, pendekatan salah.**
   `/rewind` (Esc Esc) ke pesan sebelum prompt pertama dari keduanya, dan
   pulihkan kode serta percakapannya. Pendekatan yang salah keluar dari
   context sekaligus dari file. Lalu periksa dengan `git status`, karena
   perubahan apa pun yang dibuat lewat perintah shell tidak dipulihkan
   oleh rewind. Kalau masih ada yang tersisa, `git restore .` dan
   `git clean -n`, lalu `-f`. Alternatif tanpa session: hanya
   `git restore .` dan `git clean`, lalu `/clear`.
2. **Commit yang sudah di-push di `main` merusak tampilan raw.**
   `git revert <commit>`, jalankan test, push. Jangan pernah menulis ulang
   riwayat yang sudah di-push di branch bersama. Lebih baik lagi: lebih
   dulu test yang menunjukkan tampilan raw rusak, supaya revert (atau
   perbaikannya) terbukti.
3. **`go get` untuk module terlarang.** `git restore go.mod go.sum`.
   Perubahannya berasal dari perintah shell, jadi `/rewind` tidak akan
   membatalkannya. Lalu periksa bahwa tidak ada file `.go` yang meng-import
   module itu (`go build ./...` gagal kalau ada) dan beri tahu Claude
   alasannya: tunjuk aturan dependency di `CLAUDE.md`. Kalau ini terjadi
   padahal aturannya sudah ada, pertimbangkan untuk menolak
   `Bash(go get *)` di settings proyek, supaya perintah itu butuh izin
   ([Bab 14](14-permissions-and-settings.html)).
4. **Branch belum di-push, commit terakhir seharusnya tidak ada.**
   `git reset --hard HEAD~1` kalau working tree bersih dan perubahan di
   commit itu sama sekali tidak diinginkan; `git reset HEAD~1` untuk
   menyimpan perubahannya sebagai edit yang belum di-commit dan mengulang
   commit-nya. Periksa `git status` dulu: `--hard` juga membuang pekerjaan
   yang belum di-commit.

**Kesalahan umum.** `git reset --hard` sebagai jawaban untuk segalanya.
Itu satu-satunya alat di daftar yang menghancurkan pekerjaan tanpa jalan
kembali (kecuali lewat reflog). Pakai ketika kamu tahu persis apa yang
dibuangnya.

## Tantangan — Pencarian lagi

**Cara berpikir.** Commit sebelum pencarian adalah `fc3143f` di
repository referensi; di repository-mu, cari dengan `git log --oneline`.

**Apa yang dibandingkan.** Langkah-langkah referensinya adalah:

     handlers.go   |  2 +-
     store.go      | 24 +++++++++++++++++++++---
     store_test.go | 16 +++++++++++++++-
     3 files changed, 37 insertions(+), 5 deletions(-)

dan

     handlers.go         | 4 +++-
     templates/home.html | 5 +++++
     2 files changed, 8 insertions(+), 1 deletion(-)

Digabung, dibandingkan dengan titik percabangannya:

```bash
git diff fc3143f search --stat
```

     handlers.go         |  4 +++-
     store.go            | 24 +++++++++++++++++++++---
     store_test.go       | 16 +++++++++++++++-
     templates/home.html |  5 +++++
     4 files changed, 44 insertions(+), 5 deletions(-)

Kalau langkah pertamamu menyentuh template, prompt-mu membiarkannya.
Kalau diff-mu jauh lebih besar, cari apa yang ditambahkan di luar spec:
jumlah hasil pencarian, highlight, opsi case-sensitivity. Masing-masing
adalah fitur yang tidak kamu minta. Kalau test store-mu tidak memuat kasus
`%`, jalankan mutasi dari [Bab 18](18-tests.html): hapus `escapeLike` dari
pattern dan lihat apakah ada test yang gagal.
