# 17. Logika boolean lebih dalam — Solusi PR

File solusi `.c` ada di `exercises/17/homework/solutions/`.

## Soal 1 — Harga tiket

**Soal.** Baca umur, tolak input yang tidak mungkin, dan tarik bayaran
5 atau 10.

**Cara berpikir.** Kelompokkan kasusnya menurut pesan. "That is not an
age" punya tiga penyebab: tidak ada angka, di bawah 0, di atas 130.
Satu saja sudah cukup, jadi `||` menggabungkannya. Tiket murah punya
dua penyebab, di bawah 12 atau 65 ke atas, yang digabung dengan `||`
lagi. Sisanya membayar 10.

Taruh pemanggilan `sscanf` paling depan di kondisi pertama. Kalau tidak
ada angka, `!= 1` bernilai benar, `||` sudah punya jawabannya, dan
kedua tes umur dilewati: keduanya akan menguji `age` yang tidak pernah
terbaca.

**Solusi yang dikerjakan.**

```c
// Homework 17, problem 1 -- solution.
//
// The first condition joins three reasons to reject the input with ||.
// sscanf comes first: if it found no number, || stops there and the
// two age tests are skipped. The second condition joins the two
// cheap groups.

#include <stdio.h>

int main(void) {
    char line[50] = "";
    int age = 0;

    printf("Age: ");
    fgets(line, sizeof line, stdin);

    if (sscanf(line, "%d", &age) != 1 || age < 0 || age > 130) {
        puts("That is not an age.");
    } else if (age < 12 || age >= 65) {
        puts("Ticket: 5");
    } else {
        puts("Ticket: 10");
    }
    return 0;
}
```

    Age: 8
    Ticket: 5

    Age: 64
    Ticket: 10

    Age: 65
    Ticket: 5

    Age: 200
    That is not an age.

**Kesalahan umum.**

- `age < 12 && age >= 65`. Tidak ada umur yang memenuhi keduanya, jadi
  semua orang membayar 10.
- `age > 65` alih-alih `age >= 65`. Orang berumur 65 lalu membayar 10.
  Uji batasnya: 11, 12, 64, 65.
- `age < 0 || > 130`. Setiap sisi `||` harus berupa kondisi utuh; GCC
  berhenti dengan `expected expression before '>' token`.

## Soal 2 — Tahun kabisat

**Soal.** Satu ekspresi yang menyatakan apakah sebuah tahun adalah
tahun kabisat.

**Cara berpikir.** Pecah aturannya menjadi dua cara untuk menjadi tahun
kabisat:

- habis dibagi 4 **dan** tidak habis dibagi 100, atau
- habis dibagi 400.

"Habis dibagi" adalah `year % 4 == 0`; "tidak habis dibagi" adalah
`year % 100 != 0`. Cara pertama adalah kelompok `&&`, cara kedua satu
tes saja, dan `||` menggabungkannya. `&&` memang dikerjakan lebih dulu,
tapi GCC memberi warning untuk `&&` di dalam `||` tanpa tanda kurung,
dan tanda kurung menunjukkan kedua kelompoknya.

Periksa hasilnya dengan keempat tahun uji: 2024 (habis dibagi 4, tidak
habis dibagi 100: kabisat), 2023 (tidak habis dibagi 4: bukan kabisat),
1900 (habis dibagi 100, tidak habis dibagi 400: bukan kabisat), 2000
(habis dibagi 400: kabisat).

**Solusi yang dikerjakan.**

```c
// Homework 17, problem 2 -- solution.
//
// "Divides by 4 but not by 100" is one group, joined with &&.
// "Divides by 400" is the other. Either is enough, so || joins
// them. The parentheses are not needed, because && goes first, but
// they show the two groups and keep GCC from warning.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";

    printf("Year: ");
    fgets(line, sizeof line, stdin);
    int year = atoi(line);

    bool is_leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;

    if (is_leap) {
        printf("%d is a leap year.\n", year);
    } else {
        printf("%d is not a leap year.\n", year);
    }
    return 0;
}
```

    Year: 2024
    2024 is a leap year.

    Year: 1900
    1900 is not a leap year.

    Year: 2000
    2000 is a leap year.

**Kesalahan umum.**

