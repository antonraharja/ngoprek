# 01. Apa itu sistem telepon? — Solusi PR

Coba setiap soal sendiri dulu, lalu bandingkan.

## Soal 1 — Akun, extension, atau trunk?

**Soal.** Untuk lima hal, tentukan apakah masing-masing adalah akun,
extension, atau trunk.

**Cara berpikir.** Tanyakan siapa yang memakainya. Orang menekan nomor
extension. Perangkat login dengan akun. Dua sistem telepon dihubungkan dengan
trunk.

**Solusi yang dikerjakan.** 1: extension. 2: akun. 3: trunk. 4: extension. 5: trunk.

**Kesalahan umum.** Menyebut 5500 sebagai akun karena ada telepon yang
berdering. Akunnya adalah tiga telepon di belakangnya. 5500 hanyalah nomor
yang punya aturan.

## Soal 2 — Urutkan langkahnya

**Soal.** Urutkan delapan langkah sebuah panggilan.

**Cara berpikir.** Asterisk harus tahu *siapa* yang menelepon sebelum
memutuskan *apa* yang boleh dilakukannya, dan Asterisk harus memutuskan itu
sebelum memanggil siapa pun.

**Solusi yang dikerjakan.** C, E, G, A, B, F, H, D.

**Kesalahan umum.** Menaruh G sebelum E. Aturannya bergantung pada penelepon,
jadi penelepon diperiksa lebih dulu.

## Soal 3 — SIP atau RTP?

**Soal.** Untuk empat keluhan, tentukan apakah SIP atau RTP yang diperiksa
lebih dulu.

**Cara berpikir.** Kalau masalahnya tentang login, menekan nomor, dering,
atau nada sibuk, itu pensinyalan. Kalau panggilan tersambung dan suaranya
bermasalah, itu RTP.

**Solusi yang dikerjakan.** 1: SIP. 2: RTP. 3: RTP. 4: SIP.

**Kesalahan umum.** Memilih SIP untuk nomor 3 karena teleponnya berdering
dengan normal. Justru itu bukti bahwa SIP berfungsi.

## Tantangan — Hitung leg-nya

**Soal.** Hitung channel yang terbuka pada satu saat.

**Cara berpikir.** Hitung satu channel untuk setiap endpoint yang terhubung
ke Asterisk. Queue dan ruang konferensi adalah bagian dari Asterisk, bukan
endpoint.

**Solusi yang dikerjakan.** Toko dan meja depan: 2. Pelanggan yang
menunggu: 1. Ruang konferensi: 4, satu untuk setiap orang, termasuk penelepon
dari luar. Totalnya 7.

Server sungguhan bisa menampilkan beberapa channel lagi. Sebagian layanan,
misalnya ruang konferensi, membuka channel internal untuk memutar pengumuman.

## Selesai?

Kalau kamu bisa menjelaskan perbedaan antara akun dan extension, dan antara
SIP dan RTP, pengetahuanmu sudah cukup untuk mulai. Bab berikutnya membahas
[baris perintah Linux](02-linux-command-line.html).
