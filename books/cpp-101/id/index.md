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
ini mengajarkan **C++ modern** dengan standar **C++20**. Sejak awal
setiap topik kamu memakai alat-alat siap pakai yang disediakan C++,
misalnya tipe untuk teks dan untuk daftar nilai, yang mengurus memorinya
sendiri. Teknik yang lebih lama, yang menyerahkan pekerjaan itu kepada
programmer, hanya disebut supaya kamu mengenalinya di kode lama.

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

## Cara memakai buku ini

- **Baca bab-babnya berurutan.** Setiap bab memakai apa yang diajarkan
  bab-bab sebelumnya, dan proyeknya mengandalkan semuanya.
- **Jalankan setiap contoh.** Setiap contoh adalah file di `exercises/`,
  dan baris-baris pertama file itu memberi perintah untuk meng-compile
  dan menjalankannya. Bandingkan apa yang kamu lihat dengan output yang
  tercetak di bab.
- **Ubah contohnya.** Kotak Coba ini memberimu satu perubahan untuk
  dicoba. Tebak dulu apa yang akan terjadi sebelum kamu meng-compile,
  lalu periksa. Tebakan yang salah menunjukkan bagian mana yang perlu
  kamu baca lagi. Kotak Coba ini tidak punya halaman jawaban: output
  program yang sudah diubah itulah jawabannya. Kotak di Bab 1, yang
  dikerjakan di kertas, dijawab di akhir halaman solusinya.
- **Ketik kode C++ sendiri, jangan menyalinnya.** Mengetik membuatmu
  memperhatikan setiap titik koma dan kurung kurawal, dan di situlah
  sebagian besar kesalahan awal terjadi. Perintah terminal adalah
  pengecualiannya: salin dan tempel saja, seperti yang ditunjukkan Bab 2.
- **Coba PR-nya sebelum melihat solusi.** Mulai Bab 3, setiap soal punya
  file awal di folder `homework/` bab itu. Kalau kamu macet, baca hanya
  bagian "Cara memikirkannya" di solusinya, lalu coba lagi sebelum
  melihat kodenya.
- **Kerjakan proyek di akhir setiap bagian.** Proyek itu memeriksa
  apakah kamu bisa menggabungkan gagasan-gagasan satu bagian tanpa ada
  bab yang memberi tahu gagasan mana yang harus dipakai.

Bab 2 memasang alat-alatnya dan mengunduh file contohnya. Setelah itu,
setiap bab dikerjakan di folder yang sama, `~/Workspace/cpp`, di terminal.

## Yang kamu butuhkan

- Komputer dengan Linux, atau Windows 10 atau 11. Di Windows buku ini
  memakai WSL2, yang menjalankan Linux di dalam Windows.
- Koneksi internet untuk memasang alat-alatnya.
- g++ 13 atau lebih baru. [Bab 2](02-setup.html) memasangnya.

Kalau kamu sudah pernah memprogram dengan bahasa lain, lewati Bab 1 dan
mulai dari [Bab 2](02-setup.html).
