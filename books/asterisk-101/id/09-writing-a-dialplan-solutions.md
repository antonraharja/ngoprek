# 09. Menulis dialplan — Solusi PR

Coba setiap soal sendiri dulu. Kalau sebuah extension tidak berfungsi, tanyakan
ke Asterisk apa yang sudah dibacanya: `dialplan show 3091@office`.

## Soal 1 — Jam buka

**Soal.** Ucapkan "hours", lalu 8, lalu 17.

**Cara berpikir.** Kata itu sudah ada rekamannya, jadi pakai `Playback`. Angka
disusun dari beberapa rekaman, dan `SayNumber` yang melakukannya.

**Solusi yang dikerjakan.**

```ini
[office]
exten = 3091,1,Answer()
    same = n,Wait(1)
    same = n,Playback(hours)
    same = n,SayNumber(8)
    same = n,SayNumber(17)
    same = n,Hangup()
```

**Kesalahan umum.** `SayDigits(17)` mengucapkan "one seven". `SayNumber(17)`
mengucapkan "seventeen".

## Soal 2 — Kesempatan kedua

**Soal.** Bunyikan 102 selama sepuluh detik, lalu 101 selama sepuluh detik,
lalu putar sebuah pesan.

**Cara berpikir.** Setelah `Dial` yang tidak dijawab, panggilan lanjut ke
langkah berikutnya. Jadi percobaan kedua cukup ditulis di baris berikutnya.
Tidak perlu kondisi.

**Solusi yang dikerjakan.**

```ini
[office]
exten = 3092,1,NoOp(Second chance)
    same = n,Dial(PJSIP/102,10)
    same = n,Dial(PJSIP/101,10)
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()
```

**Kesalahan umum.** Memeriksa apakah `DIALSTATUS` berisi `ANSWER` sebelum `Dial`
yang kedua. Kalau panggilan pertama dijawab, baris ini tidak pernah tercapai.

## Soal 3 — Perbaiki dialplan-nya

**Soal.** Temukan tiga kesalahan di sebuah extension.

**Cara berpikir.** Mulai dari baris pertama. Apakah priority pertamanya 1? Lalu
periksa tiga bagian di setiap baris: extension atau `same`, priority, aplikasi.

**Solusi yang dikerjakan.**

```ini
[office]
exten = 3093,1,Answer()
    same = n,Wait(1)
    same = n,Playback(hello-world)
    same = n,SayNumber(2026)
    same = n,Hangup()
```

1. Priority pertamanya 2. Asterisk mencari 1, tidak menemukannya, lalu
   menolak panggilan.
2. `hello-world.gsm`: namanya ditulis tanpa akhiran.
3. `same = SayNumber(2026)` tidak punya priority.

**Kesalahan umum.** Menemukan satu kesalahan, memperbaikinya, lalu berhenti.
Setiap kesalahan menyembunyikan kesalahan berikutnya, jadi uji lagi setelah
setiap perbaikan.

## Tantangan — Hitung mundur

**Soal.** Hitung dari 5 ke 1, lalu berbunyi bip.

**Cara berpikir.** Simpan angkanya di sebuah variabel. Ucapkan, kurangi satu,
lalu lompat kembali selama angkanya lebih besar dari 0.

**Solusi yang dikerjakan.**

```ini
[office]
exten = 3094,1,Answer()
    same = n,Wait(1)
    same = n,Set(COUNT=5)
    same = n(again),SayNumber(${COUNT})
    same = n,Set(COUNT=$[${COUNT} - 1])
    same = n,GotoIf($[${COUNT} > 0]?again)
    same = n,Playback(beep)
    same = n,Hangup()
```

`Set(COUNT=5)` memberi nilai ke sebuah variabel. `$[${COUNT} - 1]` menghitung.

**Kesalahan umum.**

- Lupa menulis kurung sikunya. `Set(COUNT=${COUNT} - 1)` tidak menghitung,
  tapi menyimpan teks `5 - 1`.
- Melompat kembali ke label yang berada *sebelum* `Set(COUNT=5)`.
  Hitungannya selalu mulai dari awal lagi, dan panggilannya tidak pernah
  berakhir.

## Selesai?

Kamu bisa menulis sebuah extension, membuatnya mengambil keputusan, dan membaca
apa yang dilakukannya. Menulis satu extension untuk setiap telepon masih butuh
banyak pengetikan. [Bab 10](10-patterns-and-variables.html) menggantikan
semuanya dengan satu extension saja.
