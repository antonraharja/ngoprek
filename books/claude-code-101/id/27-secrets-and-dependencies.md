# 27. Rahasia dan dependency

Dua temuan di versi akhir pekan bukan bug dalam arti biasa. Kodenya
melakukan apa yang memang ditulis untuknya. Masalahnya ada pada isi
repository: sebuah key di source code dan file `.env` berisi URL webhook,
keduanya ikut di-commit. Dan satu temuan dari Bab 25 sama sekali tidak
ada di kode Snipbox: versi Go yang mem-build-nya punya delapan belas
kerentanan yang sudah diketahui.

Bab ini menangani keduanya: rahasia yang bocor ke Git, dan kode yang
berasal dari orang lain.

## Temukan rahasianya

Cari di working tree dulu:

```bash
git grep -n "sk-fake"
```

    .env:2:SNIPBOX_WEBHOOK_URL=https://hooks.example.com/services/T0000/B0000/sk-fake-webhook-9d2f41c7
    .env:3:SNIPBOX_EXPORT_KEY=sk-fake-7c1e9a40b2d84f6e93a5c0d1
    extras.go:13:const exportKey = "sk-fake-7c1e9a40b2d84f6e93a5c0d1"

Rahasia sungguhan tidak punya awalan yang sama, jadi cari juga
bentuk-bentuknya: `key`, `token`, `secret`, `password`, `Bearer`, string
hex atau base64 yang panjang, URL yang memuat kredensial. Bertanya ke
Claude membantu di sini, karena ia membaca setiap file dan mengenali
pola:

```text
List every value in this repository, including its Git history, that
looks like a credential: API keys, tokens, passwords, webhook URLs with a
secret in the path, private keys. For each: the file, the commit that
added it, and whether it is still in the current tree. Do not print the
full value; show the first 8 characters.
```

Baris terakhir menjaga rahasia yang lengkap tetap di luar percakapan dan
di luar scrollback terminal-mu. Percakapan dikirim ke model; tidak ada
alasan untuk mengirim rahasia itu sekali lagi.

## Rotate dulu

Rahasia yang sudah di-commit dan di-push berarti sudah bocor. Kamu tidak
tahu siapa yang meng-clone repository-nya, job CI mana yang menyimpannya
di cache, laptop mana yang punya salinannya. Jadi langkah pertama sama
sekali tidak dilakukan di Git:

1. **Rotate**: buat URL webhook baru di layanan chat-nya dan nonaktifkan
   yang lama; buat export key baru. Nilai-nilai lama berhenti berfungsi.
2. **Hapus** rahasia itu dari kode dan berhenti melacak file-nya.
3. **Opsional, tulis ulang history**, supaya nilai lama tidak ada di
   clone baru. Ini bersih-bersih, bukan perlindungan: langkah 1-lah
   perlindungannya.

Orang melewatkan langkah 1 karena langkah 3 terasa seperti membatalkan
kesalahannya. Padahal tidak.

## Berhenti melacak file-nya

```bash
git rm --cached .env
echo .env >> .gitignore
git add .gitignore
git commit -m "Stop tracking .env"
```

    rm '.env'

`--cached` menghapus file dari Git dan membiarkannya di disk, tempat app
di mesinmu masih membacanya. Tambahkan `.env.example` berisi nama-nama
variabel tanpa nilai, supaya orang berikutnya tahu apa yang perlu diisi
(`exercises/27/dot-env-example`; ganti namanya menjadi `.env.example`):

    SNIPBOX_WEBHOOK_URL=

Rahasianya masih ada di history:

```bash
git log --oneline -S "sk-fake-webhook" --all
```

    9b32013 Stop tracking .env
    afffd87 Weekend: search highlight, sort, export, debug page, notifications, view counter

`-S` menampilkan commit yang menambah atau menghapus string itu. (Hash di
bab ini berasal dari run yang berbeda dengan Bab 25; milikmu akan berbeda
lagi.) Commit akhir pekan menambahkannya, commit baru menghapusnya, dan
siapa pun bisa membaca versi lamanya:

```bash
git show afffd87:.env
```

    # Local settings for the weekend features. Rename to .env for local use.
    SNIPBOX_WEBHOOK_URL=https://hooks.example.com/services/T0000/B0000/sk-fake-webhook-9d2f41c7
    SNIPBOX_EXPORT_KEY=sk-fake-7c1e9a40b2d84f6e93a5c0d1

## Menulis ulang history

`git filter-repo` menulis ulang setiap commit di sebuah repository. Ini
tool terpisah (`pip install git-filter-repo`, atau lewat package
manager-mu), dan ia menolak berjalan di repository yang bukan clone baru,
jadi kamu tidak bisa merusak working copy-mu secara tidak sengaja.
Kerjakan di mirror clone:

