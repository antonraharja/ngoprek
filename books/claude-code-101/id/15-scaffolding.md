# 15. Scaffolding proyek

Bagian 3 berakhir dengan tiga file tanpa kode: `spec.md`, `CLAUDE.md`, dan
`.claude/settings.json`. Bab ini mengubahnya menjadi program yang bisa
start, memeriksa flag-nya, membuka database, dan menjawab satu request.
Versi pertama itu adalah **skeleton**. Ia belum punya fitur, tetapi setiap
fitur berikutnya ditambahkan ke sana, jadi susunannya lebih penting
daripada ukurannya.

Skeleton juga menjadi pertama kalinya Claude menulis kode untuk Snipbox.
Bab ini menjalani prompt pertama itu pelan-pelan: plan dulu, baca
plan-nya, biarkan Claude menulis, lalu periksa hasilnya dengan mata dan
perintahmu sendiri sebelum commit pertama.

## Titik awal

Repository dari proyek Bagian 2 punya `readme.md`, `.gitignore`, dan satu
commit. Proyek Bagian 3 menambahkan spec dan aturan proyek. Sebelum
membuka session, pastikan semuanya ada dan sudah di-commit:

```bash
cd snipbox
git status
ls -a
```

`git status` seharusnya bilang working tree bersih. Kalau `spec.md` atau
`CLAUDE.md` belum di-commit, commit sekarang. Setiap perubahan di bagian
ini di-review sebagai diff terhadap commit terakhir, dan diff yang
mencampur spec dengan kode hasil generate sulit dibaca.

Salinan referensi ketiga file itu ada di
`projects/02-snipbox-spec/finished/` (file settings ada di `dot-claude/`
di sana; di repository-mu namanya `.claude/settings.json`). `CLAUDE.md`
menyebutkan perintah-perintahnya (`go vet ./...`, `go test ./...`,
`go run . -addr localhost:4000 -db snipbox.db`), susunannya (satu package
`main` dengan `main.go`, `store.go`, `handlers.go`, serta template dan
file static yang di-embed), dan aturannya: tidak ada dependency selain
standard library dan `modernc.org/sqlite`, tidak ada nilai default untuk
konfigurasi, tidak ada CDN, hanya `html/template`, SQL dengan parameter
`?`. Claude memuatnya di awal setiap session, jadi prompt di bagian ini
tidak mengulang aturan-aturan itu.

## Module Go

File module cukup kecil untuk kamu buat sendiri:

```bash
go mod init example.com/snipbox
```

    go: creating new go.mod: module example.com/snipbox

`go.mod` sekarang berisi path module dan baris `go` dengan versi
toolchain Go-mu, misalnya:

    module example.com/snipbox

    go 1.26.8

Baris `go` adalah versi minimum untuk mem-build module. Salinan referensi
di buku ini memakai `go 1.26.0`, supaya rilis Go 1.26 mana pun bisa
mem-build-nya. Untuk menyamakannya:

```bash
go mod edit -go=1.26.0
```

Melakukannya dengan tangan bukan aturan. Ini langkah dengan tepat satu
hasil yang benar, dan mengetiknya lebih cepat daripada menjelaskannya.
Simpan prompt untuk pekerjaan yang mengharuskan Claude membaca, memutuskan,
atau menulis lebih dari satu baris.

## Meminta plan

Mulai session di repository dan pindah ke plan mode dengan Shift+Tab,
atau start dengan `claude --permission-mode plan`. Lalu:

```text
Create the Snipbox skeleton described in spec.md, and nothing else yet:

- main.go: the -addr and -db flags, exactly as in the spec's
  Configuration section, then open the store and start the server.
- store.go: OpenStore(path) that opens the SQLite file with
  modernc.org/sqlite and creates the snippets table from the spec.
  Close and Ping methods. No other queries yet.
- The router with one route, GET /healthz, as the spec describes.

No templates, no snippet handlers, no tests yet. Done when go vet ./...
passes, go run . with no flags exits with status 2, and /healthz
answers ok.
```

Prompt ini menyebutkan file-file, isi masing-masing, dan apa yang *belum*
diinginkan. Tanpa bagian terakhir, prompt yang menyebut `spec.md`
mengundang Claude membangun seluruh spec sekaligus: dua ribu baris dalam
satu diff, yang tidak akan di-review siapa pun dengan benar.

