# 04. Menelusuri program secara manual — Solusi PR

Ini soal-soal di atas kertas, jadi "solusinya" adalah penelusuran yang sudah
selesai beserta keluarannya. Bandingkan tabelmu dengan yang ini. Keluaran yang
salah hampir selalu berasal dari satu baris dengan nilai baru di kolom yang salah,
atau satu putaran perulangan yang terlewat.

## Soal 1 — Jumlah hitungan mundur

**Soal.** Telusuri perulangan yang menghitung mundur dan tuliskan nilai yang
dicetak.

**Cara berpikir.** `i` mulai dari 5 dan turun 1 setiap putaran sampai 1, sambil
menambahkan `i` saat itu ke `s`. Saat `i` mencapai 0, `i > 0` bernilai salah dan
perulangan berhenti.

**Penelusuran.**

| Putaran (`i`) | s sebelum | s sesudah |
|---------------|-----------|-----------|
| 5             | 0         | 5         |
| 4             | 5         | 9         |
| 3             | 9         | 12        |
| 2             | 12        | 14        |
| 1             | 14        | 15        |

**Keluaran:** `15`. (Itu hanyalah 5 + 4 + 3 + 2 + 1.)

## Soal 2 — Membangun string

**Soal.** Telusuri string yang disambung tiga kali.

**Cara berpikir.** `out` awalnya kosong (`""`). Setiap putaran menempelkan `"ha"`
di akhir isi `out`.

**Penelusuran.**

| Putaran (`i`) | out sebelum | out sesudah |
|---------------|-------------|-------------|
| 0             | `""`        | `ha`        |
| 1             | `ha`        | `haha`      |
| 2             | `haha`      | `hahaha`    |

**Keluaran:** `hahaha`.

**Kesalahan umum.** Menulis `ha ha ha` dengan spasi. Programnya tidak memberi spasi:
`+` menyambung potongan-potongan itu tanpa apa pun di antaranya.

## Soal 3 — Pertukaran

**Soal.** Telusuri pertukaran tiga baris dan tuliskan keluaran akhirnya.

**Cara berpikir.** `temp` menyimpan salinan `a` supaya nilai lamanya tidak hilang
ketika `a` ditimpa di baris berikutnya.

**Penelusuran.**

| Baris         | a | b | temp |
|---------------|---|---|------|
| `a := 2`      | 2 |   |      |
| `b := 7`      | 2 | 7 |      |
| `temp := a`   | 2 | 7 | 2    |
| `a = b`       | 7 | 7 | 2    |
| `b = temp`    | 7 | 2 | 2    |

**Keluaran:** `7 2` (dua nilai dicetak dengan spasi di antaranya).

**Tugas `temp`.** Ia adalah tempat penyimpanan sementara. Tanpanya, `a = b` menimpa
`a` sebelum nilai lama `a` sampai ke `b`, sehingga keduanya menjadi 7.

## Tantangan — Temukan kejutannya

**Soal.** Telusuri program diskon.

**Cara berpikir.** `final` dihitung pada barisnya sendiri, memakai nilai `discount`
*pada saat itu* (20). Mengubah `discount` setelahnya tidak menghitung ulang `final`.

**Penelusuran.**

| Baris                       | price | discount | final |
|-----------------------------|-------|----------|-------|
| `price := 100`              | 100   |          |       |
| `discount := 20`            | 100   | 20       |       |
| `final := price - discount` | 100   | 20       | 80    |
| `discount = 50`             | 100   | 50       | 80    |

**Keluaran:** `80`.

**Mengapa.** `final` diisi sekali, ketika `discount` bernilai 20, sehingga menjadi 80
dan tetap begitu. `discount = 50` hanya mengubah `discount`. Variabel tidak mengingat
rumus yang membuatnya, hanya nilainya. Ini jebakan yang sama dengan contoh di awal
bab, dalam bentuk baru.

## Selesai?

Sekarang kamu bisa membaca program dan mengatakan apa yang akan dilakukannya sebelum
menjalankannya. Bab berikutnya, **Penamaan dan dekomposisi**, membahas separuh
lainnya dari membaca dengan baik: nama yang jelas, dan memecah pekerjaan besar
menjadi pekerjaan kecil, sehingga penelusuran mudah sejak awal.