```bash
git clone --mirror --no-local ~/snipbox-audit ~/snipbox-clean.git
cd ~/snipbox-clean.git
```

Sebuah file `replacements.txt` (`exercises/27/replacements.txt`) berisi
string literal, atau pola `regex:`, yang akan diganti di setiap file di
setiap commit:

    sk-fake-7c1e9a40b2d84f6e93a5c0d1==>REMOVED
    regex:sk-fake-webhook-[0-9a-f]+==>REMOVED

Hapus `.env` dari semua commit dan ganti key-nya di tempat ia muncul di
kode:

```bash
git filter-repo --invert-paths --path .env --replace-text ../replacements.txt
```

Bagian akhir output-nya:

    NOTICE: Removing 'origin' remote; see 'Why is my origin removed?'
            in the manual if you want to push back there.
            (was /home/ana/snipbox-audit)
    Parsed 3 commits
    New history written in 0.02 seconds; now repacking/cleaning...
    Repacking your repo and cleaning out old unneeded objects
    Completely finished after 0.04 seconds.

Periksa:

```bash
git log --all --oneline -S sk-fake
git grep -n REMOVED weekend
```

Perintah pertama tidak mencetak apa-apa. Yang kedua:

    weekend:extras.go:13:const exportKey = "REMOVED"

Setiap commit, mulai dari commit pertama yang berubah, mendapat hash
baru. Mem-push history ini berarti `git push --force` ke setiap branch,
dan setiap orang yang punya clone harus meng-clone ulang; `git pull`
akan membawa commit lama kembali. Layanan hosting bisa tetap membuat
commit lama bisa dicapai untuk sementara lewat referensi pull request dan
cache; dokumentasi GitHub tentang menghapus data sensitif dari sebuah
repository menjelaskan langkah tambahannya. Langkah-langkah ini tidak
dijalankan terhadap GitHub untuk buku ini.

::: warn
Jangan biarkan agent menjalankan `git filter-repo` atau `git push --force`
sendiri. Keduanya sulit dibatalkan. Jalankan sendiri, di sebuah mirror,
setelah kamu membaca apa yang akan dilakukannya. Deny rule di Bab 14 bisa
memblokir `git push` di Claude Code sepenuhnya.
:::

## Konfigurasi, bukan konstanta

Kalau fitur export dipertahankan, key-nya tempatnya di environment,
dibaca sekali saat start:

```go
exportKey := os.Getenv("SNIPBOX_EXPORT_KEY")
if exportKey == "" {
	// no key set: the export route is not registered at all
}
```

Tiga perubahan lagi membuat pemeriksaannya sendiri benar: key dikirim di
header (`Authorization: Bearer ...`), bukan di URL, yang akan masuk ke
access log dan history browser; perbandingannya memakai
`subtle.ConstantTimeCompare`, supaya waktu yang dibutuhkan tidak
mengungkap berapa karakter yang benar; dan variabel yang kosong berarti
"fitur mati", tidak pernah key default.

Versi finished (v3) mengambil jalan lain: ia menghapus export. Backup
Snipbox adalah salinan file database-nya (Bab 30). Fitur yang tidak ada
tidak butuh key.

## Jauhkan rahasia dari jangkauan Claude

Claude Code membaca file untuk melakukan pekerjaannya. `.env` di folder
proyek hanya berjarak satu `Read` dari percakapan. Larang di project
settings (Bab 14), di `.claude/settings.json`:

```json
{
  "permissions": {
    "deny": [
      "Read(./.env)",
      "Read(./.env.*)"
    ]
  }
}
```

Deny rule menang atas allow rule dari settings file mana pun.
`/permissions` menampilkan rule mana yang aktif. Namun deny rule untuk
tool `Read` bukan sandbox: ia hanya mengatur tool itu. Pengaturan yang
lebih kuat adalah menjauhkan rahasia production dari folder proyek sama
sekali, menyimpannya di server, dan hanya memakai nilai karangan di
mesinmu.

Jangan pernah menempelkan rahasia ke dalam prompt. Kalau Claude perlu
tahu bahwa sebuah variabel ada, beri tahu namanya saja.

## Dependency

Setiap module di `go.mod` adalah kode yang kamu jalankan dan tidak kamu
tulis. Begitu juga toolchain Go.

### Kerentanan yang diketahui

Bab 25 berakhir dengan `govulncheck` yang melaporkan:

    Your code is affected by 18 vulnerabilities from the Go standard library.

Kedelapan belasnya sudah diperbaiki di Go 1.26.12 atau sebelumnya. Baris
`toolchain` di `go.mod` memberi tahu perintah `go` versi mana yang dipakai
untuk build; kalau versinya lebih baru dari yang terpasang, `go`
mengunduhnya:

