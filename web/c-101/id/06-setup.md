# 06. Persiapan

Sebelum menulis C, ada tiga hal yang perlu ada di komputer:

1. Compiler C (program yang mengubah file `.c` menjadi program yang bisa
   dijalankan). Buku ini memakai **GCC**.
2. Sebuah editor kode.
3. Terminal untuk mengetik perintah.

Bab ini memandu persiapan ketiga hal tersebut di Windows 10 atau 11.

Di Windows, GCC didapat dari **MSYS2**, kumpulan alat yang membawa GCC dan
program lain dari dunia Linux ke Windows. Persiapannya ada tiga langkah:
instal MSYS2, pakai MSYS2 untuk menginstal GCC, lalu beri tahu Windows di
mana GCC berada supaya bisa dipakai dari terminal mana pun.

## 1. Instal MSYS2

Ada lebih dari satu cara untuk menginstal MSYS2. Pilih **salah satu** dari
dua cara di bawah. Kalau cara pertama gagal, coba cara kedua.

### Cara A: winget

Windows 10 dan 11 sudah punya `winget`, alat untuk menginstal software dari
command line. Cara pakainya:

1. Tekan **tombol Windows**, ketik **`PowerShell`**, dan buka.
2. Ketik:

        winget search MSYS2

    Akan muncul tabel yang menampilkan paket dengan nama atau deskripsi yang
    cocok. Cari paket bernama **MSYS2**. Salin nilai di kolom **Id** untuk
    baris itu (biasanya terlihat seperti `MSYS2.MSYS2`).

3. Instal dengan:

        winget install --id <tempel-id-di-sini>

    Misalnya, jika Id-nya adalah `MSYS2.MSYS2`, perintahnya adalah
    `winget install --id MSYS2.MSYS2`.

4. Setelah selesai, buka **File Explorer** dan pastikan folder `C:\msys64`
   ada. Di situlah MSYS2 berada. Kalau folder itu ada, lewati ke langkah 2.

### Cara B: unduh dari msys2.org

Kalau `winget` tidak berhasil, instal MSYS2 secara manual:

1. Buka <https://www.msys2.org/> dan unduh installer-nya (nama filenya
   diawali `msys2-x86_64-` dan berakhiran `.exe`).
2. Jalankan installer yang sudah diunduh.
3. Biarkan folder instalasi bawaannya, `C:\msys64`, dan klik terus sampai
   selesai.
4. Kalau layar terakhir menawarkan untuk menjalankan MSYS2 sekarang, kamu boleh
   menghilangkan centangnya. Langkah berikutnya membuka jendela yang tepat
   berdasarkan namanya.

::: note
Sisa buku ini mengasumsikan MSYS2 ada di `C:\msys64`. Kalau kamu menginstalnya
di tempat lain, pakai folder milikmu di setiap tempat buku ini menulis
`C:\msys64`.
:::

## 2. Instal GCC

MSYS2 menginstal paket dengan perintahnya sendiri, `pacman`, yang berjalan di
terminal MSYS2, bukan di PowerShell.

1. Tekan **tombol Windows**, ketik **`MSYS2 UCRT64`**, dan buka. Sebuah jendela
   terminal terbuka dengan prompt yang berakhiran `$`.
2. Ketik perintah ini dan tekan **Enter**:

        pacman -S mingw-w64-ucrt-x86_64-gcc

3. `pacman` menampilkan daftar yang akan diinstal dan bertanya
   `Proceed with installation? [Y/n]`. Tekan **Enter** untuk menyetujui.
   `pacman` mengunduh dan menginstal GCC, yang memakan waktu satu atau dua
   menit.
4. Tutup jendela MSYS2 setelah prompt muncul lagi. Kamu tidak akan
   membutuhkannya lagi untuk buku ini.