- `year % 4 == 0 && year % 100 != 0 && year % 400 == 0`. Tahun yang habis
  dibagi 400 juga habis dibagi 100, jadi tes tengahnya gagal: tidak ada
  tahun yang kabisat.
- `year % 4 == 0 || year % 400 == 0`. Pengecualian untuk 100 hilang, dan
  1900 dianggap kabisat.
- `year / 4 == 0`. `/` memberikan hasil bagi, `%` sisanya; "habis
  dibagi" berarti sisanya 0.

## Soal 3 — Tanpa not di luar

**Soal.** Tulis ulang `!(hp > 0 && has_shield)` dan
`!(day == 6 || day == 7)` tanpa `!` di luar.

**Cara berpikir.** Terapkan De Morgan langkah demi langkah: balik setiap
bagian, lalu tukar operatornya.

1. `!(hp > 0 && has_shield)` menjadi `!(hp > 0) || !has_shield`.
   Kebalikan `hp > 0` adalah `hp <= 0`, jadi: `hp <= 0 || !has_shield`.
   "Rentan kalau kehabisan nyawa atau tanpa perisai."
2. `!(day == 6 || day == 7)` menjadi `!(day == 6) && !(day == 7)`, yaitu
   `day != 6 && day != 7`. "Hari kerja bukan Sabtu dan bukan Minggu."

Untuk memeriksa, coba setiap kombinasi: `hp` bernilai `0` dan `5`,
`has_shield` `true` dan `false`, `day` bernilai `3`, `6`, dan `7`, lalu
bandingkan dengan program aslinya.

**Solusi yang dikerjakan.**

```c
// Homework 17, problem 3 -- solution.
//
// De Morgan: !(a && b) is !a || !b, and !(a || b) is !a && !b.
// The ! of a comparison is the opposite comparison: !(hp > 0) is
// hp <= 0, and !(day == 6) is day != 6. A bool takes a plain !.

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    int hp = 0;
    bool has_shield = true;
    int day = 3;    // 1 is Monday, 7 is Sunday

    if (hp <= 0 || !has_shield) {
        puts("Vulnerable.");
    } else {
        puts("Protected.");
    }

    if (day != 6 && day != 7) {
        puts("Working day.");
    } else {
        puts("Weekend.");
    }
    return 0;
}
```

Dengan nilai di file, kedua versi mencetak:

    Vulnerable.
    Working day.

**Kesalahan umum.**

- `day != 6 || day != 7`. Setiap hari berbeda dari paling sedikit satu
  dari 6 dan 7, jadi ini selalu benar, dan Sabtu menjadi hari kerja.
- Membalik `hp > 0` menjadi `hp < 0`. Kebalikan "lebih dari" adalah
  "kurang dari atau sama dengan": dengan `hp` bernilai `0`, `hp < 0`
  salah dan pemainnya dianggap terlindungi.
- Menghapus `!` tanpa mengubah apa-apa lagi. Itu menukar kedua pesannya.

## Soal 4 — Login

**Soal.** Baca nama dan password; periksa keduanya dalam satu kondisi.

**Cara berpikir.** Tiga pesan, diperiksa berurutan:

1. Nama kosong. Setelah `strcspn`, jawaban kosong adalah string `""`,
   yang karakter pertamanya `'\0'`. Jadi `name[0] == '\0'` mengujinya
   tanpa memanggil fungsi. (`strcmp(name, "") == 0` juga bisa.)
2. Nama dan password benar: dua tes `strcmp(...) == 0` yang digabung
   dengan `&&`.
3. Selain itu.

Pesan untuk langkah 3 tidak menyebut bagian mana yang salah. Login yang
bilang "password salah" memberi tahu orang yang menebak-nebak bahwa
namanya ada.

**Solusi yang dikerjakan.**

```c
// Homework 17, problem 4 -- solution.
//
// An empty string has '\0' as its first character, so name[0] == '\0'
// tests for it. Both strcmp calls must give 0, so && joins them.
// When the name is wrong, && skips the second strcmp.

#include <stdio.h>
#include <string.h>

int main(void) {
    char name[50] = "";
    char password[50] = "";

    printf("Name:     ");
    fgets(name, sizeof name, stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("Password: ");
    fgets(password, sizeof password, stdin);
    password[strcspn(password, "\n")] = '\0';

    if (name[0] == '\0') {
        puts("Name is empty.");
    } else if (strcmp(name, "keiko") == 0 && strcmp(password, "swordfish") == 0) {
        printf("Welcome, %s.\n", name);
    } else {
        puts("Wrong name or password.");
    }
    return 0;
}
```

    Name:     keiko
    Password: swordfish
    Welcome, keiko.

    Name:     Keiko
    Password: swordfish
    Wrong name or password.

