# 19. Operator untuk tipemu sendiri

Kamu bisa menulis `a + b` untuk angka dan string, mencetaknya dengan
`<<`, dan membandingkannya dengan `==`. Tipe buatanmu sendiri juga bisa.

## Operator adalah fungsi

`a + b` untuk tipemu sendiri memanggil fungsi bernama `operator+`.
Definisikan fungsi itu dan operatornya bisa dipakai:

```cpp
struct Point {
    int x = 0;
    int y = 0;

    bool operator==(const Point&) const = default;
};

Point operator+(const Point& a, const Point& b) {
    return {a.x + b.x, a.y + b.y};
}

std::ostream& operator<<(std::ostream& out, const Point& point) {
    return out << "(" << point.x << ", " << point.y << ")";
}
```

```cpp
Point player{2, 3};
Point step{1, 0};

Point target = player + step;
std::cout << player << " + " << step << " = " << target << "\n";
std::cout << std::boolalpha << (target == Point{3, 3}) << "\n";
```

    (2, 3) + (1, 0) = (3, 3)
    true

`operator+` menerima dua titik dan mengembalikan titik baru. Keduanya
tidak diubah.

## Membandingkan

`= default` meminta compiler menuliskan perbandingannya: dua titik sama
kalau semua member-nya sama. `!=` kemudian juga bisa dipakai.

Untuk urutan, ada `operator<=>`, yang dijuluki **spaceship operator**.
Satu baris memberimu keenam perbandingan sekaligus:

```cpp
struct Version {
    int major_number = 0;
    int minor_number = 0;
    int patch = 0;

    auto operator<=>(const Version&) const = default;
};
```

```cpp
std::vector<Version> versions = {{1, 10, 0}, {1, 2, 5}, {1, 2, 0}};
std::ranges::sort(versions);
for (const auto& [a, b, c] : versions) {
    std::cout << a << "." << b << "." << c << "\n";
}
std::cout << std::boolalpha << (versions[0] < versions[1]) << "\n";
```

    1.2.0
    1.2.5
    1.10.0
    true

Operator ini membandingkan member **sesuai urutan penulisannya**.
Perbedaan pertama yang menentukan. Jadi taruh member yang paling penting
di urutan pertama. Operator ini baru ada di C++20 dan membutuhkan
`#include <compare>`.

Dengan adanya urutan, tipemu bisa diurutkan, dan bisa menjadi key sebuah
`std::map` atau elemen sebuah `std::set`.

## Mencetak

`std::cout << point` memanggil `operator<<` dengan dua argumen: output
dan titiknya.

```cpp
std::ostream& operator<<(std::ostream& out, const Point& point) {
    return out << "(" << point.x << ", " << point.y << ")";
}
```

`std::ostream` adalah tipe dari `std::cout`. Parameternya berupa
reference, karena output tidak bisa disalin. Fungsinya mengembalikan
output yang sama, dan itulah yang membuat `std::cout << a << b` bisa
ditulis. Bentuk fungsi ini selalu sama, jadi gunakan sebagai pola.

Karena file juga merupakan output, fungsi yang sama akan menulis titik ke
file di Bab 28.

## Kapan mendefinisikan operator

Hanya kalau semua orang akan menebak dengan benar apa yang dilakukannya.
Menjumlahkan dua jumlah uang itu jelas. Menjumlahkan dua pemain tidak.
Dalam kasus itu, fungsi yang punya nama lebih baik.

::: try-this
Tambahkan `operator-` untuk `Point`, dan cetak jarak dalam x dan y antara
`target` dan `player`.
:::

## PR

::: homework
### Soal 1 — Uang

Buka `exercises/19/homework/01-money.cpp`. Jumlah uang disimpan dalam
sen. Definisikan `+`, `*` dengan bilangan bulat, dan `<<`, sehingga 1250
dicetak sebagai `12.50` dan 305 sebagai `3.05`.

### Soal 2 — Tanggal berurutan

Buka `exercises/19/homework/02-date.cpp`. Definisikan struct `Date` yang
bisa diurutkan, dan cetak tiga tanggal secara berurutan, dalam bentuk
`2026-03-09`.

### Soal 3 — Kotak yang dikunjungi

Buka `exercises/19/homework/03-set-of-points.cpp`. Sebuah robot mulai di
(0, 0) dan mengikuti gerakan: `R`, `L`, `U`, `D`. Berapa banyak kotak
berbeda yang dikunjunginya, termasuk yang pertama?

### Tantangan — Pecahan

Buka `exercises/19/homework/04-fraction.cpp`. Tulis class `Fraction` yang
selalu dalam bentuk paling sederhana: `Fraction(2, 4)` sama dengan
`Fraction(1, 2)`. Definisikan `+`, `*`, `==`, dan `<<`.
`std::gcd(a, b)` dari `<numeric>` memberikan faktor persekutuan terbesar.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](19-operators-solutions.html).
