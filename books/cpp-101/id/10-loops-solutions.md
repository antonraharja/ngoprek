# 10. Loop — Solusi PR

File solusinya ada di `exercises/10/homework/solutions/`.

## Soal 1 — Tabel perkalian

**Cara memikirkannya.** Tulis dua baris pertama dengan tangan dan lihat
apa yang berubah. Hanya bilangan kedua dan hasilnya. Bilangan kedua itu
adalah variabel loop-nya.

```cpp
constexpr int table = 7;
for (int i = 1; i <= 10; ++i) {
    std::cout << table << " x " << i << " = " << table * i << "\n";
}
```

**Kesalahan umum.**

- `i < 10`, yang berhenti di 63.

## Soal 2 — Meleset satu

**Cara memikirkannya.** Program ini menghitung 0 1 2 3 4. Jumlah
putarannya benar, tetapi nilainya salah. Kedua ujungnya harus bergeser
satu:

```cpp
for (int i = 1; i <= 5; ++i) {
```

**Kesalahan umum.**

- Hanya mengubah awalnya. `i = 1; i < 5` mencetak 1 sampai 4.

## Soal 3 — Tabungan

**Cara memikirkannya.** Kamu tidak tahu jumlah putarannya, jadi pakai
`while`. Kondisinya adalah kebalikan dari tujuannya: lanjutkan *selama*
saldonya masih kurang.

```cpp
double balance = 500'000;
int months = 0;
while (balance < goal) {
    balance += balance * monthly_rate;
    balance += deposit;
    ++months;
}
std::cout << std::format("{} months, balance {:.0f}\n", months, balance);
```

    10 months, balance 2121643

**Kesalahan umum.**

- `while (balance >= goal)`. Kondisi itu salah sejak awal, jadi
  jawabannya 0 bulan.
- Menambahkan setoran lebih dulu. Urutan di soal adalah pertumbuhan,
  lalu setoran.

## Tantangan — Collatz

**Cara memikirkannya.** Lagi-lagi jumlah putarannya tidak diketahui.
Selain bilangannya sendiri, kamu menyimpan dua nilai lagi: penghitung
langkah dan bilangan tertinggi sejauh ini.

```cpp
int steps = 0;
int highest = number;
while (number != 1) {
    std::cout << number << " ";
    if (number % 2 == 0) {
        number /= 2;
    } else {
        number = 3 * number + 1;
    }
    if (number > highest) {
        highest = number;
    }
    ++steps;
}
std::cout << "1\n";
std::cout << steps << " steps, highest " << highest << "\n";
```

Bilangan di bawah 1 tidak pernah mencapai 1, jadi solusinya menolaknya
lebih dulu.

**Kesalahan umum.**

- Dua `if` alih-alih `if` dan `else`. Setelah bilangan genap dibagi dua,
  `if` kedua melihat nilai yang *baru* dan bisa mengubahnya lagi.
- Memulai `highest` dari 0 bekerja di sini, tetapi hanya karena semua
  nilainya positif. Memulai dari nilai pertama selalu bekerja.
