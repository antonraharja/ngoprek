# Mini-proyek Bagian 1: Banner

Buat program yang mencetak banner untuk sebuah klub, tim, atau game.
Program ini hanya memakai materi Bagian 1: `std::cout`, string, escape
sequence, dan komentar.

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

    $ g++ -std=c++20 -Wall -Wextra -pedantic -o banner projects/00-banner/starter.cpp
    $ ./banner

## Petunjuk

- Cetak bingkai atas dulu dan hitung karakternya. Semua baris lain harus
  sama panjang.
- `\\` dan `\"` adalah dua karakter di kode dan satu karakter di output.
  Hitunglah output-nya.
- Kerjakan satu baris setiap kali: tambahkan satu baris, compile, lihat.

## Ide pengembangan

- Buat banner kedua dengan raw string, `R"(...)"`, yang boleh berisi
  pergantian baris sungguhan. Versi mana yang lebih mudah dibaca?

Berikutnya [Bab 5, Variabel dan tipe](05-variables-and-types.html).
