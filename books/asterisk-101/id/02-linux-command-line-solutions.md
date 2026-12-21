# 02. Baris perintah Linux — Solusi PR

Coba setiap soal sendiri dulu. Kalau sebuah perintah tidak menghasilkan yang
kamu mau, jalankan sepotong demi sepotong: mula-mula bagian sebelum `|`
pertama, lalu tambahkan satu perintah setiap kali dan lihat output-nya
setelah setiap langkah.

## Soal 1 — Panggilan tak terjawab

**Soal.** Cetak hanya panggilan yang tidak dijawab. Ada berapa?

**Cara berpikir.** Mencetak baris yang berisi sesuatu adalah tugas `grep`.
Teksnya mengandung spasi, jadi perlu tanda kutip. Untuk menghitung, ada opsi
`-c`.

**Solusi yang dikerjakan.**

```bash
grep 'NO ANSWER' exercises/02/calls.log
grep -c 'NO ANSWER' exercises/02/calls.log
```

Output:

    9

**Kesalahan umum.**

- Tidak memakai tanda kutip. `grep NO ANSWER calls.log` mencari `NO` di file
  bernama `ANSWER`, lalu mengeluh bahwa file itu tidak ada.
- Mencari `ANSWER`. Itu juga cocok dengan `ANSWERED`.

## Soal 2 — Satu telepon

**Soal.** Berapa panggilan yang dibuat 5503?

**Cara berpikir.** `grep 5503` juga menemukan panggilan *ke* 5503. Ambil dulu
hanya kolom yang kamu perlukan, yaitu penelepon di kolom 2, lalu hitung.

**Solusi yang dikerjakan.**

```bash
cut -d';' -f2 exercises/02/calls.log | grep -c 5503
```

Output:

    14

**Kesalahan umum.** `grep -c 5503` pada seluruh file menghasilkan 23, yaitu
gabungan panggilan dari 5503 dan panggilan ke 5503.

## Soal 3 — Hari yang ramai

**Soal.** Hitung jumlah panggilan untuk setiap tanggal.

**Cara berpikir.** Tanggal dan jam dipisahkan spasi, jadi `cut` bisa memotong
di situ. Setelah itu polanya sama seperti sebelumnya: urutkan, lalu hitung
baris yang sama.

**Solusi yang dikerjakan.**

```bash
cut -d' ' -f1 exercises/02/calls.log | sort | uniq -c
```

Output:

         20 2026-12-07
         20 2026-12-08

**Kesalahan umum.** Tidak memakai `sort`. Di sini hasilnya tidak berbeda,
karena log-nya memang sudah urut. Secara umum, `uniq` hanya menghitung baris
sama yang berdampingan.

## Tantangan — Panggilan terlama

**Soal.** Cetak baris panggilan dengan waktu bicara paling lama.

**Cara berpikir.** Urutkan menurut kolom 5 sebagai angka, supaya panggilan
terlama ada di baris terakhir. Lalu cetak hanya baris terakhir.

**Solusi yang dikerjakan.**

```bash
sort -t';' -k5 -n exercises/02/calls.log | tail -n 1
```

Output:

    2026-12-08 10:14:17;5501;5504;ANSWERED;390

**Kesalahan umum.** Tidak memakai `-n`. Tanpa itu, `sort` membandingkan teks
karakter demi karakter, dan `92` berada setelah `390` karena 9 lebih besar
dari 3.

## Selesai?

Sekarang kamu bisa menjelajahi server dan membedah file log. Berikutnya kamu
membangun server-nya sendiri: lanjutkan ke [Bab 3](03-ubuntu-server.html).