::: warn
Ketik nama paketnya persis: `mingw-w64-ucrt-x86_64-gcc`. MSYS2 punya beberapa
lingkungan, dan masing-masing punya GCC sendiri. Menu Start menampilkan entri
seperti **MSYS2 MSYS** dan **MSYS2 MINGW64** di samping **MSYS2 UCRT64**. Buku
ini memakai UCRT64. Nama paket yang berbeda menaruh GCC di folder lain, dan
langkah berikutnya tidak akan menemukannya.
:::

## 3. Tambahkan GCC ke PATH

`PATH` adalah daftar folder tempat Windows mencari program saat kamu mengetik
sebuah perintah. GCC sekarang ada di `C:\msys64\ucrt64\bin`, yang belum masuk
daftar itu, jadi PowerShell belum bisa menemukannya. Untuk menambahkannya:

1. Tekan **tombol Windows**, ketik **`environment`**, dan pilih
   **Edit environment variables for your account**.
2. Di kotak atas, **User variables**, pilih baris **Path** dan klik
   **Edit...**.
3. Klik **New** dan ketik:

        C:\msys64\ucrt64\bin

4. Klik **OK** di jendela ini, lalu **OK** di jendela di belakangnya.
5. Tutup semua jendela PowerShell yang terbuka, lalu buka yang baru. Jendela
   yang sudah terbuka sebelumnya masih memakai `PATH` yang lama.
6. Verifikasi instalasi:

        gcc --version

    Kamu harusnya melihat beberapa baris. Baris pertama dimulai dengan
    `gcc.exe (` dan berisi `Built by MSYS2 project`, diikuti nomor versi.
    Kalau sudah muncul, GCC sudah terinstal.

::: warn
Kalau `gcc --version` menampilkan `'gcc' is not recognized as the name of a
cmdlet, function, script file, or operable program`, berarti PowerShell tidak
menemukan GCC. Pastikan kamu sudah membuka jendela baru. Lalu buka folder
`C:\msys64\ucrt64\bin` di File Explorer dan pastikan `gcc.exe` ada di sana.
Kalau tidak ada, ulangi langkah 2 dan periksa nama paketnya. Kalau ada, buka
lagi daftar **Path** dan periksa baris yang kamu tambahkan, siapa tahu ada salah
ketik.
:::

## 4. Instal editor kode

Gunakan **Visual Studio Code** (*VS Code* disingkat). Gratis, berjalan di
Windows, dan dipakai oleh sebagian besar programmer profesional.

1. Buka <https://code.visualstudio.com> dan unduh installer-nya.
2. Jalankan. Di layar **Select Additional Tasks**, centang **Add to
   PATH** dan **Register Code as an editor for supported file types**.
3. Buka VS Code setelah instalasi selesai. Kalau VS Code sudah terbuka saat
   kamu mengubah `PATH`, tutup sepenuhnya lalu buka lagi supaya terminalnya
   mengenali GCC.
4. Instal ekstensi bahasa C:
    - Klik ikon **Extensions** di bilah kiri (atau tekan
      **Ctrl + Shift + X**).
    - Ketik **`c/c++`** di kotak pencarian.
    - Temukan ekstensi bernama **C/C++** yang diterbitkan oleh **Microsoft**
      (nama penerbit terlihat di bawah judul).
    - Klik **Install**.

Ini menambahkan pewarnaan sintaks, autocomplete, dan petunjuk error untuk file
`.c`. Ekstensi ini tidak meng-compile programmu. Itu kamu lakukan sendiri di
terminal, dengan perintah yang diberikan buku ini.

::: note
Ekstensi ini mungkin menambahkan tombol play dengan **Run C/C++ File** di kanan
atas editor. Jangan dipakai untuk buku ini. Tombol itu meng-compile dengan
pengaturannya sendiri, yang berbeda dari yang dipakai buku ini, jadi warning
yang muncul bisa berbeda atau tidak muncul sama sekali.
:::

## 5. Terminal

