# 13a. Jam buka dan hari libur — Solusi PR

Coba setiap soal sendiri dulu. Untuk soal 2, uji menit sebelum dan sesudah setiap
pergantian.

## Soal 1 — Baca kondisinya

**Soal.** Katakan dengan kalimat kapan setiap kondisi benar.

**Cara berpikir.** Baca keempat kolom satu per satu. Semuanya harus cocok pada
saat yang sama.

**Solusi yang dikerjakan.**

1. Setiap hari Jumat yang jatuh pada tanggal 13.
2. Dari jam 18:00 sampai tengah malam dan dari tengah malam sampai 07:59, pada
   hari Senin, Selasa, Rabu, atau Kamis.
3. Pada tujuh hari pertama setiap bulan.
4. Pada hari Sabtu dan Minggu di bulan Juni dan Juli, dari jam 10:00 sampai
   15:00 termasuk menit itu.

**Kesalahan umum.** Membaca nomor 2 sebagai "empat malam". Yang dihitung adalah
hari pada saat panggilan. Pada hari Jumat jam 02:00 sudah hari Jumat, jadi malam
dari Kamis ke Jumat berakhir di tengah malam. Pada hari Senin jam 02:00
kondisinya benar, padahal itu akhir dari malam Minggu ke Senin.

## Soal 2 — Sebuah toko

**Soal.** Dua jenis hari yang berbeda dan satu hari libur.

**Cara berpikir.** Hari libur lebih dulu, karena 1 Januari bisa jatuh pada hari
apa saja. Lalu satu baris untuk setiap jenis hari. Sisanya tutup.

**Solusi yang dikerjakan.**

```ini
[services]
exten = 3135,1,NoOp(Is the shop open?)
    same = n,GotoIfTime(*,*,1,jan?closed)
    same = n,GotoIfTime(10:00-20:59,mon-sat,*,*?open)
    same = n,GotoIfTime(12:00-17:59,sun,*,*?open)
    same = n(closed),Playback(ss-noservice)
    same = n,Hangup()
    same = n(open),Playback(hello-world)
    same = n,Hangup()
```

| Tekan | Hasil |
|---|---|
| 313501011200 | tutup |
| 313512282059 | buka |
| 313512282100 | tutup |
| 313512271130 | tutup, hari Minggu |
| 313512271200 | buka |

**Kesalahan umum.** Menulis `10:00-21:00`. Toko lalu buka satu menit terlalu
lama.

## Tantangan — Senin pertama

**Soal.** Gambarkan hari Senin pertama dari sebuah bulan.

**Cara berpikir.** Setiap bulan punya tepat satu hari Senin di antara tujuh hari
pertamanya.

**Solusi yang dikerjakan.**

```ini
    same = n,GotoIfTime(08:00-09:59,mon,1-7,*?closed)
```

dengan label `closed` di baris yang memutar `ss-noservice`. Barisnya ditaruh
setelah hari libur dan sebelum baris dengan `08:00-16:59,mon-fri`.

**Kesalahan umum.** Menaruhnya setelah jam biasa. Pada Senin itu jam 08:30,
baris biasa cocok lebih dulu, dan pengecualiannya tidak pernah ditanyakan.

## Selesai?

Pertanyaan "apakah kita buka?" dibutuhkan di lebih dari satu tempat. Halaman
berikutnya mengubah pertanyaan seperti itu menjadi subrutin:
[13b](13b-subroutines.html).
