# 06. Persiapan

Sebelum bisa menulis kode Lua, ada tiga hal yang perlu ada di komputer:

1. Interpreter Lua (program yang menjalankan file `.lua`).
2. Sebuah editor kode.
3. Sebuah terminal untuk mengetik perintah.

Bab ini akan menyiapkan ketiga hal tersebut di Windows 10 atau 11.

## 1. Install interpreter Lua

Ada lebih dari satu cara untuk install Lua di Windows. Pilih **salah satu**
dari dua cara di bawah. Kalau cara pertama gagal, coba cara kedua.

### Cara A: winget (disarankan)

Windows 10 dan 11 sudah dilengkapi dengan `winget`, sebuah alat untuk
menginstall software lewat command line. Cara menggunakannya:

1. Tekan **tombol Windows**, ketik **`PowerShell`**, dan buka.
2. Ketik:

        winget search lua

    Sebuah tabel akan muncul berisi daftar paket yang nama atau deskripsinya
    mengandung kata "lua". Cari paket bernama **Lua** yang diterbitkan oleh
    **Lua.org** atau **DEVCOM**. Salin nilai di kolom **Id** untuk baris tersebut.

3. Install dengan perintah:

        winget install --id <tempel-id-nya-di-sini>

    Misalnya, jika Id-nya adalah `DEVCOM.Lua`, perintahnya adalah
    `winget install --id DEVCOM.Lua`.

4. Tutup PowerShell dan buka jendela baru. Ini penting: jendela baru akan
   membaca perubahan `PATH` yang dibuat oleh installer.
5. Verifikasi instalasinya:

        lua -v

    Kamu seharusnya melihat baris yang diawali dengan `Lua 5.` diikuti nomor
    versi. Buku ini memakai Lua 5.4: kalau nomornya lebih rendah, gunakan Cara B.
    Selain itu, Lua sudah terinstall. Lanjut ke langkah 2.

::: warn
Jika `lua -v` menampilkan error yang menyebut `lua` is not recognized (tidak
dikenali sebagai cmdlet, fungsi, atau program), berarti installer tidak menambahkan
Lua ke `PATH`. Gunakan Cara B sebagai gantinya.
:::

### Cara B: Lua portable dari LuaBinaries

Jika `winget` tidak berhasil, install Lua secara manual:

1. Cari di web **LuaBinaries Windows x64** dan buka halaman SourceForge-nya.
2. Unduh file untuk **Lua 5.4** yang berakhiran `Win64_bin.zip`.
3. Buat folder bernama `C:\lua` dan ekstrak zip tersebut ke dalamnya. Sekarang
   folder itu seharusnya berisi `lua54.exe`.
4. Ganti nama `lua54.exe` menjadi `lua.exe` (atau biarkan tetap bernama
   `lua54.exe` dan sesuaikan perintah-perintah berikutnya).
5. Tambahkan `C:\lua` ke `PATH` kamu:
    - Tekan **tombol Windows**, ketik **`environment variables`**, dan buka
      **Edit the system environment variables**.
    - Klik **Environment Variables...**.
    - Di bagian **User variables**, pilih **Path** dan klik **Edit...**.
    - Klik **New**, ketik `C:\lua`, klik **OK** di setiap jendela.
6. Buka jendela PowerShell baru dan jalankan `lua -v`. Kamu seharusnya melihat
   versi Lua.

## 2. Install editor kode

Gunakan **Visual Studio Code** (disingkat *VS Code*). Gratis, bisa dipakai di
Windows, dan merupakan editor yang sama dengan yang digunakan kebanyakan
programmer profesional.

1. Buka <https://code.visualstudio.com> dan unduh installernya.
2. Jalankan. Di layar **Select Additional Tasks**, centang **Add to PATH** dan
   **Register Code as an editor for supported file types**.
