# 25. Scan stabilitas

Bagian 6 dimulai dengan versi Snipbox yang tidak kamu review. Seorang
rekan, atau dirimu sendiri di masa lalu yang sedang terburu-buru,
menghabiskan satu akhir pekan menambah fitur bersama Claude dan menerima
setiap perubahan karena app-nya masih bisa jalan. Kodenya ada di
`projects/05-snipbox-audit/starter/`. Kode itu bisa di-build, `go vet`
diam, dan test-nya lolos. Bagian ini mencari tahu apa yang salah di
dalamnya.

Akhir pekan itu menambah enam fitur:

- kata yang cocok dengan pencarian di-highlight di daftar;
- daftar bisa diurutkan (`?sort=newest`, `oldest`, `title`);
- `/snippets/{id}/raw` mendapat handler sendiri "untuk curl dan script";
- setelah login, app kembali ke halaman yang memintanya (`?next=`);
- setiap halaman snippet menampilkan jumlah view;
- sebuah webhook chat dipanggil saat snippet disimpan, ada export JSON
  untuk script backup, dan halaman debug yang menampilkan konfigurasi.

Bab ini mencari masalah **stabilitas**: hal-hal yang membuat server
crash, macet, membocorkan resource, atau memberi hasil salah saat beban
tinggi. Bab 26 mencari masalah keamanan. Keduanya tumpang tindih, dan
daftar temuan akan berisi keduanya.

## Menyiapkan starter

Bagian 6 bekerja di sebuah repository Git dengan history yang
ditinggalkan akhir pekan itu: branch `main` berisi v2, dan branch
`weekend` berisi perubahan akhir pekan dalam satu commit.
`exercises/25/setup-audit-repo.sh` membuatnya. Beri script itu folder
tempat kamu mengekstrak file buku dan folder baru untuk repository-nya:

```bash
bash exercises/25/setup-audit-repo.sh . ~/snipbox-audit
```

Output:

    6dbcb32 Snipbox v2: accounts, private snippets, pagination
    9df1b7c Weekend: search highlight, sort, export, debug page, notifications, view counter

Script itu juga membuat bare repository di sebelahnya
(`~/snipbox-audit.origin.git`) dan mem-push `main` ke sana sebagai
`origin`. Repository itu menggantikan GitHub: Bab 26 butuh remote. Hash
commit berbeda di setiap run. Lalu:

```bash
cd ~/snipbox-audit
git status
```

    On branch weekend
    nothing to commit, working tree clean

Setiap perbaikan di Bab 28 menjadi satu commit di branch ini.

## Tool dulu, Claude kemudian

Mulailah dengan tool yang memberi jawaban sama di setiap run. Tool itu
cepat, tidak memakai jatah penggunaan plan-mu, dan temuan darinya tidak
perlu diperdebatkan.

### go vet

`go vet` sudah ikut bersama Go. Ia melaporkan kode yang bisa di-compile
tetapi hampir pasti salah: `Printf` dengan jumlah argumen yang salah,
mutex yang tersalin, `return` yang tidak bisa dicapai.

```bash
go vet ./...
```

Pada starter, ia tidak mencetak apa-apa dan keluar dengan 0. Itu biasa
untuk kode yang ditulis model: kesalahan gamblang yang ditangkap `vet`
justru jarang dibuat model.

### staticcheck

`staticcheck` menjalankan lebih banyak pemeriksaan: kode yang tidak
dipakai, panggilan yang sudah deprecated, perbandingan yang mencurigakan,
penyederhanaan. Install dengan `go install`, yang menaruh binary di
`$(go env GOPATH)/bin` (tambahkan folder itu ke `PATH` kalau
`staticcheck` tidak ditemukan):

```bash
go install honnef.co/go/tools/cmd/staticcheck@latest
staticcheck -version
```

Output:

    staticcheck 2026.2.2 (0.8.2)

```bash
staticcheck ./...
```

Lagi-lagi kosong, exit code 0. Perhatikan artinya: kodenya rapi. Itu
tidak mengatakan apa pun tentang benar atau tidaknya kode itu.

### govulncheck

`govulncheck` membandingkan kode dengan database kerentanan Go, dan hanya
melaporkan kerentanan di fungsi yang bisa dicapai oleh kodemu.

