# 06. Persiapan

Sebelum menulis Go, ada tiga hal yang perlu ada di komputer:

1. **Go** itu sendiri: program yang mengompilasi dan menjalankan file `.go`.
   Buku ini membutuhkan **Go 1.25 atau yang lebih baru**.
2. **Editor kode**, program tempat kamu menulis kode. Buku ini memakai
   Visual Studio Code.
3. **Terminal**, jendela tempat kamu mengetik perintah, bukan mengeklik.

Bab ini memandu persiapan ketiganya di **Windows 11** atau **Ubuntu**. Kalau
langkahnya berbeda, setiap sistem mendapat paragrafnya sendiri, ditandai
*Windows:* atau *Ubuntu:*. Ikuti yang sesuai dengan komputermu dan lewati yang
lain.

## 1. Buka terminal

Perintah instalasi diketik di terminal, jadi buka terminal dulu.

- **Windows 11:** tekan **tombol Windows**, ketik **`Terminal`**, lalu buka
  aplikasi **Terminal**. Aplikasi ini menjalankan **PowerShell**, bahasa
  perintah bawaan Windows.
- **Ubuntu:** tekan **Ctrl + Alt + T**. Terminal ini menjalankan **bash**,
  bahasa perintah bawaan Ubuntu.

Akan muncul sebaris teks dengan kursor berkedip. Itu tandanya terminal sedang
menunggu perintah. Untuk menjalankan perintah dari buku ini, ketik perintahnya
(atau salin dengan tombol salin di blok kode lalu tempel) dan tekan **Enter**.

## 2. Instal Go

### Windows 11

Windows 11 sudah punya `winget`, alat untuk menginstal program dari terminal.
Ketik:

```bash
winget install --exact --id GoLang.Go
```

Dua pertanyaan bisa muncul di tengah jalan:

- Saat pertama kali memakai `winget`, ia mungkin bertanya
  `Do you agree to all the source agreements terms?`. Ketik `Y` lalu tekan
  **Enter**.
- Windows mungkin membuka jendela yang menanyakan apakah aplikasi ini boleh
  membuat perubahan di perangkatmu. Klik **Yes**.

Tunggu sampai `winget` menyatakan instalasi selesai. Lalu **tutup terminal dan
buka yang baru**. Terminal hanya menemukan program yang sudah terinstal sebelum
terminal itu dibuka, jadi jendela lama belum bisa menemukan `go`.

Kalau terminal berkata `'winget' is not recognized`, instal Go secara manual:
buka <https://go.dev/dl/>, unduh installer untuk **Microsoft Windows** (nama
filenya berakhiran `.msi`), jalankan, dan biarkan pilihan bawaannya. Lalu buka
terminal baru.

### Ubuntu

Di Ubuntu, program diinstal dengan `sudo`. `sudo` menjalankan satu perintah
sebagai administrator komputer, jadi ia meminta **password login-mu sendiri**
terlebih dahulu. Tidak ada yang muncul di layar saat kamu mengetik password,
bahkan titik pun tidak. Itu normal: ketik saja lalu tekan **Enter**.

Ketik dua perintah ini, satu per satu:

```bash
sudo apt update
sudo apt install golang-go
```

Perintah pertama mengambil daftar program terbaru. Perintah kedua menginstal
Go. Saat muncul pertanyaan `Do you want to continue? [Y/n]`, tekan **Enter**.

Ubuntu 26.04 LTS menginstal Go 1.26 dengan cara ini. Rilis Ubuntu yang lebih
lama menginstal Go yang lebih lama. Kalau pemeriksaan versi di langkah
berikutnya menunjukkan versi di bawah 1.25, instal Go yang lebih baru dengan
`snap`, installer Ubuntu yang lain:

```bash
sudo apt remove golang-go
sudo snap install go --classic
```

Lalu tutup terminal dan buka yang baru.

### Periksa versinya

Di sistem mana pun, ketik:

```bash
go version
```

Ubuntu mencetak ini.

Output:

    go version go1.26.8 linux/amd64

Angkamu bisa berbeda, dan di Windows barisnya berakhir dengan `windows/amd64`
(atau `windows/arm64`), bukan `linux/amd64`. Baca angka setelah `go1.`:
angkanya harus **25 atau lebih**. `go1.26.8` dan `go1.25.1` bisa dipakai;
`go1.24.5` terlalu lama untuk buku ini.

::: warn
Kalau terminal tidak menemukan Go, pesannya menyebut `go` dan mengatakan
perintah itu tidak dikenali atau tidak ditemukan. Di Windows pesannya berisi
`'go' is not recognized`. Di Ubuntu pesannya berisi `go: command not found` atau
`Command 'go' not found`. Tutup terminal, buka yang baru, lalu coba `go version`
lagi. Kalau masih gagal, ulangi langkah instalasi.
:::