3. Buka VS Code setelah instalasinya selesai.
4. Install ekstensi bahasa Lua:
    - Klik ikon **Extensions** di bilah kiri (atau tekan **Ctrl + Shift + X**).
    - Ketik **`lua`** di kotak pencarian.
    - Temukan ekstensi dari **sumneko** (nama penerbitnya tertulis di bawah
      judul; kadang tercantum sebagai **Lua Language Server**).
    - Klik **Install**.

Ini menambahkan pewarnaan sintaks, autocomplete, dan petunjuk error langsung
di file `.lua`.

## 3. Terminal

VS Code punya terminal bawaan. Buka dengan **Ctrl + `** (tombol backtick,
biasanya ada di bawah `Esc`).

Di sinilah kamu mengetik `lua nama-file.lua` untuk menjalankan sebuah skrip;
keluarannya akan muncul di terminal yang sama.

## 4. Verifikasi semuanya berjalan

Buka VS Code dan buat folder kerja:

1. Pilih **File → Open Folder...**, klik **New Folder**, beri nama
   `lua-work`, klik **Select Folder**.
2. Tekan **Ctrl + N** untuk membuat file baru.
3. Ketik:

        print("Hello, world!")

4. Simpan sebagai `hello.lua` di dalam folder tersebut (**Ctrl + S**).
5. Buka terminal (**Ctrl + `**) dan ketik:

        lua hello.lua

Kamu seharusnya melihat:

    Hello, world!

Kalau sudah muncul, berarti seluruh persiapan sudah berjalan. Lanjut ke Bab 7.

## Cara kode contoh diorganisir

Semua file latihan tersedia di bagian **Exercises** buku ini — kamu bisa
melihatnya secara online atau mengunduh file mana pun untuk dijalankan secara
lokal.

Untuk mengambil semua file sekaligus, unduh [`lua-101-files.zip`](../lua-101-files.zip), simpan di
folder `lua-work`, lalu ketik ini di terminal VS Code:

    Expand-Archive lua-101-files.zip -DestinationPath .

Sekarang folder `lua-work` berisi `exercises/` dan `projects/`.

Setiap bab yang punya kode mendapat folder tersendiri di dalam `exercises/`,
**dengan nomor yang sesuai dengan nomor babnya**: kode Bab 7 ada di
`exercises/07/`, kode Bab 20 ada di `exercises/20/`, dan seterusnya. (Bagian 1
semuanya di atas kertas, jadi kode dimulai dari Bab 7.) Mini-proyek ada
terpisah, di `projects/`.

Setiap folder bab berisi tiga jenis file:

- **File contoh** di tingkat teratas, seperti
  `exercises/08/01-comment-styles.lua`. Ini adalah program-program kecil yang
  diminta untuk dijalankan oleh kotak **Coba ini** di bab tersebut.
- **Folder `homework/`** berisi file starter untuk setiap soal PR, seperti
  `exercises/08/homework/01-annotate.lua`.
- **Folder `homework/solutions/`** berisi jawaban lengkap untuk setiap soal PR.
  Coba kerjakan PR-nya sendiri dulu — jawabannya ada di sana untuk digunakan
  ketika kamu mentok atau ingin memeriksa hasil kerjaanmu.

Ketika bab menyebut "buka `exercises/08/homework/01-annotate.lua`", temukan
file tersebut di bagian Exercises, unduh, dan simpan di path yang sama di
dalam folder `lua-work` kamu.

## Yang tidak dibahas di bab ini

- **Roblox Studio.** Roblox menggunakan Lua versinya sendiri, yang disebut
  Luau, dan skrip-skripnya berjalan di dalam Studio, bukan di terminal. Bagian
  terakhir buku ini akan membahas Studio. Untuk sekarang, semuanya dijalankan dengan
  interpreter `lua` biasa.
- **Editor lain.** Editor lain juga bisa dipakai (Notepad++, Sublime Text,
  ZeroBrane Studio), tapi buku ini mengasumsikan VS Code mulai dari sini.
  Dengan editor berbeda, pintasan keyboardnya akan berubah, tapi kodenya
  tetap sama persis.
