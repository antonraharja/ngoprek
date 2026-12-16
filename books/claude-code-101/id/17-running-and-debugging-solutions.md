# 17. Menjalankan dan debugging — Solusi PR

Kumpulan perbaikan lengkap untuk salinan yang rusak ada di
`exercises/17/homework/solutions/fixes.patch.txt`. Kalau diterapkan ke
salinan baru `exercises/17/broken/` dengan `git apply`, hasilnya adalah
`projects/03-snipbox-v1/finished/`, dan `go test ./...` lolos. Lihat file
itu setelah kamu menemukan bug-bugnya sendiri.

## Soal 1 — 500 di halaman snippet

**Soal.** Halaman snippet baru menjawab 500. Temukan penyebabnya, tulis
prompt-nya, perbaiki.

**Cara berpikir.** Reproduksi dengan langkah sesedikit mungkin, lalu baca
baris log sebagai rantai "saat mengerjakan X".

**Solusi yang dikerjakan.** Reproduksi:

```bash
rm -f snipbox.db*
go run . -addr localhost:4000 -db snipbox.db
curl -s -o /dev/null -w "%{http_code} %{redirect_url}\n" \
  -d 'title=Hello&body=hello+world' localhost:4000/snippets
curl -s -i localhost:4000/snippets/1 | head -1
```

    303 http://localhost:4000/snippets/1
    HTTP/1.1 500 Internal Server Error

Log server:

    2026/12/16 12:12:09 GET /snippets/1: snippet 1: bad created time "hello world": parsing time "hello world" as "2006-01-02 15:04:05": cannot parse "hello world" as "2006"

Waktu dibuat snippet 1 adalah `"hello world"`, yang merupakan body-nya.
Entah body disimpan di kolom `created`, atau dibaca kembali ke variabel
yang salah. Periksa yang mana dengan `sqlite3`:

```bash
sqlite3 snipbox.db 'SELECT id, title, body, created FROM snippets'
```

    1|Hello|hello world|2026-12-16 05:12:09

Datanya tersimpan dengan benar, jadi masalahnya di sisi pembacaan.
Halaman daftar berjalan (menampilkan tanggal yang benar), jadi ini query
yang hanya dipakai halaman snippet: `Snippet` di `store.go`, yang
memilih `id, title, created, body` sementara `scanSnippet` men-scan ke
ID, Title, Body, created. Urutan kolomnya salah.

Prompt-nya, dengan apa yang kamu temukan:

```text
GET /snippets/1 answers 500. Log:
GET /snippets/1: snippet 1: bad created time "hello world": ...
The row in SQLite is correct (sqlite3 shows body "hello world",
created "2026-12-16 05:12:09"), and the list page shows the right
time, so the problem is in reading one snippet. Find the cause and
fix it there. Do not change scanSnippet's error handling.
```

Perbaikannya satu baris: `SELECT` di `Snippet` mendaftar
`id, title, body, created`.

Kalimat terakhir prompt ada di sana karena Soal 3.

**Kesalahan umum.** Malah mengubah urutan argumen `Scan` di
`scanSnippet`. Itu membuat `Snippet` berjalan dan merusak `ListSnippets`,
yang memilih kolom dengan urutan yang benar. Dua query berbagi satu
scanner; query yang berbeda dari yang lain adalah yang perlu diperbaiki.

## Soal 2 — 500 berikutnya

**Soal.** Setelah Soal 1, halamannya masih menjawab 500.

**Solusi yang dikerjakan.** Log sekarang bilang:

    2026/12/16 12:02:57 GET /snippets/1: template: view.html:3:14: executing "main" at <.Snippet.Titel>: can't evaluate field Titel in type interface {}

`view.html`, baris 3, kolom 14: `{{.Snippet.Titel}}`. Field-nya `Title`.
Perbaiki salah ketiknya, restart server (template di-embed), dan halamannya
termuat.

Kamu tidak melihat error ini sebelumnya karena handler tidak pernah
sampai sejauh itu. `viewSnippet` kembali saat error store, sebelum
rendering. Satu bug menyembunyikan bug lain. Ini umum: setelah setiap
perbaikan, jalankan reproduksinya lagi dan baca output baru dari atas.

