# 10. Pattern dan variabel — Solusi PR

Coba setiap soal sendiri dulu. Untuk soal di kertas, kamu bisa memeriksa
jawabanmu dengan menulis pattern-nya di sebuah context percobaan lalu
bertanya dengan `dialplan show NUMBER@CONTEXT`.

## Soal 1 — Mana yang cocok?

**Soal.** Tentukan mana dari 5501, 5510, 55010, 0211234, 911, dan 110 yang
cocok dengan lima pattern.

**Cara berpikir.** Taruh nomornya di bawah pattern, karakter demi karakter.
Kecuali pattern-nya diakhiri `.` atau `!`, panjang keduanya harus sama.

**Solusi yang dikerjakan.**

1. `_55XX`: 5501 dan 5510.
2. `_550[1-5]`: 5501.
3. `_0.`: 0211234.
4. `_[1-9]1X`: 911 dan 110.
5. `_55X.`: 5501, 5510, dan 55010.

**Kesalahan umum.** Mengira 55010 cocok dengan `_55XX` karena awalnya sama.
Nomor itu kelebihan satu digit. Untuk nomor 5, lupa bahwa `.` membutuhkan
minimal satu karakter: `_55X.` cocok mulai dari empat digit.

## Soal 2 — Tulis pattern-nya

**Soal.** Tulis pattern untuk empat deskripsi.

**Cara berpikir.** Tulis dua atau tiga nomornya berurutan ke bawah. Kolom
yang selalu sama ditulis sebagai digit biasa. Kolom yang berubah-ubah ditulis
sebagai `X` atau himpunan dalam kurung siku.

**Solusi yang dikerjakan.**

1. `_2XXX`
2. `_330[1-38]`. Himpunannya berisi rentang 1 sampai 3, dan 8.
3. `_08XXXXXXXX` untuk sepuluh digit, dan pattern yang sama dengan tambahan
   satu, dua, dan tiga `X`. Totalnya empat pattern.
4. `_*72XXXX`

**Kesalahan umum.** Menjawab nomor 3 dengan `_08.`. Memang lebih pendek, tapi
pattern itu juga menerima nomor yang terlalu pendek atau terlalu panjang, dan
salah tekan pun ikut terkirim ke provider.

## Soal 3 — Ucapkan kembali

**Soal.** 310 diikuti empat digit mengucapkan keempat digit itu.

**Cara berpikir.** Tiga digit tetap dan empat digit yang berubah membentuk
pattern-nya. Untuk mendapat empat digit terakhir, lewati tiga yang pertama.

**Solusi yang dikerjakan.**

```ini
[office]
exten = _310XXXX,1,Answer()
    same = n,Wait(1)
    same = n,SayDigits(${EXTEN:3})
    same = n,Hangup()
```

**Kesalahan umum.** Lupa garis bawahnya. Asterisk lalu menunggu seseorang
menekan huruf-hurufnya.

## Tantangan — Siapa yang menelepon?

**Soal.** 3104 memberi telepon 101 jawaban yang berbeda dari yang lainnya.

**Cara berpikir.** Bandingkan nomor penelepon dengan 101 dan lompat ke sebuah
label kalau sama. Yang lainnya lanjut ke baris berikutnya.

**Solusi yang dikerjakan.**

```ini
[office]
exten = 3104,1,Answer()
    same = n,Wait(1)
    same = n,GotoIf($["${CALLERID(num)}" = "101"]?desk)
    same = n,Playback(tt-monkeys)
    same = n,Hangup()
    same = n(desk),Playback(hello-world)
    same = n,Hangup()
```

**Kesalahan umum.** Lupa `Hangup()` sebelum label. Setelah suara monyet,
panggilan akan lanjut dan memutar `hello-world` juga.

## Selesai?

Dialplan-nya menjadi lebih pendek. `pjsip.conf` belum: masih ada tiga section
untuk setiap telepon. Itulah topik [Bab 11](11-files-and-templates.html).
