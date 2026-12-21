# 06. Angka dan matematika — Solusi PR

File solusinya ada di `exercises/06/homework/solutions/`.

## Soal 1 — Menit

**Cara memikirkannya.** Berapa jam penuh yang muat? Itu `/`. Berapa yang
tersisa? Itu `%`.

135 menit adalah 2 kelompok berisi 60 (120 menit), dengan sisa 15. Kedua
angka itu tepat `135 / 60` dan `135 % 60`. Setiap kali kamu memecah
sebuah jumlah menjadi satuan besar dan sisanya, pasangan operator inilah
yang melakukannya.

```cpp
constexpr int minutes_per_hour = 60;
int total_minutes = 135;

int hours = total_minutes / minutes_per_hour;
int minutes = total_minutes % minutes_per_hour;

std::cout << hours << " h " << minutes << " min\n";
```

Angka 60 punya nama, `minutes_per_hour`, jadi kedua perhitungan itu
menjelaskan dirinya sendiri.

Uji juga dengan 59, 60, dan 0. Nilai di tepi batas adalah tempat kesalahan
biasanya muncul. Hitung apa yang seharusnya dicetak program sebelum kamu
menjalankannya:

| `total_minutes` | `/ 60` | `% 60` | Dicetak |
|---|---|---|---|
| 135 | 2 | 15 | `2 h 15 min` |
| 59 | 0 | 59 | `0 h 59 min` |
| 60 | 1 | 0 | `1 h 0 min` |
| 0 | 0 | 0 | `0 h 0 min` |

Yang menarik adalah 60. Itu tepat satu jam, dan sisanya 0, bukan 60.
Kalau kamu mendapat `0 h 60 min`, perhitungannya salah.

**Kesalahan umum.**

- `total_minutes / 60.0`. Itu pembagian `double` dan menghasilkan 2.25,
  yang bukan "2 jam 15 menit" tetapi "dua seperempat jam".
- Mengurangi secara manual: `minutes = total_minutes - 120`. Ini hanya
  benar untuk 135.

## Soal 2 — Persen

**Cara memikirkannya.** Telusuri program aslinya. `correct / questions`
adalah 17 / 20, yang dalam bilangan bulat bernilai 0. Lalu 0 * 100 adalah
0.

| Langkah | Nilai |
|---|---|
| `correct / questions` | 17 / 20 = 0, sisanya dibuang |
| `0 * 100` | 0 |

Operator dikerjakan dari kiri ke kanan, jadi pembagiannya terjadi lebih
dulu, saat angkanya masih lebih kecil dari angka pembaginya. Kalikan
lebih dulu, supaya pembagiannya dikerjakan pada angka yang besar:

```cpp
int percent = correct * 100 / questions;
```

1700 / 20 adalah 85.

| Langkah | Nilai |
|---|---|
| `correct * 100` | 1700 |
| `1700 / questions` | 85 |

Ini berhasil karena 1700 habis dibagi 20. Dengan 17 dari 30, jawaban
tepatnya 56.67, dan versi `int` mencetak 56: desimalnya tetap dipotong,
tetapi di akhir, tempat desimal itu paling sedikit berpengaruh.

**Percobaan yang salah.** Perbaikan yang terpikir pertama adalah
menjadikan hasilnya `double`. Dari `exercises/06/13-percent-double.cpp`:

```cpp
double percent = correct / questions * 100;
```

Output:

    0%

Tetap 0. Sisi kanan dihitung dengan dua `int`, seperti sebelumnya, dan
hanya hasil akhirnya, 0, yang dikonversi menjadi `double`. Ini jebakan
yang sama dengan `wrong` di contoh rata-rata di bab ini.

**Kesalahan umum.**

- Mengubah `percent` menjadi `double`. Pembagian bilangan bulatnya tetap
  terjadi lebih dulu.
- `correct * (100 / questions)`. Tanda kurungnya memaksa `100 / 20`
  dikerjakan dulu, yaitu 5, dan 17 * 5 adalah 85. Kelihatannya benar,
  tetapi hanya karena 100 habis dibagi 20. Dengan 30 soal, `100 / 30`
  adalah 3, dan hasilnya 51, bukan 56.

Memakai `static_cast<double>(correct) / questions * 100` juga benar, kalau
kamu ingin ada desimal di hasilnya.

## Soal 3 — Digit terakhir

