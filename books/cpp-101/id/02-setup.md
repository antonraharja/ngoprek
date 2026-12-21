# 02. Persiapan

Kamu butuh tiga hal: compiler C++, editor, dan terminal. Buku ini memakai
g++ di Linux. Di Windows, Linux berjalan di dalam **WSL2** (Windows
Subsystem for Linux). Setelah langkah 1, pekerjaannya sama di kedua
sistem. Langkah 2 sampai 4 punya catatan singkat untuk Windows, dan
langkah 5 (editor) serta langkah 6 (letak file zip yang diunduh) punya
bagian tersendiri untuk Windows.

- **Kamu memakai Linux:** mulai dari langkah 2.
- **Kamu memakai Windows 10 atau 11:** mulai dari langkah 1.

Ketiga alat itu punya tugas masing-masing:

| Alat | Tugas | Di buku ini |
|---|---|---|
| Compiler | mengubah source code-mu menjadi program | g++ |
| Editor | tempat kamu menulis dan mengubah source code | VS Code |
| Terminal | tempat kamu mengetik perintah: compile, jalankan, pindah folder | bash, di dalam Ubuntu |

Banyak tutorial memakai IDE (integrated development environment): satu
program besar yang menyembunyikan compiler dan terminal di balik
tombol-tombol. Buku ini membiarkan keduanya terlihat. Kamu melihat perintah persis yang
meng-compile programmu dan setiap pesan yang dicetak compiler, dan itu
membuat error jauh lebih mudah dipahami.

Sediakan waktu sekitar satu jam. Sebagian besar waktunya dipakai untuk
menunggu unduhan.

## 1. Khusus Windows: pasang WSL2 dan Ubuntu

**Apa itu WSL2.** WSL2 menjalankan sistem Linux sungguhan di dalam
Windows, di sebuah mesin virtual kecil yang diurus Windows untukmu.
Kamu tidak perlu menyalakan atau mematikannya sendiri: mesin itu
menyala saat kamu membuka jendela Ubuntu. **Ubuntu** adalah sistem
Linux yang dipakai buku ini. Di dalamnya, compiler, terminal, dan
file-file kamu adalah milik Linux, persis seperti di komputer yang
hanya menjalankan Linux. Karena itulah sisa bab ini, dan seluruh buku,
sama untuk keduanya.

WSL2 membutuhkan Windows 10 versi 2004 atau yang lebih baru, atau
Windows 11. Windows Update memperbarui versi Windows 10 yang lebih lama.

1. Tekan **tombol Windows**, ketik **`PowerShell`**, pilih **Run as
   administrator**, lalu jawab **Yes**.
2. Ketik perintah ini dan tekan **Enter**:

   ```powershell
   wsl --install
   ```

   Perintah ini mengaktifkan WSL2 dan mengunduh **Ubuntu**, sebuah
   sistem Linux.

3. Nyalakan ulang komputer setelah selesai.
4. Buka **Ubuntu** dari menu Start. Saat pertama kali dibuka, kamu diminta
   membuat username dan password Linux. Pakai nama pendek berhuruf kecil
   tanpa spasi, misalnya `budi`.

Password tidak terlihat saat kamu mengetiknya. Itu normal. Tetap ketik
saja, lalu tekan **Enter**. Username dan password Linux ini terpisah
dari akun Windows-mu. Pilih password yang akan kamu ingat: Ubuntu
memintanya setiap kali ada perintah yang memasang software.

::: warn
Kalau pemasangan berhenti dengan pesan tentang virtualization, artinya
fitur itu dimatikan di pengaturan BIOS/UEFI komputermu. Cari **Intel
Virtualization Technology**, **VT-x**, atau **SVM Mode**, aktifkan, lalu
jalankan `wsl --install` lagi. Mencari model komputermu ditambah "enable
virtualization" di internet biasanya memberikan langkah-langkahnya.
:::

Untuk melihat sistem Linux mana saja yang terpasang dan versi WSL yang
dipakai masing-masing, ketik ini di PowerShell:

    wsl -l -v

Kolom `VERSION` untuk Ubuntu harus berisi `2`. Ada tiga perintah lagi
yang berguna di PowerShell kalau ada yang tidak beres:

| Perintah | Kegunaan |
|---|---|
| `wsl --update` | memperbarui WSL itu sendiri |
| `wsl --shutdown` | menghentikan semua sistem Linux yang sedang berjalan; jendela Ubuntu berikutnya menyalakannya lagi |
| `wsl --list --online` | menampilkan daftar sistem Linux yang bisa dipasang |

Mulai dari sini, ketik semua perintah di jendela Ubuntu, bukan di
PowerShell. Keduanya terlihat mirip, tetapi programnya berbeda. Prompt
Ubuntu diakhiri `$` dan menampilkan nama Linux-mu, seperti
`budi@laptop:~$`. Prompt PowerShell diawali `PS`.

### File di Windows dan di Linux

Ubuntu punya file-nya sendiri, terpisah dari file Windows. Keduanya
tetap bisa saling menjangkau:

- **Dari Ubuntu ke Windows:** drive C: muncul sebagai folder `/mnt/c`.
  Folder Downloads Windows-mu adalah `/mnt/c/Users/<name>/Downloads`,
  dengan `<name>` diganti username Windows-mu. Kalau kamu tidak tahu
  username-nya, `ls /mnt/c/Users` menampilkan daftar folder pengguna.
- **Dari Windows ke Ubuntu:** di File Explorer, ketik `\\wsl$\Ubuntu`
  di address bar. Folder home Linux-mu adalah
  `\\wsl$\Ubuntu\home\budi`, dengan nama Linux-mu sendiri. File
  Explorer mungkin juga menampilkan entri **Linux** di panel kirinya
  yang menuju ke tempat yang sama. Kalau `wsl -l -v` menampilkan Ubuntu
  dengan nama lain, misalnya `Ubuntu-24.04`, pakai nama itu di path-nya.
  Windows versi baru juga menerima `\\wsl.localhost\` sebagai ganti
  `\\wsl$\`.

Pekerjaanmu disimpan di file Linux, seperti yang dijelaskan langkah 4.
Windows bisa menjangkaunya, tetapi lambat, begitu juga Linux yang
menjangkau file Windows. Simpan file masing-masing di sisinya sendiri,
dan salin ke sisi lain saat kamu membutuhkannya.

Folder untuk buku ini adalah `~/Workspace/cpp` di Ubuntu. Di File
Explorer, folder itu adalah `\\wsl$\Ubuntu\home\budi\Workspace\cpp`.
Kalau kamu menyimpan proyek lain di `C:\Workspace`, jangan taruh
proyek ini di sana: semua yang ada di buku ini di-compile dan dijalankan
di Ubuntu, jadi foldernya ada di sisi Linux.

## 2. Pasang alat-alatnya

Di buku ini, perintah ada di blok yang bisa kamu salin dan tempel apa
adanya. Hanya perintah yang disalin: kode C++ yang kamu tulis sendiri
lebih baik diketik, seperti dijelaskan di [halaman awal](index.html).
Yang dicetak terminal sebagai balasan ada di bawah **Output:**.
Yang kamu ketik ke program yang sudah berjalan, misalnya gdb, ada di
bawah **Input:**.

Di Linux, buka terminal. Di Ubuntu, **Ctrl + Alt + T** membukanya. Di
Windows, pakai jendela Ubuntu dari langkah 1.

Terminal adalah jendela untuk mengetik perintah; langkah 3
menjelaskannya. Untuk sekarang: terminal menampilkan satu baris pendek
yang diakhiri `$`, misalnya `budi@laptop:~$`, yang disebut **prompt**,
lalu menunggu. Salin satu baris dari blok perintah, tempel ke
terminal, lalu tekan **Enter**. Tunggu sampai prompt-nya muncul lagi
sebelum kamu menempel baris berikutnya.

Cara menempel bergantung pada terminalnya:

- **Terminal Linux dan Windows Terminal** (bawaan Windows 11 versi 22H2
  dan yang lebih baru):
  **Ctrl + Shift + V**. Ctrl + V saja tidak menempel di kebanyakan
  terminal Linux.
- **Jendela Ubuntu di Windows 10 dan Windows 11 yang lebih lama**, yang
  terbuka di jendela console lama: **klik kanan** untuk menempel. Ctrl + Shift + V baru berfungsi
  setelah kamu mengaktifkan **Use Ctrl+Shift+C/V as Copy/Paste** di
  **Properties** jendela itu (klik kanan title bar-nya).

Di Ubuntu, termasuk WSL2, dan di Debian:

```bash
sudo apt update
sudo apt install build-essential gdb cmake unzip
```

`sudo` menjalankan perintah sebagai administrator dan meminta password
Linux-mu. `apt` adalah package manager Ubuntu: `apt` mengunduh software
dari server Ubuntu dan memasangnya.

- `apt update` mengunduh daftar paket terbaru. Perintah ini tidak
  memasang apa pun. Jalankan lebih dulu, karena kalau tidak `apt`
  mungkin mencari versi yang sudah tidak ada di server.
- `apt install` memasang paket-paket yang disebut sesudahnya, ditambah
  semua yang dibutuhkan paket itu. Perintah ini menampilkan apa yang
  akan dipasang dan bertanya `Do you want to continue? [Y/n]`. Tekan
  **Enter** untuk menyetujui.

Paket-paketnya:

| Paket | Isinya | Dipakai mulai |
|---|---|---|
| `build-essential` | g++, compiler C gcc, `make`, dan file-file yang dibutuhkan compiler untuk membuat program | Bab 3 |
| `gdb` | debugger | Bab 24 |
| `cmake` | alat build untuk program yang lebih besar | Bab 29 |
| `unzip` | membuka file `.zip` | bab ini |

::: note
Di sistem Linux lain nama paketnya berbeda:

| Sistem | Perintah |
|---|---|
| Fedora | `sudo dnf install gcc-c++ libasan libubsan make gdb cmake unzip` |
| Arch Linux | `sudo pacman -S base-devel gdb cmake unzip` |
:::

### Periksa versinya

Sekarang periksa versi compiler-nya:

```bash
g++ --version
```

Output:

    g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0
    Copyright (C) 2025 Free Software Foundation, Inc.
    This is free software; see the source for copying conditions.  There is NO
    warranty; not even for MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

Baris pertama diakhiri nomor versi seperti `13.3.0` atau `15.2.0`.
Versimu mungkin berbeda dari yang ditampilkan di sini. Output di buku
ini dibuat dengan g++ 15.2.

::: warn
Kamu butuh versi **13 atau lebih baru**. Versi yang lebih lama tidak punya
`std::format`, yang dipakai buku ini mulai Bab 8. Ubuntu 24.04 dan yang
lebih baru punya versi yang cukup baru.

- **WSL2 dengan Ubuntu yang lebih lama:** jalankan
  `wsl --install -d Ubuntu-24.04` di PowerShell. Buka **Ubuntu 24.04**
  dari menu Start, buat user Linux seperti di langkah 1, dan pakai
  jendela itu seterusnya. Supaya sistem itu yang dijalankan `wsl`,
  jalankan `wsl --set-default Ubuntu-24.04` di PowerShell. Namanya
  `Ubuntu-24.04`, jadi pakai nama itu di path File Explorer, dan pojok
  VS Code (langkah 5) menampilkan **WSL: Ubuntu-24.04**.
- **Komputer yang menjalankan Ubuntu 22.04:** sistem ini datang dengan
  g++ 11. Cara paling sederhana adalah meng-upgrade sistemnya ke Ubuntu
  24.04. Upgrade ini mengunduh banyak data, menanyakan beberapa hal, dan
  menyalakan ulang komputer di akhir:

  ```bash
  sudo do-release-upgrade
  ```

  Kalau tidak bisa meng-upgrade, pasang g++ 13 dari PPA toolchain
  Ubuntu, sumber paket tambahan yang dikelola developer Ubuntu, lalu
  jadikan g++ 13 sebagai perintah `g++`. `add-apt-repository` memintamu
  menekan **Enter** untuk melanjutkan.

  ```bash
  sudo add-apt-repository ppa:ubuntu-toolchain-r/test
  sudo apt update
  sudo apt install g++-13
  sudo update-alternatives --install /usr/bin/g++ g++ /usr/bin/g++-13 100
  ```

  Setelah itu, `g++ --version` menampilkan 13, dan semua perintah di
  buku ini, termasuk CMake di Bab 29, berjalan seperti yang ditampilkan.
:::

Untuk melihat versi Ubuntu yang kamu punya:

```bash
grep PRETTY_NAME /etc/os-release
```

Output:

    PRETTY_NAME="Ubuntu 26.04.1 LTS"

`grep` mencetak baris-baris sebuah file yang berisi teks tertentu. Di
sini `grep` mencetak baris di `/etc/os-release` yang berisi nama
sistemnya.

Versi rilis mana pun mulai 24.04 sudah cukup. Untuk 22.04, lihat
peringatan di atas.

::: note
gdb dibutuhkan mulai Bab 24 dan CMake mulai Bab 29. Kamu bisa
memeriksanya sekarang atau nanti saat sampai di sana. Keduanya punya
opsi `--version` yang sama. Menambahkan `| head -1` hanya menampilkan
baris pertama dari apa yang dicetak sebuah perintah:

```bash
gdb --version | head -1
```

Output:

    GNU gdb (Ubuntu 17.1-2ubuntu1) 17.1

```bash
cmake --version | head -1
```

Output:

    cmake version 4.2.3
:::

### Kalau perintahnya tidak ada

Kalau kamu mengetik perintah yang belum terpasang, bash menjawab dengan
`command not found`. Di Ubuntu jawaban itu sering ditambah nama paket
yang berisi perintah itu dan baris `sudo apt install` untuk
memasangnya. Periksa ejaannya dulu, lalu pasang paket yang disebutkan.

Untuk memeriksa apakah sebuah perintah sudah terpasang, dan di mana,
pakai `command -v`. Perintah ini mencetak lokasi perintahnya, atau
tidak mencetak apa-apa kalau belum terpasang:

```bash
command -v g++
```

Output:

    /usr/bin/g++

Kalau `g++` tidak ada setelah pemasangan di atas, pemasangannya belum
selesai. Jalankan lagi kedua perintah `apt` dan baca baris-baris
terakhir yang dicetaknya: pemasangan yang gagal diakhiri baris yang
diawali `E:`.

## 3. Terminal

Terminal adalah jendela tempat kamu mengetik perintah, dan sebuah
program yang disebut **shell** menjalankannya. Shell di Ubuntu adalah
**bash**. Setiap perintah adalah satu baris: sebuah nama, lalu opsi dan
nama file yang dipisahkan spasi. Tekan **Enter** untuk menjalankannya.

Shell selalu punya **folder saat ini**, yaitu folder tempat kamu
berada. Perintah mencari file di situ kecuali kamu menyebut folder
lain. **Folder home**-mu adalah tempat file-file milikmu sendiri.
Letaknya `/home/` diikuti nama Linux-mu, dan `~` adalah singkatannya.

Beberapa perintah saja sudah cukup:

| Perintah | Kegunaan |
|---|---|
| `pwd` | menampilkan folder tempat kamu berada |
| `ls` | menampilkan daftar file di sini |
| `cd name` | masuk ke folder `name` |
| `cd ..` | naik satu folder |
| `cd ~` | pergi ke folder home-mu |
| `mkdir name` | membuat folder |
| `cp from to` | menyalin file `from` menjadi file baru `to` |

Path yang diawali `/` adalah path **absolut**: path itu dimulai dari
puncak sistem file dan artinya sama dari folder mana pun. Path lainnya
**relatif** terhadap folder saat ini. `exercises/03/01-hello.cpp`
berarti "di folder saat ini, masuk ke `exercises`, lalu `03`, lalu ambil
`01-hello.cpp`". Path itu hanya berfungsi kalau folder saat ini berisi
`exercises`, dan itulah sebabnya setiap sesi dimulai di folder yang
sama.

Ada dua nama yang istimewa di setiap folder: `.` adalah folder itu
sendiri, dan `..` adalah folder di atasnya.

Tekan **Tab** untuk melengkapi nama file dan **panah atas** untuk
memunculkan lagi perintah terakhir. Keduanya menghemat banyak ketikan.
Tab juga menangkap kesalahan: kalau Tab tidak melengkapi sebuah nama,
nama itu tidak ada di tempat yang kamu cari.

| Tombol | Kegunaan |
|---|---|
| **Tab** | melengkapi nama perintah atau nama file |
| **Panah atas**, **panah bawah** | menelusuri perintah-perintah sebelumnya |
| **Ctrl + C** | menghentikan program yang sedang berjalan |
| **Ctrl + L** | membersihkan layar |

::: warn
**Ctrl + C** di terminal tidak menyalin. Tombol itu menghentikan
program yang sedang berjalan. Di terminal Linux dan Windows Terminal,
menyalin adalah **Ctrl + Shift + C** dan menempel adalah
**Ctrl + Shift + V**. Di jendela console lama, pilih teksnya
lalu klik kanan untuk menyalin, dan klik kanan lagi untuk menempel,
kecuali kamu sudah mengaktifkan Ctrl + Shift + C/V di Properties-nya
(langkah 2).
:::

## 4. Folder kerjamu

Simpan semua pekerjaan untuk buku ini di satu folder, `Workspace/cpp` di
folder home-mu. `Workspace` berisi satu folder untuk setiap topik
yang kamu pelajari:

```bash
mkdir -p ~/Workspace/cpp
cd ~/Workspace/cpp
```

`-p` membuat `mkdir` ikut membuat `Workspace` kalau folder itu belum
ada, dan tidak mengeluh kalau foldernya sudah ada, jadi kedua baris ini
aman dijalankan lagi.

Mulai setiap sesi dengan `cd ~/Workspace/cpp`. Periksa di mana kamu berada
dengan `pwd`:

```bash
pwd
```

Output:

    /home/budi/Workspace/cpp

Mesin yang dipakai buku ini punya user Linux `budi`. Path-mu
menampilkan namamu sendiri.

::: note
Di WSL2, simpan folder ini di folder home Linux-mu seperti di atas, bukan
di bawah `/mnt/c`. Meng-compile di drive Windows jauh lebih lambat. Untuk
melihat foldernya di File Explorer, ketik `explorer.exe .` di dalamnya.
:::

## 5. Pasang editor

Buku ini menganggap kamu memakai **Visual Studio Code**, tetapi editor
teks apa pun bisa dipakai.

- **Di Linux:** pasang dari <https://code.visualstudio.com> atau dari
  software centre sistemmu.
- **Di Windows:** pasang versi Windows dengan **Add to PATH** dicentang.
  Buka VS Code, masuk ke **Extensions** (Ctrl + Shift + X), dan pasang
  **WSL** buatan Microsoft. Lalu tutup VS Code dan jendela Ubuntu, dan
  buka jendela Ubuntu yang baru.

Di Windows, VS Code adalah program Windows, tetapi bisa bekerja di
dalam Ubuntu. Extension **WSL** membuat jendelanya menampilkan dan
mengedit file Linux, dan terminalnya berjalan di Ubuntu. Saat pertama
kali kamu membuka folder Linux dengan cara ini, VS Code memasang bagian
server kecil di dalam Ubuntu, yang memakan waktu sebentar.

Di kedua sistem, buka folder kerjamu dari terminal:

```bash
cd ~/Workspace/cpp
code .
```

`.` adalah folder saat ini, jadi `code .` membuka folder tempat kamu
berada.

Di WSL2, pojok kiri bawah VS Code sekarang menampilkan **WSL: Ubuntu**.
Pasang extension **C/C++** buatan Microsoft di jendela ini. Extension itu
menambahkan warna, pelengkapan otomatis, dan penanda error.

Penanda error-nya butuh satu pengaturan. Kalau tidak diatur, extension
itu memeriksa kodemu sebagai C++17, standar yang dipakai g++ kalau
tidak diberi opsi `-std`, sehingga ia memberi tanda merah di bawah kode
C++20 yang di-compile g++ tanpa keluhan, misalnya `std::format` yang
dipakai mulai Bab 8. Tekan
**Ctrl + ,** (koma) untuk membuka pengaturan, ketik `cppStandard` di
kotak pencarian, dan pilih `c++20` di **C_Cpp > Default: Cpp Standard**.

Meski begitu, penanda di editor hanyalah petunjuk. Yang menentukan
adalah apa yang dicetak g++ di terminal.

Kalau pojok itu tidak menampilkan **WSL: Ubuntu**, VS Code membuka
folder itu sebagai folder Windows. Tutup, lalu buka lagi dengan
`code .` dari jendela Ubuntu.

Buka terminal di dalam VS Code lewat menu **Terminal > New Terminal**,
atau dengan **Ctrl + backtick** (di kebanyakan keyboard, tombol di bawah
`Esc`). Terminal itu dimulai di `~/Workspace/cpp`. Sekarang kamu bisa mengedit
file di bagian atas jendela dan meng-compile-nya di bagian bawah.

::: warn
Simpan dulu sebelum meng-compile. Compiler membaca file yang ada di
disk, bukan yang ada di layarmu. VS Code menandai file yang belum
disimpan dengan titik di tab-nya. **Ctrl + S** menyimpan; **File > Auto
Save** menyimpan setiap perubahan untukmu.
:::

::: note
Extension itu menambahkan tombol play yang meng-compile file. Jangan pakai
tombol itu untuk buku ini. Tombol itu punya pengaturan sendiri, jadi kamu
akan melewatkan warning yang diandalkan buku ini.
:::

## 6. Ambil file contohnya

Unduh [`cpp-101-files.zip`](../cpp-101-files.zip) dan buka isinya di
folder kerja. Di Linux:

```bash
cd ~/Workspace/cpp
unzip ~/Downloads/cpp-101-files.zip
```

Kalau Ubuntu-mu memakai bahasa Indonesia, folder unduhannya bernama
`~/Unduhan`. Ganti `Downloads` dengan `Unduhan` di perintah itu.

Di WSL2 file itu ada di folder Downloads Windows-mu:

```bash
cd ~/Workspace/cpp
unzip "/mnt/c/Users/<name>/Downloads/cpp-101-files.zip"
```

Ganti `<name>`, bersama `<` dan `>`-nya, dengan username Windows-mu.
Tanda kutipnya menjaga path tetap utuh kalau namamu mengandung spasi.
Tab bisa mengetikkan namanya untukmu: ketik `unzip "/mnt/c/Users/`,
tekan **Tab** dua kali untuk menampilkan folder-folder user, ketik
huruf-huruf pertama namamu dan tekan **Tab** lagi, lalu tambahkan
`Downloads/cpp-101-files.zip"`.