Claude membaca `spec.md`, `CLAUDE.md`, dan `go.mod` yang masih kosong,
lalu menampilkan plan. Contoh yang dipersingkat:

```text
Plan: Snipbox skeleton

1. go get modernc.org/sqlite (the only allowed dependency).
2. main.go
   - flag.String for -addr and -db, both with "" as the value and
     "(required)" in the usage text.
   - If either is empty: print "snipbox: -addr and -db are required"
     to stderr, flag.Usage(), os.Exit(2).
   - OpenStore(*dbPath), newApp(store), http.Server{Addr, Handler},
     log the address, ListenAndServe.
3. store.go
   - Store{db *sql.DB}; OpenStore opens "file:<path>?_pragma=..." with
     busy_timeout and WAL, SetMaxOpenConns(1), executes the schema
     with CREATE TABLE IF NOT EXISTS snippets (id, title, body, created).
4. app.go
   - app{store}; routes() returns a ServeMux with "GET /healthz";
     healthz pings the store, writes "ok\n" as text/plain, or 500.
5. Check: go vet ./..., go run . (expect exit 2), run with
   -addr localhost:4000 -db snipbox.db and curl /healthz.
```

## Membaca plan

Baca plan itu terhadap prompt dan spec, baris demi baris. Empat pertanyaan
mencakup sebagian besar plan:

- **Apakah mengikuti spec?** Flag-nya tidak punya nilai default, exit
  status-nya 2, tabelnya punya empat kolom dari bagian Data di spec. Ya.
- **Apakah ada tambahan?** Plan yang bilang "default ke :8080 kalau -addr
  kosong" melanggar spec dan aturan tanpa default. Plan ini tidak. File
  `app.go` tambahan tidak ada di susunan spec. Itu tambahan kecil yang
  masuk akal (router dan state bersama untuk handler), tetapi tetap sebuah
  keputusan, jadi jadikan itu keputusanmu: terima, atau minta router-nya
  di `main.go`.
- **Apakah kamu paham setiap baris?** `SetMaxOpenConns(1)` mungkin baru
  bagimu. Tanyakan sebelum menyetujui:

  ```text
  Why SetMaxOpenConns(1)? What breaks without it?
  ```

  Jawabannya, singkatnya: SQLite hanya mengizinkan satu penulis dalam satu
  waktu, dan database in-memory (`:memory:`, dipakai test nanti) hanya ada
  di dalam koneksi yang membuatnya. Koneksi kedua akan melihat database
  kosong.
- **Bagaimana cara memeriksanya?** Langkah 5 menyebutkan perintahnya. Kamu
  juga akan menjalankannya sendiri.

Kalau plan-nya sudah benar, setujui. Pilih opsi yang memintamu menyetujui
setiap edit kalau kamu ingin melihat setiap file saat ditulis; untuk plan
sekecil ini, menerima edit secara otomatis juga tidak masalah, karena kamu
tetap membaca seluruh diff sebelum commit.

::: try-this
Sebelum menyetujui, balas dengan "Change step 4: put the router and the
health handler in main.go, no app.go". Baca plan yang baru. Lalu putuskan
susunan mana yang kamu suka, dan katakan. Plan adalah draft yang kamu
edit, bukan tawaran yang diterima atau ditolak utuh.
:::

## Apa yang muncul

Setelah edit, Claude menjalankan pemeriksaan yang ia janjikan, lalu
melapor. Jangan anggap laporannya sebagai hasil. Lihat repository-nya:

```bash
git status --short
```

    ?? .gitignore
    ?? app.go
    ?? go.mod
    ?? go.sum
    ?? main.go
    ?? store.go

(`.gitignore`-mu sudah di-commit kalau kamu mengerjakan proyek Bagian 2;
daftar ini berasal dari repository baru.) Enam file, semuanya sesuai
harapan. `go.sum` muncul karena Claude menjalankan `go get` atau
`go mod tidy`; file ini menyimpan checksum setiap module di build dan
di-commit bersama `go.mod`.

