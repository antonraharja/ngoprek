# 17. Menjalankan dan debugging

Cepat atau lambat app melakukan sesuatu yang salah, dan refleksnya adalah
menempelkan "rusak, perbaiki" ke session. Claude lalu akan memperbaiki
*sesuatu*. Kadang itu penyebabnya. Kadang itu gejalanya, dan penyebabnya
tetap ada, sekarang lebih sulit dilihat.

Bab ini membahas debugging bersama agent tanpa kehilangan jejak apa yang
terjadi: menjalankan program sehingga output-nya terlihat, membaca tiga
jenis output error Go, memberi Claude apa yang ia butuhkan, meminta
hipotesis sebelum perbaikan, dan memeriksa bahwa perbaikan benar-benar
menghilangkan penyebabnya. Bahan latihannya adalah salinan Snipbox dengan
empat bug di dalamnya, di `exercises/17/broken/`.

## Menjalankan server

Ada dua cara menjalankan Snipbox saat development:

```bash
go run . -addr localhost:4000 -db snipbox.db
```

meng-compile ke direktori sementara dan menjalankan hasilnya. Setelah
setiap perubahan, hentikan dengan Ctrl+C dan jalankan perintahnya lagi;
template di-embed, jadi perubahan template juga butuh restart.

```bash
go build -o snipbox .
./snipbox -addr localhost:4000 -db snipbox.db
```

mem-build binary yang kamu simpan (di Windows, `snipbox.exe` dan
`.\snipbox.exe`). `.gitignore` mengecualikannya.

Jalankan server di terminal tersendiri, bukan di dalam session Claude
Code, supaya log-nya tetap terlihat olehmu. Kalau kamu ingin Claude yang
menjalankannya, ia bisa menjalankannya di background (Ctrl+B memindahkan
perintah yang sedang berjalan ke sana) dan membaca output-nya sendiri;
lalu minta ia menghentikan server setelah selesai, supaya kamu tidak
menemukan server itu masih memegang port sejam kemudian. Port yang masih
terpakai terlihat seperti ini:

    2026/12/16 12:10:09 listen tcp 127.0.0.1:4108: bind: address already in use

Itu bukan bug di kode. Cari proses lamanya (`lsof -i :4000` di macOS dan
Linux, `netstat -ano | findstr :4000` di Windows) dan hentikan.

## Tiga jenis output error

Go melaporkan masalah dalam tiga bentuk yang berbeda. Belajarlah
membedakannya sekilas, karena masing-masing menunjukkan tempat mencari
dengan cara yang berbeda.

