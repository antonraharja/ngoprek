# 06. Persiapan

Sebelum menulis C, ada tiga hal yang perlu ada di komputer:

1. Compiler C (program yang mengubah file `.c` menjadi program yang bisa
   dijalankan). Buku ini memakai **GCC**.
2. Sebuah editor kode.
3. Terminal untuk mengetik perintah.

Bab ini memandu persiapan ketiga hal tersebut di Windows 10 atau 11.

Compiler-nya tidak berjalan langsung di Windows. Compiler berjalan di
**WSL2** (Windows Subsystem for Linux), fitur Windows yang menjalankan
sistem Linux sungguhan di dalam Windows, berdampingan dengan program lain.
Sistem Linux yang dipakai buku ini adalah **Ubuntu**. GCC diinstal di
Ubuntu, program C-mu di-compile dan dijalankan di sana, dan kamu mengetik
perintahnya di jendela terminal Ubuntu. Editornya tetap program Windows
biasa yang membuka file di dalam Ubuntu. Persiapannya ada empat langkah:
instal WSL2 dan Ubuntu, instal GCC di Ubuntu, pelajari beberapa perintah
terminal, lalu instal editornya.

## 1. Instal WSL2 dan Ubuntu

WSL2 membutuhkan Windows 10 versi 2004 atau lebih baru (build 19041 atau
lebih baru), atau Windows 11. Untuk mengeceknya, tekan **tombol Windows +
R**, ketik **`winver`**, lalu tekan **Enter**. Jendela yang muncul
menampilkan versi dan nomor build-nya.

1. Tekan **tombol Windows** dan ketik **`PowerShell`**. Di daftar sebelah
   kanan, pilih **Run as administrator**, lalu jawab **Yes** saat Windows
   bertanya apakah boleh.
2. Ketik perintah ini dan tekan **Enter**:

        wsl --install

    Perintah ini menyalakan fitur WSL2 dan mengunduh **Ubuntu**, distribusi
    bawaan yang diinstal `wsl --install`. Prosesnya makan waktu beberapa
    menit.

3. Setelah selesai, restart komputer.
4. Setelah restart, jendela Ubuntu mungkin terbuka sendiri untuk
   menyelesaikan instalasi. Kalau tidak, tekan **tombol Windows**, ketik
   **`Ubuntu`**, dan buka.
5. Saat pertama kali dijalankan, Ubuntu memintamu membuat user Linux:
   pertama username, lalu password yang diketik dua kali. Pakai username
   pendek dengan huruf kecil tanpa spasi, misalnya `budi`. Akun ini hanya
   milik Ubuntu. Tidak harus sama dengan nama atau password Windows-mu.

::: warn
Saat kamu mengetik password, tidak ada yang muncul di layar: tidak ada
huruf, tidak ada titik. Ini normal di terminal Linux. Ketik saja lalu tekan
**Enter**. Ingat password-nya: Ubuntu memintanya setiap kali kamu menginstal
software.
:::

Kalau prompt sudah muncul, Ubuntu siap dipakai. Bentuknya seperti ini,
dengan username dan nama komputermu:

    budi@LAPTOP:~$

::: warn
Kalau `wsl --install` atau peluncuran pertama Ubuntu berhenti dengan pesan
yang menyebut virtualization, berarti dukungan virtualisasi prosesor sedang
mati. Dukungan ini dinyalakan di pengaturan BIOS/UEFI komputer, biasanya
dengan nama **Intel Virtualization Technology (VT-x)**, **Intel VT**, atau
**SVM Mode** di prosesor AMD. Cara membuka pengaturan itu tergantung
pembuat komputernya; cari nama model komputermu ditambah "enable
virtualization". Setelah dinyalakan, jalankan `wsl --install` lagi.
:::

## 2. Instal GCC

Ubuntu menginstal software dengan `apt`, package manager-nya. Mulai dari
sini, semuanya diketik di jendela Ubuntu, bukan di PowerShell.

Di buku ini, perintah untuk terminal Ubuntu ada di blok yang bisa kamu
salin dan tempel apa adanya. Yang dicetak terminal sebagai balasan ada di
bawah **Output:**. Yang kamu ketik ke program yang sudah berjalan ada di
bawah **Input:**.

1. Perbarui daftar paket yang tersedia di Ubuntu:

    ```bash
    sudo apt update
    ```

    `sudo` menjalankan perintah sebagai administrator. Pertama kali, `sudo`
    bertanya `[sudo] password for budi:`. Ketik password Linux dari langkah
    1 (sekali lagi, tidak terlihat) lalu tekan **Enter**.

