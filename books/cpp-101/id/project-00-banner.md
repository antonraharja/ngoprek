# Mini-proyek Bagian 1: Banner

Buat program yang mencetak banner untuk sebuah klub, tim, atau game.
Program ini hanya memakai materi Bagian 1: `std::cout`, string, escape
sequence, dan komentar.

Programnya kecil, tetapi melatih dua kebiasaan yang menjadi inti
Bagian 1: bekerja dalam langkah-langkah kecil dengan compile setelah
setiap langkah, dan memeriksa output dengan persis, karakter demi
karakter, alih-alih menganggapnya benar karena kelihatannya sudah kurang
lebih pas.

## Apa yang harus dibuat

Kira-kira seperti ini, dengan teksmu sendiri:

    +------------------------------+
    |                              |
    |       K E I K O ' S          |
    |       \\ GAME CLUB //        |
    |                              |
    |  Members: 7                  |
    |  Next meeting: "Friday"      |
    |                              |
    +------------------------------+

Persyaratan:

- Bingkai dari `+`, `-`, dan `|`, dengan sisi yang lurus.
- Paling sedikit satu backslash dan satu tanda kutip ganda di output.
- Satu angka yang dihitung oleh program, bukan diketik sebagai teks.
- Komentar di bagian atas yang menyebutkan untuk siapa banner itu.
- Bisa di-compile tanpa error atau warning.

## File

Di `projects/00-banner/`:

- `starter.cpp` adalah kerangka yang harus diisi.
- `finished.cpp` adalah versi yang ditampilkan di atas. Lihat setelah
  kamu mencoba.

Compile dan jalankan versimu:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o banner projects/00-banner/starter.cpp
./banner
```

## Rencanakan sebelum menulis kode

Gambar dulu banner-nya, di kertas berpetak atau di file teks kosong di
VS Code, satu karakter per kotak. Tentukan:

- **Lebarnya.** Hitung setiap karakter di bingkai atas, termasuk
  sudut-sudutnya. Contohnya selebar 32 karakter: satu `|`, 30 karakter
  spasi dan teks, dan satu `|` lagi.
- **Baris-barisnya.** Baris mana yang berisi teks, mana yang kosong,
  dan di mana angkanya diletakkan.
- **Letak teksnya.** Teks yang dimulai di kolom yang sama di setiap
  baris paling mudah. Teks di tengah terlihat lebih bagus tetapi butuh
  lebih banyak hitungan.

Gambar itu adalah spesifikasimu: saat output program sama dengan
gambar itu, programnya selesai. Menuliskannya lebih dulu berarti kamu
tidak merancang dan men-debug pada waktu yang sama.

## Bangun bertahap

Compile dan jalankan setelah setiap tahap. Kalau ada yang salah,
letaknya di baris-baris yang baru kamu tambahkan, tempat yang jauh
lebih kecil untuk dicari daripada seluruh program.

### Tahap 1: bingkai atas dan bawah

Ganti baris `TODO` dengan dua pernyataan: bingkai atas dan bingkai
bawah. Keduanya string yang sama, jadi tulis sekali lalu salin
barisnya.

**Test:** jalankan dan periksa bahwa kedua baris punya lebar sesuai
gambarmu. Di VS Code, status bar di bagian bawah menampilkan kolom
kursor (`Col`), yang membantu saat menghitung deretan `-` yang panjang.

### Tahap 2: baris-baris kosong

Tambahkan baris kosong di antara kedua bingkai: satu `|`, spasi, dan
satu `|`. Salin baris bingkai atas, lalu ganti karakter-karakternya,
supaya panjangnya tetap sama.

**Test:** `|` di kanan setiap baris harus tepat di bawah `+` di
bingkai. Kalau ada yang menonjol atau kurang, hitung lagi spasi di
baris itu.

### Tahap 3: teksnya

Ganti beberapa baris kosong dengan baris teks. Untuk masing-masing,
mulai dari salinan baris kosong lalu timpa spasinya dengan huruf,
supaya panjang barisnya tetap. Setiap huruf yang kamu tambahkan
menggantikan satu spasi.

Untuk menaruh kata di tengah, kurangi lebar bagian dalam dengan panjang
kata itu, lalu bagi sisa spasinya ke kedua sisi. Dengan lebar dalam 30
dan kata 10 huruf, hasilnya 10 spasi di setiap sisi. Kalau sisanya
ganjil, satu sisi mendapat satu spasi lebih banyak. Pilih satu sisi,
misalnya kanan, dan pakai sisi itu untuk setiap baris.

Pakai karakter biasa saja, yaitu yang ada di keyboard bahasa Inggris.
File disimpan sebagai byte, satuan data yang kecil, dan satu karakter
biasa memakan satu byte. Huruf seperti `é` atau karakter garis seperti
`─` memakan dua atau tiga. Sebagian versi `awk` yang dipakai untuk
pemeriksaan di bawah menghitung byte, bukan karakter, sehingga baris
dengan karakter seperti itu terlihat lebih panjang daripada aslinya.

**Test:** pemeriksaan tepi yang sama seperti di tahap 2, di setiap
baris.

### Tahap 4: backslash dan tanda kutip

Tambahkan karakter-karakter khususnya. Di sinilah kebanyakan banner
menjadi miring. Di kode, `\\` dan `\"` masing-masing dua karakter,
tetapi di output masing-masing satu. Kalau kamu meratakan kodenya,
output-nya sekarang kurang satu spasi untuk setiap escape sequence.
Selalu hitung output-nya, jangan kodenya.

