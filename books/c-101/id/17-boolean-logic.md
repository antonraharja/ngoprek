# 17. Logika boolean lebih dalam

Bab 16 mengajukan satu pertanyaan per kondisi. Keputusan nyata sering
butuh beberapa: *apakah level-nya cukup tinggi **dan** apakah pemainnya
punya kunci?* Bab ini menggabungkan kondisi dengan `&&`, `||`, dan `!`,
dan melihat apa yang dianggap benar oleh C.

## Tiga operator logika

| Operator | Nama | Benar kalau                        |
|----------|------|------------------------------------|
| `&&`     | dan  | **kedua** sisinya benar            |
| `\|\|`   | atau | **paling sedikit satu** sisi benar |
| `!`      | tidak | satu-satunya operand-nya salah    |

Gerbang level dari PR Bab 16 butuh `if` di dalam `if`. Dengan `&&`,
pertanyaan utamanya muat dalam satu kondisi:

```c
int level = 12;
bool has_key = true;

if (level >= 10 && has_key) {
    puts("You can enter the dungeon.");
}
if (level < 10 || !has_key) {
    puts("You are blocked.");
}
```

Output:

    You can enter the dungeon.

Baca `&&` sebagai "dan", `||` sebagai "atau", dan `!has_key` sebagai
"tidak punya kunci". Tombol `|` biasanya ada di atas Enter, diketik
dengan Shift.

`&&` dan `||` ditulis dobel. `&` atau `|` tunggal adalah operator lain
yang bekerja pada bit-bit sebuah angka, yang tidak dipakai di buku ini.
Dengan nilai `bool`, hasilnya sering kebetulan sama, sehingga salah
ketik ini sulit ditemukan.

## Tabel kebenaran

Hanya ada empat kombinasi dari dua nilai benar/salah, jadi seluruh
perilaku operatornya muat dalam satu tabel. Ini
`exercises/17/01-truth-table.c`:

```c
bool t = true;
bool f = false;

puts("a  b  a&&b  a||b  !a");
printf("%d  %d  %d     %d     %d\n", t, t, t && t, t || t, !t);
printf("%d  %d  %d     %d     %d\n", t, f, t && f, t || f, !t);
printf("%d  %d  %d     %d     %d\n", f, t, f && t, f || t, !f);
printf("%d  %d  %d     %d     %d\n", f, f, f && f, f || f, !f);
```

Output:

    a  b  a&&b  a||b  !a
    1  1  1     1     0
    1  0  0     1     0
    0  1  0     1     1
    0  0  0     0     1

Dua baris yang perlu diingat: `&&` bernilai 1 hanya di baris pertama,
dan `||` bernilai 0 hanya di baris terakhir. `!` mengubah 1 menjadi 0
dan 0 menjadi 1. Seperti perbandingan, ketiga operator ini memberikan
`int`, `1` atau `0`.

## Nilai apa pun yang bukan nol dianggap benar

Di C, kondisi adalah angka. `0` berarti salah, dan **setiap nilai
lain** berarti benar: `1`, `3`, `-20`, semuanya. `<stdbool.h>`
mendefinisikan `true` sebagai `1` dan `false` sebagai `0`, tapi `if`
tidak butuh `bool`. `exercises/17/02-nonzero.c`:

```c
int lives = 3;
int gold = 0;
int debt = -20;

if (lives) {
    puts("lives is not zero: true");
}
if (gold) {
    puts("gold is not zero: true");
} else {
    puts("gold is zero: false");
}
if (debt) {
    puts("debt is not zero: true");
}

printf("!lives = %d\n", !lives);
printf("!gold  = %d\n", !gold);

bool has_gold = gold;
bool in_debt = debt;
printf("has_gold = %d, in_debt = %d\n", has_gold, in_debt);
```

Output:

    lives is not zero: true
    gold is zero: false
    debt is not zero: true
    !lives = 0
    !gold  = 1
    has_gold = 0, in_debt = 1

Baris terakhir menunjukkan sifat `bool`: menyimpan nilai bukan nol apa
pun ke dalamnya akan menyimpan `1`. Karena itulah Bab 13 memasukkan
hasil `isdigit` dan tes `<ctype.h>` lainnya ke `bool` sebelum
mencetaknya. Fungsi-fungsi itu hanya menjanjikan "bukan nol" untuk ya,
bukan `1`; dengan glibc, `isdigit('7')` memberikan 2048. Di dalam
kondisi, kamu bisa memakainya langsung:

```c
char c = '7';
if (isdigit(c)) {
    puts("a digit");
}
```

Aturan ini menjelaskan tiga hal yang sudah terlihat:

- `if (lives = 0)` dari Bab 16 bernilai salah, karena nilai
  assignment-nya 0.
- `if (strcmp(a, b))` benar kalau kedua string **berbeda**, karena
  `strcmp` mengembalikan bukan nol dalam kasus itu. Tulis
  `strcmp(a, b) == 0` atau `strcmp(a, b) != 0`; keduanya menyatakan apa
  yang diuji.
- `if (has_key)` tidak butuh perbandingan, karena `bool` sudah bernilai
  0 atau 1.

Menulis `if (lives)` untuk `if (lives != 0)` umum di kode C yang akan
kamu baca. Buku ini menulis perbandingannya untuk angka dan
menghilangkannya untuk variabel `bool`, sehingga kondisinya terbaca
sebagai pertanyaan dalam kedua kasus.

## Kondisi bernama dengan `bool`

Kondisi adalah nilai, jadi bisa disimpan. `bool` dengan nama yang baik
mengubah kondisi yang panjang menjadi `if` yang pendek dan mudah dibaca.
`exercises/17/03-named-conditions.c`:

```c
int level = 12;
bool has_key = true;
bool is_night = false;

bool can_enter = level >= 10 && has_key;
bool needs_torch = is_night || level < 5;

if (can_enter) {
    puts("You can enter the dungeon.");
}
if (!needs_torch) {
    puts("No torch needed.");
}
printf("can_enter = %d, needs_torch = %d\n", can_enter, needs_torch);
```

Output:

    You can enter the dungeon.
    No torch needed.
    can_enter = 1, needs_torch = 0

Tanda kurung tidak dibutuhkan di `level >= 10 && has_key`: perbandingan
dikerjakan sebelum `&&` dan `||`, seperti `*` dikerjakan sebelum `+`.
Beri nama variabel `bool` supaya terbaca sebagai pertanyaan atau
pernyataan ya/tidak: `can_enter`, `has_key`, `is_night`.

## Short-circuit evaluation

`&&` dan `||` mengerjakan sisi kiri lebih dulu, dan berhenti begitu
jawabannya pasti:

- `a && b`: kalau `a` salah, jawabannya salah, dan `b` **tidak pernah
  dihitung**.
- `a || b`: kalau `a` benar, jawabannya benar, dan `b` tidak pernah
  dihitung.

Ini disebut **short-circuit evaluation**. Dengan ini sisi kiri bisa
*menjaga* sisi kanan. `exercises/17/04-short-circuit.c`:

```c
char line[50] = "";
int total = 0;
int count = 0;

printf("Total and count: ");
fgets(line, sizeof line, stdin);

if (sscanf(line, "%d %d", &total, &count) != 2) {
    puts("Please type two whole numbers, such as 90 3.");
} else if (count != 0 && total / count > 20) {
    printf("High average: %d\n", total / count);
} else {
    puts("No high average.");
}
```

    Total and count: 90 3
    High average: 30

    Total and count: 90 0
    No high average.

Dengan `90 0`, `count != 0` bernilai salah, jadi `&&` tidak pernah
menghitung `total / count`, dan pembagian dengan nol tidak pernah
terjadi. Tukar kedua sisinya, `total / count > 20 && count != 0`, maka
pembagiannya dijalankan lebih dulu: program berhenti di situ dengan
`Floating point exception`, seperti di Bab 16, tanpa mencetak apa-apa
lagi.

Jadi urutan `&&` dan `||` adalah bagian dari arti, bukan hanya gaya.
Taruh pemeriksaan yang membuat sisanya aman di sebelah kiri.

::: try-this
Buka `exercises/17/04-short-circuit.c`. Jalankan dengan `90 3` dan
`90 0`. Lalu tukar kedua sisi `&&`, compile, dan jalankan lagi dengan
`90 0`. Kembalikan seperti semula setelahnya.
:::