**Compile error** datang dari `go build`, `go run`, dan `go vet`, sebelum
apa pun berjalan:

    app.go:13:12: pattern templates/*.htm: no matching files found

File, baris, kolom, pesan. Tidak ada yang berjalan, jadi tidak ada log dan
tidak ada request yang terlibat. Perbaikannya ada di posisi itu, atau di
dekatnya.

**Panic** terjadi saat program berjalan. Di handler, `net/http` menangkap
panic, mencatat stack trace ke log, dan menutup koneksi. Client sama
sekali tidak melihat response:

    curl: (52) Empty reply from server

Log server punya detailnya:

    2026/12/16 12:02:54 http: panic serving 127.0.0.1:44678: runtime error: index out of range [0] with length 0
    goroutine 11 [running]:
    net/http.(*conn).serve.func1()
    	net/http/server.go:1897 +0xbd
    panic({0xa91960?, 0x2880b59e678?})
    	runtime/panic.go:860 +0x13a
    main.(*app).home(0x2880b5b4c70, {0xafafa8, 0x2880b70a690}, 0x2880b6623c0)
    	example.com/snipbox/handlers.go:28 +0x265
    net/http.HandlerFunc.ServeHTTP(0x2880b64a0c0?, {0xafafa8?, 0x2880b70a690?}, 0x72f136?)
    	net/http/server.go:2286 +0x29
    ...

Baca stack trace seperti ini:

1. **Baris pertama**: apa yang salah. `index out of range [0] with length
   0` berarti kode membaca elemen 0 dari slice kosong.
2. **Frame-frame**, yang terbaru di atas, masing-masing berupa baris fungsi
   dan baris `file:line` di bawahnya. Lewati frame milik `net/http` dan
   `runtime`, dan cari yang pertama di kodemu sendiri: `main.(*app).home`
   di `handlers.go:28`. Di situlah kejadiannya.
3. **Frame di bawahnya** menunjukkan bagaimana kode sampai ke sana: di
   sini, lewat router, dari koneksi HTTP. Untuk handler, frame-frame ini
   selalu sama dan jarang menarik.

Angka hex adalah nilai argumen dan offset; abaikan saja. (Trace ini
berasal dari binary yang di-build dengan `go build -trimpath`, yang
memendekkan path file. Tanpa flag itu, kamu melihat path lengkap di
disk-mu.)

**Error yang dikembalikan** adalah kasus normal di Go: fungsi
mengembalikan `error`, pemanggil menambahkan context, dan di suatu tempat
error itu di-log. `serverError` di Snipbox mencatat method, path, dan
error, dan hanya mengirim "Internal Server Error" ke client:

    2026/12/16 12:02:30 GET /snippets/1: snippet 1: bad created time "hello world": parsing time "hello world" as "2006-01-02 15:04:05": cannot parse "hello world" as "2006"

Baca dari kiri ke kanan sebagai rantai "saat mengerjakan X": saat melayani
`GET /snippets/1`, saat membaca snippet 1, waktu dibuatnya adalah
`"hello world"`, yang bukan waktu. Setiap `fmt.Errorf("...: %w", err)` di
kode menambahkan satu mata rantai. Tidak ada nomor baris, jadi kata-kata di
setiap mata rantai itulah yang membawamu ke kodenya. Inilah alasan store
membungkus error-nya dengan apa yang sedang ia kerjakan.

## Salinan yang rusak

`exercises/17/broken/` adalah Snipbox v1 dengan empat bug. Salin ke suatu
tempat di luar folder buku, jadikan repository Git supaya perubahanmu
terlihat, lalu mulai:

```bash
cp -r exercises/17/broken ~/snipbox-broken
cd ~/snipbox-broken
git init -q && git add . && git commit -qm "Broken copy"
go run . -addr localhost:4000 -db snipbox.db
```

    app.go:13:12: pattern templates/*.htm: no matching files found
    exit status 1

## Bug 1: beri Claude error-nya, bukan deskripsi

Mulai session di direktori itu. Prompt yang lemah:

```text
it doesn't build
```

Claude akan menjalankan build sendiri dan mungkin menemukannya. Tetapi
kamu sudah punya error-nya yang persis, dan mengirimnya menghemat satu
langkah dan menghapus tebakan soal perintah mana yang kamu jalankan:

```text
go run . -addr localhost:4000 -db snipbox.db fails with:

app.go:13:12: pattern templates/*.htm: no matching files found

Explain the cause before changing anything.
```

Jawabannya: pattern `//go:embed` bilang `*.htm`, file-nya `*.html`, dan
pattern embed yang tidak cocok dengan apa pun adalah compile error. Satu
karakter. Kalau penyebabnya sejelas itu, biarkan Claude memperbaikinya,
lalu jalankan programnya sendiri.

## Bug 2: reproduksi dulu

Dengan embed yang sudah diperbaiki, server bisa start. Buka
`http://localhost:4000/` di browser: halamannya tidak termuat. Curl
menunjukkan balasan kosong, dan log server menunjukkan panic dari bagian
sebelumnya.

Sebelum menulis prompt, cari cara terpendek untuk memunculkannya lagi. Bug
yang bisa kamu picu dengan satu perintah adalah bug yang bisa dipakai
Claude untuk memeriksa perbaikannya:

```bash
rm -f snipbox.db*                 # start from an empty database
go run . -addr localhost:4000 -db snipbox.db
curl -i localhost:4000/           # in another terminal
```

    curl: (52) Empty reply from server

Lalu buat snippet lewat form dan reload `/`: halamannya berjalan. Jadi bug
ini butuh daftar yang kosong. Sekarang prompt-nya punya semuanya:

```text
GET / panics on an empty database. Steps:
  rm -f snipbox.db*; go run . -addr localhost:4000 -db snipbox.db
  curl -i localhost:4000/   -> curl: (52) Empty reply from server
After creating one snippet, GET / works.

Server log:
http: panic serving 127.0.0.1:44678: runtime error: index out of range [0] with length 0
goroutine 11 [running]:
...
main.(*app).home(...)
	example.com/snipbox/handlers.go:28 +0x265
...

Give me your hypothesis for the cause first. Do not edit yet.
```

Prompt ini punya langkah-langkahnya, apa yang terjadi, apa yang
diharapkan (tersirat dari "setelah membuat satu snippet, berjalan"), dan
log lengkapnya, bukan ringkasannya. "Do not edit yet" membuat jawaban
berikutnya pendek dan mudah dibaca.

Hipotesis terlihat seperti ini (dipersingkat):

```text
handlers.go:28 sets "Latest": snippets[0].Title. ListSnippets returns
an empty slice when there are no rows, so index 0 is out of range.
This happens whenever the list is empty, which also includes a search
with no results, not only an empty database.
```

Kalimat terakhir adalah bagian yang berguna: hipotesis ini memprediksi
cara kedua memicu bug, yang tidak kamu laporkan. Periksa prediksi seperti
itu sebelum menerima perbaikan. Prediksi yang ternyata benar adalah bukti
terbaik bahwa penyebabnya dipahami.

## Logging sementara

Kalau penyebabnya tidak ada di output error, tambahkan baris log dan
lihat. Minta secara eksplisit, dan tandai supaya mudah dicari dan
dihapus:

```text
Add one temporary log line at the start of the template data in home,
prefixed DEBUG, with the query and the number of snippets. Nothing else.
```

```go
log.Printf("DEBUG home: q=%q, %d snippets", q, len(snippets))
```

Dua request, satu tanpa query dan satu dengan `?q=hello` pada database
yang punya satu snippet tetapi tidak ada yang cocok:

    2026/12/16 12:10:19 DEBUG home: q="", 0 snippets
    2026/12/16 12:10:19 http: panic serving 127.0.0.1:47602: runtime error: index out of range [0] with length 0
    2026/12/16 12:10:19 DEBUG home: q="hello", 0 snippets
    2026/12/16 12:10:19 http: panic serving 127.0.0.1:47604: runtime error: index out of range [0] with length 0

Baris kedua mengonfirmasi prediksinya: pencarian tanpa hasil juga panic.
Hapus baris DEBUG sebelum commit:

```bash
git diff | grep DEBUG
```

Kalau tidak ada yang tercetak, baris itu sudah hilang. `%q` di baris log
memberi tanda kutip pada string, jadi query kosong tampil sebagai `""`
bukan tidak ada apa-apa, dan query dengan spasi di belakang menampilkan
spasinya.

::: try-this
Minta Claude menambahkan baris DEBUG, lalu minta ia menghapus semua
debugging sementara yang ia tambahkan di session ini. Periksa dengan
`git diff` bahwa baris itu dan import `log` (kalau ditambahkan untuk baris
itu) sudah hilang.
:::

## Perbaiki penyebabnya saja

Sekarang perbaikannya. Ada beberapa cara menghentikan panic, dan hanya
satu yang memperbaiki penyebabnya:

- **Recover dari panic di middleware.** Halaman akan menampilkan 500
  alih-alih balasan kosong. Berguna nanti sebagai jaring pengaman
  ([Bab 25](25-stability-scan.html)), tetapi di sini akan menyembunyikan
  bug yang perbaikannya satu baris.
- **Mengembalikan 500 kalau daftarnya kosong.** Mengubah crash menjadi
  halaman error untuk setiap pengguna baru.
- **Memeriksa panjang sebelum mengakses index.** Memperbaiki penyebabnya.

Dan fiturnya sendiri: spec sama sekali tidak punya baris "Latest".
Seseorang menambahkan fitur yang tidak diminta, dan fitur itu crash.
Perbaikan yang benar adalah menghapusnya, dan itu keputusanmu, bukan
keputusan Claude:

```text
The "Latest" line is not in spec.md. Remove it from handlers.go and
home.html. Then reproduce: empty database, curl /, and a search with no
results. Both must answer 200.
```

Prompt perbaikan yang baik menyebutkan penyebabnya dalam satu kalimat,
perubahannya, dan pemeriksaannya. Minta juga test untuk kasus ini, begitu
kamu sudah sampai di [Bab 18](18-tests.html); bug yang pernah kembali
sekali cenderung kembali lagi.

## Satu error bisa menyembunyikan error lain

`GET /snippets/1` di salinan rusak menjawab 500 dengan error
`bad created time` yang ditunjukkan di bagian "Error yang dikembalikan"
di atas. Setelah kamu memperbaikinya, request yang sama tetap menjawab
500, sekarang dengan pesan lain dari template. Kedua bug itu sudah ada
sejak awal; yang pertama menghentikan handler sebelum sampai ke yang
kedua.

Jadi setelah perbaikan, jalankan reproduksinya lagi dan baca output yang
baru. "Masih 500" bukan berarti "perbaikannya tidak berhasil". PR bab ini
berisi kedua bug itu.

## Apa yang diberikan ke Claude, singkatnya

| Berikan | Bukan |
|---|---|
| Perintah persis yang kamu jalankan | "waktu aku start" |
| Error atau log lengkap, ditempelkan | "semacam panic" |
| Apa yang kamu harapkan | |
| Langkah terpendek untuk mereproduksinya | "kadang-kadang terjadi" |
| Apa yang sudah kamu singkirkan | |
| "Hipotesis dulu, jangan edit dulu" untuk apa pun yang tidak jelas | "perbaiki" |

Kalau session sudah berputar-putar lewat beberapa percobaan yang gagal,
ide-ide salah sebelumnya tetap ada di context dan menarik jawaban
berikutnya ke arah sana. Pakai `/rewind` untuk kembali ke sebelum
percobaan pertama, atau `/clear` dan mulai session baru dengan ringkasan
tertulis pendek tentang apa yang kamu ketahui
([Bab 13](13-the-context-window.html)).

## PR (pekerjaan rumah)

Pakai salinan `exercises/17/broken/` milikmu dengan bug 1 dan 2 sudah
diperbaiki. File lain ada di `exercises/17/homework/`.

::: homework
### Soal 1 — 500 di halaman snippet

Buat snippet dan buka. Halamannya menjawab 500. Temukan penyebabnya dari
log, tulis prompt yang akan kamu kirim (dengan reproduksi dan log-nya),
lalu perbaiki.

### Soal 2 — 500 berikutnya

Setelah Soal 1, halaman snippet masih menjawab 500. Temukan penyebab
kedua dan perbaiki. Jelaskan kenapa kamu tidak melihat error ini
sebelumnya.

### Soal 3 — Perbaikan yang salah

`exercises/17/homework/03-wrong-fix.txt` adalah perbaikan yang bisa saja
diusulkan Claude untuk Soal 1. Bersama perbaikanmu untuk Soal 2,
halamannya termuat. Jelaskan kenapa perbaikan itu salah, dan apa yang
ditampilkan halaman dengan perbaikan itu.

### Tantangan — Biarkan test yang menemukannya

Ambil salinan baru dari module yang rusak, perbaiki hanya bug 1 (pattern
embed), lalu jalankan `go test ./...`. Bug lain mana yang ditemukan test,
dan dari baris output mana kamu bisa mengetahuinya?
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](17-running-and-debugging-solutions.html).
