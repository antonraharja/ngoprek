# Mini-proyek Bagian 4: Tebak Angka

Proyek ini memakai Bagian 3 dan 4: variabel, angka acak, input,
perbandingan, percabangan, dan loop. Hasilnya adalah game kecil yang
interaktif. Ini juga program yang diagram alirnya kamu gambar di
[mini-proyek Bagian 1](project-00-flowchart.html), dan kodenya mengikuti
diagram alir itu langkah demi langkah.

## Apa yang harus dibuat

Sebuah program yang, saat dijalankan:

1. Memilih bilangan bulat acak dari 1 sampai 100, yaitu *target*, dan
   menyembunyikannya.
2. Berulang-ulang:
    - menampilkan prompt untuk tebakan dan membacanya,
    - menolak jawaban yang bukan angka dari 1 sampai 100, tanpa
      menghitungnya,
    - menghitung percobaan,
    - mencetak `Too low.`, `Too high.`, atau `Correct!` sesuai
      perbandingan tebakan dengan target.
3. Kalau tebakannya benar, mencetak berapa percobaan yang dibutuhkan,
   lalu berhenti.
4. Kalau input-nya habis sebelum itu, mencetak target-nya lalu berhenti.

Satu permainan biasa:

    I am thinking of a number between 1 and 100.
    Guess: 50
    Too high.
    Guess: 25
    Too low.
    Guess: 37
    Too high.
    Guess: 31
    Too high.
    Guess: 28
    Correct! You got it in 5 attempts.

Jawaban yang bukan tebakan valid:

    I am thinking of a number between 1 and 100.
    Guess: abc
    That is not a number.
    Guess: 150
    Pick a number from 1 to 100.
    Guess: 50
    Too high.
    Guess: 25
    Too high.
    Guess: 12
    Too high.
    Guess: 6
    Too low.
    Guess: 9
    Correct! You got it in 5 attempts.

`abc` dan `150` tidak dihitung, jadi permainannya tetap butuh 5
percobaan. Menekan Ctrl+D di prompt `Guess:` mengakhiri
permainan dengan baris seperti:

    Game over. The number was 11.

Target-mu berbeda setiap kali program dijalankan, jadi permainanmu tidak
akan sama persis dengan contoh ini.

## File

Starter dan versi jadi ada di `projects/03-number-guess/`:

- `starter.c`: include, buffer input, dan satu prompt, dengan komentar
  TODO untuk sisanya. File ini bisa langsung di-compile dan dijalankan:
  ia membaca satu tebakan dan mencetak satu baris pengganti, yang harus
  kamu ganti.
- `finished.c`: versi yang sudah berfungsi. Lihat setelah kamu mencoba
  punyamu.

Di terminal, di folder `~/c-work`-mu, compile dan jalankan versimu
dengan:

    gcc -std=c17 -Wall -Wextra -pedantic -o guess projects/03-number-guess/starter.c
    ./guess

## Petunjuk

- `srand(time(NULL))` sekali, lalu `rand() % 100 + 1` sekali, keduanya
  **sebelum** loop (Bab 12). Di dalam loop, target-nya harus tetap sama.
- Loop-nya berbentuk baca-validasi-ulangi dari Bab 20, dengan
  `while (true)` dan `break`. Diagram alir Bagian 1 menunjukkan bentuk yang
  persis ini.
- Baca setiap tebakan dengan `fgets`. Kalau ia mengembalikan `NULL`,
  input-nya sudah habis: cetak target-nya lalu keluar dari loop.
- Ambil angkanya dari baris dengan `sscanf(line, "%d", &guess)` dan
  periksa bahwa ia mengembalikan `1` (Bab 16). Untuk `sscanf` yang gagal
  atau angka di luar 1 sampai 100, cetak pesan lalu `continue`. Taruh
  pemeriksaannya **sebelum** `attempts++`, supaya jawaban yang salah
  tidak dihitung.
- Pakai `if`, `else if`, `else` untuk tiga jawabannya, bukan `switch`.
  `break` di dalam `switch` hanya keluar dari `switch`, bukan dari
  loop, dan permainannya tidak akan pernah selesai. `switch` juga butuh
  satu `case` per angka; ia hanya membandingkan dengan nilai tetap.
- Counter percobaan mulai dari `0` sebelum loop dan naik dengan
  `attempts++` di badan loop.

## Apa yang belum boleh kamu gunakan

- Array untuk menyimpan daftar tebakan sebelumnya (Bab 22). Permainannya
  tidak membutuhkannya.
- Fungsi buatanmu sendiri (Bab 21). Seluruh permainan muat di `main`.

## Tantangan yang lebih besar (opsional)

Kalau versi dasarnya sudah berjalan, coba salah satu dari ini:

- **Main lagi.** Sesudah tebakan yang benar, tanyakan
  `Play again? (y/n) ` dan mulai permainan baru dengan target baru kalau
  jawabannya `y`. Ini butuh loop kedua di sekeliling permainan. Target
  dan counter percobaan diatur di awal loop luar, supaya setiap permainan
  mulai dari awal. Panggil `srand` hanya sekali, sebelum kedua loop.
- **Rentang yang diketahui.** Simpan tebakan tertinggi yang terlalu
  rendah dan tebakan terendah yang terlalu tinggi, lalu cetak rentang
  yang tersisa sesudah setiap jawaban, seperti `(between 26 and 36)`.
  Ini pola terendah dan tertinggi dari Bab 20.
- **Batas.** Izinkan paling banyak 7 percobaan. Sesudah tebakan salah
  ketujuh, cetak target-nya lalu berhenti. Pencarian biner, yang membagi
  dua rentangnya setiap kali, selalu butuh 7 atau kurang, jadi ini tetap
  adil.
- **Tata bahasa.** Cetak `1 attempt`, bukan `1 attempts`, untuk tebakan
  pertama yang benar.

Tidak satu pun dari ini wajib untuk menganggap proyeknya selesai.

## Selesai?

Kalau permainannya memilih target, menolak jawaban yang salah tanpa
menghitungnya, memberi petunjuk yang benar, dan berakhir dengan jumlah
percobaan, lanjut ke proyek Bagian 4 yang kedua,
[Batu-Gunting-Kertas](project-rock-paper-scissors.html).
