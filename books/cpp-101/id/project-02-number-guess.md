# Mini-proyek Bagian 3: Tebak Angka

Ini game dari flowchart di Bab 1. Program memilih sebuah angka, dan
pemain punya tujuh tebakan untuk menemukannya.

## Apa yang harus dibuat

Satu permainan bisa terlihat seperti ini, dengan input seperti `abc`
ditangani dengan benar:

    I picked a number from 1 to 100. You have 7 guesses.
    Guess 1: 50
    Too high.
    Guess 2: abc
    That is not a number.
    Guess 2: 25
    Too low.
    Guess 3: 37
    Correct, in 3 guesses.
    Again? (y/n): n

Persyaratan:

- Angka random dari 1 sampai 100 untuk setiap permainan.
- Petunjuk setelah setiap tebakan yang salah.
- Paling banyak tujuh tebakan. Setelah itu angkanya ditampilkan.
- Input yang tidak valid dan angka di luar jangkauan tidak mengurangi
  jatah tebakan.
- Pemain bisa bermain lagi.

## File

`projects/02-number-guess/` berisi `starter.cpp`, yang memilih angkanya,
dan `finished.cpp`.

    $ g++ -std=c++20 -Wall -Wextra -pedantic -o number-guess projects/02-number-guess/starter.cpp
    $ ./number-guess

## Buat selangkah demi selangkah

Compile dan uji setelah setiap langkah:

1. Satu tebakan, dengan "correct", "too low", atau "too high".
2. Loop yang berulang sampai tebakannya benar.
3. Penghitung, dan batas tujuh tebakan.
4. Pemeriksaan input dari Bab 10.
5. Loop kedua yang membungkus semuanya, untuk "Again?".

## Petunjuk

- Ada dua hal yang bisa mengakhiri loop dalam: angkanya ditemukan, atau
  jatah tebakannya habis. Tulis keduanya di kondisi:
  `while (!found && used < max_guesses)`.
- Setelah loop, `found` memberi tahu yang mana dari keduanya.
- Selama pengujian, cetak angka rahasianya atau pakai seed yang tetap.

## Pikirkan

Tujuh tebakan selalu cukup kalau kamu bermain dengan baik. Mengapa? Tebak
selalu angka di tengah dari yang tersisa, maka jangkauannya menjadi
setengahnya: 100, 50, 25, 12, 6, 3, 1. Ini disebut **binary search**
(pencarian biner), dan dengan cara inilah program menemukan satu kata di
antara sejuta kata yang sudah urut dalam sekitar dua puluh langkah.

## Ide pengembangan

- Biarkan pemain memilih tingkat kesulitan yang menentukan jangkauan dan
  jumlah tebakan.
- Simpan skor terbaik dari semua permainan selama program berjalan.
- Tukar perannya: kamu memikirkan sebuah angka dan program yang menebak.

Berikutnya [Bab 12, Fungsi](12-functions.html).
