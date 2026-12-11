# Mini-proyek Bagian 2: Banner Nama

Proyek pertamamu yang sesungguhnya, menggunakan hanya apa yang sudah kamu
pelajari sejauh ini: `puts`, `printf`, dan komentar. Tujuannya: cetak banner
ASCII art yang menyambut pemain dengan namanya.

## Apa yang harus dibuat

Sebuah program yang mencetak banner berbentuk persegi panjang seperti ini:

    +----------------------------------+
    |                                  |
    |          WELCOME, PLAYER         |
    |                                  |
    |             KEIKO                |
    |                                  |
    |      Press ENTER to begin        |
    |                                  |
    +----------------------------------+

Persyaratan:

- Satu panggilan `puts` atau `printf` per baris output.
- Border atas dan bawah menggunakan `+` di sudut, `-` di sepanjang tepinya.
- Border samping menggunakan `|`.
- Taruh **namamu sendiri** di tengah, dipusatkan dengan perkiraan mata.
  Penempatan tepat di tengah tidak diperlukan.
- Tambahkan blok baris komentar `//` di bagian atas dengan dua hal: untuk
  siapa banner ini, dan tanggalnya.
- Program di-compile tanpa error dan tanpa warning.

## File

Starter dan versi jadi ada di `projects/01-name-banner/`:

- `starter.c`: kerangka dengan komentar TODO. Buka dan selesaikan. File ini
  bisa langsung di-compile dan dijalankan, dan mencetak satu baris pengganti,
  yang harus kamu ganti.
- `finished.c`: versi yang sudah berfungsi. Lihat setelah kamu mencoba
  punyamu, bukan sebelumnya.

Di terminal VS Code, di folder `c-work`-mu, compile dan jalankan versimu
dengan:

    gcc -std=c17 -Wall -Wextra -pedantic -o banner projects/01-name-banner/starter.c
    .\banner.exe

## Petunjuk

- Lebarnya terserah kamu. Kotak 36 karakter (34 tanda hubung di antara dua
  `+`) terbaca dengan baik di sebagian besar terminal.
- Hitung karakter dengan teliti. Kesalahan satu karakter itu umum dan terlihat.
  Border samping yang miring berarti teks dan border-mu punya panjang yang
  berbeda.
- Spasi di antara dua `|` membuat baris kosong. Kamu butuh setidaknya dua.
- `puts` adalah pilihan paling sederhana untuk baris yang tidak pernah berubah,
  dan `puts` menambahkan baris baru untukmu.
- Untuk baris nama, lebar field dari Bab 09 menghemat hitungan. Di
  `printf("|             %-21s|\n", "KEIKO")`, nama diisi spasi sampai 21
  karakter, jadi border kanan tetap di tempatnya berapa pun panjang namanya,
  sampai 21 karakter. 1 + 13 + 21 + 1 = 36, lebar penuhnya.

## Apa yang belum boleh kamu gunakan

- Variabel. Ketik setiap string secara lengkap di panggilannya sendiri.
- Loop. Belum ada `for` untuk mengulang tanda hubung.
- Fungsi buatanmu sendiri. Hanya `main`, `puts`, dan `printf` yang dibutuhkan.

Semua ini datang di Bagian 3, Bagian 4, dan Bagian 5, dan akan membuat program
ini lebih pendek dan lebih mudah diubah. Untuk sekarang, cara panjang adalah
cara yang benar.

## Selesai?

Kalau banner sudah terlihat benar, di-compile tanpa warning, dan komentar di
atas menyebutkan untuk siapa banner itu, kamu selesai. Lanjut ke
[Bab 11 — Variabel dan tipe](11-variables-and-types.html).