`sscanf` di Bab 16 mengandalkan aturan yang sama, dalam rantai
`else if` alih-alih `&&`: setiap tes hanya dijalankan kalau tes
sebelumnya lolos.

## Urutan operator dan tanda kurung

Urutannya, dari yang pertama sampai terakhir:

1. `!`
2. `<`, `>`, `<=`, `>=`
3. `==`, `!=`
4. `&&`
5. `||`

Dua akibatnya sering menimbulkan bug.

**`&&` sebelum `||`.** `a || b && c` berarti `a || (b && c)`. GCC
memberi warning kalau keduanya dicampur tanpa tanda kurung: `suggest
parentheses around '&&' within '||'`. Tulis tanda kurung yang kamu
maksud. `exercises/17/07-precedence.c` menunjukkan bahwa pengelompokan
mengubah jawabannya:

```c
printf("t || (f && f) = %d\n", t || (f && f));
printf("(t || f) && f = %d\n", (t || f) && f);
```

Output:

    t || (f && f) = 1
    (t || f) && f = 0

**`!` sebelum perbandingan.** `!lives == target` berarti
`(!lives) == target`: pertama `!lives`, yang bernilai 0 atau 1, lalu
perbandingannya. Itu hampir tidak pernah yang dimaksud. GCC memberi
warning: `logical not is only applied to the left hand side of
comparison`. Untuk membalik perbandingannya, taruh di dalam tanda
kurung, `!(lives == target)`, atau lebih baik, pakai operator
kebalikannya: `lives != target`.

## Rentang

"Antara 1 dan 10" adalah dua perbandingan yang digabung dengan `&&`:

```c
bool inside = x >= 1 && x <= 10;
```

"Di luar 1 sampai 10" berarti terlalu kecil atau terlalu besar, jadi
`||`:

```c
bool outside = x < 1 || x > 10;
```

Tulis rentangnya dengan variabel di kiri kedua perbandingan, atau
mengikuti urutan garis bilangan, `1 <= x && x <= 10`. Keduanya umum.

### `1 <= x <= 10` bisa di-compile, dan salah

Di matematika, `1 ≤ x ≤ 10` adalah rentang. Di C,
`exercises/17/06-chained-compare.c` menulisnya seperti itu:

```c
if (1 <= x <= 10) {
    printf("%d is in range.\n", x);
} else {
    printf("%d is out of range.\n", x);
}
```