Sekarang kamu punya dua folder:

```bash
ls
```

Output:

    exercises  projects

- `exercises` punya satu folder per bab, dinamai dengan nomornya:
  contoh Bab 3 ada di `exercises/03`. Di dalam masing-masing, `homework/`
  punya file awal untuk setiap soal dan `homework/solutions/` berisi
  jawabannya.
- `projects/` berisi proyek di akhir setiap bagian.

Folder-foldernya dimulai dari `03`, karena Bab 1 dan 2 tidak punya kode.
Beginilah isi folder satu bab:

```bash
ls exercises/03
```

Output:

    01-hello.cpp          04-exit-code.cpp       07-raw-lines.cpp
    02-several-lines.cpp  05-layout.cpp          08-endl.cpp
    03-escapes.cpp        06-unknown-escape.cpp  homework

```bash
ls exercises/03/homework
```

Output:

    01-introduce-yourself.cpp  03-receipt.cpp        solutions
    02-quote.cpp               04-one-statement.cpp

Kalau `unzip` bilang tidak bisa menemukan file-nya, path-nya salah.
Ketik path-nya sampai `Downloads/` lalu tekan **Tab** dua kali: shell
menampilkan isi folder itu, dan kamu bisa melihat nama persis file
zip-nya.

::: warn
Kamu mengerjakan PR di file-file awal di dalam `exercises/`. Kalau
nanti kamu mengunduh zip-nya lagi, misalnya untuk versi buku yang lebih
baru, dan membukanya di folder yang sama, unzip bertanya dulu sebelum
mengganti file yang sudah ada:

    replace exercises/03/01-hello.cpp? [y]es, [n]o, [A]ll, [N]one, [r]ename:

