# 06. Angka dan matematika — Solusi PR

File solusinya ada di `exercises/06/homework/solutions/`.

## Soal 1 — Menit

**Cara memikirkannya.** Berapa jam penuh yang muat? Itu `/`. Berapa yang
tersisa? Itu `%`.

```cpp
constexpr int minutes_per_hour = 60;
int total_minutes = 135;

int hours = total_minutes / minutes_per_hour;
int minutes = total_minutes % minutes_per_hour;

std::cout << hours << " h " << minutes << " min\n";
```

Uji juga dengan 59, 60, dan 0. Nilai di tepi batas adalah tempat kesalahan
biasanya muncul.

## Soal 2 — Persen

**Cara memikirkannya.** Telusuri program aslinya. `correct / questions`
adalah 17 / 20, yang dalam bilangan bulat bernilai 0. Lalu 0 * 100 adalah
0.

Kalikan lebih dulu, supaya pembagiannya dikerjakan pada angka yang besar:

```cpp
int percent = correct * 100 / questions;
```

1700 / 20 adalah 85.

**Kesalahan umum.**

- Mengubah `percent` menjadi `double`. Pembagian bilangan bulatnya tetap
  terjadi lebih dulu.

Memakai `static_cast<double>(correct) / questions * 100` juga benar, kalau
kamu ingin ada desimal di hasilnya.

## Soal 3 — Digit terakhir

**Cara memikirkannya.** `code % 10` memberikan digit terakhir.
`code /= 10` membuangnya. Lalu ulangi.

```cpp
int code = 4827;

std::cout << code % 10 << "\n";
code /= 10;
std::cout << code % 10 << "\n";
code /= 10;
std::cout << code % 10 << "\n";
code /= 10;
std::cout << code % 10 << "\n";
return 0;
```

Dua baris yang sama muncul berulang kali. Bab 10 menggantinya dengan loop,
yang juga bisa menangani angka sepanjang apa pun.

## Tantangan — Kembalian

**Cara memikirkannya.** Mulai dari uang kertas terbesar. `/` memberi tahu
berapa lembar yang muat, `%` memberi tahu sisanya. Lanjutkan dengan sisa
itu.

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

Periksa: 50000 + 20000 + 10000 + 5000 + 2000 + 500 = 87500.