Kode ini bisa di-compile, dengan dua warning:

    exercises/17/06-chained-compare.c: In function 'main':
    exercises/17/06-chained-compare.c:18:16: warning: comparison of constant '10' with boolean expression is always true [-Wbool-compare]
       18 |     if (1 <= x <= 10) {
          |                ^~
    exercises/17/06-chained-compare.c:18:11: warning: comparisons like 'X<=Y<=Z' do not have their mathematical meaning [-Wparentheses]
       18 |     if (1 <= x <= 10) {
          |         ~~^~~~

C membacanya dari kiri ke kanan sebagai `(1 <= x) <= 10`. `1 <= x`
memberikan `0` atau `1`, dan keduanya `<= 10`. Jadi kondisinya selalu
benar, seperti kata warning pertama:

    A number from 1 to 10: 50
    50 is in range.

    A number from 1 to 10: -3
    -3 is in range.

::: try-this
Compile `exercises/17/06-chained-compare.c` dan baca kedua warning-nya.
Jalankan dengan `50`. Lalu tulis kondisinya sebagai `x >= 1 && x <= 10`
dan jalankan dengan `0`, `1`, `10`, dan `11`.
:::

## Hukum De Morgan

Kondisi dengan `!` di depan sebuah kelompok bisa ditulis ulang tanpa
`!` itu. Kedua aturannya disebut **hukum De Morgan**:

- `!(a && b)` sama dengan `!a || !b`
- `!(a || b)` sama dengan `!a && !b`

Dengan kata-kata: untuk membalik sebuah kelompok, balik setiap bagiannya
dan tukar `&&` dengan `||`. "Tidak (kaya dan terkenal)" sama dengan
"tidak kaya, atau tidak terkenal".

Kebalikan sebuah perbandingan adalah perbandingan lawannya:

| Perbandingan | Kebalikannya |
|--------------|--------------|
| `x == y`     | `x != y`     |
| `x < y`      | `x >= y`     |
| `x > y`      | `x <= y`     |

Jadi "tidak di dalam 1 sampai 10" menjadi kondisi "di luar" dari atas.
`exercises/17/05-range.c` menghitung keduanya:

```c
bool inside = x >= 1 && x <= 10;
bool outside_not = !(x >= 1 && x <= 10);
bool outside_or = x < 1 || x > 10;
```

    A number from 1 to 10: 5
    inside:  1
    !(x >= 1 && x <= 10): 0
    x < 1 || x > 10:      0

    A number from 1 to 10: 11
    inside:  0
    !(x >= 1 && x <= 10): 1
    x < 1 || x > 10:      1

Kedua versi selalu sama. Pakai yang terbaca lebih wajar; kondisi tanpa
`!(...)` biasanya lebih mudah diperiksa.

Kesalahan yang umum adalah hanya membalik separuhnya:
`!(x >= 1 && x <= 10)` ditulis ulang menjadi `x < 1 && x > 10`, dengan
`&&` tetap. Tidak ada angka yang sekaligus di bawah 1 dan di atas 10,
jadi kondisi itu selalu salah.

::: try-this
Jalankan `exercises/17/05-range.c` dengan `0`, `1`, `10`, dan `11`. Lalu
tambahkan baris yang mencetak `x < 1 && x > 10` dan periksa bahwa
hasilnya `0` untuk setiap angka yang kamu coba.
:::

## PR

File PR ada di `exercises/17/homework/`. Soal 1, 2, 4, dan Tantangan
bisa di-compile, dijalankan, dan mencetak satu baris pengganti, yang
kamu ganti dengan kodemu sendiri. Soal 3 adalah program yang berjalan
dan perlu ditulis ulang.

::: homework
### Soal 1 — Harga tiket

Buka `exercises/17/homework/01-ticket-price.c`. Baca umur dengan `fgets`
dan `sscanf`. Kalau tidak ada angka, atau umurnya di bawah 0 atau di
atas 130, cetak `That is not an age.` Anak di bawah 12 tahun dan orang
dewasa 65 tahun ke atas membayar 5, yang lain 10:

    Age: 8
    Ticket: 5

Gabungkan kondisinya dengan `||`, supaya setiap pesan hanya muncul
sekali di kode.

### Soal 2 — Tahun kabisat

Buka `exercises/17/homework/02-leap-year.c`. Sebuah tahun adalah tahun
kabisat kalau habis dibagi 4, kecuali tahun yang habis dibagi 100, yang
hanya kabisat kalau juga habis dibagi 400. Simpan jawabannya di `bool`
bernama `is_leap`, dengan satu ekspresi, lalu cetak
`2024 is a leap year.` atau `1900 is not a leap year.` Coba 2024, 2023,
1900, dan 2000.

### Soal 3 — Tanpa not di luar

Buka `exercises/17/homework/03-without-not.c`. Dua kondisi berbentuk
`!( ... )`. Tulis ulang masing-masing tanpa `!` di luar, dengan hukum
De Morgan. Output-nya harus tetap sama untuk setiap nilai variabel di
bagian atas.

### Soal 4 — Login

Buka `exercises/17/homework/04-login.c`. Baca nama dan password. Cetak
`Name is empty.` kalau tidak ada yang diketik untuk nama,
`Welcome, keiko.` kalau namanya `keiko` dan password-nya `swordfish`,
dan `Wrong name or password.` untuk yang lain. Periksa nama dan password
dalam satu kondisi dengan `&&`.

### Tantangan — Segitiga

Buka `exercises/17/homework/05-triangle.c`. Baca tiga panjang sisi
bilangan bulat dari satu baris. Kalau tidak bisa membentuk segitiga
(ada sisi yang tidak positif, atau dua sisi bersama tidak lebih panjang
dari sisi ketiga), cetak `Not a triangle.` Kalau bisa, cetak apakah
segitiganya sama sisi, sama kaki, atau sembarang. Simpan setiap aturan
di `bool` dengan nama yang baik:

    Three sides: 5 5 8
    Isosceles: two sides are equal.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](17-boolean-logic-solutions.html).
