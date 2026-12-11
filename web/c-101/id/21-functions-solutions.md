# 21. Fungsi — Solusi PR

File solusi `.c` ada di `exercises/21/homework/solutions/`.

## Soal 1 — Kotak

**Soal.** Tulis `print_row(edge, middle, width)` dan gambar kotak 10
kali 4 dengan empat pemanggilan.

**Cara berpikir.** Setiap baris kotak punya bentuk yang sama: satu
karakter, deretan karakter lain, lalu karakter pertama lagi. Hanya kedua
karakter itu yang berubah, jadi keduanya menjadi parameter, dengan lebar
sebagai yang ketiga. Deretannya sepanjang `width - 2`, karena kedua tepi
memakai dua dari `width` tempat. `main` lalu hanya menggambarkan kotaknya:
atas, dua sisi, bawah.

**Solusi yang dikerjakan.**

```c
// Homework 21, problem 1 -- solution.
//
// print_row prints the first edge, a loop of width - 2 middle
// characters, the second edge and the newline. main describes the box
// as four rows and leaves the drawing to the function.

#include <stdio.h>

void print_row(char edge, char middle, int width) {
    putchar(edge);
    for (int i = 0; i < width - 2; i++) {
        putchar(middle);
    }
    putchar(edge);
    putchar('\n');
}

int main(void) {
    print_row('+', '-', 10);
    print_row('|', ' ', 10);
    print_row('|', ' ', 10);
    print_row('+', '-', 10);
    return 0;
}
```

Output:

    +--------+
    |        |
    |        |
    +--------+

**Kesalahan umum.**

- Mengulang `width` kali untuk bagian tengah. Setiap baris jadi selebar
  12 karakter, bukan 10.
- Menukar `edge` dan `middle` di pemanggilan. `print_row('-', '+', 10)`
  di-compile dan mencetak `-++++++++-`. Argument dicocokkan menurut
  posisi, dan dua parameter `char` tidak bisa dibedakan dari tipenya.
- Menulis `print_row` di bawah `main` tanpa prototype. GCC berhenti
  dengan `implicit declaration of function 'print_row'`.

## Soal 2 — Tahun kabisat

**Soal.** Kembalikan apakah sebuah tahun adalah tahun kabisat.

**Cara berpikir.** Aturannya punya tiga kasus, dan ketiganya tumpang
tindih: 2000 habis dibagi 4, 100, dan 400. Tes kasus yang paling khusus
dulu, dan kembalikan begitu ada yang cocok. Habis dibagi 400: kabisat.
Kalau tidak, habis dibagi 100: bukan kabisat. Kalau tidak juga,
jawabannya adalah apakah tahun itu habis dibagi 4. Tes terakhir itu
sudah berupa `bool`, jadi bisa langsung dikembalikan.

**Solusi yang dikerjakan.**

```c
// Homework 21, problem 2 -- solution.
//
// The rule as early returns, from the most specific case to the most
// general one: divisible by 400 is a leap year, by 100 is not, by 4
// is. Anything else is not.

#include <stdbool.h>
#include <stdio.h>

bool is_leap_year(int year) {
    if (year % 400 == 0) {
        return true;
    }
    if (year % 100 == 0) {
        return false;
    }
    return year % 4 == 0;
}

int main(void) {
    printf("1900: %d\n", is_leap_year(1900));
    printf("2000: %d\n", is_leap_year(2000));
    printf("2024: %d\n", is_leap_year(2024));
    printf("2026: %d\n", is_leap_year(2026));
    return 0;
}
```

Output:

    1900: 0
    2000: 1
    2024: 1
    2026: 0

Aturan yang sama muat dalam satu ekspresi, dengan `&&` dan `||` dari
Bab 17:

```c
return year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
```

Kedua versi benar. Versi dengan early return lebih mudah dicocokkan
dengan aturannya, satu baris demi satu baris.

**Kesalahan umum.**

- Mengetes 4 lebih dulu. `if (year % 4 == 0) { return true; }`
  mengembalikan `true` untuk 1900 sebelum aturan 100 sempat diperiksa.
- Mencetak di dalam `is_leap_year`. Soalnya meminta fungsi yang
  mengembalikan jawaban, supaya pemanggil juga bisa memakainya di `if`.
- Menghilangkan `return` terakhir. GCC memberi warning `control reaches
  end of non-void function`.

## Soal 3 — Clamp

**Soal.** Kembalikan `x`, ditarik masuk ke rentang `low` sampai `high`.

**Cara berpikir.** Dua kasus perlu diubah: di bawah rentang dan di
atasnya. Masing-masing adalah guard dengan early return. Nilai yang lolos
kedua guard sudah ada di dalam rentang dan dikembalikan apa adanya. Uji
setiap kasus dengan pemanggilannya sendiri, supaya kesalahan di satu
kasus tidak bisa bersembunyi di balik kasus lain.

**Solusi yang dikerjakan.**