## 3. Instal VS Code

Gunakan **Visual Studio Code** (disingkat *VS Code*). Gratis dan berjalan di
Windows maupun Ubuntu.

Windows:

```bash
winget install --exact --id Microsoft.VisualStudioCode
```

Ubuntu:

```bash
sudo snap install code --classic
```

Di Windows tanpa `winget`, unduh installer dari <https://code.visualstudio.com>,
jalankan, dan biarkan **Add to PATH** tetap dicentang. Di Ubuntu kamu juga bisa
membuka **App Center**, mencari **Visual Studio Code**, lalu mengeklik
**Install**.

Buka VS Code dari menu Start (Windows) atau daftar aplikasi (Ubuntu). Kalau VS
Code sudah terbuka saat kamu menginstal Go, tutup lalu buka lagi supaya VS Code
menemukan Go.

## 4. Instal ekstensi Go

**Ekstensi** menambahkan fitur ke VS Code. Ekstensi Go mengajari VS Code
tentang Go:

1. Klik ikon **Extensions** di bilah kiri (empat kotak kecil), atau tekan
   **Ctrl + Shift + X**.
2. Ketik **`go`** di kotak pencarian.
3. Temukan ekstensi bernama **Go** yang diterbitkan oleh **Go Team at Google**
   (nama penerbit terlihat di bawah judul).
4. Klik **Install**.

Saat pertama kali kamu membuka file `.go`, mungkin muncul pesan di pojok kanan
bawah bahwa beberapa alat Go belum ada (sering kali alat bernama `gopls`). Klik
**Install** atau **Install All**. Ini butuh koneksi internet dan memakan waktu
satu atau dua menit. Kalau pesan itu tidak muncul, atau sudah kamu tutup,
instal alatnya sendiri: tekan **Ctrl + Shift + P**, ketik
**`Go: Install/Update Tools`**, tekan **Enter**, centang semua kotak, lalu klik
**OK**.

Dengan ekstensi ini, VS Code mewarnai kode Go, menyarankan nama saat kamu
mengetik, dan memberi garis bawah merah pada kesalahan. Ekstensi ini juga
merapikan file `.go` setiap kali kamu menyimpannya: indentasinya dibetulkan, dan
baris `import` bisa ditambah atau dihapus. Bab 8 menjelaskan mengapa hal itu
penting.

## 5. Buat folder kerja

Semua file Go-mu disimpan di satu **folder kerja**: `C:\Workspace\Go` di
Windows, `~/Workspace/Go` di Ubuntu. (`~` adalah nama singkat Ubuntu untuk
folder home-mu, misalnya `/home/keiko`.) Buat folder itu di terminal.

Windows:

```bash
mkdir C:\Workspace\Go
```

Ubuntu:

```bash
mkdir -p ~/Workspace/Go
```

Sekarang buka folder itu di VS Code:

1. Pilih **File → Open Folder...**.
2. Masuk ke folder `Workspace` (di Windows ada di drive `C:`, di Ubuntu ada di
   folder home-mu), klik sekali folder `Go` di dalamnya, lalu klik
   **Select Folder** (Windows) atau **Open** (Ubuntu).
3. VS Code bertanya **Do you trust the authors of the files in this
   folder?**. Klik **Yes, I trust the authors**. Folder itu milikmu, dan kalau
   kamu menjawab tidak, VS Code mematikan sebagian fitur ekstensi Go.

VS Code punya terminal sendiri di bagian bawah jendela. Buka lewat menu
**Terminal → New Terminal**, atau dengan pintasan **Ctrl + `** (tombol backtick,
di bawah `Esc` pada kebanyakan keyboard). Terminal ini menjalankan PowerShell di
Windows dan bash di Ubuntu, sama seperti terminal yang kamu pakai tadi, dan
dimulai di folder yang sedang dibuka VS Code. Mulai sekarang, "terminal" di
buku ini berarti terminal yang ini.

Periksa bahwa terminal berada di folder kerja.

Windows:

```bash
Get-Location
```

Output:

    Path
    ----
    C:\Workspace\Go

Ubuntu:

```bash
pwd
```

Output:

    /home/keiko/Workspace/Go

Di Ubuntu kamu melihat nama user-mu sendiri sebagai ganti `keiko`. Setiap
perintah di buku ini dijalankan dari folder ini, kecuali halamannya menyuruhmu
`cd` ke folder lain.

## 6. Program pertamamu

1. Tekan **Ctrl + N** untuk membuat file baru yang kosong.
2. Langsung simpan dengan **Ctrl + S**. Beri nama `hello.go`, pastikan
   tersimpan di folder `Go`, lalu klik **Save**. Menyimpan lebih dulu memberi
   tahu VS Code bahwa ini file Go, jadi ekstensi Go langsung membantu sejak
   baris pertama.
3. Ketik programnya:

```go
package main