```bash
go install golang.org/x/vuln/cmd/govulncheck@latest
govulncheck ./...
```

Dengan Go 1.26.8, bagian akhir output-nya:

    Your code is affected by 18 vulnerabilities from the Go standard library.
    This scan also found 2 vulnerabilities in packages you import and 0
    vulnerabilities in modules you require, but your code doesn't appear to call
    these vulnerabilities.
    Use '-show verbose' for more details.

dan exit code-nya 3. Di atas ringkasan itu, setiap entri menyebut nama
kerentanannya, di versi mana ia diperbaiki, dan jejak dari kodemu ke
kerentanan itu:

    Vulnerability #2: GO-2026-7051
        Excessive CPU consumption in IDNA processing in net/http
      More info: https://pkg.go.dev/vuln/GO-2026-7051
      Standard library
        Found in: net/http@go1.26.8
        Fixed in: net/http@go1.26.12
        Example traces found:
          #1: extras.go:47:11: snipbox.app.notify calls http.Post, which eventually calls http.Request.write

Ini bukan bug di Snipbox. Ini ada di versi Go yang mem-build-nya.
Perbaikannya adalah Go yang lebih baru, dan itu dikerjakan di Bab 27.
Output-mu akan berbeda: database-nya bertambah setiap minggu, dan versi
Go-mu mungkin lebih baru.

### Race detector

Tool terakhir adalah yang menemukan sesuatu di starter:

```bash
go test ./...
```

    ok  	example.com/snipbox	0.304s

```bash
go test -race ./...
```

Output-nya dimulai dengan:

    ==================
    WARNING: DATA RACE
    Read at 0x00c000588150 by goroutine 124:
      runtime.mapaccess1_fast64()
          /usr/lib/go-1.26/src/internal/runtime/maps/runtime_fast64.go:15 +0x0
      example.com/snipbox.(*app).viewSnippet()
          /home/ana/snipbox-audit/handlers.go:143 +0x174
    ...
    Previous write at 0x00c000588150 by goroutine 55:
      runtime.mapassign_fast64()
          /usr/lib/go-1.26/src/internal/runtime/maps/runtime_fast64.go:196 +0x0
      example.com/snipbox.(*app).viewSnippet()
          /home/ana/snipbox-audit/handlers.go:143 +0x1b3

dan test `TestViewCounter` gagal. Baris 143 adalah penghitung view:

```go
a.views[sn.ID]++
```

`a.views` adalah map biasa yang dipakai bersama oleh semua request, dan
setiap request berjalan di goroutine-nya sendiri. Dua request ke halaman
snippet pada saat yang sama menulis ke map itu bersamaan. Di Go, akibatnya
bukan sekadar hitungan yang salah: runtime bisa menghentikan seluruh
proses dengan `fatal error: concurrent map writes`.

Tanpa `-race`, test-nya lolos, dan begitulah race ini bisa masuk. Race
detector hanya melihat race yang terjadi selama ia berjalan, jadi ia
butuh test yang benar-benar mengirim request bersamaan. `TestViewCounter`
melakukannya: ia mengirim dua puluh request sekaligus.

::: try-this
Jalankan `go test -race -run TestViewCounter -count=5 ./...` di starter.
Lalu jalankan tanpa `-race`. Hitung berapa run yang gagal di setiap
kasus.
:::

## Meminta Claude melakukan scan

Tool sudah selesai. Yang tidak bisa mereka lihat adalah perilaku:
panggilan yang bisa macet selamanya, error yang dibuang begitu saja,
goroutine yang tidak pernah ditunggu. Membaca kode untuk mencari hal-hal
seperti ini adalah pekerjaan yang dikerjakan Claude dengan baik, karena ia
bisa membaca setiap file dan memegang sebuah checklist.

Mulai session di folder starter. Pakai plan mode (Bab 11), supaya scan-nya
hanya membaca dan melapor, tanpa mengubah apa pun:

```text
Scan this Go web app for stability problems. Do not change any file.

Look for:
- errors that are ignored or only partly handled
- network calls, server settings or database calls without a timeout
- goroutines that can block forever or are never waited for
- shared state written from several goroutines
- input whose size is not limited
- code that can panic on user input (index out of range, nil pointer)
- resources that are never closed (response bodies, rows, files)

For each problem give: file:line, what goes wrong, under which input or
load, and how I can reproduce it. Mark anything you are not sure about
as "unconfirmed". Do not report style issues.
```

