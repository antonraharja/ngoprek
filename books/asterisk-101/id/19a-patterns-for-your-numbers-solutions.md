# 19a. Pattern untuk nomormu sendiri — Solusi PR

Coba dulu setiap soal sendiri. Pemeriksaannya tidak membutuhkan telepon maupun
provider, jadi ulangi setelah setiap perubahan.

## Soal 1 — Negara lain

**Soal.** Tulis pattern untuk sistem penomoran dengan panjang tetap.

**Cara berpikir.** Tulis setiap nomor dengan 9 di depannya dan ganti digit yang bebas.
Lalu tentukan urutannya: nomor bebas pulsa dan nomor mahal bentuknya sama dengan nomor
nasional, jadi keduanya di depan.

**Solusi yang dikerjakan.**

```ini
[na-emergency]
exten = 911,1,NoOp(emergency)
exten = 9911,1,Goto(911,1)

[na-blocked]
exten = _91900NXXXXXX,1,NoOp(blocked)

[na-toll-free]
exten = _91800NXXXXXX,1,NoOp(toll-free)
exten = _91888NXXXXXX,1,NoOp(toll-free)

[na-national]
exten = _91NXXNXXXXXX,1,NoOp(national)

[na-international]
exten = _9011ZXXXXX.,1,NoOp(international)
```

Include-nya di `[na-office]` mengikuti urutan yang sama, dengan `na-refused` di akhir.
Pemeriksaannya berkata `0 wrong`.

**Kesalahan umum.** Meletakkan `na-national` di atas `na-blocked`. Setiap nomor
nasional berfungsi, dan setiap nomor mahal juga. Hanya baris dengan 919005550123 yang
menemukannya.

## Soal 2 — Baca pattern-nya

**Soal.** Temukan kesalahan di empat pattern.

**Cara berpikir.** Coba satu nomor yang seharusnya cocok dan satu yang seharusnya
tidak.

**Solusi yang dikerjakan.**

1. Menerima semua yang dimulai dengan 9 dan punya sedikitnya tiga digit, termasuk nomor
   internasional.
2. `!` menerima sisa apa pun. Nomor dengan 8, 9 atau 20 digit juga cocok.
3. Garis bawahnya tidak ada. Tanpa itu, ini bukan pattern melainkan extension bernama
   `908XXXXXXXX`, yang tidak bisa dihubungi siapa pun.
4. `_900.` berawalan sama dengan `_900ZXXXXX.`, tapi lebih lebar. Masalah utamanya
   adalah alasannya: PIN yang diketahui semua orang di toko bukan perlindungan. Yang
   tidak membutuhkan suatu jenis nomor sebaiknya tidak mendapat context-nya.

**Kesalahan umum.** Melewatkan nomor 3. `dialplan show` menampilkannya tanpa keluhan
apa pun.

## Tantangan — Periksa rencana yang sebenarnya

**Soal.** Uji context dari Bab 19 dengan daftarmu sendiri.

**Cara berpikir.** Telusuri tabel di "Siapa boleh menghubungi apa" kolom demi kolom,
dan tulis satu baris untuk setiap izin **dan** untuk setiap izin yang tidak ada.

**Solusi yang dikerjakan.** Salah satu daftar yang mungkin adalah
`exercises/19/homework/solutions/19a-02-office-plan.txt`. Pemeriksaannya menemukan satu baris:

    WRONG  store 9200000012345678: expected invalid, found out-local
    1 wrong

Inilah titik di `_9NXXXXX.`. Untuk memperbaikinya, ganti baris di `[out-local]` dengan
dua baris yang panjangnya tetap.

**Kesalahan umum.** Hanya menulis nomor yang seharusnya berfungsi. Daftar seperti itu
juga memberi `0 wrong` untuk `[wide-open]`.

## Selesai?

Kamu tahu nomor mana yang keluar dari kantor. Siapa yang boleh menghubunginya,
seberapa sering, dan lewat provider mana adalah isi dari
[19b](19b-limits-and-second-provider.html).