2. Instal GCC:

    ```bash
    sudo apt install build-essential
    ```

    `build-essential` adalah paket yang membawa GCC, `make`, dan file yang
    dibutuhkan program C untuk di-compile. `apt` menampilkan daftar yang
    akan diinstal dan bertanya `Do you want to continue? [Y/n]`. Tekan
    **Enter** untuk menyetujui. `apt` mengunduh dan menginstal semuanya,
    yang memakan waktu satu atau dua menit.

3. Verifikasi instalasi:

    ```bash
    gcc --version
    ```

    Kamu harusnya melihat beberapa baris. Baris pertama dimulai dengan
    `gcc (Ubuntu`, diikuti nomor versi. Lalu cek `make`, yang dipakai di
    Bab 40:

    ```bash
    make --version
    ```

    Baris pertamanya dimulai dengan `GNU Make`. Kalau keduanya muncul, GCC
    sudah terinstal.

::: warn
Kalau `gcc --version` menampilkan `Command 'gcc' not found` atau
`gcc: command not found`, paket `build-essential` belum terinstal.
Jalankan lagi kedua perintah di langkah ini dan periksa pesan error di
bagian akhir output `apt`.
:::

## 3. Terminal

Jendela Ubuntu adalah terminal yang menjalankan **bash**, program yang
membaca perintahmu. Buka kapan saja dari menu Start dengan mengetik
**`Ubuntu`**. Beberapa perintah sudah cukup untuk buku ini:

- `pwd` mencetak folder tempatmu berada ("print working directory").
- `ls` menampilkan daftar file di folder saat ini.
- `cd nama` masuk ke folder `nama`; `cd ..` naik satu tingkat.
- `mkdir nama` membuat folder baru bernama `nama`.
- `cd ~` kembali ke home folder-mu. `~` adalah singkatannya.