Dua baris terakhir itu penting. Tanpa keduanya, scan kembali dengan dua
puluh item, separuhnya soal penamaan dan komentar, dan masalah yang
sebenarnya sulit ditemukan di antaranya. Meminta reproduksi untuk setiap
temuan membuat model memeriksa klaimnya sendiri, dan memberimu cara untuk
memeriksanya.

Balasannya kira-kira berbentuk seperti ini (dipersingkat; kata-katanya
berbeda di setiap run):

```text
1. handlers.go:143 - concurrent writes to a.views (map). Reproduce:
   go test -race -run TestViewCounter.
2. extras.go:47 - http.Post uses http.DefaultClient, which has no
   timeout; the error is ignored and res.Body is never closed. A
   webhook that accepts the connection and never answers keeps one
   goroutine and one connection per saved snippet.
3. main.go:90 - http.Server has no ReadHeaderTimeout, ReadTimeout,
   WriteTimeout or IdleTimeout. A client that sends half a request
   keeps the connection open forever.
4. main.go:92 - no graceful shutdown; SIGTERM ends in-flight requests.
5. handlers.go:79 - r.ParseForm without http.MaxBytesReader: the body
   size is not limited. (unconfirmed: net/http may apply a limit)
...
```

## Mengubah balasan menjadi daftar temuan

Balasan di terminal hilang setelah `/clear`. Minta Claude menulis temuan
ke sebuah file dengan format tetap, dan simpan file itu di repository
selama kamu mengerjakannya:

```text
Write the findings to findings.md as a table: number, title, file:line,
category (stability or security), severity (critical, high, medium,
low), status (unverified). Below the table, one section per finding with
the reproduction.
```

Kolom **status** adalah inti langkah ini. Setiap temuan dimulai sebagai
`unverified`. Statusnya menjadi `confirmed` hanya setelah kamu
mereproduksinya, atau `rejected` kalau ternyata salah. Bab 28 hanya
memperbaiki temuan yang sudah confirmed.

## Verifikasi sendiri setiap temuan

Scan oleh model adalah daftar klaim. Sebagian benar, sebagian setengah
benar, dan sebagian salah dengan cara yang meyakinkan. Sebelum kamu
menghabiskan prompt untuk perbaikan, jalankan reproduksinya.

**Temuan 1, race**, sudah dikonfirmasi oleh test yang gagal di atas.

**Temuan 2, webhook.** Kamu butuh server yang menerima koneksi dan tidak
pernah menjawab. `exercises/25/blackhole.py` adalah server seperti itu:

```bash
python3 exercises/25/blackhole.py 9999 &
SNIPBOX_WEBHOOK_URL=http://localhost:9999/hook go run . -addr localhost:4000 -db snipbox.db
```

Register, simpan lima snippet, lalu hitung koneksi yang terbuka ke port
9999 (di Linux pakai `ss`; di macOS `netstat -an | grep 9999`):

```bash
ss -tn state established '( dport = :9999 )' | tail -n +2 | wc -l
```

    5

Tiga puluh detik kemudian jawabannya masih `5`, dan tidak pernah turun.
Satu goroutine dan satu koneksi bocor per snippet. Confirmed.

**Temuan 3, tidak ada timeout server.** `exercises/25/slowheader.py`
membuka koneksi, mengirim dua baris pertama sebuah request, lalu
menunggu:

```bash
python3 exercises/25/slowheader.py 4000 30
```

    still open after 30s

Setiap koneksi seperti itu menahan satu goroutine dan satu file
descriptor selama client menginginkannya. Kalau jumlahnya cukup banyak,
script dari satu laptop saja bisa menghabiskan apa yang bisa dibuka
server. Script yang sama terhadap versi finished, yang memasang
`ReadHeaderTimeout: 5 * time.Second`:

    closed by server after 5.0s: b''

Confirmed.

**Temuan 5, ukuran body.** Klaim ini ditandai unconfirmed, dan itu tepat.
Kirim body sebesar 11 MB:

```bash
head -c 11000000 /dev/zero | tr '\0' 'a' > big.txt
curl -s -b jar -w '%{http_code}\n' -o /dev/null \
  --data-urlencode "title=big" --data-urlencode "body@big.txt" \
  localhost:4000/snippets
```

    400