import "fmt"

func main() {
	fmt.Println("Hello, world!")
}
```

Saat kamu mengetik, VS Code langsung menambahkan penutup `}`, `)` atau `"`
begitu kamu mengetik pembukanya. Jangan ketik penutupnya untuk kedua kali.
Kalau jadi ada dua, hapus satu. Simpan lagi dengan **Ctrl + S**.

Di terminal, jalankan programnya:

```bash
go run hello.go
```

Output:

    Hello, world!

Kalau baris itu muncul, seluruh persiapan berfungsi.

## Bagaimana kode contoh diorganisasi

Buku ini dilengkapi file contoh, starter PR, dan solusi untuk setiap bab. Cara
paling mudah mendapatkannya adalah mengunduh semuanya sekaligus:

1. Unduh [`go-101-files.zip`](../go-101-files.zip). Browser-mu menyimpannya di
   folder **Downloads**.
2. Di terminal VS Code, di dalam folder kerja, ekstrak file itu dengan perintah
   untuk sistemmu.

Windows:

```bash
Expand-Archive $HOME\Downloads\go-101-files.zip -DestinationPath .
```

Ubuntu:

```bash
unzip ~/Downloads/go-101-files.zip
```

Di Ubuntu, kalau terminal berkata `Command 'unzip' not found`, instal dulu
dengan `sudo apt install unzip` lalu jalankan perintah `unzip` itu lagi.

Sekarang folder kerjamu berisi dua folder, `exercises` dan `projects`. Kamu
bisa melihatnya di panel **Explorer** di sisi kiri VS Code. Klik sebuah folder
di sana untuk membukanya, dan klik sebuah file untuk membukanya di editor.

Setiap bab yang punya kode mendapat folder tersendiri di bawah `exercises/`,
**diberi nomor sesuai bab**: kode Bab 7 ada di `exercises/07/`, Bab 20 ada di
`exercises/20/`, dan seterusnya. (Bagian 1 semuanya di atas kertas dan Bab 6
adalah persiapan, jadi kode dimulai dari Bab 7.) Mini-proyek ada terpisah di
`projects/`.

Folder setiap bab menyimpan tiga jenis file:

- **File contoh** di tingkat atas, seperti
  `exercises/08/01-comment-styles.go`. Ini adalah program kecil yang diminta
  oleh kotak **Coba ini** di setiap bab.
- **Folder `homework/`** berisi file starter untuk setiap soal PR, seperti
  `exercises/08/homework/01-annotate.go`.
- **Folder `homework/solutions/`** berisi jawaban yang sudah dikerjakan untuk
  setiap soal PR. Coba dulu sendiri — jawaban ada di sana kalau kamu buntu atau
  ingin mengecek pekerjaanmu.

Kamu juga bisa melihat [file latihan](../exercises/) secara online dan mengunduh
satu file saja. Simpan di tempat yang sama di dalam folder kerjamu, misalnya
`exercises/08/homework/01-annotate.go`. Di Windows, periksa namanya setelah
disimpan: secara bawaan Windows menyembunyikan akhiran nama file, dan file yang
tersimpan sebagai `01-annotate.go.txt` tetap terlihat seperti `01-annotate.go`.
Untuk melihat nama lengkapnya, buka **File Explorer** dan nyalakan
**View → Show → File name extensions**.

::: note
Setiap file adalah program lengkap dengan `func main`-nya sendiri. `go run`
dengan nama file hanya mengompilasi file itu, jadi ini tidak menimbulkan masalah.
Tapi VS Code melihat seluruh folder, jadi `main` mungkin diberi garis bawah merah
dengan pesan `main redeclared in this block`. Untuk latihan-latihan ini kamu bisa
mengabaikannya. Kalau `go run` berhasil, file-nya baik-baik saja.
:::

## Apa yang tidak dicakup bab ini

- **Web.** Bagian 9 dan 10 buku ini membuat server web dan aplikasi web kecil.
  Untuk sekarang, semua berjalan sebagai program teks di terminal.
- **Module.** Banyak panduan Go dimulai dengan `go mod init`. Program satu file
  yang dijalankan dengan `go run <file>` tidak membutuhkannya. Bab 25 menjelaskan
  package dan module.
- **Editor lain.** Editor lain juga bisa dipakai (misalnya GoLand, Sublime Text
  atau Vim), tapi buku ini mengasumsikan VS Code mulai dari sini. Dengan editor
  berbeda, pintasan keyboard berubah, tapi kodenya identik.
