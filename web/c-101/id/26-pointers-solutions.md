# 26. Pointer — Solusi PR

File solusi `.c` ada di `exercises/26/homework/solutions/`.

## Soal 1 — Gandakan

**Soal.** Tulis dua fungsi yang mengubah variabel milik pemanggil.

**Cara berpikir.** Fungsi hanya bisa mengubah variabel pemanggil kalau
ia tahu di mana variabel itu berada. Jadi kedua fungsi menerima
pointer, `int *`, dan pemanggilannya mengirim `&coins` dan `&total`. Di
dalam fungsi, variabelnya adalah `*value` atau `*total`, dan operator
biasa bekerja padanya: `*value *= 2` menggandakannya, `*total += amount`
menambahkan ke dalamnya.

**Solusi yang dikerjakan.**

```c
// Homework 26, problem 1 -- solution.
//
// Each function receives the address of the caller's variable and
// changes the variable through *. The call passes &coins, not coins.

#include <stdio.h>

void double_it(int *value) {
    *value *= 2;
}

void add_to(int *total, int amount) {
    *total += amount;
}

int main(void) {
    int coins = 7;
    int total = 0;

    printf("coins: %d\n", coins);
    double_it(&coins);
    printf("coins after double_it: %d\n", coins);
    double_it(&coins);
    printf("coins after double_it: %d\n", coins);

    add_to(&total, 5);
    add_to(&total, 12);
    add_to(&total, 8);
    printf("total: %d\n", total);
    return 0;
}
```

Output:

    coins: 7
    coins after double_it: 14
    coins after double_it: 28
    total: 25

**Kesalahan umum.**

- Menulis `value *= 2;` tanpa `*`. Itu mengalikan alamatnya, dan GCC
  berhenti dengan `invalid operands to binary *`: alamat tidak bisa
  dikalikan.
- Memanggil `double_it(coins)`. GCC berhenti dengan
  `makes pointer from integer without a cast` dan menyarankan `&`.
- Menulis `int double_it(int value)` dan mengembalikan hasilnya. Itu
  juga berhasil, tapi tugasnya adalah mengubah variabel lewat pointer.

## Soal 2 — Urutkan tiga

**Soal.** Urutkan tiga variabel milik pemanggil.

**Cara berpikir.** Tiga nilai bisa diurutkan dengan tiga langkah
bandingkan-lalu-tukar, seperti bubble sort kecil (Bab 23):

1. Kalau `*a > *b`, tukar. Sekarang `*b` adalah yang lebih besar dari
   dua yang pertama.
2. Kalau `*b > *c`, tukar. Sekarang `*c` adalah yang terbesar dari
   ketiganya.
3. Kalau `*a > *b`, tukar lagi. Dua yang pertama sekarang berurutan.

`a`, `b`, dan `c` sudah berisi alamat, jadi dikirim ke `swap` apa
adanya: `swap(a, b)`, bukan `swap(&a, &b)`.

**Solusi yang dikerjakan.**

```c
// Homework 26, problem 2 -- solution.
//
// Three compare-and-swap steps sort three values: after the first two,
// the largest is in *c; the third puts the smaller two in order. a, b
// and c are already pointers, so they are passed to swap without &.

#include <stdio.h>

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void sort_three(int *a, int *b, int *c) {
    if (*a > *b) {
        swap(a, b);
    }
    if (*b > *c) {
        swap(b, c);
    }
    if (*a > *b) {
        swap(a, b);
    }
}

void show(int x, int y, int z) {
    printf("%d %d %d -> ", x, y, z);
    sort_three(&x, &y, &z);
    printf("%d %d %d\n", x, y, z);
}

int main(void) {
    show(3, 1, 2);
    show(9, 8, 7);
    show(5, 5, 1);
    return 0;
}
```

Output:

    3 1 2 -> 1 2 3
    9 8 7 -> 7 8 9
    5 5 1 -> 1 5 5

Parameter `x`, `y`, dan `z` milik `show` adalah variabelnya sendiri,
jadi `sort_three(&x, &y, &z)` mengurutkannya, dan `printf` kedua
menampilkan hasilnya.

**Kesalahan umum.**

- `swap(&a, &b)` di dalam `sort_three`. `&a` adalah alamat pointer `a`,
  bertipe `int **`, dan GCC berhenti dengan
  `passing argument 1 of 'swap' from incompatible pointer type`.
