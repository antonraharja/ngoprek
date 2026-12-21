# 14a. Lima keluhan dan satu log — Solusi PR

Coba setiap soal sendiri dulu. Mulai dari daftar yang dicetak `calls.sh`, lalu
lihat satu panggilannya.

## Soal 1 — Angka yang sama

**Soal.** Dua panggilan berakhir dengan `(1:0/0/1)`. Temukan bedanya.

**Cara berpikir.** Angka itu hanya mengatakan "tidak tersedia". Lihat baris-baris
tepat sebelumnya.

**Solusi yang dikerjakan.**

```bash
grep C-00000008 exercises/14/sample-day.log | grep app_dial
```

Output:

    ... app_dial.c: Called PJSIP/103
    ... app_dial.c: Everyone is busy/congested at this time (1:0/0/1)

Di sini ada baris `Called PJSIP/103`, jadi teleponnya punya alamat dan menerima
panggilan itu. Telepon itu menolak di detik yang sama: seseorang menekan
"tolak", atau teleponnya melakukannya sendiri. Di `C-00000002` baris ini tidak
ada.

**Kesalahan umum.** Berhenti di "tidak tersedia" lalu menyuruh orang ke toko untuk
memeriksa kabelnya. Untuk melihat apa yang dijawab telepon, kamu membutuhkan
pesan SIP: [15a](15a-failed-calls.html).

## Soal 2 — Sudah kembali

**Soal.** Temukan saat telepon 104 kembali.

**Cara berpikir.** Sebuah telepon kembali saat melakukan registrasi. Cari
akunnya, tanpa nomor panggilan.

**Solusi yang dikerjakan.**

```bash
grep 'Endpoint 104' exercises/14/sample-day.log
```

Output:

    [2026-12-12 10:59:48] ... Endpoint 104 is now Reachable

Sejak 10:59:48. Panggilan pertama setelah itu adalah `C-0000000a` jam 11:00:08,
dan panggilan itu dijawab.

**Kesalahan umum.** Mengambil waktu panggilannya. Teleponnya sudah kembali 20
detik sebelumnya.

## Soal 3 — Tutup

**Soal.** Kenapa 5500 mengatakan tidak ada layanan pada jam 10:59?

**Cara berpikir.** Baca kondisi di langkah pertama, lalu tanggal di awal baris.

**Solusi yang dikerjakan.**

    GotoIfTime("PJSIP/103-0000000c", "08:00-17:00,mon-fri,*,*?open")

12 Desember 2026 adalah hari Sabtu, dan aturannya berbunyi `mon-fri`. Tidak ada
`Goto` setelah baris itu, jadi kondisinya salah. Bukan kerusakan: dialplan
melakukan apa yang disuruh. Kalau kantor buka di hari Sabtu, aturannya yang harus
diubah.

**Kesalahan umum.** Hanya memeriksa jamnya. Keempat kolomnya harus cocok.

## Tantangan — Hitung hasilnya

**Soal.** Berapa kali setiap hasil muncul?

**Cara berpikir.** Ambil hanya kolom hasilnya, buang judulnya, lalu urutkan dan
hitung.

**Solusi yang dikerjakan.**

```bash
bash exercises/14/calls.sh exercises/14/sample-day.log | tail -n +2 | cut -c58- | sort | uniq -c
```

Output:

          4 -
          3 answered
          2 failed (1:0/0/1)
          1 failed (1:1/0/0)
          1 gave up while ringing
          1 no answer
          1 sound file missing

`tail -n +2` mulai dari baris kedua.

**Kesalahan umum.** Tidak memakai `sort`. `uniq` hanya membandingkan baris yang
bersebelahan.

## Selesai?

Log memberitahumu apa yang dipikirkan Asterisk. [Bab 15](15-reading-sip.html)
menunjukkan apa yang dikatakan telepon.