Jawab `N` (N besar, untuk None). Jawaban ini menyimpan semua file yang
sudah kamu punya dan hanya menambahkan yang baru. `A` mengganti
semuanya, dan PR-mu hilang.
:::

## 7. Pastikan semuanya berfungsi

Compile dan jalankan contoh pertama:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o hello exercises/03/01-hello.cpp
./hello
```

Output:

    Hello, world!

Kalau kamu melihat `Hello, world!`, persiapannya selesai. Kalau g++ tidak
menemukan kesalahan, ia tidak mencetak apa-apa.

Perintah itu terdiri dari bagian-bagian ini:

| Bagian | Arti |
|---|---|
| `g++` | compiler-nya |
| `-std=c++20` | pakai standar C++20 |
| `-Wall -Wextra -pedantic` | aktifkan warning |
| `-o hello` | beri nama `hello` untuk programnya |
| `exercises/03/01-hello.cpp` | source file-nya |

`./hello` berarti "program `hello` di folder ini". `./` dibutuhkan
karena shell tidak mencari perintah di folder saat ini. Shell mencari
di daftar folder sistem yang tetap, seperti `/usr/bin`, tempat `g++`
berada. Menulis `./` memberi tahu shell persis di mana programnya.

Compiler membuat file baru, `hello`, di sebelah folder-folder tadi:

```bash
ls
```

Output:

    exercises  hello  projects

Kalau kamu meng-compile dari folder yang salah, path relatifnya tidak
menuju ke file itu, dan g++ memberitahukannya:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o hello exercise/03/01-hello.cpp
```