**Test:** compile, jalankan, dan lihat lagi tepi kanannya. Periksa
bahwa g++ tidak memberi warning. Warning tentang escape sequence yang
tidak dikenal berarti ada `\` tunggal di suatu tempat, seperti di
Bab 3.

### Tahap 5: angka yang dihitung

Cetak angkanya dengan `<<` tersendiri, di luar tanda kutip, supaya
programnya yang menghitung. Taruh teks sebelum dan sesudahnya sebagai
string terpisah.

Lebar angka itu termasuk dalam panjang baris. Hasil 7 memakan satu
kolom, hasil 12 memakan dua. Hitung digit hasilnya, bukan digit
perhitungannya: `4 + 3` adalah lima karakter di kode dan satu di
output.

**Test:** periksa tepinya, lalu ubah salah satu angka di perhitungan
untuk melihat bahwa output-nya ikut berubah. Kembalikan lagi
sesudahnya.

### Tahap 6: komentarnya

Tambahkan komentar di bagian atas yang menyebutkan untuk siapa banner
itu. Compile sekali lagi. Komentar tidak bisa mengubah output, tetapi
`*/` yang hilang di akhir komentar blok akan menyembunyikan kode di
bawahnya.

## Memeriksa lebarnya

Menghitung dengan mata bisa saja, tetapi sebuah perintah bisa
menghitungkannya untukmu. Di sini perintah itu memeriksa versi yang
sudah selesai. Perintah compile di bagian atas `finished.cpp` juga
menamai programnya `banner`, jadi program itu menggantikan `banner`
milikmu:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o banner projects/00-banner/finished.cpp
./banner | awk '{ print length }'
```

Output:

    32
    32
    32
    32
    32
    32
    32
    32
    32

`|` di antara kedua perintah mengirim output `./banner` ke `awk`, alat
pengolah teks kecil yang tersedia di Linux, dan `{ print length }`
menyuruhnya mencetak panjang setiap baris. Setiap baris banner ini
panjangnya 32 karakter, jadi sisi-sisinya lurus.

Untuk memeriksa banner-mu sendiri, compile lagi `starter.cpp` dengan
perintah di bagian "File" dan jalankan baris `awk` yang sama. Kalau ada
angka yang berbeda, baris itulah yang harus diperbaiki, dan selisihnya
menunjukkan berapa karakter.

## Pilihan desain

- **Satu pernyataan per baris output.** Setiap baris kode menghasilkan
  satu baris banner, jadi baris yang miring di output menunjuk tepat
  satu baris di kode. Satu pernyataan panjang juga bisa, tetapi
  kesalahannya jadi lebih sulit ditemukan.
- **Lebar yang tetap.** Semua hitungan dibandingkan dengan satu angka.
  Tentukan angka itu lebih dulu dan jangan diubah di tengah jalan,
  karena kalau diubah setiap baris harus dihitung lagi.
- **String biasa dengan escape sequence.** Itulah yang diajarkan
  bagian ini, dan string seperti itu memaksamu menghitung escape
  sequence dengan teliti. Ide pertama di bagian "Ide pengembangan"
  membuat banner yang sama dengan raw string, jadi kamu bisa
  membandingkan kedua cara itu.

## Petunjuk

- Cetak bingkai atas dulu dan hitung karakternya. Semua baris lain harus
  sama panjang.
- `\\` dan `\"` adalah dua karakter di kode dan satu karakter di output.
  Hitunglah output-nya.
- Kerjakan satu baris setiap kali: tambahkan satu baris, compile, lihat.
- Kalau ada baris yang meleset satu karakter dan kamu tidak bisa melihat
  sebabnya, cari escape sequence di baris itu.

## Ide pengembangan

- Buat banner kedua dengan raw string, `R"(...)"`, yang boleh berisi
  pergantian baris sungguhan. Versi mana yang lebih mudah dibaca?
- Tambahkan baris berisi jumlah hari sampai pertemuan berikutnya, yang
  dihitung dari dua angka, dan jaga bingkainya tetap lurus.

Berikutnya [Bab 5, Variabel dan tipe](05-variables-and-types.html).
