# 15. Membaca SIP — Solusi PR

Coba setiap soal sendiri dulu. Mulai dari baris pertama setiap pesan, tulis
berurutan ke bawah, dan baru setelah itu lihat header-nya.

## Soal 1 — Sebuah registrasi

**Soal.** Baca sebuah registrasi dan cari tahu kenapa gagal.

**Cara berpikir.** Daftar baris pertamanya adalah: `REGISTER`, `401`,
`REGISTER`, `401`. `REGISTER` kedua punya header `Authorization`, jadi telepon
memang mengirim bukti.

**Solusi yang dikerjakan.** Akun 103, dari `From` dan dari `username` di
`Authorization`. Registrasinya gagal. `401` kedua menyatakan bahwa buktinya
salah. Akunnya ada di telepon, jadi periksa password-nya.

**Kesalahan umum.** Menganggap `401` *pertama* sebagai error-nya. Pesan itu
bagian dari setiap registrasi.

## Soal 2 — Panggilan yang gagal

**Soal.** Baca sebuah `INVITE` yang ditolak.

**Cara berpikir.** `488 Not Acceptable Here` berkaitan dengan bagian isi pesan.
Lihat baris `m=audio` dan baris-baris `a=rtpmap`.

**Solusi yang dikerjakan.** 102 menghubungi 1000. Satu-satunya codec yang
ditawarkan adalah nomor 3, GSM. (101 adalah untuk tombol.) Endpoint-nya
mengizinkan `g722`, `ulaw` dan `alaw`, jadi tidak ada yang sama. Tambahkan
codec di telepon, atau `gsm` ke `allow` di server.

**Kesalahan umum.** Mencari di dialplan. Panggilan itu tidak pernah sampai ke
sana: server menolaknya sebelum langkah pertama.

## Soal 3 — Satu lagi

**Soal.** Cari tahu siapa menghubungi siapa, dan bagaimana akhirnya.

**Cara berpikir.** Lihat baris pertama log: pesannya *diterima* (received)
atau *dikirim* (transmitted)?

**Solusi yang dikerjakan.** Server yang mengirim `INVITE`, ke telepon 103. Ini
leg kedua dari sebuah panggilan: ada yang menekan 5503. Telepon menjawab
`486 Busy Here`. Apa yang didengar penelepon tidak ada di file ini. Itu
diputuskan oleh dialplan, yang mendapat `DIALSTATUS=BUSY`.

**Kesalahan umum.** Mengira nomor di `From` adalah telepon yang dihubungi.
`From` adalah peneleponnya. Tujuannya ada di baris pertama dan di `To`.

## Tantangan — Teleponmu sendiri

**Soal.** Cari codec yang ditawarkan teleponmu dan codec yang dipakai.

**Cara berpikir.** Penawarannya ada di `INVITE` dan berisi banyak codec.
Jawabannya ada di `200 OK`. Codec pertama yang muncul di jawaban biasanya
adalah yang dipakai.

**Solusi yang dikerjakan.** Bandingkan kedua baris `m=audio`. Untuk memastikan
selama panggilan berlangsung: `pjsip show channelstats` punya kolom berisi
codec.

**Kesalahan umum.** Melihat `INVITE` pertama dan `401`. `401` tidak punya SDP.
Gulir sampai `200 OK`.

## Selesai?

Kamu bisa mengikuti percakapan antara telepon dan server. Masih ada satu jenis
masalah yang tidak ditunjukkan SIP secara langsung: panggilannya tersambung,
tapi tidak ada suara. Lanjutkan ke [Bab 16](16-no-audio.html).
