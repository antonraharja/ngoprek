# 10b. Bekerja dengan nilai — Solusi PR

Coba setiap soal sendiri dulu. Soal 1 bisa kamu periksa dengan sebuah extension
percobaan yang berisi satu `NoOp` untuk setiap baris.

## Soal 1 — Di atas kertas

**Soal.** Lima ekspresi dengan `NUM=02100001000` dan `N=12`.

**Cara berpikir.** Untuk `:`, hitung karakternya: lewati dulu, lalu ambil. Untuk
`$[ ]`, lihat tanda kutipnya lebih dulu.

**Solusi yang dikerjakan.**

1. `021`
2. `10`. Mundur empat karakter dari akhir, ke `1000`, lalu ambil dua.
3. `2`. 12 adalah dua kali 5, dan sisanya 2.
4. `0`. Dengan tanda kutip keduanya adalah teks, dan `1` ada sebelum `9`.
5. `8`. Tanpa tiga karakter pertama, tersisa delapan.

**Kesalahan umum.** Menjawab 1 untuk nomor 4. Sebagai jumlah, 12 lebih besar
dari 9. Tanda kutip mengubah pertanyaannya.

## Soal 2 — Dari 0 ke 62

**Soal.** Ganti angka 0 di depan dengan 62.

**Cara berpikir.** Bandingkan karakter pertamanya. Kalau 0, taruh 62 di depan
semua yang ada setelahnya.

**Solusi yang dikerjakan.**

```ini
[office]
exten = _3105X.,1,Set(NUMBER=${EXTEN:4})
    same = n,ExecIf($["${NUMBER:0:1}" = "0"]?Set(NUMBER=62${NUMBER:1}))
    same = n,NoOp(The number is ${NUMBER})
    same = n,Answer()
    same = n,SayDigits(${NUMBER})
    same = n,Hangup()
```

Uji dengan 3105084000000001, yang menghasilkan 6284000000001, dan dengan
310562840, yang tetap 62840.

**Kesalahan umum.** Memakai `${EXTEN:0:1}` di dalam kondisi. Karakter pertama
`EXTEN` adalah angka 3 dari 3105.

## Tantangan — 12 jam

**Soal.** Ucapkan jam dari 00 sampai 23 pada jam dengan 12 angka.

**Cara berpikir.** 15 dan 3 berselisih 12, jadi sisa pembagian dengan 12 hampir
selalu jawabannya. Hasilnya salah untuk 0 dan 12, karena sisanya 0 sedangkan jam
menunjukkan 12.

**Solusi yang dikerjakan.**

```ini
[office]
exten = _3106XX,1,Set(HOUR=$[${EXTEN:4} % 12])
    same = n,ExecIf($[${HOUR} = 0]?Set(HOUR=12))
    same = n,Answer()
    same = n,SayNumber(${HOUR})
    same = n,Hangup()
```

**Kesalahan umum.** Mengurangi 12 kalau jamnya lebih besar dari 12. Itu benar
untuk 13 sampai 23 dan untuk 12, tapi salah untuk 00.

## Selesai?

Dialplan-nya tidak lagi berulang-ulang. Akun-akunnya masih. Itulah topik
[Bab 11](11-files-and-templates.html).
