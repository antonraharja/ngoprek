# 15b. Menyepakati codec — Solusi PR

Coba setiap soal sendiri dulu. Tabel dengan empat tawaran berisi semua yang kamu
butuhkan untuk soal 1.

## Soal 1 — Siapa menjawab apa?

**Soal.** Temukan jawaban dan codec untuk tiga tawaran, dengan
`allow=alaw,g722,ulaw`.

**Cara berpikir.** Tulis daftar server sebagai nomor: `8 9 0`. Coret semua yang
tidak ditawarkan telepon. Yang tersisa adalah jawabannya.

**Solusi yang dikerjakan.**

1. `8 0 101`, yang dipakai alaw.
2. `9 0 101`, yang dipakai g722.
3. `488 Not Acceptable Here`. Nomor 3 dan 18 tidak ada di daftar.

**Kesalahan umum.** Menjawab `0 8 101` untuk nomor 1, karena telepon menyebut ulaw
lebih dulu. Jawabannya memakai urutan server.

## Soal 2 — Satu koneksi untuk lima panggilan

**Soal.** Berapa upload yang dibutuhkan lima panggilan, dan berapa yang muat?

**Cara berpikir.** Satu panggilan ke luar punya satu leg di koneksi internet,
dengan 80 kbit/s di setiap arah. Leg yang lain tetap di dalam kantor.

**Solusi yang dikerjakan.** 5 kali 80 adalah 400 kbit/s, atau 40 persen dari
upload. 1000 dibagi 80 adalah 12,5, jadi 12 panggilan akan memenuhi koneksinya.

Dalam praktiknya, rencanakan setengahnya. Yang lain juga memakai koneksi itu, dan
suara yang pertama kali terganggu: halaman web yang datang terlambat tetap utuh,
suara tidak.

**Kesalahan umum.** Menghitung dengan 10 Mbit/s dari download, atau dengan 64
kbit/s, tanpa amplopnya.

## Tantangan — Kerja yang tidak perlu

**Soal.** Kedua telepon kenal alaw, dan Asterisk menerjemahkan dari g722.

**Cara berpikir.** Ikuti baris-baris `m=audio` secara berurutan. Apa yang
diketahui server pada saat harus memilih codec untuk 101?

**Solusi yang dikerjakan.** Leg-nya disepakati satu per satu. Untuk 101, codec
pertama di daftar server yang dimiliki kedua sisi adalah g722. 104 memilih alaw di
leg-nya sendiri. Tidak ada yang membandingkan keduanya.

Dengan `allow=alaw` untuk akun 101, leg pertama harus memakai alaw, dan tidak ada
yang diterjemahkan. Menaruh alaw di *urutan pertama* tidak pasti membantu: telepon
di rekaman ini tetap pada urutannya sendiri dan terus memakai g722.

Harganya: 101 lalu memakai alaw dengan *semua orang*, dan kehilangan suara yang
lebih bagus dengan semua rekan lain. Untuk satu telepon tua, itu tidak sepadan.
Biarkan seperti semula.

**Kesalahan umum.** Menganggap penerjemahan sebagai kerusakan. Justru itulah
alasan telepon lama dan baru bisa saling berbicara.

## Selesai?

Codec dan alamat sudah disepakati, dan masih bisa tidak ada suara. Lanjutkan ke
[Bab 16](16-no-audio.html).