VS Code punya terminal bawaan. Buka dengan **Ctrl + `** (tombol backtick,
biasanya di bawah `Esc`). Di Windows, terminal ini menjalankan PowerShell, jadi
semua yang ada di langkah 3 juga berlaku di sana.

Di sinilah kamu meng-compile program dengan `gcc` lalu menjalankannya;
output-nya muncul di terminal yang sama.

## 6. Verifikasi semua berfungsi

Buka VS Code dan buat folder kerja:

1. Pilih **File → Open Folder...**, klik **New Folder**, beri nama
   `c-work`, klik **Select Folder**.
2. Tekan **Ctrl + N** untuk membuat file baru.
3. Ketik:

        #include <stdio.h>

        int main(void) {
            printf("Hello, world!\n");
            return 0;
        }

4. Simpan sebagai `hello.c` di dalam folder tersebut (**Ctrl + S**).
5. Buka terminal (**Ctrl + `**) dan ketik:

        gcc -std=c17 -Wall -Wextra -pedantic -o hello hello.c

    Kalau GCC tidak menemukan kesalahan, GCC tidak mencetak apa pun dan prompt
    muncul lagi. Sebuah file baru, `hello.exe`, muncul di folder.

6. Jalankan program barunya:

        .\hello.exe

Kamu harusnya melihat:

    Hello, world!

Kalau sudah muncul, seluruh persiapan berfungsi. Bab 7 menjelaskan apa yang
dilakukan setiap bagian dari perintah dan program tersebut.

## Bagaimana kode contoh diorganisasi

Semua file latihan tersedia di bagian **Exercises** buku ini — kamu bisa
melihatnya secara online atau mengunduh file mana pun untuk dijalankan secara
lokal.

Untuk mengambil semua file sekaligus, unduh [`c-101-files.zip`](../c-101-files.zip), simpan di
folder `c-work`, lalu ketik ini di terminal VS Code:

    Expand-Archive c-101-files.zip -DestinationPath .

Sekarang folder `c-work` berisi `exercises/` dan `projects/`.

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

Kalau bab berkata "buka `exercises/08/homework/01-annotate.c`", temukan
file tersebut di bagian Exercises, unduh, dan simpan di path yang sama di
dalam folder `c-work` kamu. Jalankan setiap perintah dari folder `c-work`,
yaitu tempat terminal VS Code dimulai.

Komentar di bagian atas setiap file memberikan perintah untuk meng-compile-nya,
misalnya:

    gcc -std=c17 -Wall -Wextra -pedantic -o hello exercises/07/01-hello.c
    .\hello.exe

::: note
Setiap file adalah program lengkap dengan `main`-nya sendiri. `gcc` hanya
meng-compile file yang kamu sebutkan, jadi ini tidak menimbulkan masalah. File
`.exe` yang dihasilkan masuk ke `c-work`, dengan nama sesuai yang ditulis
setelah `-o`. Meng-compile lagi dengan nama yang sama menimpa `.exe` yang lama.
File `.exe` boleh kamu hapus kapan saja; yang penting adalah file `.c`-nya.
:::

## Apa yang tidak dicakup bab ini

- **Compiler lain.** Visual Studio dari Microsoft datang dengan compiler C
  sendiri, MSVC, dan Clang adalah compiler lain yang juga umum. Keduanya bisa
  dipakai, tapi perintah, opsi, dan pesannya berbeda dari GCC. Buku ini memakai
  GCC dari awal sampai akhir.
- **Alat build.** Program C yang lebih besar di-build dengan alat seperti
  `make`, bukan dengan perintah `gcc` yang diketik. Bab 40 membahasnya. Sampai
  saat itu, setiap program cukup satu perintah.
- **Linux dan macOS.** Di Linux, instal GCC dengan package manager sistemnya.
  Di macOS, `xcode-select --install` menginstal compiler yang bisa dipanggil
  dengan `gcc` (sebenarnya Clang). Perintah `gcc`-nya sama; jalankan programnya
  dengan `./hello`, bukan `.\hello.exe`.
- **Editor lain.** Editor lain juga bisa dipakai (Notepad++, Sublime Text), tapi
  buku ini mengasumsikan VS Code mulai dari sini. Dengan editor berbeda, pintasan
  keyboard berubah, tapi kodenya identik.