- Membandingkan `a > b` alih-alih `*a > *b`. Itu membandingkan
  alamatnya, yang menyatakan di mana variabelnya berada, bukan nilai
  mana yang lebih besar. GCC tidak memberi warning.
- Berhenti setelah dua langkah. `3 1 2` menjadi `1 2 3`, tapi `9 8 7`
  menjadi `8 7 9`.

## Soal 3 — Bagi dengan sisa

**Soal.** Kembalikan dua hasil dan satu tanda berhasil dari satu
fungsi.

**Cara berpikir.** Ini pola `read_in_range` di
`exercises/26/04-read-int.c`: nilai kembalian menyatakan berhasil atau
tidak, dan hasilnya keluar lewat pointer. Pembaginya diperiksa lebih
dulu; kalau 0, fungsi mengembalikan `false` sebelum membagi, jadi
program tidak pernah membagi dengan nol (Bab 16). Pemanggil
mendeklarasikan dua variabel hasil dan mengirim alamatnya.

**Solusi yang dikerjakan.**

```c
// Homework 26, problem 3 -- solution.
//
// The return value answers "did it work?"; the two results go out
// through the pointers. The check comes before the division, so the
// program never divides by zero.

#include <stdbool.h>
#include <stdio.h>

bool divide(int dividend, int divisor, int *quotient, int *remainder) {
    if (divisor == 0) {
        return false;
    }
    *quotient = dividend / divisor;
    *remainder = dividend % divisor;
    return true;
}

int main(void) {
    char line[50] = "";
    int dividend = 0;
    int divisor = 0;

    printf("Two numbers: ");
    while (fgets(line, sizeof line, stdin) != NULL) {
        if (sscanf(line, "%d %d", &dividend, &divisor) != 2) {
            puts("Please type two whole numbers.");
        } else {
            int quotient = 0;
            int remainder = 0;
            if (divide(dividend, divisor, &quotient, &remainder)) {
                printf("%d / %d = %d remainder %d\n", dividend, divisor, quotient, remainder);
            } else {
                puts("Cannot divide by zero.");
            }
        }
        printf("Two numbers: ");
    }
    printf("\n");
    return 0;
}
```

Satu sesi, diakhiri dengan Ctrl+D:

    Two numbers: 17 5
    17 / 5 = 3 remainder 2
    Two numbers: 8 0
    Cannot divide by zero.
    Two numbers: hello
    Please type two whole numbers.
    Two numbers: -17 5
    -17 / 5 = -3 remainder -2
    Two numbers: 

Untuk bilangan yang dibagi negatif, `/` membulatkan ke arah nol dan `%`
mengikuti tanda bilangan yang dibagi (Bab 12): -3 kali 5 ditambah -2
adalah -17.

**Kesalahan umum.**

- Membagi sebelum memeriksa: `*quotient = dividend / divisor;` sebagai
  baris pertama. Untuk `8 0` program berhenti dengan
  `Floating point exception`.
- Mencetak hasilnya di dalam `divide`. Lalu `divide` tidak bisa dipakai
  oleh program yang ingin memakai angkanya untuk hal lain.
- Lupa `&` di `divide(dividend, divisor, quotient, remainder)`. GCC
  berhenti dengan `makes pointer from integer without a cast` untuk
  kedua argumen.

## Soal 4 — Perbaiki pointer-nya

**Soal.** Buat file ini bisa di-compile tanpa warning.