**Home folder**-mu adalah `/home/budi` (dengan username-mu). Linux menulis
path folder dengan garis miring biasa, `/`, sedangkan Windows memakai `\`.

Coba:

```bash
cd ~
pwd
```

Output:

    /home/budi

Di terminal inilah kamu meng-compile program dengan `gcc` lalu
menjalankannya; output-nya muncul di jendela yang sama.

## 4. Folder kerja

Semua pekerjaan C di buku ini dilakukan di satu folder, `c-work`, di dalam
home folder-mu. Buat folder itu lalu masuk ke dalamnya:

```bash
mkdir ~/c-work
cd ~/c-work
pwd
```

Output:

    /home/budi/c-work

`mkdir` cukup sekali. Mulai sekarang, awali setiap sesi dengan
`cd ~/c-work`.

Folder ini ada di dalam sistem file Linux, bukan di drive `C:`. Untuk
melihatnya dari Windows, buka File Explorer di `\\wsl$\Ubuntu\home\budi`,
atau ketik ini di terminal Ubuntu saat berada di dalam folder itu:

```bash
explorer.exe .
```

`.` artinya "folder saat ini". Windows bisa membaca dan menyalin file di
sana seperti di folder lain.

Ubuntu juga bisa menjangkau drive Windows: drive `C:` adalah `/mnt/c`, jadi
folder Downloads Windows-mu adalah `/mnt/c/Users/<nama>/Downloads`, dengan
`<nama>` adalah nama user Windows-mu. Ini berguna untuk menyalin file masuk.

::: note
Simpan file C-mu di `~/c-work`, bukan di folder di bawah `/mnt/c`. Program
Linux mengakses file di drive Windows lewat jalur yang lebih lambat, dan
meng-compile di sana terasa jauh lebih lama.
:::

## 5. Instal editor kode

Gunakan **Visual Studio Code** (*VS Code* disingkat). Gratis, berjalan di
Windows, dan dipakai oleh sebagian besar programmer profesional. VS Code
diinstal di Windows, dan ekstensi **WSL**-nya membuat VS Code bisa membuka
dan mengedit file di Ubuntu.

1. Buka <https://code.visualstudio.com> dan unduh installer untuk Windows.
2. Jalankan. Di layar **Select Additional Tasks**, centang **Add to
   PATH** dan **Register Code as an editor for supported file types**.
3. Buka VS Code setelah instalasi selesai dan instal ekstensi WSL:
    - Klik ikon **Extensions** di bilah kiri (atau tekan
      **Ctrl + Shift + X**).
    - Ketik **`wsl`** di kotak pencarian.
    - Temukan ekstensi bernama **WSL** yang diterbitkan oleh **Microsoft**
      (nama penerbit terlihat di bawah judul).
    - Klik **Install**.
4. Tutup VS Code. Tutup juga jendela Ubuntu, lalu buka yang baru, supaya
   perintah `code` dikenali.
5. Di jendela Ubuntu yang baru, buka folder kerjamu di VS Code:

    ```bash
    cd ~/c-work
    code .
    ```

    Pertama kali, Ubuntu mengunduh bagian server kecil dari VS Code, yang
    makan waktu sebentar. Lalu VS Code terbuka dengan `c-work` di daftar
    file sebelah kiri, dan pojok kiri bawah menampilkan **WSL: Ubuntu**.
    Label itu berarti VS Code sedang bekerja dengan file di dalam Ubuntu.

6. Instal ekstensi bahasa C di jendela ini:
    - Buka lagi **Extensions** dan ketik **`c/c++`** di kotak pencarian.
    - Temukan ekstensi bernama **C/C++** yang diterbitkan oleh
      **Microsoft**.
    - Klik **Install** (tombolnya mungkin bertuliskan **Install in WSL:
      Ubuntu**). Ekstensi untuk kode diinstal di sisi Ubuntu, terpisah dari
      ekstensi WSL.

Ini menambahkan pewarnaan sintaks, autocomplete, dan petunjuk error untuk file
`.c`. Ekstensi ini tidak meng-compile programmu. Itu kamu lakukan sendiri di
terminal, dengan perintah yang diberikan buku ini.

::: warn
Kalau `code .` menampilkan `code: command not found`, Ubuntu tidak menemukan
VS Code. Pastikan VS Code terinstal di Windows dengan **Add to PATH**
dicentang (jalankan installer-nya lagi kalau ragu), lalu tutup semua jendela
Ubuntu dan buka yang baru. Jendela yang sudah terbuka sebelumnya tidak melihat
perubahannya.
:::

::: note
Ekstensi C/C++ mungkin menambahkan tombol play dengan **Run C/C++ File** di
kanan atas editor. Jangan dipakai untuk buku ini. Tombol itu meng-compile
dengan pengaturannya sendiri, yang berbeda dari yang dipakai buku ini, jadi
warning yang muncul bisa berbeda atau tidak muncul sama sekali.
:::

VS Code juga punya terminal bawaan. Buka dengan **Ctrl + `** (tombol
backtick, biasanya di bawah `Esc`). Di jendela yang dibuka dengan `code .`,
terminal ini adalah terminal bash di Ubuntu yang dimulai di `~/c-work`, jadi
bisa kamu pakai sebagai ganti jendela Ubuntu yang terpisah.

## 6. Verifikasi semua berfungsi

1. Di jendela VS Code dari langkah 5, tekan **Ctrl + N** untuk membuat file
   baru.
2. Ketik:

        #include <stdio.h>

        int main(void) {
            printf("Hello, world!\n");
            return 0;
        }

3. Simpan sebagai `hello.c` di `c-work` (**Ctrl + S**; dialog simpan dimulai
   di `/home/budi/c-work`).