```c
// Homework 21, problem 3 -- solution.
//
// Two guards with early returns handle the out-of-range cases. When
// neither fires, x is already in range and is returned unchanged.

#include <stdio.h>

int clamp(int x, int low, int high) {
    if (x < low) {
        return low;
    }
    if (x > high) {
        return high;
    }
    return x;
}

int main(void) {
    printf("clamp(-5, 0, 100) = %d\n", clamp(-5, 0, 100));
    printf("clamp(150, 0, 100) = %d\n", clamp(150, 0, 100));
    printf("clamp(42, 0, 100) = %d\n", clamp(42, 0, 100));
    return 0;
}
```

Output:

    clamp(-5, 0, 100) = 0
    clamp(150, 0, 100) = 100
    clamp(42, 0, 100) = 42

**Kesalahan umum.**

- Mengubah `x` lalu lupa mengembalikannya: `x = low;` di dalam `if`, dan
  tidak ada `return x;` di akhir. GCC memberi warning `control reaches
  end of non-void function`.
- Berharap `clamp(x, 0, 100);` di barisnya sendiri mengubah `x`. Fungsi
  mendapat salinan (pass by value). Tulis `x = clamp(x, 0, 100);`.
- Tertukar urutan argument di pemanggilan, misalnya `clamp(0, 100, -5)`.
  Ketiganya `int`, jadi GCC tidak bisa menangkapnya.

## Soal 4 — Perbaiki fungsinya

**Soal.** Buat file ini bisa di-compile tanpa warning, dengan `main`
tetap di atas.