```bash
go get toolchain@go1.26.12
```

    go: added toolchain go1.26.12

```bash
git diff go.mod
```

    @@ -2,6 +2,8 @@ module example.com/snipbox
     
     go 1.26.0
     
    +toolchain go1.26.12
    +
     require (
     	golang.org/x/crypto v0.62.0
     	modernc.org/sqlite v1.64.0

```bash
go version
govulncheck ./...
```

    go version go1.26.12 linux/amd64
    No vulnerabilities found.

Lalu test-nya, dengan toolchain baru:

```bash
go test ./...
```

    ok  	example.com/snipbox	0.252s

(`go test -race` masih gagal pada penghitung view; itu urusan Bab 28.)
Commit perubahan ini sendirian, dengan alasannya di pesan commit.

### Module yang sudah usang

`go list -m -u` menampilkan update yang tersedia. Untuk module yang kamu
butuhkan secara langsung:

```bash
go list -m -u -f '{{if not .Indirect}}{{.Path}} {{.Version}}{{if .Update}} [{{.Update.Version}}]{{end}}{{end}}' all
```

    example.com/snipbox 
    golang.org/x/crypto v0.62.0
    modernc.org/sqlite v1.64.0

Tidak ada versi di dalam kurung siku: keduanya sudah terbaru.
`go list -m -u all` tanpa filter mencetak 30 baris, satu per module di
build, sebagian besar adalah dependency dari `modernc.org/sqlite`.

Untuk meng-update satu module: `go get modernc.org/sqlite@latest`, lalu
`go mod tidy`, `go test -race ./...`, dan lihat release notes module itu
untuk apa pun yang mengubah perilaku. Satu module per commit, supaya
update yang rusak bisa di-revert sendirian.

### Dependency yang ditambahkan Claude

Minta Claude membuat sebuah fitur dan ia mungkin menambah module: router,
library validasi, package UUID. Masing-masing membawa dependency, update,
dan kerentanannya sendiri. Di setiap diff yang kamu review (Bab 20),
lihat `go.mod` lebih dulu, dan untuk setiap baris baru tanyakan:

- Apakah standard library sudah melakukan ini? (Routing, template,
  logging, dan pemeriksaan cross-origin di Snipbox semuanya dari standard
  library.)
- Siapa yang memeliharanya, dan kapan release terakhirnya?
- Apa lisensinya, dan apakah cocok dengan lisensimu?
- Berapa module yang ikut ditariknya? Bandingkan `go list -m all | wc -l`
  sebelum dan sesudah.

Sebuah aturan di `CLAUDE.md` mengubah ini menjadi pertanyaan, bukan
kejutan:

    - Do not add a dependency without asking first. Name the module, the
      reason, and the standard library alternative.

## Ringkasan

- Rahasia yang di-commit berarti bocor. Rotate dulu, lalu hapus, lalu
  (opsional) tulis ulang history dengan `git filter-repo` di sebuah
  mirror.
- `git rm --cached` berhenti melacak sebuah file; history masih
  menyimpannya.
- Rahasia datang dari environment, tidak pernah dari konstanta, dan nilai
  kosong mematikan fitur.
- Larang `Read` terhadap file `.env` di project settings; lebih baik
  lagi, jauhkan rahasia sungguhan dari folder proyek.
- `govulncheck` mencakup toolchain Go sekaligus module. Update satu hal
  per commit, dan jalankan test setelah masing-masing.
- Review setiap baris baru di `go.mod`.

## PR (pekerjaan rumah)

File-nya ada di `exercises/27/homework/`.

::: homework
### Soal 1 — Semua yang ada di history

Di repository audit, temukan setiap commit yang memuat nilai berawalan
`sk-fake`, di file mana pun, di branch mana pun. Tulis perintahnya, dan
jelaskan kenapa `git grep sk-fake` saja tidak cukup.

### Soal 2 — Settings

Tulis `.claude/settings.json` untuk Snipbox yang melarang membaca `.env`
dan `.env.*`, dan melarang `git push`. Periksa bahwa isinya JSON yang
valid. Mulai dari `exercises/27/homework/settings-starter.json`.

### Soal 3 — Toolchain berikutnya

Release patch Go yang baru keluar bulan depan. Tulis langkah-langkah yang
kamu ambil untuk memindahkan Snipbox ke versi itu, mulai dari mengetahui
bahwa versi itu ada sampai commit-nya. Perintah mana yang menunjukkan
bahwa perpindahan itu memperbaiki sesuatu?

### Tantangan — Di mana lagi

Setelah history ditulis ulang, sebutkan setiap tempat di mana export key
lama mungkin masih ada. Termasuk tempat di luar Git.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](27-secrets-and-dependencies-solutions.html).