`ParseForm` membaca paling banyak 10 MB dari body URL-encoded, lalu
menyerah dengan error. Jadi body-nya memang dibatasi, hanya saja jauh
lebih tinggi daripada yang dibutuhkan sebuah snippet (`maxBody` adalah
20000 karakter). Temuannya menjadi: "batasnya 10 MB, seharusnya beberapa
puluh KB". Severity low. Inilah bentuk umum temuan yang setengah benar:
mekanismenya nyata, akibatnya lebih kecil daripada yang diklaim.

::: note
Kalau sebuah temuan bergantung pada perilaku library, minta sumbernya:
"show me where net/http limits the form size". Claude bisa membaca
standard library di instalasi Go-mu (`go env GOROOT`). Kalau ia tidak
bisa menunjukkan kodenya, klaim itu hanya tebakan.
:::

## Yang tidak ditemukan oleh scan stabilitas

- **Masalah beban.** Scan membaca kode. Scan tidak memberitahumu berapa
  request per detik yang bisa ditangani Snipbox, atau apa yang terjadi
  saat SQLite sibuk. Itu butuh load test (Bab 24).
- **Masalah di jalur kode yang tidak dijalankan test mana pun.** Race
  detector menemukan penghitung view hanya karena ada test yang mengirim
  request bersamaan.
- **Perilaku yang bergantung pada lingkungan**: disk penuh, file database
  tanpa izin tulis, jaringan yang lambat. Tanyakan satu per satu dengan
  menyebut namanya ("what happens when the database file is read-only?")
  dan periksa jawabannya dengan mencobanya.

Scan yang bersih bukan berarti app-nya stabil. Itu hanya berarti satu
daftar masalah yang diketahui sudah berkurang.

## Ringkasan

- Jalankan dulu tool yang deterministik: `go vet`, `staticcheck`,
  `govulncheck`, `go test -race`.
- Lalu minta Claude melakukan scan di plan mode, dengan checklist,
  reproduksi untuk setiap temuan, dan tanda "unconfirmed" untuk yang
  diragukan.
- Tulis temuan ke sebuah file dengan kolom status.
- Reproduksi setiap temuan sebelum memperbaikinya. Siap-siap menemukan
  sebagian yang salah atau lebih kecil daripada yang diklaim.

## PR (pekerjaan rumah)

File-nya ada di `exercises/25/homework/`.

::: homework
### Soal 1 — Scan v2

Jalankan `go vet`, `staticcheck` dan `go test -race` pada
`projects/04-snipbox-v2/finished/`. Catat apa yang dilaporkan
masing-masing. Lalu sebutkan dua masalah stabilitas v2 yang tidak bisa
ditemukan oleh tool mana pun.

### Soal 2 — Nyata atau tidak

`exercises/25/homework/claims.txt` berisi enam temuan dari scan terhadap
starter. Untuk masing-masing, putuskan apakah temuan itu nyata, setengah
benar, atau salah. Sebutkan baris kode atau perintah yang menjadi dasar
keputusanmu.

### Soal 3 — Reproduksi kebocoran dalam test

Temuan webhook dikonfirmasi dengan script dan `ss`. Tulis test Go yang
menunjukkannya: jalankan `httptest.Server` yang handler-nya tertahan
sampai test selesai, arahkan `SNIPBOX_WEBHOOK_URL` ke server itu
(`t.Setenv`), panggil `a.notify` di sebuah goroutine, lalu periksa bahwa
fungsi itu belum kembali setelah satu detik. Test ini harus lolos di
starter dan gagal begitu client webhook punya timeout yang lebih pendek
dari itu.

### Tantangan — Coba buat crash

Race detector melaporkan race pada penghitung view. Coba buat server
crash dengan `fatal error: concurrent map writes`: build starter tanpa
`-race`, simpan satu snippet public, lalu kirim banyak request bersamaan
ke halamannya. `exercises/25/hammer/` adalah load generator kecil
(`go run . URL WORKERS SECONDS`). Catat berapa request yang kamu kirim dan
apakah server-nya berhenti. Lalu jelaskan kenapa race ini harus diperbaiki
apa pun hasilmu.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](25-stability-scan-solutions.html).