**Cara berpikir.** Compile dan baca pesan-pesannya dari atas:

    exercises/26/homework/04-fix-the-pointers.c: In function 'add_potion':
    exercises/26/homework/04-fix-the-pointers.c:24:5: warning: value computed is not used [-Wunused-value]
       24 |     *potions++;
          |     ^~~~~~~~~~
    exercises/26/homework/04-fix-the-pointers.c: In function 'main':
    exercises/26/homework/04-fix-the-pointers.c:35:14: error: passing argument 1 of 'take_hit' makes pointer from integer without a cast [-Wint-conversion]
       35 |     take_hit(health, 30);
          |              ^~~~~~
          |              |
          |              int
    exercises/26/homework/04-fix-the-pointers.c:35:14: note: possible fix: take the address with '&'
       35 |     take_hit(health, 30);
          |              ^~~~~~
          |              &
    exercises/26/homework/04-fix-the-pointers.c:15:20: note: expected 'int *' but argument is of type 'int'
       15 | void take_hit(int *health, int damage) {
          |               ~~~~~^~~~~~
    exercises/26/homework/04-fix-the-pointers.c:36:21: error: initialization of 'double *' from incompatible pointer type 'int *' [-Wincompatible-pointer-types]
       36 |     double *purse = &gold;
          |                     ^
    exercises/26/homework/04-fix-the-pointers.c:37:14: error: passing argument 1 of 'add_gold' from incompatible pointer type [-Wincompatible-pointer-types]
       37 |     add_gold(purse, 15);
          |              ^~~~~
          |              |
          |              double *
    exercises/26/homework/04-fix-the-pointers.c:19:20: note: expected 'int *' but argument is of type 'double *'
       19 | void add_gold(int *gold, int amount) {
          |               ~~~~~^~~~

1. **`*potions++`** memajukan pointer-nya alih-alih menambah `int`-nya.
   Tulis `(*potions)++;`.
2. **`take_hit(health, 30)`** mengirim nilai `health`; fungsinya butuh
   alamatnya. Tulis `take_hit(&health, 30)`, seperti kata note-nya.
3. **`double *purse = &gold;`** mengarahkan `double *` ke sebuah `int`.
   `purse` harus `int *`. Error di baris 37 adalah akibat dari error
   ini dan ikut hilang bersamanya.

Setelah ketiganya diperbaiki, compile lagi menampilkan satu warning
lagi, yang baru diperiksa GCC setelah error-nya hilang:

    exercises/26/homework/04-fix-the-pointers.c: In function 'main':
    exercises/26/homework/04-fix-the-pointers.c:40:13: warning: 'target' is used uninitialized [-Wuninitialized]
       40 |     *target = 0;
          |     ~~~~~~~~^~~
    exercises/26/homework/04-fix-the-pointers.c:31:10: note: 'target' was declared here
       31 |     int *target;
          |          ^~~~~~

4. **`int *target;`** tidak menunjuk ke mana pun, dan `*target = 0`
   menulis ke tempat acak. Tidak ada bagian program yang butuh
   `target`, jadi ia dihapus, bersama deklarasinya.

**Solusi yang dikerjakan.**

```c
// Homework 26, problem 4 -- solution.
//
// take_hit needs the address of health: &health. purse must have the
// type of what it points to: int *. *potions++ moved the pointer
// instead of adding to the int; (*potions)++ adds to the int. target
// pointed nowhere and was not needed, so it is gone.

#include <stdio.h>

void take_hit(int *health, int damage) {
    *health -= damage;
}

void add_gold(int *gold, int amount) {
    *gold += amount;
}

void add_potion(int *potions) {
    (*potions)++;
}

int main(void) {
    int health = 100;
    int gold = 50;
    int potions = 0;

    printf("Health %d, gold %d\n", health, gold);

    take_hit(&health, 30);
    int *purse = &gold;
    add_gold(purse, 15);
    printf("Health %d, gold %d\n", health, gold);

    add_potion(&potions);
    add_potion(&potions);
    printf("Potions: %d\n", potions);
    return 0;
}
```

Output:

    Health 100, gold 50
    Health 70, gold 65
    Potions: 2

**Kesalahan umum.**

- Memperbaiki `purse` dengan cast, `double *purse = (double *) &gold;`.
  Error-nya hilang, tapi tipenya tetap salah; cast hanya menyuruh GCC
  berhenti memeriksa. Cocokkan tipenya.
- Mengubah `int *target;` menjadi `int *target = NULL;` dan
  mempertahankan `*target = 0;`. Warning-nya hilang, dan program crash
  dengan `Segmentation fault`. Pointer `NULL` juga tidak boleh
  di-dereference.
- Berhenti saat error-nya hilang, sebelum warning terakhir muncul.
  Selalu compile sekali lagi setelah perbaikan.

## Tantangan — Stack angka

**Soal.** Tulis `push` dan `pop` untuk stack di dalam array, dan loop
perintah yang memakainya.

**Cara berpikir.** `count` punya dua tugas: ia jumlah nilai di stack,
sekaligus indeks tempat nilai berikutnya ditaruh.

- **push**: kalau `*count == capacity`, stack penuh: kembalikan
  `false`. Kalau tidak, simpan nilainya di `values[*count]` dan tambah
  jumlahnya dengan 1.
- **pop**: kalau `*count == 0`, stack kosong: kembalikan `false`. Kalau
  tidak, kurangi jumlahnya dengan 1 lebih dulu; `values[*count]` lalu
  adalah nilai terakhir. Simpan di `*value`.

`pop` punya dua hasil, nilainya dan "berhasil atau tidak", jadi ia
memakai pola Soal 3: kembalian `bool`, nilai lewat pointer.

Untuk perintahnya, `sscanf(line, "push %d", &value) == 1` cocok dengan
baris yang diawali kata `push` lalu sebuah angka. Teks di format selain
konversi `%` harus muncul di input apa adanya. `pop` dan `show`
dicocokkan sebagai satu baris utuh dengan `strcmp`.

**Solusi yang dikerjakan.**

```c
// Homework 26, challenge -- solution.
//
// count is the number of values on the stack and also the index where
// the next push goes. push and pop change the caller's count through
// the pointer; pop hands the value out through a second pointer, so
// the return value is free to say whether it worked.

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

void print_stack(const int values[], size_t count) {
    printf("Stack:");
    for (size_t i = 0; i < count; i++) {
        printf(" %d", values[i]);
    }
    printf(" (%zu)\n", count);
}

bool push(int values[], size_t *count, size_t capacity, int value) {
    if (*count == capacity) {
        return false;
    }
    values[*count] = value;
    (*count)++;
    return true;
}

bool pop(int values[], size_t *count, int *value) {
    if (*count == 0) {
        return false;
    }
    (*count)--;
    *value = values[*count];
    return true;
}

int main(void) {
    int stack[4] = {0};
    const size_t CAPACITY = sizeof(stack) / sizeof(stack[0]);
    size_t count = 0;
    char line[50] = "";

    printf("A stack of up to %zu numbers.\n", CAPACITY);
    while (true) {
        printf("> ");
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n");
            break;
        }
        line[strcspn(line, "\n")] = '\0';
        if (line[0] == '\0') {
            break;
        }

        int value = 0;
        if (sscanf(line, "push %d", &value) == 1) {
            if (!push(stack, &count, CAPACITY, value)) {
                puts("Stack is full.");
            }
        } else if (strcmp(line, "pop") == 0) {
            if (pop(stack, &count, &value)) {
                printf("Popped %d\n", value);
            } else {
                puts("Stack is empty.");
            }
        } else if (strcmp(line, "show") == 0) {
            print_stack(stack, count);
        } else {
            puts("Unknown command.");
        }
    }

    print_stack(stack, count);
    return 0;
}
```

Satu sesi, diakhiri dengan baris kosong:

Input:

```text
pop
push 3
push 8
push 1
show
pop
push 4
push 9
push 2
show
hello
```

Output:

    A stack of up to 4 numbers.
    > pop
    Stack is empty.
    > push 3
    > push 8
    > push 1
    > show
    Stack: 3 8 1 (3)
    > pop
    Popped 1
    > push 4
    > push 9
    > push 2
    Stack is full.
    > show
    Stack: 3 8 4 9 (4)
    > hello
    Unknown command.
    > 
    Stack: 3 8 4 9 (4)

**Kesalahan umum.**

- Di `pop`, membaca `values[*count]` sebelum mengurangi jumlahnya. Itu
  membaca satu posisi setelah nilai terakhir: salinan lama yang
  tertinggal, atau `values[4]`, di luar array, kalau stack penuh.
- Menulis `*count--;`. Seperti `*count++`, GCC memberi warning
  `value computed is not used`, dan jumlahnya tidak pernah berubah.
- Menguji `push` dengan `strcmp(line, "push") == 0`. Barisnya
  `push 3`, bukan `push`, jadi tidak pernah cocok.

## Selesai?

Sekarang kamu bisa mengambil alamat sebuah variabel, menyimpannya di
pointer, dan memakai pointer itu untuk membaca dan mengubah variabelnya.
Fungsi bisa mengubah variabel milik pemanggilnya, menyerahkan beberapa
hasil, dan menyatakan berhasil atau tidak. Bab berikutnya, **Pointer dan
array**, menunjukkan bahwa array selama ini sudah bekerja dengan
pointer, dan memakai itu untuk menelusuri array dan mengurutkannya
dengan `qsort` dari library.
