# C++ 101

Buku ini mengajarkan C++ untuk remaja dan mahasiswa tahun pertama. Kamu
tidak perlu punya pengalaman pemrograman, dan lajunya cepat: babnya
pendek, setiap bab memperkenalkan satu gagasan, dan hampir setiap gagasan
disertai program yang bisa kamu jalankan.

C++ adalah bahasa yang di-compile: sebuah program bernama compiler
menerjemahkan source code-mu menjadi program native yang berjalan
langsung di prosesor. C++ dipakai untuk game dan game engine, browser,
database, komponen sistem operasi, robotika, dan perangkat lunak ilmiah.
C++ juga sering menjadi bahasa pertama di perkuliahan ilmu komputer.

Bahasa ini sudah ada sejak tahun 1980-an dan sudah banyak berubah. Buku
ini mengajarkan **C++ modern** dengan standar **C++20**. Kamu akan
memakai `std::string`, `std::vector`, dan smart pointer sejak awal setiap
topik. Teknik yang lebih lama, seperti array gaya C dan `new`/`delete`
manual, hanya disebut supaya kamu mengenalinya di kode lama.

Di akhir buku kamu bisa menulis program command-line kecil dalam C++:
terbagi menjadi beberapa file, membaca dan menyimpan data, menangani
input yang salah, di-build dengan CMake, dan dilengkapi test.

## Susunan buku ini

Ada tujuh bagian. Setiap bagian diakhiri sebuah proyek yang hanya memakai
materi yang sudah diajarkan sampai titik itu.

- **Bagian 1. Mulai.** Apa itu program, memasang alat-alatnya, program
  pertama, dan membaca error compiler.
- **Bagian 2. Nilai dan teks.** Variabel, tipe, angka, string, membaca
  input, dan memformat output.
- **Bagian 3. Keputusan dan loop.** `if`, `switch`, `while`, `for`, dan
  pola loop yang muncul di kebanyakan program.
- **Bagian 4. Fungsi dan koleksi.** Fungsi, reference, `std::vector`, map
  dan set, lambda, dan algoritma standar.
- **Bagian 5. Tipe buatanmu sendiri.** Struct, class, operator, dan
  memecah program menjadi beberapa file.
- **Bagian 6. Memori.** Pointer, masa hidup, smart pointer, move, dan
  menemukan bug memori.
- **Bagian 7. Program yang lebih besar.** Pewarisan, template, penanganan
  error, file, CMake dan testing, serta proyek akhir.

## Susunan setiap bab

- Penjelasan singkat dengan program contoh. Programnya ada di folder
  `exercises/`, jadi kamu bisa meng-compile dan mengubahnya.
- Kotak **Coba ini**: perubahan kecil untuk langsung dikerjakan.
- **PR**: tiga soal dan satu **Tantangan**.
- Halaman solusi yang menjelaskan cara berpikirnya sebelum kodenya.

Kerjakan PR-nya. Membaca kode dan menulis kode adalah dua keterampilan
yang berbeda, dan hanya yang kedua yang membuatmu bisa membangun sesuatu.

## Yang kamu butuhkan

- Komputer dengan Linux, atau Windows 10 atau 11. Di Windows buku ini
  memakai WSL2, yang menjalankan Linux di dalam Windows.
- Koneksi internet untuk memasang alat-alatnya.
- g++ 13 atau lebih baru. [Bab 2](02-setup.html) memasangnya.

Kalau kamu sudah pernah memprogram dengan bahasa lain, lewati Bab 1 dan
mulai dari [Bab 2](02-setup.html).