Kalau kamu menjalankan `go vet` sebelum dependency ditambahkan, kamu akan
melihat:

    store.go:7:2: no required module provides package modernc.org/sqlite; to add it:
    	go get modernc.org/sqlite

Itulah sebabnya plan dimulai dengan `go get`. Setelah `go mod tidy`:

    go: finding module for package modernc.org/sqlite
    go: found modernc.org/sqlite in modernc.org/sqlite v1.64.0

Sekarang periksa skeleton-nya sendiri. Pertama flag-nya:

```bash
go vet ./...
go run .
```

`go vet` tidak mencetak apa pun kalau tidak menemukan masalah. `go run .`
tanpa flag:

    snipbox: -addr and -db are required
    Usage of /tmp/go-build3624286791/b001/exe/snipbox:
      -addr string
        	listen address, for example localhost:4000 (required)
      -db string
        	path of the SQLite database file (required)
    exit status 2

Baris `Usage of` menyebut binary sementara yang di-build oleh `go run`;
binary hasil `go build` menampilkan namanya sendiri di sana.
`exit status 2` adalah `go run` yang melaporkan exit status program.

Lalu server-nya. Jalankan di satu terminal:

```bash
go run . -addr localhost:4000 -db snipbox.db
```

    2026/12/16 12:01:39 listening on localhost:4000

dan kirim request dari terminal kedua:

```bash
curl -i localhost:4000/healthz
curl -s -o /dev/null -w "%{http_code}\n" localhost:4000/
```

    HTTP/1.1 200 OK
    Content-Type: text/plain; charset=utf-8
    Date: Wed, 16 Dec 2026 05:01:40 GMT
    Content-Length: 3

    ok
    404

`/` menjawab 404 karena skeleton belum punya halaman depan. Itu benar
untuk langkah ini. Hentikan server dengan Ctrl+C dan lihat database yang
dibuat program:

```bash
ls
sqlite3 snipbox.db .schema
```

    app.go
    go.mod
    go.sum
    main.go
    snipbox.db
    snipbox.db-shm
    snipbox.db-wal
    store.go
    CREATE TABLE snippets (
    	id      INTEGER PRIMARY KEY,
    	title   TEXT NOT NULL,
    	body    TEXT NOT NULL,
    	created TEXT NOT NULL
    );

File `-shm` dan `-wal` milik write-ahead log SQLite, yaitu
`journal_mode(WAL)` di connection string. Keduanya bagian dari database
selama database terbuka. `.gitignore` dari Bagian 2 sudah mengecualikan
`*.db`, `*.db-shm`, dan `*.db-wal`; kalau punyamu belum, perbaiki sebelum
`git add` pertama.

::: note
Program command-line `sqlite3` bersifat opsional (Bab 02). Snipbox tidak
membutuhkannya; Snipbox memakai engine SQLite yang di-compile ke dalam
`modernc.org/sqlite`. Tanpa `sqlite3`, minta Claude menampilkan schema
dengan program Go pendek, atau lewati pemeriksaan ini.
:::

## Membaca kodenya

Diff-nya sekitar 130 baris Go. Baca semuanya sebelum commit. Ini kode yang
menjadi dasar setiap fitur berikutnya, dan ini terakhir kalinya ia sependek
ini.

```bash
git diff        # nothing: all files are new and untracked
git add .
git diff --staged
```

Untuk file baru, `git diff` tidak menampilkan apa-apa, karena Git
membandingkan dengan index, dan file untracked tidak ada di sana.
`git add` lalu `git diff --staged` menampilkan semua yang akan masuk ke
commit.

Yang perlu dicari di skeleton:

- **Error**: setiap `err` diperiksa. `OpenStore` menutup database kalau
  schema gagal, jadi start yang gagal tidak membocorkan koneksi.
- **Jalur keluar**: flag yang hilang keluar dengan 2 sebelum apa pun
  dibuka. Error database menghentikan program dengan `log.Fatal`, yang
  mencetak error dan keluar dengan status 1.
- **Lapisan data**: teks schema cocok dengan tabel di spec.
- **Tidak ada tambahan**: tidak ada route yang tidak diminta, tidak ada
  package helper, tidak ada file konfigurasi, tidak ada environment
  variable.