**Cara memikirkannya.** `code % 10` memberikan digit terakhir.
`code /= 10` membuangnya. Lalu ulangi.

Membagi dengan 10 menggeser setiap digit satu tempat ke kanan, dan digit
terakhir jatuh. Sisa bagi dari pembagian itu tepat digit yang jatuh
tadi. Telusuri:

| Langkah | `code` | `code % 10` yang dicetak |
|---|---|---|
| awal | 4827 | 7 |
| `code /= 10` | 482 | 2 |
| `code /= 10` | 48 | 8 |
| `code /= 10` | 4 | 4 |

```cpp
int code = 4827;

std::cout << code % 10 << "\n";
code /= 10;
std::cout << code % 10 << "\n";
code /= 10;
std::cout << code % 10 << "\n";
code /= 10;
std::cout << code % 10 << "\n";
```

Dua baris yang sama muncul berulang kali. Bab 10 memperkenalkan loop,
yang mengulang baris seperti ini, dan Bab 12 memakai loop untuk memecah
angka sepanjang apa pun digit demi digit.

**Kesalahan umum.**

- `code / 10` tanpa `=`. Ini menghitung angka yang lebih pendek lalu
  membuangnya, jadi `code` tetap 4827 dan setiap baris mencetak 7.
- `code % 100` untuk digit kedua. Itu menghasilkan 27, dua digit
  terakhir sekaligus. Membagi dulu, lalu mengambil `% 10`, memberi satu
  digit setiap kali.

## Tantangan — Kembalian

**Cara memikirkannya.** Mulai dari uang kertas terbesar. `/` memberi tahu
berapa lembar yang muat, `%` memberi tahu sisanya. Lanjutkan dengan sisa
itu.

Inilah yang dilakukan kasir: berikan sebanyak mungkin uang kertas
terbesar, lalu lanjutkan dengan yang masih harus dibayar. Untuk uang
rupiah di soal ini, cara itu selalu menghasilkan jumlah lembar dan keping
paling sedikit. (Cara ini tidak berhasil untuk setiap kumpulan nilai.
Dengan koin 1, 3, dan 4, jumlah 6 akan menjadi 4 + 1 + 1, padahal
3 + 3 memakai satu koin lebih sedikit.)

```cpp
int change = 87500;

std::cout << "50000: " << change / 50000 << "\n";
change %= 50000;
std::cout << "20000: " << change / 20000 << "\n";
```

Sisa file-nya mengulang langkah yang sama untuk setiap nilai uang. Output:

    50000: 1
    20000: 1
    10000: 1
    5000: 1
    2000: 1
    1000: 0
    500: 1

Telusuri sisanya setelah setiap uang kertas:

| Uang | `change / note` | `change` setelah `%=` |
|---|---|---|
| 50000 | 1 | 37500 |
| 20000 | 1 | 17500 |
| 10000 | 1 | 7500 |
| 5000 | 1 | 2500 |
| 2000 | 1 | 500 |
| 1000 | 0 | 500 |
| 500 | 1 | 0 |

Periksa: 50000 + 20000 + 10000 + 5000 + 2000 + 500 = 87500.

**Percobaan yang salah.** Membagi jumlah aslinya dengan setiap uang
kertas, tanpa menyimpan sisanya. Dari
`exercises/06/14-change-no-remainder.cpp`:

```cpp
std::cout << "50000: " << change / 50000 << "\n";
std::cout << "20000: " << change / 20000 << "\n";
std::cout << "10000: " << change / 10000 << "\n";
```

Output:

    50000: 1
    20000: 4
    10000: 8

Setiap baris menjawab "berapa lembar uang ini yang muat di 87500?", dan
itu pertanyaan yang berbeda. Pelanggannya akan mendapat 1 + 4 + 8
lembar senilai 50000 + 80000 + 80000 = 210000, jauh lebih banyak dari
87500. `%=` setelah setiap baris itulah
yang membuat baris berikutnya bekerja dengan jumlah yang masih harus
dibayar.

**Kesalahan umum.**

- Lupa `%=` setelah salah satu baris. Baris berikutnya lalu menghitung
  uang kertas untuk uang yang sudah dibayarkan.
- Mulai dari uang terkecil. 87500 / 500 adalah 175 koin, dan tidak ada
  yang tersisa untuk uang kertas yang lebih besar.