Output:

    cc1plus: fatal error: exercise/03/01-hello.cpp: No such file or directory
    compilation terminated.

Di sini nama foldernya salah ketik: `exercise`, bukan `exercises`.
Pesan yang sama muncul kalau kamu tidak berada di `~/Workspace/cpp`. Jalankan
`pwd`, lalu pakai Tab untuk melengkapi nama file-nya.

Pakai opsi yang sama untuk setiap program. Untuk menghemat ketikan, kamu
bisa memberinya nama pendek. Jalankan dua perintah ini sekali saja:

```bash
echo "alias g20='g++ -std=c++20 -Wall -Wextra -pedantic'" >> ~/.bashrc
source ~/.bashrc
```

`~/.bashrc` adalah file yang dibaca bash setiap kali terminal dibuka.
Perintah pertama menambahkan satu baris di akhir file itu. Perintah
kedua membuat terminal saat ini membacanya lagi, jadi kamu tidak perlu
membuka terminal baru.

Setelah itu, `g20 -o hello exercises/03/01-hello.cpp` sama artinya dengan
perintah yang panjang. Buku ini selalu menampilkan bentuk panjangnya.

## Kalau ada yang tidak berfungsi

| Yang kamu lihat | Penyebab biasanya | Yang harus dilakukan |
|---|---|---|
| `g++: command not found` | alat-alatnya belum terpasang | jalankan kedua perintah `apt` dari langkah 2 |
| `No such file or directory` dari g++ | folder salah, atau salah ketik di nama file | `pwd`, lalu lengkapi namanya dengan Tab |
| `code: command not found` di WSL2 | VS Code dipasang tanpa **Add to PATH**, atau jendela Ubuntu-nya dibuka sebelum pemasangan | buka jendela Ubuntu baru; kalau tidak membantu, pasang lagi VS Code dengan **Add to PATH** dicentang |
| `unzip: command not found` | `unzip` belum terpasang | `sudo apt install unzip` |
| Program mencetak teks lama | file belum disimpan, atau belum di-compile lagi | simpan, compile, jalankan |
| `extended character “ is not valid in an identifier` | tanda kutip miring `“ ”` di kode yang disalin dari dokumen, chat, atau halaman web | ketik ulang tanda kutipnya di VS Code; lihat Bab 4 |
| Tanda merah di VS Code di bawah kode yang bisa di-compile g++ | extension C/C++ belum diatur ke C++20 | atur **C_Cpp > Default: Cpp Standard** ke `c++20` (langkah 5) |

Bab berikutnya menjelaskan programnya sendiri.