Skeleton lengkapnya ada di `exercises/15/skeleton/`
([main.go](../exercises/15/skeleton/main.go),
[store.go](../exercises/15/skeleton/store.go),
[app.go](../exercises/15/skeleton/app.go)). Punyamu tidak harus identik.
Bandingkan perilakunya, bukan kata-katanya.

## Commit pertama

Kalau diff-nya sudah benar, commit. Kamu bisa mengetik perintahnya, atau
meminta:

```text
Commit this with a message that says what the skeleton does.
```

Settings proyek dari Bagian 3 menaruh `git commit` di daftar `ask`, jadi
Claude menampilkan perintahnya dan menunggumu. Hasilnya di repository
referensi:

```bash
git log --oneline
git show --stat --format= HEAD
```

    fb84777 Add server skeleton with required flags and /healthz
     .gitignore |  5 +++++
     app.go     | 31 +++++++++++++++++++++++++++++++
     go.mod     | 17 +++++++++++++++++
     go.sum     | 50 ++++++++++++++++++++++++++++++++++++++++++++++++++
     main.go    | 33 +++++++++++++++++++++++++++++++++
     store.go   | 45 +++++++++++++++++++++++++++++++++++++++++++++
     6 files changed, 181 insertions(+)

Mulai sekarang, setiap langkah di bagian ini berakhir dengan cara yang
sama: pemeriksaan lolos, diff dibaca, satu commit.
[Bab 19](19-small-steps.html) menjadikannya rutinitas.

## Kalau scaffold-nya salah

Tiga hal sering terjadi dengan prompt pertama, dan masing-masing punya
perbaikan yang lebih murah daripada berdebat dengan hasilnya:

- **Kodenya terlalu banyak.** Claude juga membuat template dan handler.
  Jangan coba me-review-nya. Tolak edit-nya, atau `git restore .` dan
  `git clean -n` (lalu `-f`) setelah memeriksa daftarnya, dan kirim prompt
  yang lebih sempit yang menyebutkan apa yang tidak boleh dibuat.
- **Susunan yang berbeda.** Claude memakai direktori `cmd/snipbox/` dan
  `internal/`. Itu susunan Go yang umum, tetapi bukan yang ada di
  `CLAUDE.md`. Tanyakan alasannya. Kalau jawabannya "itu standar", tunjuk
  `CLAUDE.md`. Kalau alasannya nyata, putuskan, lalu perbarui `CLAUDE.md`
  supaya session berikutnya tidak bertanya lagi.
- **Nilai karangan.** `-addr` punya default `:8080`. Aturan tanpa default
  ada di `CLAUDE.md` untuk hal ini. Minta Claude menghapusnya dan memeriksa
  flag lain untuk masalah yang sama.

Dalam setiap kasus, perbaiki juga penyebabnya: prompt yang terlalu
terbuka, atau aturan yang belum ada di `CLAUDE.md`.

## PR (pekerjaan rumah)

File-nya ada di `exercises/15/homework/`.

::: homework
### Soal 1 — Review sebuah plan

`exercises/15/homework/01-plan.txt` adalah plan untuk skeleton yang bisa
saja ditulis Claude. Temukan setidaknya empat tempat yang tidak mengikuti
spec, `CLAUDE.md`, atau prompt di bab ini.

### Soal 2 — Skeleton bermasalah

`exercises/15/homework/02-main.go` adalah `main.go` untuk skeleton. File
ini bisa di-compile. Daftar apa saja yang salah dibandingkan spec, lalu
tulis prompt yang akan kamu kirim untuk memperbaikinya.

### Soal 3 — Checklist-mu

Tulis checklist perintah dan pemeriksaan yang dijalankan setelah prompt
scaffolding apa pun, sebelum commit pertama. Minimal enam item. Setiap
item harus bisa dikerjakan dalam waktu kurang dari satu menit.

### Tantangan — Path yang salah

Jalankan skeleton dengan `-db` yang menunjuk ke direktori yang tidak ada,
misalnya `-db missing/snipbox.db`. Apa yang terjadi, dan dari mana pesan
itu berasal? Apakah perilakunya bisa diterima untuk v1? Tulis jawabanmu
sebelum bertanya ke Claude.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](15-scaffolding-solutions.html).