4. Buka terminal (**Ctrl + `**) dan ketik:

    ```bash
    gcc -std=c17 -Wall -Wextra -pedantic -o hello hello.c
    ```

    Kalau GCC tidak menemukan kesalahan, GCC tidak mencetak apa pun dan prompt
    muncul lagi. Sebuah file baru, `hello`, muncul di folder:

    ```bash
    ls
    ```

    Output:

        hello  hello.c

5. Jalankan program barunya:

    ```bash
    ./hello
    ```

    Output:

        Hello, world!

Kalau `Hello, world!` sudah muncul, seluruh persiapan berfungsi. `./` artinya
"program di folder ini"; tanpa itu, bash tidak mencari di folder saat ini.
Bab 7 menjelaskan apa yang dilakukan setiap bagian dari perintah dan program
tersebut.

## Bagaimana kode contoh diorganisasi

Semua file latihan tersedia di bagian **Exercises** buku ini — kamu bisa
melihatnya secara online atau mengunduh file mana pun untuk dijalankan secara
lokal.

Untuk mengambil semua file sekaligus, unduh [`c-101-files.zip`](../c-101-files.zip)
di browser Windows. File itu masuk ke folder Downloads Windows-mu. Salin ke
`c-work` lalu ekstrak di sana. `unzip` belum terinstal di Ubuntu secara
bawaan, jadi instal dulu (sekali saja):

```bash
sudo apt install unzip
cd ~/c-work
cp /mnt/c/Users/<nama>/Downloads/c-101-files.zip .
unzip c-101-files.zip
```

Ganti `<nama>` dengan nama user Windows-mu. Sekarang folder `c-work` berisi
`exercises/` dan `projects/`.

Setiap bab yang punya kode mendapat folder tersendiri di bawah `exercises/`,
**diberi nomor sesuai bab**: kode Bab 7 ada di `exercises/07/`, Bab 8 ada di
`exercises/08/`, dan seterusnya. (Bagian 1 semuanya di atas kertas, jadi kode
dimulai dari Bab 7.) Mini-proyek ada terpisah di `projects/`.

Folder setiap bab menyimpan tiga jenis file:

- **File contoh** di tingkat atas, seperti
  `exercises/08/01-comment-styles.c`. Ini adalah program kecil yang diminta
  oleh kotak **Coba ini** di setiap bab.
- **Folder `homework/`** berisi file starter untuk setiap soal PR, seperti
  `exercises/08/homework/01-annotate.c`.
- **Folder `homework/solutions/`** berisi jawaban yang sudah dikerjakan untuk
  setiap soal PR. Coba dulu sendiri — jawaban ada di sana kalau kamu stuck atau
  ingin mengecek pekerjaanmu.

Kalau bab berkata "buka `exercises/08/homework/01-annotate.c`", file itu
sudah ada kalau kamu mengekstrak zip-nya. Untuk mengambil satu file saja,
temukan file tersebut di bagian Exercises, unduh, lalu salin dari Downloads
ke path yang sama di dalam `c-work`, buat dulu folder-nya kalau perlu:

```bash
mkdir -p ~/c-work/exercises/08/homework
cp /mnt/c/Users/<nama>/Downloads/01-annotate.c ~/c-work/exercises/08/homework/
```

(`-p` membuat `mkdir` membuat setiap folder yang belum ada di path itu, dan
diam saja kalau folder-nya sudah ada.) Jalankan setiap perintah dari folder
`c-work`, yaitu tempat terminal VS Code dimulai.

Komentar di bagian atas setiap file memberikan perintah untuk meng-compile-nya,
misalnya:

```bash
gcc -std=c17 -Wall -Wextra -pedantic -o hello exercises/07/01-hello.c
./hello
```

::: note
Setiap file adalah program lengkap dengan `main`-nya sendiri. `gcc` hanya
meng-compile file yang kamu sebutkan, jadi ini tidak menimbulkan masalah.
Program yang dihasilkan masuk ke `c-work`, dengan nama sesuai yang ditulis
setelah `-o`. Meng-compile lagi dengan nama yang sama menimpa program yang
lama. Program itu boleh kamu hapus kapan saja; yang penting adalah file
`.c`-nya.
:::

## Apa yang tidak dicakup bab ini

- **Compiler lain.** Visual Studio dari Microsoft datang dengan compiler C
  sendiri, MSVC, dan Clang adalah compiler lain yang juga umum. GCC juga bisa
  berjalan langsung di Windows, lewat MSYS2. Semuanya bisa dipakai, tapi
  perintah, opsi, dan pesannya berbeda dari yang ditunjukkan buku ini. Buku
  ini memakai GCC di WSL2 dari awal sampai akhir.
- **Alat build.** Program C yang lebih besar di-build dengan alat seperti
  `make`, bukan dengan perintah `gcc` yang diketik. `build-essential` sudah
  menginstalnya; Bab 40 membahasnya. Sampai saat itu, setiap program cukup
  satu perintah.
- **Linux dan macOS.** Di komputer yang langsung menjalankan Linux, lewati
  langkah 1 dan instal GCC dengan package manager sistemnya (di Ubuntu,
  perintah `apt` yang sama dengan langkah 2). Di macOS,
  `xcode-select --install` menginstal compiler yang bisa dipanggil dengan
  `gcc` (sebenarnya Clang). Perintah di buku ini sama; pesan compiler-nya
  bisa berbeda kata-katanya.
- **Editor lain.** Editor lain juga bisa dipakai, tapi buku ini mengasumsikan
  VS Code mulai dari sini. Dengan editor berbeda, pintasan keyboard berubah,
  tapi kodenya identik. Editor Windows tanpa dukungan WSL tetap bisa membuka
  file lewat `\\wsl$\Ubuntu\home\<user>`.
