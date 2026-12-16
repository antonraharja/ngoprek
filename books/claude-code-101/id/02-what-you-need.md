# 02. Yang kamu butuhkan

Bab ini mendaftar apa yang kamu butuhkan sebelum Bab 3 meng-install
Claude Code: sebuah akun, komputer yang didukung, dan tool yang dipakai
di sisa buku ini. Di bagian akhir ada checklist. Kalau terminal, Git,
dan Go sudah ter-install, baca bagian akun dan checklist-nya, lalu
lanjutkan.

## Akun

Claude Code butuh salah satu dari ini:

- **Langganan Claude** yang mencakup Claude Code: Pro, Max, Ultra, Team,
  atau Enterprise. Kamu login dengan akun yang sama dengan yang kamu
  pakai di claude.ai. Paket gratis claude.ai tidak mencakup Claude Code.
- **Akun Claude Console** (platform API), ditagih per token.
- **Akun penyedia cloud** dengan akses ke model Claude: Amazon Bedrock,
  Google Cloud, atau Microsoft Foundry. Organisasimu yang menyiapkannya;
  buku ini tidak membahasnya.

Paket apa saja yang ada, dan berapa harganya, bisa berubah. Buku ini
tidak mencantumkan harga. Lihat halaman harga di claude.com sebelum
memilih.

### Batas pemakaian dan tagihan per token

Dua cara bayar yang umum berperilaku berbeda, dan ada gunanya tahu kamu
memakai yang mana sebelum session yang panjang.

| | Langganan (Pro, Max, ...) | Console (API) |
|---|---|---|
| Kamu membayar | Jumlah tetap per bulan | Setiap token yang dikirim ke dan dari model |
| Batasnya | Batas pemakaian per jendela waktu; kalau tercapai, kamu menunggu atau membeli pemakaian tambahan | Batas pengeluaran yang kamu atur di Console |
| Cocok untuk | Pemakaian harian satu orang | Otomasi, CI, organisasi yang menganggarkan per token |

**Token** adalah potongan teks, kira-kira satu kata pendek atau bagian
dari kata yang panjang. Semua yang dibaca Claude dihitung: prompt-mu,
file yang dibukanya, output perintah yang dijalankannya, dan percakapan
sejauh ini. Balasannya dan kode yang ditulisnya juga dihitung. Session
yang membaca file log besar memakai banyak token walaupun prompt-mu
hanya satu baris.

Di dalam session, `/usage` menunjukkan apa yang sudah dipakai session
itu dan, untuk langganan, seberapa dekat kamu dengan batas paketmu.
(`/cost` adalah nama lain untuk perintah yang sama.) Pada langganan,
biaya yang ditampilkan adalah perkiraan dengan harga daftar, bukan
tagihanmu. Bab 13 menunjukkan cara menjaga session tetap kecil.

::: note
Kalau kamu memakai Claude Code di kantor, tanyakan dulu akun mana yang
harus dipakai. Banyak perusahaan punya paket Team atau Enterprise,
dengan pengaturan yang dikelola administrator, dan tidak mengizinkan
akun pribadi untuk kode perusahaan.
:::

## Komputer yang didukung

Claude Code berjalan di:

| Sistem | Versi |
|---|---|
| macOS | 13.0 atau lebih baru |
| Windows | Windows 10 versi 1809 atau lebih baru, Windows Server 2019 atau lebih baru |
| Linux | Ubuntu 20.04+, Debian 10+, Alpine Linux 3.19+ |

Ia butuh memori minimal 4 GB, prosesor x64 atau ARM64, dan koneksi
internet: modelnya berjalan di server Anthropic, bukan di komputermu.
Node.js tidak diperlukan untuk installer standar.

### Windows: native atau WSL

Di Windows ada dua pilihan:

- **Windows native.** Claude Code berjalan di PowerShell atau CMD.
  Install juga [Git for Windows](https://git-scm.com/downloads/win):
  paket ini membawa Git Bash, yang dipakai Claude Code untuk menjalankan
  perintah shell. Tanpanya, Claude Code menjalankan perintah lewat
  PowerShell.
- **WSL 2** (Windows Subsystem for Linux). Kamu mendapat sistem Linux
  sungguhan di dalam Windows, dan meng-install Claude Code di dalamnya
  seperti di Linux. Ini juga satu-satunya pilihan di Windows yang
  mendukung sandbox Claude Code (Bab 14).

Buku ini menampilkan perintah untuk shell Bash. Di macOS, Linux, dan WSL
itu terminal biasa. Di Windows native, pakai Git Bash untuk perintah di
buku ini, atau terjemahkan ke PowerShell. Kalau Windows berbeda dengan
cara yang penting, teksnya menyebutkannya.

## Terminal dan shell

Kamu perlu terbiasa dengan:

- berpindah antar folder (`cd`, `ls` atau `dir`, `pwd`),
- menjalankan program dan membaca apa yang dicetaknya,
- mengatur environment variable untuk satu perintah atau satu session,
- menghentikan program dengan Ctrl+C.

Claude Code sendiri berjalan di terminal. Kamu mengetik prompt di
dalamnya, dan ia menunjukkan perintah yang ingin dijalankannya. Terminal
apa pun bisa: Terminal atau iTerm2 di macOS, Windows Terminal di
Windows, terminal di desktop Linux-mu, atau panel terminal di editormu.

## Git

Bagian 2 membahas Git dan GitHub, dan setiap bagian sesudahnya
memakainya. Install Git dan periksa versinya:

```bash
git --version
```

    git version 2.53.0

Nomor versimu akan berbeda. Versi yang cukup baru mana pun sudah cukup.
Kalau perintahnya tidak ditemukan:

- **macOS:** jalankan `xcode-select --install`, atau install Git dengan
  Homebrew (`brew install git`).
- **Linux:** pakai package manager, misalnya `sudo apt install git`.
- **Windows:** install Git for Windows (lihat di atas). Di WSL, pakai
  `sudo apt install git` di dalam WSL.

## Editor

Kamu membaca setiap perubahan yang dibuat Claude, jadi kamu butuh editor
yang bagus dalam menampilkan kode dan diff. Pakai yang sudah kamu kenal.
VS Code dan IDE JetBrains punya integrasi Claude Code (Bab 1), tapi buku
ini tidak mengharuskannya: semuanya bisa dikerjakan dengan terminal dan
editor apa pun.

## Go

Snipbox, aplikasi yang dibangun mulai Bagian 4, ditulis dengan Go. File
`go.mod`-nya berisi `go 1.26.0`, jadi kamu butuh **Go 1.26 atau lebih
baru**. Install dari [go.dev/dl](https://go.dev/dl/) atau lewat package
manager, lalu periksa:

```bash
go version
```

    go version go1.26.8 linux/amd64

Versi dan platform-mu akan berbeda. Kalau package manager-mu punya Go
yang lebih lama, pakai installer dari go.dev.

Kamu tidak perlu ahli Go. Kodenya dijelaskan di bagian yang penting.
Kalau belum pernah menulis Go, [Go 101](../../go-101/id/index.html) di
situs ini membahas bahasanya dari awal.

Database Snipbox adalah SQLite. Driver Go yang dipakai buku ini ditulis
murni dengan Go, jadi tidak ada compiler C yang perlu di-install.
Program command-line `sqlite3` opsional, tapi berguna untuk melihat isi
database di Bab 24 dan 25:

```bash
sqlite3 --version
```

Kalau tidak ada: `brew install sqlite` di macOS, `sudo apt install
sqlite3` di Debian dan Ubuntu, atau unduhan "command-line tools" dari
[sqlite.org](https://sqlite.org/download.html) di Windows.

## Akun GitHub

Bagian 2 membuat repository di GitHub, dan Bagian 7 menjalankan Claude
di GitHub Actions. Kalau belum punya akun, buat di
[github.com](https://github.com). Akun gratis sudah cukup. Bab 8
meng-install tool command-line GitHub `gh`; sekarang belum perlu.

Kalau perusahaanmu memakai GitLab atau host Git lain, kamu tetap bisa
mengikuti buku ini. Perintah Git-nya sama. Bagian yang khusus GitHub
(`gh`, Actions) punya padanan yang tidak dibahas di buku ini.

## Yang tidak kamu butuhkan

- **Komputer yang kuat.** Modelnya berjalan di tempat lain. Komputermu
  menjalankan terminal, Git, dan compiler Go.
- **Pengalaman memakai tool AI.** Bab 3 dimulai dari instalasi.
- **API key**, kalau kamu berlangganan. Kamu login lewat browser.
- **Docker, akun cloud, atau server** untuk Bagian 1 sampai 6. Bab 30
  menunjukkan cara deploy, dan apa yang dibutuhkan untuk itu.

## Folder untuk buku ini

Pilih satu folder untuk pekerjaanmu, misalnya `code` di folder home.
Setiap proyek di buku ini punya subfolder sendiri, dan Claude Code
selalu dijalankan di dalam folder proyek, tidak pernah di folder home.
Bab 4 menjelaskan alasannya: Claude Code bekerja pada folder tempat ia
dijalankan, dan kamu tidak ingin ia melihat-lihat semua milikmu.

File contoh buku ini (latihan dan proyek yang ditautkan dari setiap bab)
bisa dilihat di situs ini atau diunduh sebagai satu file zip dari
[halaman utama buku](../index.html).

## Checklist

Kerjakan daftar ini sebelum Bab 3. Setiap baris adalah sesuatu yang bisa
kamu periksa dengan perintah atau dengan melihat.

- [ ] Aku punya akun Claude yang mencakup Claude Code, atau akun
      Console, dan aku tahu yang mana yang akan kupakai.
- [ ] Sistemku ada di tabel di atas. Di Windows aku sudah memilih antara
      Windows native (dengan Git for Windows) dan WSL 2.
- [ ] Aku bisa membuka terminal dan menjalankan `cd`, `ls` (atau `dir`),
      dan `pwd`.
- [ ] `git --version` mencetak sebuah versi.
- [ ] `go version` mencetak 1.26 atau lebih baru.
- [ ] (Opsional) `sqlite3 --version` mencetak sebuah versi.
- [ ] Aku punya editor yang nyaman untuk membaca kode.
- [ ] Aku punya akun GitHub, atau akan membuatnya sebelum Bab 8.
- [ ] Aku punya folder untuk proyek-proyek di buku ini.

Kalau semua baris yang wajib sudah dicentang, lanjutkan ke
[Bab 3](03-install-and-first-session.html).