**Kesalahan umum.**

- `if (strcmp(name, "keiko") && strcmp(password, "swordfish"))` tanpa
  `== 0`. Setiap `strcmp` bernilai bukan nol kalau string-nya *berbeda*,
  jadi ini hanya benar kalau keduanya salah.
- `name == ""`. GCC memberi warning `comparison with string literal
  results in unspecified behavior`, dan tesnya tidak pernah benar.
- Menguji nama kosong paling akhir. Nama kosong bukan `keiko`, jadi
  rantainya berhenti lebih dulu di `Wrong name or password.`

## Tantangan — Segitiga

**Soal.** Baca tiga sisi; tolak yang tidak mungkin; sebutkan jenis
segitiganya.

**Cara berpikir.** Tulis setiap aturan sebagai `bool`:

- `all_positive`: `a > 0 && b > 0 && c > 0`. Rangkaian `&&` hanya benar
  kalau setiap bagiannya benar.
- `sides_fit`: setiap pasangan sisi bersama lebih panjang dari sisi
  ketiga: `a + b > c && a + c > b && b + c > a`. Dengan `1 2 3`,
  `1 + 2` tidak lebih panjang dari `3`, jadi "segitiga"-nya datar.
- `all_equal`: `a == b && b == c`. Dua perbandingan sudah cukup: kalau
  `a` sama dengan `b` dan `b` sama dengan `c`, maka `a` sama dengan `c`.
- `two_equal`: `a == b || b == c || a == c`.

Lalu atur urutan rantainya. Tolak dulu: `!all_positive || !sides_fit`.
Lalu sama sisi sebelum sama kaki, karena tiga sisi yang sama juga
membuat `two_equal` benar. Sembarang adalah sisanya.

**Solusi yang dikerjakan.**

```c
// Homework 17, challenge -- solution.
//
// Each rule gets a bool with a name, so the if chain at the end reads
// like the task. The checks for "equilateral" come before "isosceles",
// because three equal sides also have two equal sides.

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    char line[50] = "";
    int a = 0;
    int b = 0;
    int c = 0;

    printf("Three sides: ");
    fgets(line, sizeof line, stdin);

    if (sscanf(line, "%d %d %d", &a, &b, &c) != 3) {
        puts("Type three whole numbers, such as 3 4 5.");
    } else {
        bool all_positive = a > 0 && b > 0 && c > 0;
        bool sides_fit = a + b > c && a + c > b && b + c > a;
        bool all_equal = a == b && b == c;
        bool two_equal = a == b || b == c || a == c;

        if (!all_positive || !sides_fit) {
            puts("Not a triangle.");
        } else if (all_equal) {
            puts("Equilateral: all three sides are equal.");
        } else if (two_equal) {
            puts("Isosceles: two sides are equal.");
        } else {
            puts("Scalene: no sides are equal.");
        }
    }
    return 0;
}
```

    Three sides: 3 4 5
    Scalene: no sides are equal.

    Three sides: 2 2 2
    Equilateral: all three sides are equal.

    Three sides: 1 2 3
    Not a triangle.

    Three sides: 3 4
    Type three whole numbers, such as 3 4 5.

**Kesalahan umum.**

- `a == b == c`. Seperti `1 <= x <= 10`, ini bisa di-compile, dengan
  warning `suggest parentheses around comparison in operand of '=='`.
  `a == b` memberikan 0 atau 1, yang lalu dibandingkan dengan `c`.
  `2 2 2` lalu tidak dianggap sama sisi, karena `1 == 2` salah.
- Menguji `two_equal` sebelum `all_equal`. `2 2 2` lalu mencetak
  `Isosceles`.
- Hanya memeriksa `a + b > c`. `1 10 2` lolos tes itu padahal bukan
  segitiga.

## Selesai?

Lanjut ke [Bab 18 — Loop](18-loops.html), di mana program bisa
mengulang pertanyaan sampai jawabannya valid.
