# 06. Angka dan matematika

C++ menghitung dengan operator yang biasa, tetapi pembagian dan ukuran
angka punya aturan yang perlu kamu ketahui.

## Operator

```cpp
std::cout << 7 + 2 << "\n";
std::cout << 7 - 2 << "\n";
std::cout << 7 * 2 << "\n";
std::cout << 7 / 2 << "\n";
std::cout << 7 % 2 << "\n";
std::cout << 7.0 / 2 << "\n";
std::cout << 2 + 3 * 4 << "\n";
std::cout << (2 + 3) * 4 << "\n";
```

Output:

    9
    5
    14
    3
    1
    3.5
    14
    20

- `*` adalah perkalian dan `/` adalah pembagian.
- `%` adalah **sisa bagi** dari pembagian bilangan bulat, juga disebut
  *modulo*. 7 dibagi 2 adalah 3, sisa 1.
- `*`, `/`, dan `%` dikerjakan sebelum `+` dan `-`. Pakai tanda kurung
  kalau urutannya tidak jelas.

## Pembagian bilangan bulat

Baris keempat mencetak `3`, bukan `3.5`. Kalau kedua sisinya bilangan
bulat, hasilnya bilangan bulat dan sisanya dibuang. Kalau salah satu
sisinya `double`, hasilnya `double`.

Ini bug angka yang paling umum di C++. Dari `exercises/06/02-average.cpp`:

```cpp
int total = 250;
int count = 3;

double wrong = total / count;
double right = static_cast<double>(total) / count;
```

    wrong: 83
    right: 83.3333

`wrong` adalah `double`, tetapi itu tidak membantu. `total / count`
dihitung lebih dulu, dengan dua `int`, dan kerusakannya sudah terjadi
sebelum hasilnya disimpan.

`static_cast<double>(total)` membuat `double` dengan nilai `total`.
Pembagiannya lalu mempertahankan desimalnya. `static_cast<int>(x)` bekerja
ke arah sebaliknya dan memotong desimalnya.

## Kegunaan %

- `n % 2` bernilai 0 untuk bilangan genap.
- `n % 10` adalah digit terakhir, dan `n / 10` membuang digit terakhir.
- `seconds / 60` dan `seconds % 60` memecah detik menjadi menit dan detik
  yang tersisa.

## Bentuk singkat

| Singkat | Panjang |
|---|---|
| `score += 10;` | `score = score + 10;` |
| `score -= 10;` | `score = score - 10;` |
| `score *= 2;` | `score = score * 2;` |
| `++score;` | `score = score + 1;` |
| `--score;` | `score = score - 1;` |

`/=` dan `%=` juga ada.

## Fungsi matematika

`<cmath>` punya fungsi-fungsi kalkulator ilmiah, dan `<numbers>` punya
konstanta seperti pi:

```cpp
double radius = 2.5;
std::cout << "area: " << std::numbers::pi * std::pow(radius, 2) << "\n";
std::cout << "sqrt: " << std::sqrt(2.0) << "\n";
std::cout << "round: " << std::round(2.6) << "\n";
std::cout << "floor: " << std::floor(2.6) << "\n";
std::cout << "abs: " << std::abs(-7) << "\n";
```

    area: 19.635
    sqrt: 1.41421
    round: 3
    floor: 2
    abs: 7

C++ tidak punya operator pangkat. `x ^ 2` bisa di-compile untuk bilangan
bulat, tetapi melakukan hal lain yang tidak berhubungan pada bit angka
itu. Tulis `x * x` atau `std::pow(x, 2)`.

## Batas

```cpp
std::cout << "largest int: " << std::numeric_limits<int>::max() << "\n";

std::int64_t people = 8'000'000'000;
std::cout << "people: " << people << "\n";

double sum = 0.1 + 0.2;
std::cout << std::boolalpha << "0.1 + 0.2 == 0.3: " << (sum == 0.3) << "\n";
```

    largest int: 2147483647
    people: 8000000000
    0.1 + 0.2 == 0.3: false

**`int` punya nilai terbesar**, sekitar 2,1 miliar di sistem yang dipakai
buku ini. Melewatinya disebut **overflow**. Untuk `int` itu undefined
behaviour, jadi hasilnya tidak bisa dipercaya. Untuk angka yang lebih
besar pakai `std::int64_t` dari `<cstdint>`, yang mencapai sekitar 9
kuintiliun (angka 9 diikuti 18 nol). Tanda `'` di `8'000'000'000` hanya
membantu pembaca.

**`double` tidak persis.** Tipe ini punya sekitar 16 digit penting dan
tidak bisa menyimpan 0.1 dengan persis, sama seperti kamu tidak bisa
menulis 1/3 dengan persis dalam desimal. Jadi `0.1 + 0.2` tidak persis
`0.3`. Ada dua kebiasaan yang mengikutinya:

- Jangan membandingkan `double` dengan `==`.
- Simpan uang sebagai bilangan bulat dari satuan terkecilnya, seperti
  rupiah atau sen.

::: try-this
Taruh `2147483647 + 1` di sebuah pernyataan `std::cout` dan compile.
Compiler bisa melihat overflow ini dan memberimu warning. Kebanyakan
overflow terjadi pada nilai yang tidak bisa dilihatnya.
:::

## PR

::: homework
### Soal 1 — Menit

Buka `exercises/06/homework/01-minutes.cpp`. Ubah 135 menit menjadi
`2 h 15 min`. Programnya harus benar untuk jumlah menit berapa pun.

### Soal 2 — Persen

Buka `exercises/06/homework/02-percent.cpp`. 17 jawaban benar dari 20
seharusnya 85%, tetapi programnya mencetak 0%. Jelaskan sebabnya dan
perbaiki.

### Soal 3 — Digit terakhir

Buka `exercises/06/homework/03-last-digits.cpp`. Cetak digit-digit dari
4827 di baris terpisah, dimulai dari yang terakhir: 7, 2, 8, 4.

### Tantangan — Kembalian

Buka `exercises/06/homework/04-change.cpp`. Seorang pelanggan mendapat
kembalian 87500. Cetak berapa lembar atau keping dari setiap uang kertas
dan koin yang harus diberikan, dengan jumlah sesedikit mungkin.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](06-numbers-and-math-solutions.html).
