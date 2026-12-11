# C 101

Buku ini mengajarkan C sebagai bahasa pemrograman pertama untuk pemula. C adalah
bahasa yang kecil: kata kuncinya sedikit dan standard library-nya pendek. Compiler
menerjemahkan kode sumber C menjadi program native yang berjalan langsung di
komputer, tanpa perlu apa pun lagi untuk menjalankannya. C dipakai untuk menulis
sistem operasi, perangkat lunak di dalam perangkat embedded, dan banyak alat serta
library yang menjadi dasar bahasa lain. Pelajaran dibangun dari awal sehingga tidak
ada pengetahuan sebelumnya yang dibutuhkan. Di akhir buku, kamu bisa menulis alat
baris perintah kecil buatanmu sendiri: program yang membaca dan menulis file,
menerima argumen baris perintah, mengelola memorinya sendiri, menangani error, serta
diuji dengan test dan di-build dengan `make`. Buku ini memakai standar C17 dan
compiler GCC, dan semuanya hanya memakai standard library C.

C memeriksa lebih sedikit dibanding banyak bahasa yang lebih baru. Compiler menerima
sebagian kesalahan yang baru terlihat saat program dijalankan. Karena itu, setiap
program di buku ini di-compile dengan warning dinyalakan sejak bab pertama yang
memakai kode, dan Bagian 6 punya satu bab tentang menemukan bug memori.

## Struktur buku ini

Buku ini dibagi menjadi delapan bagian. Setiap bagian diakhiri dengan sebuah
proyek kecil yang hanya menggunakan hal-hal yang telah diajarkan hingga saat
itu, sehingga pembaca tidak pernah diminta menggunakan fitur yang belum dipelajari.

- **Bagian 1.** Sebelum menulis kode: apa itu pemrograman, cara merencanakan
  program di atas kertas dengan diagram alir, tiga pola yang membentuk setiap
  program, menelusuri program secara manual, serta memberi nama dan memecah
  masalah menjadi langkah. Tidak perlu komputer. **Lewati bagian ini jika kamu
  sudah pernah menulis kode sebelumnya.**
- **Bagian 2.** Memulai: menginstal GCC di WSL2 Ubuntu, meng-compile dan menjalankan
  program pertama, komentar, mencetak dengan `printf`, membaca error dan warning
  compiler.
- **Bagian 3.** Dasar-dasar: variabel dan tipe, angka dan matematika, karakter dan
  string, bekerja dengan teks, membaca input dari keyboard.
- **Bagian 4.** Keputusan dan pengulangan: `if`, `else`, `switch`, logika boolean,
  loop `for`, `while`, dan `do ... while`, nested loop, pola loop yang umum, dan
  game pertama yang nyata.
- **Bagian 5.** Fungsi dan array: menulis fungsi, array dan cara bekerja dengannya,
  scope dan masa hidup variabel, memecah program menjadi header file dan beberapa
  file sumber.
- **Bagian 6.** Pointer dan memori: pointer, pointer dan array, string dan pointer,
  memori dinamis dengan `malloc` dan `free`, dan menemukan bug memori.
- **Bagian 7.** Struct: struct, struct dan pointer, `enum`, `typedef`, dan `union`,
  linked list, dan merancang modul kecil.
- **Bagian 8.** Alat baris perintah: file, argumen baris perintah, menangani error,
  testing kode C, build dengan `make`, dan proyek akhir berupa alat daftar tugas
  yang menyimpan daftarnya di sebuah file.

## Struktur setiap bab

Setiap bab memiliki struktur yang sama:

- Penjelasan singkat tentang satu ide.
- Contoh kode yang bisa dibuka dari folder `exercises/`, di-compile, dan
  dijalankan di komputer pembaca.
- Beberapa prompt **Coba ini** di dalam bab. Ini adalah perubahan satu baris
  yang dimaksudkan untuk dijawab segera.
- Bagian **PR** di akhir dengan tiga hingga lima masalah dan satu
  **Tantangan** opsional.
- Halaman solusi PR terpisah (ditautkan di akhir bagian PR) yang menjelaskan
  cara memikirkan setiap masalah, kemudian menampilkan solusi dan kesalahan umum.

## Yang kamu butuhkan

- Untuk Bagian 1: hanya selembar kertas dan pensil.
- Untuk Bagian 2 dan seterusnya: komputer dengan Windows 10 atau 11,
  koneksi internet untuk menginstal WSL2 dengan Ubuntu, GCC, dan editor teks, dan
  keyboard.

Bab berikutnya memulai Bagian 1 dengan menanyakan apa sebenarnya sebuah program.
Jika kamu sudah pernah menulis kode dan ingin melewatinya, bab
[Persiapan](06-setup.html) akan menginstal GCC dan editor kamu.
