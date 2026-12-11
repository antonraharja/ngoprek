# 21. Fungsi

Kamu sudah memanggil fungsi sejak Bab 07: `printf`, `puts`, `strlen`,
`atoi`, `fgets`, `isdigit`. Masing-masing mengerjakan satu tugas di balik
sebuah nama, dan kamu memakainya tanpa membaca kodenya. Sekarang kamu
menulis fungsimu sendiri. Fungsi adalah langkah bernama dari Bab 05 yang
dijadikan kode: beberapa baris dengan sebuah nama, yang kamu jalankan
dengan menulis nama itu.

Fungsi memberi tiga hal:

- **Dipakai ulang.** Tulis baris-barisnya sekali, panggil sesering yang
  kamu perlu.
- **Nama.** `if (is_prime(n))` mengatakan apa yang diperiksa; loop yang
  memeriksanya bisa tinggal di tempat lain.
- **Satu tempat untuk diperbaiki.** Bug di dalam fungsi diperbaiki
  sekali, untuk setiap panggilan.

Setiap contoh adalah program lengkap di `exercises/21/`.

## Mendefinisikan dan memanggil

Ini `exercises/21/01-first-function.c`:

```c
// Chapter 21 example: define a function and call it three times.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o first-function exercises/21/01-first-function.c
// Run:     ./first-function

#include <stdio.h>

void print_rule(void) {
    puts("--------------------");
}

int main(void) {
    print_rule();
    puts("Keiko Tanaka");
    puts("Level 12 ranger");
    print_rule();
    puts("Gold: 40");
    print_rule();
    return 0;
}
```

Output:

    --------------------
    Keiko Tanaka
    Level 12 ranger
    --------------------
    Gold: 40
    --------------------

**Definisi** fungsi punya dua bagian. Baris pertama adalah *kepala*-nya:

    void print_rule(void)

- **`void`** sebelum nama adalah **tipe kembalian** (*return type*): apa
  yang diserahkan fungsi saat selesai. `void` berarti tidak ada.
- **`print_rule`** adalah namanya. Aturannya sama dengan nama variabel
  (Bab 11), dan buku ini memakai snake_case untuk keduanya.
- **`(void)`** adalah daftar **parameter**, nilai-nilai yang diterima
  fungsi. `void` di sini berarti tidak menerima apa pun.

*Badan* fungsi di antara `{` dan `}` berisi statement-statement-nya,
persis seperti badan `main`.

**Pemanggilan** adalah nama diikuti tanda kurung dan titik koma:
`print_rule();`. Program melompat ke dalam fungsi, menjalankan badannya
dari atas ke bawah, lalu kembali ke baris sesudah pemanggilan. Di sini
itu terjadi tiga kali, jadi garisnya dicetak tiga kali, dan baris tanda
minus itu hanya ditulis di satu tempat. Untuk memperpanjang garisnya,
kamu mengubah satu string.

Sekarang kamu bisa melihat apa sebenarnya bingkai dari Bab 07.
`int main(void) { ... }` adalah definisi fungsi biasa: tidak menerima
apa pun dan mengembalikan `int`. `main` adalah satu-satunya fungsi yang
dipanggil sistem untukmu saat program mulai. Setiap fungsi lain hanya
berjalan kalau ada yang memanggilnya.

::: note
Tulis `(void)` untuk fungsi tanpa parameter, bukan tanda kurung kosong.
Di C17, `void print_rule()` berarti "parameternya tidak disebutkan", dan
GCC lalu tidak memeriksa pemanggilannya: `print_rule(5);` di-compile
tanpa satu warning pun. Dengan `(void)`, pemanggilan yang sama adalah
error.
:::

### Di mana fungsi ditulis

