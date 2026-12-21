# 02. Persiapan

Kamu butuh tiga hal: compiler C++, editor, dan terminal. Buku ini memakai
g++ di Linux. Di Windows, Linux berjalan di dalam **WSL2** (Windows
Subsystem for Linux), dan semua yang ada setelah langkah 1 sama saja.

- **Kamu memakai Linux:** mulai dari langkah 2.
- **Kamu memakai Windows 10 atau 11:** mulai dari langkah 1.

## 1. Khusus Windows: pasang WSL2 dan Ubuntu

1. Tekan **tombol Windows**, ketik **`PowerShell`**, pilih **Run as
   administrator**, lalu jawab **Yes**.
2. Ketik perintah ini dan tekan **Enter**:

        wsl --install

    Perintah ini mengaktifkan WSL2 dan mengunduh **Ubuntu**, sebuah
    sistem Linux.

3. Nyalakan ulang komputer setelah selesai.
4. Buka **Ubuntu** dari menu Start. Saat pertama kali dibuka, kamu diminta
   membuat username dan password Linux. Pakai nama pendek berhuruf kecil
   tanpa spasi, misalnya `budi`.

Password tidak terlihat saat kamu mengetiknya. Itu normal.

::: warn
Kalau pemasangan berhenti dengan pesan tentang virtualization, artinya
fitur itu dimatikan di pengaturan BIOS/UEFI komputermu. Cari **Intel
Virtualization Technology**, **VT-x**, atau **SVM Mode**, aktifkan, lalu
jalankan `wsl --install` lagi. Mencari model komputermu ditambah "enable
virtualization" di internet biasanya memberikan langkah-langkahnya.
:::

Mulai dari sini, ketik semua perintah di jendela Ubuntu, bukan di
PowerShell.

## 2. Pasang alat-alatnya

Di buku ini, baris yang diawali `$ ` adalah perintah yang harus diketik.
Tanda `$` mewakili prompt, jadi jangan ikut diketik. Baris tanpa tanda itu
adalah balasan yang dicetak terminal.

Di Ubuntu, termasuk WSL2, dan di Debian:

    $ sudo apt update
    $ sudo apt install build-essential gdb cmake unzip

`sudo` menjalankan perintah sebagai administrator dan meminta password
Linux-mu.

Di sistem Linux lain nama paketnya berbeda:

| Sistem | Perintah |
|---|---|
| Fedora | `sudo dnf install gcc-c++ libasan libubsan make gdb cmake unzip` |
| Arch Linux | `sudo pacman -S base-devel gdb cmake unzip` |

`g++` adalah compiler-nya. `gdb` (Bab 24) dan `cmake` (Bab 29) dipakai
nanti.

Sekarang periksa versi compiler-nya:

    $ g++ --version

Baris pertama diakhiri nomor versi seperti `13.3.0` atau `15.2.0`.

::: warn
Kamu butuh versi **13 atau lebih baru**. Versi yang lebih lama tidak punya
`std::format`, yang dipakai buku ini mulai Bab 8. Ubuntu 24.04 dan yang
lebih baru punya versi yang cukup baru. Kalau WSL2 memberimu Ubuntu yang
lebih lama, jalankan `wsl --install -d Ubuntu-24.04` di PowerShell dan
pakai yang itu.
:::

## 3. Terminal

Beberapa perintah saja sudah cukup:

| Perintah | Kegunaan |
|---|---|
| `pwd` | menampilkan folder tempat kamu berada |
| `ls` | menampilkan daftar file di sini |
| `cd name` | masuk ke folder `name` |
| `cd ..` | naik satu folder |
| `cd ~` | pergi ke folder home-mu |
| `mkdir name` | membuat folder |

Tekan **Tab** untuk melengkapi nama file dan **panah atas** untuk
memunculkan lagi perintah terakhir. Keduanya menghemat banyak ketikan.

## 4. Folder kerjamu

Simpan semua pekerjaan untuk buku ini di satu folder:

    $ mkdir ~/cpp-work
    $ cd ~/cpp-work

Mulai setiap sesi dengan `cd ~/cpp-work`.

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

Di kedua sistem, buka folder kerjamu dari terminal:

    $ cd ~/cpp-work
    $ code .

Di WSL2, pojok kiri bawah VS Code sekarang menampilkan **WSL: Ubuntu**.
Pasang extension **C/C++** buatan Microsoft di jendela ini. Extension itu
menambahkan warna, pelengkapan otomatis, dan penanda error.

Buka terminal di dalam VS Code dengan **Ctrl + backtick** (tombol di bawah
`Esc`). Terminal itu dimulai di `cpp-work`.

::: note
Extension itu menambahkan tombol play yang meng-compile file. Jangan pakai
tombol itu untuk buku ini. Tombol itu punya pengaturan sendiri, jadi kamu
akan melewatkan warning yang diandalkan buku ini.
:::

## 6. Ambil file contohnya

Unduh [`cpp-101-files.zip`](../cpp-101-files.zip) dan buka isinya di
folder kerja. Di Linux:

    $ cd ~/cpp-work
    $ unzip ~/Downloads/cpp-101-files.zip

Di WSL2 file itu ada di folder Downloads Windows-mu. Ganti `<name>` dengan
username Windows-mu:

    $ cd ~/cpp-work
    $ unzip /mnt/c/Users/<name>/Downloads/cpp-101-files.zip

Sekarang kamu punya dua folder:

- `exercises/NN/` berisi contoh untuk bab NN. Di dalamnya, `homework/`
  punya file awal untuk setiap soal dan `homework/solutions/` berisi
  jawabannya.
- `projects/` berisi proyek di akhir setiap bagian.

## 7. Pastikan semuanya berfungsi

Compile dan jalankan contoh pertama:

    $ g++ -std=c++20 -Wall -Wextra -pedantic -o hello exercises/03/01-hello.cpp
    $ ./hello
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

`./hello` berarti "program `hello` di folder ini".

Pakai opsi yang sama untuk setiap program. Untuk menghemat ketikan, kamu
bisa memberinya nama pendek. Jalankan dua perintah ini sekali saja:

    $ echo "alias g20='g++ -std=c++20 -Wall -Wextra -pedantic'" >> ~/.bashrc
    $ source ~/.bashrc

Setelah itu, `g20 -o hello exercises/03/01-hello.cpp` sama artinya dengan
perintah yang panjang. Buku ini selalu menampilkan bentuk panjangnya.

Bab berikutnya menjelaskan programnya sendiri.
