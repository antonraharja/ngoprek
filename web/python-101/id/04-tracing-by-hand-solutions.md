# 04. Menelusuri program secara manual — Solusi pekerjaan rumah

Ini adalah soal-soal di atas kertas, jadi "solusi"-nya adalah penelusuran yang
sudah selesai dan keluarannya. Bandingkan tabelmu dengan yang ini. Keluaran yang
salah hampir selalu berasal dari satu baris dengan nilai baru di kolom yang salah,
atau satu putaran loop yang terlewat.

## Soal 1 — Jumlah hitungan mundur

**Soal.** Telusuri loop yang menghitung mundur dan tuliskan nilai yang dicetak.

**Cara berpikir.** `i` dimulai dari 5 dan turun 1 setiap putaran
sampai 1, dan setiap putaran menambahkan `i` saat itu ke `s`.

**Penelusuran.**

| Putaran (`i`) | s sebelum | s sesudah |
|---------------|-----------|-----------|
| 5             | 0         | 5         |
| 4             | 5         | 9         |
| 3             | 9         | 12        |
| 2             | 12        | 14        |
| 1             | 14        | 15        |

Output:

```text
15
```

Itu hanyalah 5 + 4 + 3 + 2 + 1.

**Kesalahan umum.**

- Berhenti di 0, atau menambahkan 0 sebagai putaran keenam.
  `range(5, 0, -1)` berhenti *sebelum* 0, jadi di putaran terakhir `i`
  bernilai 1. Menambahkan 0 tidak mengubah apa-apa di sini, tapi di loop
  lain putaran tambahan itu adalah bug sungguhan.
- Mulai dari 4. Angka pertama di `range` ikut dihitung: di putaran
  pertama `i` bernilai 5.

## Soal 2 — Membangun string

**Soal.** Telusuri string yang digabungkan tiga kali.

**Cara berpikir.** `out` dimulai kosong (`""`). Setiap putaran menempelkan
`"ha"` ke akhir isi `out`.

**Penelusuran.**

| Putaran (`i`) | out sebelum | out sesudah |
|---------------|-------------|-------------|
| 0             | `""`        | `ha`        |
| 1             | `ha`        | `haha`      |
| 2             | `haha`      | `hahaha`    |

Output:

```text
hahaha
```

**Kesalahan umum.**

- Menulis `ha ha ha` dengan spasi. Programnya tidak menambahkan spasi
  — `+` menggabungkan potongan-potongan tanpa apa pun di antaranya.
- Menulis `hahahaha` (empat kali). `range(3)` memberi tiga putaran: 0, 1
  dan 2.

## Soal 3 — Pertukaran

**Soal.** Telusuri pertukaran tiga baris dan tuliskan keluaran akhirnya.

**Cara berpikir.** `temp` menyimpan salinan `a` sehingga nilai lamanya tidak
hilang saat `a` ditimpa di baris berikutnya.

**Penelusuran.**

| Baris         | a | b | temp |
|---------------|---|---|------|
| `a = 2`       | 2 |   |      |
| `b = 7`       | 2 | 7 |      |
| `temp = a`    | 2 | 7 | 2    |
| `a = b`       | 7 | 7 | 2    |
| `b = temp`    | 7 | 2 | 2    |

Output:

```text
7 2
```

`print(a, b)` menaruh spasi di antara kedua nilai.

**Apa yang dilakukan `temp`.** Ia adalah tempat penyimpanan sementara. Tanpanya, `a = b`
menimpa `a` sebelum nilai lama `a` sampai ke `b`, sehingga keduanya berakhir sebagai 7.

**Kesalahan umum.**

- Mengerjakan baris dengan urutan yang salah, misalnya `a = b` sebelum
  `temp = a`. Maka `temp` menyalin `a` yang baru (7), angka 2 hilang, dan
  keluarannya `7 7`.
- Menjawab `2 7`. Pertukaran itu memang mengubah kedua nilai: baca dua
  baris terakhir tabelnya.

## Tantangan — Temukan kejutannya

**Soal.** Telusuri program diskon, di mana `price` dan `discount`
masing-masing berubah lebih dari sekali.

**Cara berpikir.** Setiap baris memakai nilai yang dipegang nama-nama itu
*pada saat itu*, yaitu nilai terakhir yang tertulis di kolomnya.
`price = price - discount` membaca `price` saat ini, mengurangkan, lalu
menulis hasilnya kembali ke `price`.

**Penelusuran.**

| Baris                        | price | discount |
|------------------------------|-------|----------|
| `price = 100`                | 100   |          |
| `discount = 20`              | 100   | 20       |
| `price = price - discount`   | 80    | 20       |
| `discount = discount + 10`   | 80    | 30       |
| `price = price - discount`   | 50    | 30       |

Output:

```text
50
```

**Mengapa.** Pengurangan kedua memakai 30, karena `discount` sudah
menjadi 30 di baris sebelumnya. Pengurangan itu juga dimulai dari 80,
bukan 100, karena pengurangan pertama sudah mengubah `price`.

**Kesalahan umum.**

- Menjawab 70: mengurangkan 30 dari 100, lupa bahwa `price` sudah
  turun menjadi 80.
- Menjawab 60: mengurangkan 20 dua kali, lupa bahwa `discount` sudah
  berubah menjadi 30.

## Selesai?

Sekarang kamu bisa membaca program dan mengatakan apa yang akan dilakukannya
sebelum menjalankannya. Bab berikutnya — **Penamaan dan dekomposisi** — membahas
separuh lainnya dari membaca dengan baik: nama-nama yang jelas, dan memecah
pekerjaan besar menjadi pekerjaan kecil, sehingga penelusurannya mudah sejak awal.
