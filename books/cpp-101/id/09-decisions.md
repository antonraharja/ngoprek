# 09. Keputusan

Program menjadi menarik ketika ia melakukan hal yang berbeda dalam
situasi yang berbeda. Untuk itulah `if` ada.

## if, else if, else

```cpp
if (age < 0) {
    std::cout << "That is not an age.\n";
} else if (age < 12) {
    std::cout << "Child ticket: 20000\n";
} else {
    std::cout << "Adult ticket: 40000\n";
}
```

    Age: 9
    Child ticket: 20000

Kondisinya diperiksa dari atas ke bawah. Kondisi pertama yang benar
menang, bloknya dijalankan, dan sisanya dilewati. `else` menangkap semua
yang tersisa. Bagian `else if` boleh sebanyak yang kamu mau, dan `else`
boleh tidak ada.

Karena urutannya berpengaruh, `age < 12` tidak perlu menyebut "dan tidak
di bawah 0". Kasus itu sudah ditangani sebelumnya.

Selalu tulis kurung kurawalnya, bahkan untuk satu pernyataan saja. Tanpa
kurung kurawal, hanya pernyataan pertama yang menjadi bagian dari `if`,
apa pun kesan yang diberikan indentasinya.

## Membandingkan

| Operator | Arti |
|---|---|
| `==` | sama dengan |
| `!=` | tidak sama dengan |
| `<` `>` | kurang dari, lebih dari |
| `<=` `>=` | paling banyak, paling sedikit |

Perbandingan menghasilkan `bool`. Operator ini juga bekerja pada string:
`"apple" < "banana"` membandingkan menurut urutan kamus kalau setidaknya
salah satu sisinya `std::string`. Semua huruf besar berada sebelum
huruf kecil.

Satu `=` adalah pengisian nilai, dua adalah perbandingan. Kode yang
tertukar tetap bisa di-compile. Dari
`exercises/09/05-single-equals.cpp`:

    exercises/09/05-single-equals.cpp: In function ‘int main()’:
    exercises/09/05-single-equals.cpp:11:15: warning: suggest parentheses around assignment used as truth value [-Wparentheses]
       11 |     if (score = 10) {
          |         ~~~~~~^~~~

Program itu mencetak `You win with 10` padahal skornya 0: ia menyimpan
10 ke `score`, dan angka apa pun selain 0 dianggap benar. Warning itu
satu-satunya tanda, dan kamu hanya mendapatkannya dengan `-Wall`.

## Menggabung kondisi

```cpp
int age = 15;
bool with_parent = true;
bool banned = false;

bool old_enough = age >= 18 || (age >= 13 && with_parent);

if (old_enough && !banned) {
```

| Operator | Nama | Benar kalau |
|---|---|---|
| `a && b` | dan | keduanya benar |
| `a \|\| b` | atau | setidaknya satu benar |
| `!a` | bukan | `a` salah |

- `&&` dikerjakan sebelum `||`. Tetap tambahkan tanda kurung saat kamu
  mencampur keduanya.
- Sisi kanan dilewati kalau sisi kiri sudah menentukan hasilnya. Jadi
  `count != 0 && total / count > 5` tidak pernah membagi dengan nol.
- Rentang membutuhkan dua perbandingan. `0 <= x <= 10` bisa di-compile
  tetapi tidak melakukan apa yang tertulis. Tulis `0 <= x && x <= 10`.

Memberi nama pada kondisi yang panjang, seperti `old_enough`, membuat
`if` terbaca seperti kalimat.

## Variabel di dalam if

Variabel bisa dibuat di dalam `if` itu sendiri. Variabel itu hanya ada
di dalam `if` dan `else`-nya:

```cpp
if (auto at = email.find('@'); at != std::string::npos) {
    std::cout << "user: " << email.substr(0, at) << "\n";
} else {
    std::cout << "there is no @ in it\n";
}
```

    Email: budi.example.com
    there is no @ in it

Inilah pemeriksaan `npos` yang dijanjikan Bab 7.

## switch

Saat satu nilai dibandingkan dengan daftar nilai yang tetap, `switch`
lebih mudah dibaca daripada banyak `else if`:

```cpp
// Chapter 09 example: choosing between fixed values with switch.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o switch exercises/09/03-switch.cpp
// Run:     ./switch

#include <iostream>

int main() {
    char key = ' ';
    std::cout << "Move (w/a/s/d): ";
    std::cin >> key;

    switch (key) {
    case 'w':
        std::cout << "up\n";
        break;
    case 's':
        std::cout << "down\n";
        break;
    case 'a':
    case 'd':
        std::cout << "sideways\n";
        break;
    default:
        std::cout << "unknown key\n";
        break;
    }
```

- Setiap `case` adalah satu nilai. `default` dijalankan kalau tidak ada
  yang cocok.
- `break` keluar dari `switch`. Tanpa itu, program lanjut ke case
  berikutnya. Di sini hal itu sengaja dipakai: `'a'` tidak punya kode
  sendiri dan berbagi kode dengan `'d'`.
- `switch` bekerja dengan bilangan bulat, `char`, dan enum (Bab 17),
  tidak dengan string.

## Operator kondisional

Untuk memilih antara dua nilai, ada bentuk pendeknya:

```cpp
std::string label = score >= 50 ? "pass" : "fail";
```

Bacalah sebagai "kalau skornya paling sedikit 50 maka pass, kalau tidak
fail". Pakai hanya untuk pilihan yang kecil.

::: try-this
Tambahkan tiket lansia ke `exercises/09/01-ticket.cpp`: 30000 mulai umur
60. Di mana `else if` yang baru harus diletakkan? Uji 11, 12, 59, dan
60.
:::

## PR

::: homework
### Soal 1 — Nilai huruf

Buka `exercises/09/homework/01-grade.cpp`. Ubah skor menjadi huruf: 90
ke atas adalah A, 80 ke atas adalah B, 70 ke atas adalah C, sisanya D.
Skor di bawah 0 atau di atas 100 tidak valid.

### Soal 2 — Tahun kabisat

Buka `exercises/09/homework/02-leap-year.cpp`. Sebuah tahun adalah tahun
kabisat kalau bisa dibagi 4. Tahun yang bisa dibagi 100 adalah
pengecualian: tahun itu kabisat hanya kalau juga bisa dibagi 400. Uji
2023, 2024, 1900, dan 2000.

### Soal 3 — Kalkulator

Buka `exercises/09/homework/03-calculator.cpp`. Program ini membaca
sesuatu seperti `7 / 2`. Cetak hasilnya untuk `+`, `-`, `*`, dan `/`.
Tangani pembagian dengan nol dan operasi yang tidak dikenal.

### Tantangan — Baris tic-tac-toe

Buka `exercises/09/homework/04-tic-tac-toe-line.cpp`. Program ini
membaca satu baris papan, misalnya `X.X`. Cetak `X wins` atau `O wins`
untuk tiga tanda yang sama, `still open` kalau masih ada `.`, dan
`nobody` untuk selain itu. Tolak input yang bukan tiga karakter `X`,
`O`, atau `.`.

`line.find_first_not_of("XO.")` mencari karakter pertama yang bukan
salah satu dari ketiganya.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](09-decisions-solutions.html).