**Cara berpikir.** Compile dan baca pesannya dari atas:

    exercises/21/homework/04-fix-the-functions.c: In function 'main':
    exercises/21/homework/04-fix-the-functions.c:19:14: error: implicit declaration of function 'take_damage' [-Wimplicit-function-declaration]
       19 |     health = take_damage(health, 12);
          |              ^~~~~~~~~~~
    exercises/21/homework/04-fix-the-functions.c:25:27: error: implicit declaration of function 'is_alive' [-Wimplicit-function-declaration]
       25 |     printf("Alive: %d\n", is_alive(health));
          |                           ^~~~~~~~
    exercises/21/homework/04-fix-the-functions.c: At top level:
    exercises/21/homework/04-fix-the-functions.c:37:6: error: conflicting types for 'is_alive'; have '_Bool(int,  int)'
       37 | bool is_alive(int health, int max_health) {
          |      ^~~~~~~~
    exercises/21/homework/04-fix-the-functions.c:25:27: note: previous implicit declaration of 'is_alive' with type 'int()'
       25 |     printf("Alive: %d\n", is_alive(health));
          |                           ^~~~~~~~
    exercises/21/homework/04-fix-the-functions.c: In function 'is_alive':
    exercises/21/homework/04-fix-the-functions.c:37:31: warning: unused parameter 'max_health' [-Wunused-parameter]
       37 | bool is_alive(int health, int max_health) {
          |                           ~~~~^~~~~~~~~~
    exercises/21/homework/04-fix-the-functions.c: In function 'take_damage':
    exercises/21/homework/04-fix-the-functions.c:35:1: warning: control reaches end of non-void function [-Wreturn-type]
       35 | }
          | ^

Tiga masalah:

1. **Pemanggilan sebelum definisi.** `main` tidak boleh dipindah, jadi
   kedua fungsi butuh prototype di atasnya. Error `conflicting types`
   adalah akibat dari yang pertama: sesudah pemanggilan yang tidak
   dikenal, GCC menebak fungsi yang mengembalikan `int`, padahal
   definisinya mengembalikan `bool`. Error itu hilang bersama error
   `implicit declaration`.
2. **`unused parameter 'max_health'`.** `is_alive` menerima dua
   parameter, memakai satu, dan `main` memberikan satu argument.
   Parameter kedua itu sisa, jadi dihapus, di definisi dan di
   prototype.
3. **`control reaches end of non-void function`.** Kedua tes di
   `take_damage` saling berlawanan, jadi salah satunya selalu benar,
   tapi GCC tidak menalar sejauh itu: ia melihat `else if` tanpa `else`
   sesudahnya. Ganti tes kedua dengan `return` biasa sesudah `if`.

**Solusi yang dikerjakan.**

```c
// Homework 21, problem 4 -- solution.
//
// 1. main calls take_damage and is_alive before their definitions, so
//    both get a prototype above main.
// 2. take_damage could reach its closing brace without a return. The
//    second test is the opposite of the first, so it becomes a plain
//    return after the if.
// 3. is_alive never used max_health, and main passes one argument, so
//    the parameter goes.

#include <stdbool.h>
#include <stdio.h>

int take_damage(int health, int damage);
bool is_alive(int health);

int main(void) {
    int health = 100;

    health = take_damage(health, 12);
    printf("Damage 12 -> health %d\n", health);

    health = take_damage(health, 150);
    printf("Damage 150 -> health %d\n", health);

    printf("Alive: %d\n", is_alive(health));
    return 0;
}

int take_damage(int health, int damage) {
    if (damage >= health) {
        return 0;
    }
    return health - damage;
}

bool is_alive(int health) {
    return health > 0;
}
```

Output:

    Damage 12 -> health 88
    Damage 150 -> health 0
    Alive: 0

**Kesalahan umum.**

- Menulis prototype `is_alive` dengan dua parameter,
  `bool is_alive(int health, int max_health);`. GCC lalu berhenti dengan
  `too few arguments to function 'is_alive'` di pemanggilan dalam `main`.
- Membungkam warning `return` dengan `return 0;` di akhir sambil
  mempertahankan `else if`. Itu bisa di-compile, tapi barisnya tidak
  pernah berjalan, dan pembaca berikutnya harus mencari tahu kenapa baris
  itu ada.
- Memperbaiki error pertama saja dan berharap sisanya tetap. Compile lagi
  sesudah setiap perbaikan: error `conflicting types` hilang dengan
  sendirinya, kedua warning tidak.

## Tantangan — Jam

**Soal.** Baca jam dan menit, lalu cetak waktunya dalam format 12 jam.

**Cara berpikir.** Dua tugas, dua fungsi. Membaca angka yang valid
adalah tugas `read_in_range`, disalin dari contoh. Mengubah waktu 24 jam
menjadi 12 jam adalah tugas `print_12_hour`:

- AM atau PM hanya bergantung pada jam: di bawah 12 adalah AM, mulai 12
  adalah PM.
- Jam yang ditampilkan adalah `hour % 12`, yang memberi 0 untuk 0 dan
  12. Keduanya ditampilkan sebagai 12.
- Menitnya butuh nol di depan: `%02d`.

`main` mengajukan dua pertanyaan, memeriksa setiap jawaban terhadap
nilai "tidak ada input" (`low - 1`, di sini `-1`), lalu memanggil
`print_12_hour`.

**Solusi yang dikerjakan.**

```c
// Homework 21, challenge -- solution.
//
// read_in_range is the function from exercises/21/09-read-in-range.c.
// print_12_hour turns 0 into 12, 13-23 into 1-11, and picks AM or PM
// from the original hour.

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

void print_12_hour(int hour, int minute) {
    char suffix = 'A';
    if (hour >= 12) {
        suffix = 'P';
    }

    int shown = hour % 12;
    if (shown == 0) {
        shown = 12;
    }

    printf("Time: %d:%02d %cM\n", shown, minute, suffix);
}

int main(void) {
    printf("Hour (0 to 23): ");
    int hour = read_in_range(0, 23);
    if (hour < 0) {
        puts("No time given.");
        return 1;
    }

    printf("Minute (0 to 59): ");
    int minute = read_in_range(0, 59);
    if (minute < 0) {
        puts("No time given.");
        return 1;
    }

    print_12_hour(hour, minute);
    return 0;
}
```

Tiga kali dijalankan:

    Hour (0 to 23): 15
    Minute (0 to 59): 7
    Time: 3:07 PM

    Hour (0 to 23): 24
    Enter a number from 0 to 23: abc
    Enter a number from 0 to 23: 0
    Minute (0 to 59): 30
    Time: 12:30 AM

    Hour (0 to 23): 12
    Minute (0 to 59): 
    No time given.

Pada yang terakhir, input berakhir (Ctrl+D) di pertanyaan menit.

`print_12_hour` membiarkan `hour` tidak berubah dan menaruh nilai hasil
konversi di variabel baru, `shown`. AM atau PM ditentukan dari jam
aslinya, jadi urutan kedua langkah itu tidak penting.

**Kesalahan umum.**

- Memeriksa `hour < 1` sesudah membaca. Itu tes "tidak ada input" untuk
  rentang yang mulai dari 1. Di sini 0 adalah jam yang valid, dan nilai
  "tidak ada input" adalah `-1`, jadi tesnya `hour < 0`.
- Mengubah `hour` ke format 12 jam dulu, lalu menentukan AM atau PM dari
  situ. Sesudah `hour = hour % 12`, 15 sudah menjadi 3, dan waktunya
  tercetak `3:07 AM`.
- Mencetak menit dengan `%d`. 7 menit tampil sebagai `3:7 PM`.
- Menulis `if (hour > 12)` untuk PM. Jam 12 adalah tengah hari, yaitu
  PM.

## Selesai?

Sekarang kamu bisa menulis fungsimu sendiri dengan parameter dan nilai
kembalian, mendeklarasikannya dengan prototype, `return` lebih awal dari
dalam loop, dan kamu tahu bahwa setiap argument diberikan sebagai
salinan. Bab berikutnya, **Array**, menyimpan banyak nilai bertipe sama
di bawah satu nama, dan menunjukkan cara memberikannya ke fungsi.
