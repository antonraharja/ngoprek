# Mini-proyek Bagian 2: Banner Nama

Proyek pertamamu yang sesungguhnya, hanya memakai apa yang sudah kamu lihat
sejauh ini: `print` dan komentar. Tujuannya: cetak banner ASCII art yang
menyambut pemain dengan namanya.

**ASCII art** adalah gambar yang dibuat hanya dari huruf, angka, dan simbol
yang ada di keyboard, seperti `+`, `-` dan `|`. (ASCII adalah nama kumpulan
dasar karakter-karakter itu.)

## Apa yang harus dibuat

Sebuah program yang mencetak banner berbentuk persegi panjang seperti ini:

```text
+----------------------------------+
|                                  |
|         WELCOME, PLAYER          |
|                                  |
|              KEIKO               |
|                                  |
|       Press ENTER to begin       |
|                                  |
+----------------------------------+
```

Syarat:

- Satu panggilan `print` untuk setiap baris output.
- Bingkai atas dan bawah memakai `+` di sudut dan `-` di sepanjang sisinya.
- Bingkai samping memakai `|`.
- Taruh **namamu sendiri** (atau nama temanmu) di tengah, rata tengah.
- Tambahkan baris komentar `#` di bagian atas berisi dua hal: untuk siapa
  banner itu, dan tanggalnya.

Baris `Press ENTER to begin` hanya teks, seperti layar judul di sebuah game.
Program ini tidak menunggu tombol apa pun; ia mencetak banner lalu selesai.
Bab 15 menunjukkan cara membuat program menunggu pemain.

## File

Versi starter dan versi selesai ada di `projects/01-name-banner/`:

- `starter.py`: rencananya dalam bentuk komentar. Buka dan tulis kodenya.
- `finished.py`: versi yang sudah berjalan. Lihat setelah kamu mencoba
  versimu, bukan sebelumnya.

Jalankan versimu dengan:

```bash
python projects/01-name-banner/starter.py
```

## Petunjuk

- Lebarnya terserah kamu. Kotak selebar 36 karakter (34 tanda `-` di antara
  dua `+`) muat di kebanyakan terminal.
- Hitung karakter dengan teliti. Bingkai samping yang bengkok berarti baris itu
  panjangnya berbeda dari baris lainnya.
- Biarkan VS Code menghitung untukmu. Taruh kursor tepat setelah `|` terakhir
  di sebuah baris. Bilah di kanan bawah jendela menampilkan sesuatu seperti
  `Ln 12, Col 44`: `Ln` adalah nomor baris dan `Col` adalah kolom, posisi
  kursor di baris itu. Setiap baris harus berakhir di kolom yang sama.
- Untuk membuat sebuah kata rata tengah, ambil sisa spasinya lalu bagi dua.
  Setiap baris punya 34 tempat di antara karakter `|`. `KEIKO` memakai 5,
  sisanya 29: taruh 14 spasi sebelumnya dan 15 sesudahnya. Kalau angkanya
  ganjil, salah satu sisi mendapat satu lebih banyak.
- Spasi di antara dua `|` membentuk baris kosong. Kamu butuh setidaknya dua.

## Yang belum boleh dipakai

- Cara menyimpan sepotong teks dengan sebuah nama lalu memakainya lagi. Ketik
  setiap string selengkapnya di baris `print`-nya sendiri.
- Loop. Belum ada cara untuk mengulang tanda `-` secara otomatis.
- Fungsi buatanmu sendiri. Hanya `print` bawaan yang boleh dipakai.

Semua itu datang di Bagian 3 sampai 5 dan membuat program ini lebih pendek dan
lebih mudah diubah. Untuk sekarang, cara yang panjang adalah cara yang benar.

## Selesai?

Ketika banner-nya terlihat benar dan komentar di bagian atas menyebutkan untuk
siapa banner itu, kamu sudah selesai. Lanjut ke
[Bab 11 — Variabel dan tipe](11-variables-and-types.html).
