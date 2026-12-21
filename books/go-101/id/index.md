# Go 101

Buku ini mengajarkan Go, yang juga dikenal sebagai Golang, sebagai bahasa
pemrograman pertama untuk pemula. Go kecil dan aturannya sedikit, dan
compiler-nya (alat yang mengubah kodemu menjadi program yang bisa dijalankan
komputer) menunjukkan banyak kesalahan sebelum program dijalankan. Pelajaran
dibangun dari awal sehingga tidak ada pengetahuan sebelumnya yang dibutuhkan.
Di akhir buku, kamu bisa menulis program kecil yang berguna buatanmu sendiri:
alat yang dijalankan dengan mengetik perintah dan bekerja dengan file, program
yang mengerjakan beberapa hal sekaligus, serta aplikasi web kecil dan layanan
yang bisa diajak bicara oleh program lain, lengkap dengan test dan dibangun
menjadi program yang bisa kamu berikan ke orang lain. Semuanya hanya memakai
apa yang sudah ada di dalam Go, tanpa perlu menginstal tambahan apa pun.

## Struktur buku ini

Buku ini dibagi menjadi sepuluh bagian. Setiap bagian diakhiri dengan sebuah
proyek kecil yang hanya menggunakan hal-hal yang telah diajarkan hingga saat
itu, sehingga pembaca tidak pernah diminta menggunakan fitur yang belum dipelajari.

- **Bagian 1.** Sebelum menulis kode: apa itu pemrograman, cara merencanakan
  program di atas kertas dengan diagram alir, tiga pola yang membentuk setiap
  program. Tidak perlu komputer. **Lewati bagian ini jika kamu sudah pernah
  menulis kode sebelumnya.**
- **Bagian 2.** Memulai: menginstal Go, menjalankan program pertama,
  memperbaiki error pertama.
- **Bagian 3.** Dasar-dasar: variabel, string, angka, membaca input dari keyboard.
- **Bagian 4.** Keputusan dan pengulangan: `if`, `switch`, `for`, game pertama
  yang nyata.
- **Bagian 5.** Data dan kode yang dapat digunakan ulang: fungsi, error, slice,
  map, memisahkan kode ke beberapa package.
- **Bagian 6.** Struct dan interface: method, pointer, komposisi, dan merancang
  tipe sendiri.
- **Bagian 7.** Program baris perintah: file, `defer`, argumen dan flag baris
  perintah, error secara mendalam, testing dengan `go test`, waktu dan
  tanggal, serta alat daftar tugas.
- **Bagian 8.** Mengerjakan banyak hal sekaligus: goroutine, channel, berbagi
  data dengan aman, timeout dan `context`, serta pencari file duplikat.
- **Bagian 9.** Web: server, route, form, template HTML, menyimpan data,
  dan dua proyek web kecil.
- **Bagian 10.** Aplikasi sungguhan: membangun dan memanggil API JSON,
  logging, konfigurasi, release program sebagai satu file (`.exe` di Windows),
  menyusun program yang
  lebih besar, dan proyek akhir yang menggabungkan semuanya.

## Struktur setiap bab

Setiap bab memiliki struktur yang sama:

- Penjelasan singkat tentang satu ide.
- Contoh kode yang bisa dibuka dari folder `exercises/` dan dijalankan di
  komputer pembaca.
- Beberapa prompt **Coba ini** di dalam bab. Ini adalah perubahan satu baris
  yang dimaksudkan untuk dijawab segera.
- Bagian **PR** di akhir dengan tiga hingga lima masalah dan satu
  **Tantangan** opsional.
- Halaman solusi PR terpisah (ditautkan di akhir bagian PR) yang menjelaskan
  cara memikirkan setiap masalah, kemudian menampilkan solusi dan kesalahan umum.

## Yang kamu butuhkan

- Untuk Bagian 1: hanya selembar kertas dan pensil.
- Untuk Bagian 2 dan seterusnya: komputer dengan Windows 11 atau Ubuntu,
  koneksi internet untuk menginstal Go dan editor teks, dan keyboard.

Bab berikutnya memulai Bagian 1 dengan menanyakan apa sebenarnya sebuah program.
Jika kamu sudah pernah menulis kode dan ingin melewatinya, bab
[Persiapan](06-setup.html) akan menginstal Go dan editor kamu.