**Kesalahan umum.** Tidak me-restart server setelah memperbaiki
template, lalu menyimpulkan bahwa perbaikannya tidak berhasil.

## Soal 3 — Perbaikan yang salah

**Soal.** Kenapa perbaikan di `exercises/17/homework/03-wrong-fix.txt`
salah?

**Solusi yang dikerjakan.** Dengan perbaikan yang salah itu (dan salah
ketik template sudah diperbaiki), halaman snippet menjawab 200 dan
menampilkan:

```html
<h1>Hello</h1>
<p class="meta">1 Jan 0001 00:00 - <a href="/snippets/1/raw">raw</a></p>
<pre><code>2026-12-16 05:11:18</code></pre>
```

dan tampilan raw mengembalikan `2026-12-16 05:11:18` alih-alih body-nya.
Body dan waktu masih tertukar. Perbaikan itu menghilangkan pesan error,
bukan penyebabnya:

- Penjelasannya ("beberapa baris punya nilai created yang bukan waktu yang
  valid") adalah tebakan yang dibantah bukti. Pemeriksaan `sqlite3`
  menunjukkan barisnya benar.
- `t, _ := time.Parse(...)` membuang error, jadi waktu nol
  (`1 Jan 0001`) ditampilkan tanpa tanda apa pun bahwa ada yang salah.
- Pemeriksaan yang menangkap bug ini hilang. Lain kali kolom atau format
  tidak cocok, tidak ada yang akan memberi tahu.

Perbaikan yang membuat error hilang tanpa menjelaskan error-nya patut
dicurigai. Minta penyebabnya dalam satu kalimat dan periksa terhadap
bukti. Di sini penyebabnya adalah "SELECT di `Snippet` mendaftar kolom
dengan urutan berbeda dari urutan scan di `scanSnippet`", dan output
`sqlite3` mendukungnya.

**Kesalahan umum.** Menerima perbaikan karena halamannya termuat.
"Termuat" bukan syaratnya; syaratnya adalah spec: judul, waktu, dan body
snippet.

## Tantangan — Biarkan test yang menemukannya

**Solusi yang dikerjakan.** Dengan hanya pattern embed yang diperbaiki,
`go test ./...` memberi (baris stack trace dipersingkat):

    http: panic serving 127.0.0.1:35596: runtime error: index out of range [0] with length 0
    ...
    --- FAIL: TestHomeEmpty (0.00s)
        handlers_test.go:53: Get "http://127.0.0.1:39195/": EOF
    GET /snippets/1: snippet 1: bad created time "hello, world": ...
    --- FAIL: TestCreateAndView (0.00s)
        handlers_test.go:68: view /snippets/1: got 500 "Internal Server Error\n"
    GET /snippets/1: snippet 1: bad created time "<script>alert(1)</script>": ...
    --- FAIL: TestCreateAndGet (0.00s)
        store_test.go:26: snippet 1: bad created time "world": ...
    FAIL
    FAIL	example.com/snipbox	0.007s

- **Bug 2, panic-nya**: `TestHomeEmpty` gagal dengan `EOF`, yaitu cara
  client test melihat "Empty reply from server", dan panic-nya ada di log
  di atasnya.
- **Bug 3, urutan kolom**: `TestCreateAndView` (500 di tampilan) dan
  `TestCreateAndGet` (test store, dengan teks error-nya) sama-sama gagal.
  Test store menunjuk langsung ke store, tanpa HTTP di antaranya.
- **Bug 4, salah ketik template**: tidak dilaporkan. Bug ini tersembunyi
  di balik bug 3 persis seperti di browser. Perbaiki bug 3 dan jalankan
  test lagi, maka `TestCreateAndView` gagal dengan error template.
- `TestBodyIsEscaped` menghasilkan baris log ketiga (body-nya adalah
  script) tetapi lolos: test itu hanya memeriksa bahwa teks script mentah
  tidak ada di halaman, dan halaman 500 memang tidak berisi itu. Test yang
  lolos karena alasan yang salah adalah topik
  [Bab 18](18-tests.html).

Tiga dari empat bug ditemukan dalam waktu kurang dari satu detik, tanpa
menjalankan server atau browser. Itulah argumen untuk bab berikutnya.