Fungsi didefinisikan **di luar** semua fungsi lain, di tingkat teratas
file. Di bab ini setiap fungsi ada di atas `main`. Mendefinisikan fungsi
di dalam `main` bukan C standar. GCC menerimanya sebagai ekstensinya
sendiri, dan `-pedantic` memberi warning:

    nested.c: In function 'main':
    nested.c:4:5: warning: ISO C forbids nested functions [-Wpedantic]
        4 |     void greet(void) {
          |     ^~~~

Pindahkan definisinya ke luar `main`, dan warning-nya hilang.

## Parameter

Fungsi yang selalu melakukan hal yang persis sama tidak banyak gunanya.
**Parameter** membuat pemanggil bisa memasukkan nilai. Ini
`exercises/21/02-parameters.c`:

```c
// Chapter 21 example: a function with two parameters.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o parameters exercises/21/02-parameters.c
// Run:     ./parameters

#include <stdio.h>

void print_row(char symbol, int width) {
    for (int i = 0; i < width; i++) {
        putchar(symbol);
    }
    putchar('\n');
}

int main(void) {
    print_row('*', 3);
    print_row('*', 6);
    print_row('=', 12);

    int stars = 4;
    print_row('#', stars * 2);
    return 0;
}
```

Output:

    ***
    ******
    ============
    ########

`print_row` menerima dua parameter, sebuah `char` bernama `symbol` dan
sebuah `int` bernama `width`. Setiap parameter punya tipenya sendiri,
dipisahkan dengan koma. `char symbol, width` tidak berhasil: GCC berhenti
dengan `unknown type name 'width'`. `putchar` dari `<stdio.h>` mencetak
satu karakter.

Dua kata untuk dua hal:

- **Parameter** adalah variabel di definisi: `symbol`, `width`.
- **Argument** adalah nilai di pemanggilan: `'*'` dan `3`.

Saat pemanggilan berjalan, setiap parameter mulai dengan nilai
argument-nya. Argument dicocokkan **menurut posisi**: argument pertama
ke parameter pertama, yang kedua ke yang kedua. Argument bisa berupa
ekspresi apa pun dengan tipe yang benar: literal, variabel, atau
perhitungan seperti `stars * 2`, yang dihitung dulu lalu diberikan
sebagai `8`.

Jumlah argument harus cocok. Ubah pemanggilan pertama menjadi
`print_row(3);` dan GCC berhenti:

    exercises/21/02-parameters.c: In function 'main':
    exercises/21/02-parameters.c:15:5: error: too few arguments to function 'print_row'; expected 2, have 1
       15 |     print_row(3);
          |     ^~~~~~~~~
    exercises/21/02-parameters.c:7:6: note: declared here
        7 | void print_row(char symbol, int width) {
          |      ^~~~~~~~~

`note`-nya menunjuk ke definisi, jadi kamu bisa melihat parameter apa
saja yang diharapkan fungsi itu. Pemanggilan dengan tiga argument
memberi `too many arguments` dengan cara yang sama.

::: try-this
Di `exercises/21/02-parameters.c`, tukar kedua argument di salah satu
pemanggilan: `print_row(3, '*');`. Program di-compile tanpa warning.
Jalankan dan jelaskan kenapa baris pertamanya tampak kosong. (Petunjuk:
`3` menjadi `char`, kode karakter 3, yang tidak tampil di layar, dan
`'*'` adalah angka 42, Bab 13.)
:::

## `return`: menyerahkan nilai kembali

`printf` hanya mencetak. `strlen` menyerahkan sebuah angka yang bisa
disimpan, dibandingkan, atau dicetak oleh pemanggil. Untuk menyerahkan
nilai, beri fungsi tipe kembalian selain `void`, dan akhiri dengan
**`return`** dan nilainya. Ini `exercises/21/03-return-values.c`:

```c
// Chapter 21 example: functions that return a value.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o return-values exercises/21/03-return-values.c
// Run:     ./return-values

#include <stdio.h>

int square(int n) {
    return n * n;
}

int larger(int a, int b) {
    if (a > b) {
        return a;
    }
    return b;
}

double to_fahrenheit(double celsius) {
    return celsius * 9.0 / 5.0 + 32.0;
}

int main(void) {
    int area = square(7);
    printf("A 7 by 7 square has area %d\n", area);

    printf("Larger of 12 and 30: %d\n", larger(12, 30));
    printf("Larger of -5 and -9: %d\n", larger(-5, -9));

    printf("25.0 C is %.1f F\n", to_fahrenheit(25.0));
    printf("Sum of two squares: %d\n", square(3) + square(4));
    return 0;
}
```

Output:

    A 7 by 7 square has area 49
    Larger of 12 and 30: 30
    Larger of -5 and -9: -5
    25.0 C is 77.0 F
    Sum of two squares: 25

`int square(int n)` dibaca: *menerima `int` bernama `n`, mengembalikan
`int`*. Pemanggilan fungsi yang mengembalikan nilai **adalah** nilai
itu, jadi ia bisa ditaruh di mana pun sebuah nilai bisa ditaruh: di sisi
kanan `=`, sebagai argument `printf`, atau dalam perhitungan seperti
`square(3) + square(4)`.

`return` melakukan dua hal: menetapkan nilainya, dan **langsung
mengakhiri fungsi**. Di `larger`, kalau `a > b` benar, `return a;`
keluar dari fungsi, dan `return b;` tidak pernah berjalan. Jadi `if`-nya
tidak butuh `else`.

Nilainya diubah ke tipe kembalian, seperti pada assignment (Bab 12).
Fungsi yang dideklarasikan mengembalikan `int` lalu menjalankan
`return 2.9;` menyerahkan `2`.

Fungsi `void` juga bisa memakai `return`, tanpa nilai: `return;`
mengakhirinya lebih awal. Kamu akan melihatnya di bawah.

Kalau pemanggil mengabaikan nilai yang dikembalikan, seperti pada baris
yang hanya berisi `square(7);`, nilainya dibuang. GCC tidak memberi
warning: `printf` juga mengembalikan nilai (jumlah karakter yang
ditulisnya), dan tidak ada yang memakainya.

## Dua warning yang datang bersama fungsi

`exercises/21/04-two-warnings.c` sengaja berisi dua kesalahan:

```c
int sign(int n) {
    if (n > 0) {
        return 1;
    } else if (n < 0) {
        return -1;
    }
}

void greet(int times) {
    puts("Hello!");
}
```

GCC meng-compile-nya, dengan dua warning:

    exercises/21/04-two-warnings.c: In function 'greet':
    exercises/21/04-two-warnings.c:18:16: warning: unused parameter 'times' [-Wunused-parameter]
       18 | void greet(int times) {
          |            ~~~~^~~~~
    exercises/21/04-two-warnings.c: In function 'sign':
    exercises/21/04-two-warnings.c:16:1: warning: control reaches end of non-void function [-Wreturn-type]
       16 | }
          | ^

**`unused parameter 'times'`** datang dari `-Wextra`. `greet` menerima
sebuah angka dan tidak pernah memakainya, jadi `greet(3)` mencetak
`Hello!` sekali, bukan tiga kali. Entah badannya kurang sebuah loop,
entah parameternya tidak seharusnya ada. Keduanya bug, dan warning-nya
tidak bisa tahu yang mana; kamu yang memutuskan.

**`control reaches end of non-void function`** adalah yang lebih
berbahaya. "Control" adalah titik tempat program sedang berjalan. Untuk
`n == 0`, tidak ada tes yang benar, program berjalan melewati kedua
`return` dan sampai di `}` penutup sebuah fungsi yang menjanjikan `int`.
Tidak ada nilai untuk diserahkan, dan pemanggil mendapat apa saja yang
kebetulan tertinggal. Program mencetak:

    sign(8) = 1
    sign(-3) = -1
    sign(0) = 14
    Hello!

`14` bukan tanda bilangan. Di mesin lain, atau dengan opsi compiler
lain, angkanya berbeda. Setiap jalur di dalam fungsi non-`void` harus
berakhir dengan `return`. Di sini, `return 0;` sesudah rangkaian `if`
memperbaikinya.

::: try-this
Perbaiki kedua fungsi di `exercises/21/04-two-warnings.c`: tambahkan
`return 0;` yang hilang di `sign`, dan beri `greet` sebuah loop yang
mencetak `Hello!` sebanyak `times` kali. Compile sampai tidak ada
warning, lalu jalankan.
:::

## Deklarasikan sebelum dipakai: prototype

C membaca file dari atas ke bawah. Saat bertemu sebuah pemanggilan, C
harus sudah mengenal fungsinya: namanya, parameternya, dan tipe
kembaliannya. Itu sebabnya fungsi-fungsi sejauh ini ada di atas `main`.
Ini `exercises/21/05-prototype.c`:

```c
// Chapter 21 example: a prototype lets main come first.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o prototype exercises/21/05-prototype.c
// Run:     ./prototype

#include <stdio.h>

int cube(int n);

int main(void) {
    printf("3 cubed is %d\n", cube(3));
    printf("10 cubed is %d\n", cube(10));
    return 0;
}

int cube(int n) {
    return n * n * n;
}
```

Output:

    3 cubed is 27
    10 cubed is 1000

`int cube(int n);` adalah **prototype**, disebut juga **deklarasi**:
kepala fungsi diikuti titik koma, bukan badan. Ia memberi tahu compiler
*ada fungsi `cube`, menerima `int` dan mengembalikan `int`; badannya
menyusul*. Dengan itu, `main` bisa memanggil `cube` sebelum definisinya.
Prototype dan definisi harus sepakat soal tipe-tipenya.

Hapus baris prototype-nya, compile, dan GCC berhenti:

    exercises/21/05-prototype.c: In function 'main':
    exercises/21/05-prototype.c:9:31: error: implicit declaration of function 'cube' [-Wimplicit-function-declaration]
        9 |     printf("3 cubed is %d\n", cube(3));
          |                               ^~~~

Pesan yang sama dengan `printf` yang salah eja di Bab 10. Di sana artinya
"tidak ada fungsi seperti itu"; di sini fungsinya ada, tapi lebih ke
bawah. GCC belum membaca sampai sana. Dua cara memperbaikinya: pindahkan
definisinya ke atas pemanggilan, atau tambahkan prototype.

Prototype membuat `main` bisa ditaruh paling atas, jadi file dibaca dari
gambaran besar ke detail. Prototype juga dibutuhkan kalau dua fungsi
saling memanggil, karena salah satunya harus datang lebih dulu. Bab 25
memindahkan prototype ke file header, dan itulah yang dibawa masuk oleh
`#include <stdio.h>`: prototype `printf`, `puts`, dan lainnya.

Di buku ini, program kecil mendefinisikan fungsinya di atas `main` dan
tidak memakai prototype. Kalau sebuah program punya prototype, itu karena
urutannya membutuhkannya.

## Pass by value: fungsi mendapat salinan

Apa yang terjadi kalau fungsi mengubah parameternya? Ini
`exercises/21/06-pass-by-value.c`:

```c
// Chapter 21 example: a function gets a copy of each argument.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o pass-by-value exercises/21/06-pass-by-value.c
// Run:     ./pass-by-value

#include <stdio.h>

void add_bonus(int score) {
    score += 10;
    printf("Inside add_bonus: %d\n", score);
}

int with_bonus(int score) {
    return score + 10;
}

int main(void) {
    int score = 70;

    add_bonus(score);
    printf("After add_bonus: %d\n", score);

    score = with_bonus(score);
    printf("After with_bonus: %d\n", score);
    return 0;
}
```

Output:

    Inside add_bonus: 80
    After add_bonus: 70
    After with_bonus: 80

`add_bonus` mengubah `score`-nya menjadi 80, dan `score` milik `main`
tetap 70. Kedua variabel itu bernama sama, tapi mereka dua variabel yang
terpisah. Saat `add_bonus(score)` berjalan, C mengambil **nilai** `score`
milik `main`, 70, dan menaruh salinannya ke parameter. Fungsi bekerja
pada salinan itu, dan salinannya hilang saat fungsi selesai. Ini disebut
**pass by value**, dan di C setiap argument diberikan dengan cara ini.

Jadi fungsi tidak bisa mengubah variabel milik pemanggilnya dengan
mengubah parameternya. Kalau kamu ingin nilai baru, **kembalikan** nilai
itu dan biarkan pemanggil menyimpannya, seperti yang dilakukan
`score = with_bonus(score);`. Baris itu juga memperlihatkan seluruh
alurnya dalam satu baris: nilai lama masuk, nilai baru keluar, dan
pemanggil yang memutuskan ke mana nilainya pergi.

Bab 26 memperkenalkan pointer, yang membuat fungsi bisa mengubah
variabel milik pemanggilnya dengan sengaja. Sampai saat itu, nilai masuk
lewat parameter dan keluar lewat `return`.

## Fungsi yang menjawab ya atau tidak

Fungsi yang mengembalikan `bool` (dari `<stdbool.h>`, Bab 11) mengubah
sebuah tes menjadi nama. Namai fungsi seperti itu sebagai pertanyaan:
`is_prime`, `is_vowel`, `has_key`. Dengan begitu pemanggilannya enak
dibaca di dalam `if`. Ini `exercises/21/07-is-prime.c`:

```c
// Chapter 21 example: a function that returns a bool, with early returns.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o is-prime exercises/21/07-is-prime.c
// Run:     ./is-prime

#include <stdbool.h>
#include <stdio.h>

bool is_prime(int n) {
    if (n < 2) {
        return false;
    }
    for (int d = 2; d * d <= n; d++) {
        if (n % d == 0) {
            return false;
        }
    }
    return true;
}

int main(void) {
    printf("Primes up to 50:");
    for (int n = 1; n <= 50; n++) {
        if (is_prime(n)) {
            printf(" %d", n);
        }
    }
    printf("\n");
    return 0;
}
```

Output:

    Primes up to 50: 2 3 5 7 11 13 17 19 23 29 31 37 41 43 47

Bilangan prima adalah bilangan bulat di atas 1 yang hanya habis dibagi 1
dan dirinya sendiri. Fungsinya dibangun dari **early return** (`return`
lebih awal):

- **Penjaga dulu.** `n < 2` adalah kasus mudah: bukan prima, langsung
  kembalikan `false`. Sisa fungsi boleh menganggap `n` paling sedikit 2.
  Pemeriksaan seperti ini di awal fungsi disebut **guard** (penjaga).
- **Kembalikan begitu jawabannya diketahui.** Pembagi pertama yang
  ditemukan membuktikan bahwa `n` bukan prima. `return false;` mengakhiri
  loop dan fungsinya dalam satu langkah; tanpa flag found, tanpa `break`.
- **Baris terakhir adalah kasus "tidak ditemukan".** Program hanya
  sampai melewati loop kalau tidak ada pembagi yang ditemukan, jadi
  `return true;`.

`d * d <= n` menghentikan loop lebih awal: kalau `n` punya pembagi yang
lebih besar dari akar kuadratnya, ia juga punya pembagi yang lebih kecil
dari akar itu, yang sudah dicoba loop.

Bandingkan dengan pola mencari di Bab 20, yang butuh flag, `break`, dan
`if` sesudah loop. Di dalam fungsi, `return` mengerjakan ketiganya. Di
`main`, pemanggilan `is_prime(n)` berdiri sendiri di dalam `if`, seperti
`bool` pada umumnya (Bab 17).

## `return` keluar dari semua loop sekaligus

Bab 19 mencari pasangan digit pertama yang hasil kalinya 12. `break` di
loop dalam hanya keluar dari loop dalam, jadi loop luar butuh flag
`found` di kondisinya. Di dalam fungsi, `return` keluar dari fungsi, dan
dari setiap loop di dalamnya, dalam satu langkah. Ini
`exercises/21/08-return-from-loops.c`:

```c
// Chapter 21 example: return leaves every loop in the function at once.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o return-loops exercises/21/08-return-from-loops.c
// Run:     ./return-loops

#include <stdio.h>

void print_first_pair(int product) {
    for (int a = 1; a <= 9; a++) {
        for (int b = 1; b <= 9; b++) {
            if (a * b == product) {
                printf("%d = %d x %d\n", product, a, b);
                return;
            }
        }
    }
    printf("%d is not a product of two digits\n", product);
}

int main(void) {
    print_first_pair(12);
    print_first_pair(81);
    print_first_pair(13);
    return 0;
}
```

Output:

    12 = 2 x 6
    81 = 9 x 9
    13 is not a product of two digits

`return;` tanpa nilai berlaku di fungsi `void`. Saat ada yang cocok,
fungsi mencetak pasangannya lalu selesai: kedua loop berhenti, dan baris
"not a product" sesudahnya dilewati. Baris itu hanya berjalan kalau kedua
loop selesai tanpa ada yang cocok. Bentuk yang sama, "`return` dari dalam
loop kalau berhasil, tangani kegagalan sesudahnya", berlaku untuk
pencarian apa pun.

## Membaca input di dalam fungsi

Loop baca-validasi-ulangi dari Bab 20 panjangnya beberapa baris, dan
program yang menanyakan tiga angka akan mengulangnya tiga kali. Pindahkan
ke dalam fungsi, dan setiap pertanyaan cukup satu pemanggilan. Ini
`exercises/21/09-read-in-range.c`:

```c
// Chapter 21 example: the read-validate-repeat loop moved into a function.
// read_in_range returns a number from low to high, or low - 1 when the
// input has run out.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-range exercises/21/09-read-in-range.c
// Run:     ./read-range

#include <stdbool.h>
#include <stdio.h>

int read_in_range(int low, int high) {
    char line[50] = "";
    int number = 0;

    while (true) {
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n");
            return low - 1;
        }
        if (sscanf(line, "%d", &number) == 1 && number >= low && number <= high) {
            return number;
        }
        printf("Enter a number from %d to %d: ", low, high);
    }
}

int main(void) {
    printf("Level (1 to 99): ");
    int level = read_in_range(1, 99);
    if (level < 1) {
        puts("No level given.");
        return 1;
    }

    printf("Lives (1 to 5): ");
    int lives = read_in_range(1, 5);
    if (lives < 1) {
        puts("No lives given.");
        return 1;
    }

    printf("Starting at level %d with %d lives\n", level, lives);
    return 0;
}
```

Satu sesi:

    Level (1 to 99): abc
    Enter a number from 1 to 99: 150
    Enter a number from 1 to 99: 12
    Lives (1 to 5): 9
    Enter a number from 1 to 5: 3
    Starting at level 12 with 3 lives

Dan satu sesi di mana input berakhir (Ctrl+D) di pertanyaan kedua:

    Level (1 to 99): 12
    Lives (1 to 5): 
    No lives given.

Yang perlu diperhatikan:

- **Dua jalan keluar, keduanya `return`.** Angka yang valid dikembalikan,
  akhir input mengembalikan `low - 1`. Loop `while (true)` itu tidak
  punya `break`, dan GCC tidak memberi warning soal `return` yang hilang
  di akhir fungsi: ia bisa melihat bahwa loop-nya tidak pernah berakhir
  sendiri.
- **Sebuah nilai yang berarti "tidak ada jawaban".** Fungsi hanya bisa
  mengembalikan satu `int`. Setiap jawaban valid ada di antara `low` dan
  `high`, jadi `low - 1` tidak mungkin tertukar dengan jawaban. Pemanggil
  memeriksanya, mencetak pesan, dan mengakhiri program dengan
  `return 1;`. `return` di `main` mengakhiri seluruh program; `return` di
  `read_in_range` hanya mengakhiri fungsinya.
- **Pemanggil yang mencetak pertanyaannya.** Fungsi tidak bisa tahu
  apakah ia sedang menanyakan level atau jumlah nyawa. Memberikan teks
  pertanyaan sebagai parameter butuh array dan pointer (Bab 22 dan 27),
  jadi untuk sekarang prompt pertama dicetak oleh `main`, dan fungsi
  mencetak prompt ulangan, yang hanya butuh angka-angkanya.
- **Fungsi punya variabelnya sendiri.** `line` dan `number` hanya ada di
  dalam `read_in_range`. `main` tidak bisa melihatnya, dan setiap
  pemanggilan mulai dengan yang baru. Bab 24 membahas di mana sebuah
  variabel bisa dipakai, dan berapa lama ia hidup.

## Menamai fungsi dan memberi masing-masing satu tugas

Nama fungsi mengikuti snake_case yang sama dengan variabel. Beberapa
kebiasaan membuatnya lebih mudah dibaca:

- **Namai fungsi dengan kata kerja** untuk apa yang dikerjakannya:
  `print_row`, `read_in_range`, `add_bonus`. Fungsi yang mengembalikan
  nilai hasil hitungan juga boleh dinamai menurut nilainya: `square`,
  `larger`, `cube`.
- **Namai fungsi `bool` sebagai pertanyaan**: `is_prime`,
  `is_leap_year`.
- **Satu tugas per fungsi.** Kalau kamu butuh kata "dan" untuk
  menjelaskannya, mungkin itu dua fungsi. `read_in_range` membaca sebuah
  angka; ia tidak sekaligus memutuskan apa yang dilakukan program kalau
  angkanya tidak ada.
- **Kembalikan, jangan cetak**, kalau pemanggil mungkin ingin melakukan
  hal lain dengan hasilnya. `square` mengembalikan luasnya, dan pemanggil
  yang memilih cara menampilkannya. Fungsi yang mencetak hanya bisa
  mencetak.
- **Buat tetap pendek.** Kalau fungsi sudah tidak muat di layar, cari
  langkah di dalamnya yang pantas punya nama sendiri.

## Fungsi yang memanggil dirinya sendiri

Fungsi bisa memanggil fungsi apa pun, termasuk dirinya sendiri. Itu
disebut **rekursi**. Ini `exercises/21/10-factorial.c`:

```c
// Chapter 21 example: a recursive function, one that calls itself.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o factorial exercises/21/10-factorial.c
// Run:     ./factorial

#include <stdio.h>

long long factorial(int n) {
    if (n <= 1) {
        return 1;
    }
    return n * factorial(n - 1);
}

int main(void) {
    printf("4! = %lld\n", factorial(4));
    printf("10! = %lld\n", factorial(10));
    printf("20! = %lld\n", factorial(20));
    return 0;
}
```

Output:

    4! = 24
    10! = 3628800
    20! = 2432902008176640000

Faktorial `n` adalah `n` dikali faktorial `n - 1`, dan faktorial 1
adalah 1. Fungsinya mengatakan persis itu. Telusuri `factorial(4)`
dengan tangan (Bab 04):

    factorial(4) = 4 * factorial(3)
                       factorial(3) = 3 * factorial(2)
                                          factorial(2) = 2 * factorial(1)
                                                             factorial(1) = 1
                                          factorial(2) = 2 * 1 = 2
                       factorial(3) = 3 * 2 = 6
    factorial(4) = 4 * 6 = 24

Setiap pemanggilan menunggu pemanggilan yang dibuatnya, dan masing-masing
punya `n` sendiri. Dua bagian wajib ada:

- **Kasus dasar** (*base case*) yang mengembalikan nilai tanpa memanggil
  dirinya sendiri: `n <= 1`. Tanpa itu, pemanggilannya tidak pernah
  berhenti.
- **Langkah menuju kasus dasar**: setiap pemanggilan memberikan `n - 1`,
  jadi `n` makin kecil sampai mencapai 1.

::: warn
Setiap pemanggilan yang belum selesai memakai sedikit memori, dan memori
itu terbatas. Fungsi rekursif yang masuk sejuta pemanggilan dalamnya,
atau yang tidak punya kasus dasar, membuat program berhenti dengan
`Segmentation fault (core dumped)`. Fungsi yang menjumlahkan angka 1
sampai `n` dengan memanggil dirinya sendiri berhasil untuk `n` = 100000
di Ubuntu, dan crash untuk `n` = 10000000. Loop dari Bab 20 mengerjakan
tugas yang sama tanpa batas seperti itu. Pakai rekursi hanya kalau kamu
tahu kedalamannya tetap kecil.
:::

## PR

File PR ada di `exercises/21/homework/`. Setiap starter bisa langsung
di-compile dan dijalankan, dan mencetak satu baris pengganti, kecuali
Soal 4, yang berjenis "perbaiki error". Tulis fungsimu di atas `main`.

::: homework
### Soal 1 — Kotak

Buka `exercises/21/homework/01-box.c`. Tulis
`void print_row(char edge, char middle, int width)`, yang mencetak
`edge`, lalu `width - 2` salinan `middle`, lalu `edge` lagi dan newline.
Panggil empat kali dari `main` untuk mencetak kotak 10 kali 4:

    +--------+
    |        |
    |        |
    +--------+

### Soal 2 — Tahun kabisat

Buka `exercises/21/homework/02-leap-year.c`. Tulis
`bool is_leap_year(int year)`, yang **mengembalikan** (bukan mencetak)
apakah `year` tahun kabisat: habis dibagi 4, kecuali tahun yang habis
dibagi 100, yang hanya kabisat kalau juga habis dibagi 400. Panggil
untuk empat tahun dan cetak setiap hasilnya dengan `%d`:

    1900: 0
    2000: 1
    2024: 1
    2026: 0

### Soal 3 — Clamp

Buka `exercises/21/homework/03-clamp.c`. Tulis
`int clamp(int x, int low, int high)`, yang mengembalikan `low` kalau
`x` di bawah `low`, `high` kalau `x` di atas `high`, dan `x` kalau
tidak. Uji dengan tiga pemanggilan, satu untuk setiap kasus:

    clamp(-5, 0, 100) = 0
    clamp(150, 0, 100) = 100
    clamp(42, 0, 100) = 42

### Soal 4 — Perbaiki fungsinya

Buka `exercises/21/homework/04-fix-the-functions.c`. File ini tidak bisa
di-compile: GCC melaporkan error untuk dua pemanggilan di `main`, dan
dua warning untuk fungsi-fungsi di bawahnya. Perbaiki setiap pesan tanpa
memindahkan `main`, sehingga program di-compile tanpa warning dan
mencetak:

    Damage 12 -> health 88
    Damage 150 -> health 0
    Alive: 0

### Tantangan — Jam

Buka `exercises/21/homework/05-clock.c`. Baca jam dari 0 sampai 23 dan
menit dari 0 sampai 59, lalu cetak waktunya dalam format 12 jam:

    Hour (0 to 23): 15
    Minute (0 to 59): 7
    Time: 3:07 PM

Jam 0 adalah 12 AM, dan jam 12 adalah 12 PM. Tulis dua fungsi:
`read_in_range`, seperti di `exercises/21/09-read-in-range.c`, dan
`void print_12_hour(int hour, int minute)`, yang mencetak baris `Time:`
dengan menit dua digit (`%02d`, Bab 14). Kalau input habis, cetak
`No time given.` dan akhiri dengan `return 1;`.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](21-functions-solutions.html).
