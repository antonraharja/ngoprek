# 04. Menelusuri program secara manual — Solusi PR

Ini soal-soal di atas kertas, jadi "solusinya" adalah penelusuran yang sudah
selesai beserta outputnya. Bandingkan tabelmu dengan yang ini. Output yang
salah hampir selalu berasal dari satu baris dengan nilai baru di kolom yang salah,
atau satu putaran loop yang terlewat.

## Soal 1 — Jumlah hitungan mundur

**Soal.** Telusuri loop yang menghitung mundur dan tuliskan nilai yang
dicetak.

**Cara berpikir.** `i` mulai dari 5 dan turun 1 setiap putaran sampai 1, sambil
menambahkan `i` saat itu ke `s`. Saat `i` mencapai 0, `i > 0` bernilai salah dan
loop berhenti.

**Penelusuran.**

| Putaran (`i`) | s sebelum | s sesudah |
|---------------|-----------|-----------|
| 5             | 0         | 5         |
| 4             | 5         | 9         |
| 3             | 9         | 12        |
| 2             | 12        | 14        |
| 1             | 14        | 15        |

**Output:** `15`. (Itu hanyalah 5 + 4 + 3 + 2 + 1.)

## Soal 2 — Mencetak di dalam loop

**Soal.** Telusuri loop yang mencetak `ha` tiga kali.

**Cara berpikir.** Tidak ada yang dicetak sebelum loop. Setiap putaran mencetak
`ha` tepat setelah apa pun yang sudah ada di baris itu. Setelah loop,
`printf("\n")` mengakhiri barisnya.

**Penelusuran.**

| Putaran (`i`) | sudah tercetak |
|---------------|----------------|
| 0             | `ha`           |
| 1             | `haha`         |
| 2             | `hahaha`       |

Setelah putaran 2, `i++` membuat `i` bernilai 3, `i < 3` bernilai salah, dan loop
berhenti. `printf("\n")` terakhir lalu mengakhiri baris.

**Output:** `hahaha`.

**Kesalahan umum.**

- Menulis `ha ha ha` dengan spasi. Programnya tidak mencetak spasi: `printf` hanya
  mencetak apa yang ada di antara tanda kutip.
- Menulis `ha` di tiga baris terpisah. Tidak ada `\n` di dalam loop, jadi ketiganya
  tercetak di baris yang sama.

## Soal 3 — Pertukaran

**Soal.** Telusuri pertukaran tiga baris dan tuliskan output akhirnya.

**Cara berpikir.** `temp` menyimpan salinan `a` supaya nilai lamanya tidak hilang
ketika `a` ditimpa di baris berikutnya.

**Penelusuran.**

| Baris             | a | b | temp |
|-------------------|---|---|------|
| `int a = 2;`      | 2 |   |      |
| `int b = 7;`      | 2 | 7 |      |
| `int temp = a;`   | 2 | 7 | 2    |
| `a = b;`          | 7 | 7 | 2    |
| `b = temp;`       | 7 | 2 | 2    |

**Output:** `7 2` (`%d` pertama menjadi `a`, yang kedua menjadi `b`, dengan spasi
dari teks di antara keduanya).

**Tugas `temp`.** Ia adalah tempat penyimpanan sementara. Tanpanya, `a = b` menimpa
`a` sebelum nilai lama `a` sampai ke `b`, sehingga keduanya menjadi 7.

## Tantangan — Temukan kejutannya

**Soal.** Telusuri program diskon.

**Cara berpikir.** `final` dihitung pada barisnya sendiri, memakai nilai `discount`
*pada saat itu* (20). Mengubah `discount` setelahnya tidak menghitung ulang `final`.

**Penelusuran.**

| Baris                           | price | discount | final |
|---------------------------------|-------|----------|-------|
| `int price = 100;`              | 100   |          |       |
| `int discount = 20;`            | 100   | 20       |       |
| `int final = price - discount;` | 100   | 20       | 80    |
| `discount = 50;`                | 100   | 50       | 80    |

**Output:** `80`.

**Mengapa.** `final` diisi sekali, ketika `discount` bernilai 20, sehingga menjadi 80
dan tetap begitu. `discount = 50;` hanya mengubah `discount`. Variabel tidak mengingat
rumus yang membuatnya, hanya nilainya. Ini jebakan yang sama dengan contoh di awal
bab, dalam bentuk baru.

## Selesai?

Sekarang kamu bisa membaca program dan mengatakan apa yang akan dilakukannya sebelum
menjalankannya. Bab berikutnya, **Penamaan dan dekomposisi**, membahas separuh
lainnya dari membaca dengan baik: nama yang jelas, dan memecah pekerjaan besar
menjadi pekerjaan kecil, sehingga penelusuran mudah sejak awal.
