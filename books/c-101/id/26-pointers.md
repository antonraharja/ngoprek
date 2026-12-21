# 26. Pointer

Beberapa hal di bab-bab sebelumnya ditunda dengan "nanti": `&` di
`scanf("%d", &age)`, `NULL` yang dikembalikan `fgets` di akhir input,
`int *` di pesan-pesan GCC, dan aturan bahwa fungsi menerima salinan
argumennya sehingga tidak bisa mengubah variabel milik pemanggil.
Semuanya berakar pada satu gagasan: sebuah nilai bisa menyatakan **di
mana** nilai lain disimpan. Nilai seperti itu disebut **pointer**.

Bab ini membahas apa itu alamat, cara menyimpannya di variabel pointer,
dan cara fungsi memakai pointer untuk mengubah variabel milik pemanggil
serta mengembalikan lebih dari satu hasil. Contoh-contohnya ada di
`exercises/26/`.

## Memori dan alamat

Selama program berjalan, variabel-variabelnya tinggal di memori
komputer. Bayangkan memori sebagai deretan kotak bernomor yang sangat
panjang, masing-masing berisi satu byte. Nomor sebuah kotak adalah
**alamat**-nya.

Sebuah variabel memakai kotak sebanyak yang dibutuhkan tipenya: `int`
memakai 4 (Bab 11 mengukurnya dengan `sizeof`), `double` memakai 8.
Alamat sebuah variabel adalah nomor kotak pertamanya. Program yang
menentukan di mana setiap variabel ditaruh; kamu tidak pernah memilih
nomornya sendiri, tapi kamu bisa menanyakannya.

## Mengambil alamat dengan `&`

Operator `&` di depan variabel menghasilkan alamatnya. `printf`
mencetak alamat dengan `%p`. Ini `exercises/26/01-addresses.c`:

```c
// Chapter 26 example: every variable has an address. & gives it, and
// printf prints it with %p.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o addresses exercises/26/01-addresses.c
// Run:     ./addresses

#include <stdio.h>

int main(void) {
    int score = 90;
    int lives = 3;
    double price = 2.50;

    printf("score = %d, stored at %p\n", score, (void *) &score);
    printf("lives = %d, stored at %p\n", lives, (void *) &lives);
    printf("price = %.2f, stored at %p\n", price, (void *) &price);

    printf("sizeof(score):  %zu\n", sizeof(score));
    printf("sizeof(&score): %zu\n", sizeof(&score));
    printf("sizeof(&price): %zu\n", sizeof(&price));
    return 0;
}
```

Satu kali jalan:

    score = 90, stored at 0x7ffed1c1f188
    lives = 3, stored at 0x7ffed1c1f18c
    price = 2.50, stored at 0x7ffed1c1f190
    sizeof(score):  4
    sizeof(&score): 8
    sizeof(&price): 8

- **Alamatnya** dicetak dalam heksadesimal, dengan awalan `0x`.
  Alamat-alamat ini berubah setiap kali program dijalankan: sistem
  menaruh memori program di tempat lain setiap kali, sebagai
  perlindungan terhadap serangan. Angkamu akan berbeda dari ini.
- **`lives` terletak 4 kotak setelah `score`**: `...188` dan `...18c`
  berselisih 4 (`c` adalah 12 dalam heksadesimal), ukuran sebuah `int`.
  Di sini compiler memilih menaruhnya bersebelahan; ia tidak wajib
  begitu.
- **Sebuah alamat memakai 8 byte** di Ubuntu 64-bit, apa pun tipe yang
  ditunjuknya.
- **`(void *)`** adalah cast, seperti `(double)` di Bab 12. `%p`
  mengharapkan alamat bertipe `void *`, "alamat dari apa saja" secara
  umum, yang dibahas lagi di Bab 27. Tanpa cast, `-pedantic` membuat
  GCC memberi warning:

      exercises/26/01-addresses.c:13:36: warning: format '%p' expects argument of type 'void *', but argument 3 has type 'int *' [-Wformat=]

  Tulis cast itu setiap kali kamu mencetak alamat.

`int *` di warning itu adalah tipe `&score`: "alamat sebuah `int`".
Bab 15 menunjukkan tipe yang sama di warning untuk pemanggilan `scanf`
tanpa `&`.

## Variabel pointer

Sebuah alamat bisa disimpan di variabel. Variabel yang menyimpan alamat
sebuah `int` dideklarasikan dengan `*` di antara tipe dan nama:

```c
int *p = &score;
```

Baca dari namanya ke luar: `p` adalah pointer (`*`) ke sebuah `int`.
Tipenya `int *`. Dikatakan "`p` menunjuk ke `score`".

Dengan pointer kamu bisa menjangkau variabel yang ditunjuknya. `*p`,
dengan `*` di depan pointer, berarti "variabel di alamat yang ada di
`p`". Ini disebut **dereference** pointer. `*p` bekerja seperti
variabelnya sendiri: kamu bisa membacanya, mengisinya, dan memakainya
dalam hitungan. Ini `exercises/26/02-first-pointer.c`:

```c
// Chapter 26 example: a pointer variable holds an address. * reads and
// changes the variable it points to.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o first-pointer exercises/26/02-first-pointer.c
// Run:     ./first-pointer

#include <stdio.h>

int main(void) {
    int score = 90;
    int *p = &score;            // p holds the address of score

    printf("score:    %d\n", score);
    printf("&score:   %p\n", (void *) &score);
    printf("p:        %p\n", (void *) p);
    printf("*p:       %d\n", *p);

    *p = 75;                    // changes score, through p
    printf("score is now %d\n", score);

    *p += 10;
    printf("score is now %d\n", score);

    int bonus = 5;
    p = &bonus;                 // p now points to another variable
    *p = 20;
    printf("score %d, bonus %d\n", score, bonus);
    return 0;
}
```

Satu kali jalan:

    score:    90
    &score:   0x7ffe292ec048
    p:        0x7ffe292ec048
    *p:       90
    score is now 75
    score is now 85
    score 85, bonus 20

- **`p` menyimpan angka yang sama dengan `&score`.** Hanya itu sebuah
  pointer: variabel yang nilainya berupa alamat.
- **`*p = 75;`** menyimpan 75 di kotak yang ditunjuk `p`, yaitu
  `score`. Baris itu tidak pernah menyebut `score`, tapi `score` tetap
  berubah.
- **`p = &bonus;`** (tanpa `*`) mengubah pointer-nya sendiri: sejak itu
  ia menunjuk ke `bonus`, dan `*p = 20` mengubah `bonus`.

`*` punya dua tugas, dan letaknya yang membedakan:

| Letak | Arti | Contoh |
|---|---|---|
| Di deklarasi | "variabel ini adalah pointer" | `int *p = &score;` |
| Di depan pointer, di tempat lain | "variabel yang ditunjuknya" | `*p = 75;` |

`&` dan `*` saling membatalkan: `*&score` adalah `score`, dan `&*p`
adalah `p`.

Bab 11 menunjukkan pesan `initialization of 'int' from 'char *'` untuk
`int score = "fifty";`. Sekarang tipenya bisa dibaca: `char *` adalah
pointer ke sebuah `char`. String literal menyerahkan alamat karakter
pertamanya. Bab 28 membahas string dan pointer.

::: try-this
Tambahkan pointer kedua, `int *q = &score;`, ke
`exercises/26/02-first-pointer.c`. Ubah `score` lewat `q` dan cetak
`*p` sebelum `p` dipindah ke `bonus`. Dua pointer ke variabel yang sama
melihat nilai yang sama.
:::

## Pointer harus menunjuk ke suatu tempat

Pointer yang dideklarasikan tanpa nilai berisi sampah, seperti variabel
lain yang tidak diinisialisasi (Bab 11). Melakukan dereference padanya
membaca atau menulis tempat acak di memori. Dengan `int *p;` sebagai
ganti `int *p = &score;` di `exercises/26/02-first-pointer.c`, GCC
memberi warning:

    exercises/26/02-first-pointer.c: In function 'main':
    exercises/26/02-first-pointer.c:14:5: warning: 'p' is used uninitialized [-Wuninitialized]
       14 |     printf("p:        %p\n", (void *) p);
          |     ^~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    exercises/26/02-first-pointer.c:10:10: note: 'p' was declared here
       10 |     int *p;
          |          ^

Tetap dijalankan, program mencetak:

    score:    90
    &score:   0x7ffc72cf9188
    p:        (nil)
    Segmentation fault (core dumped)

Di sini `p` kebetulan bernilai 0, yang dicetak glibc sebagai `(nil)`.
`*p` lalu meminta kotak nomor 0, yang tidak boleh dipakai program mana
pun, dan sistem menghentikan program. **Segmentation fault** adalah nama
dari sistem untuk "program ini menyentuh memori yang bukan miliknya".
Di lain waktu, sampahnya bisa berupa alamat yang *sedang* dipakai, dan
program menimpa salah satu variabelnya sendiri tanpa pesan apa pun.
Jadi: **beri setiap pointer nilai saat mendeklarasikannya.** Kalau
belum ada yang bisa ditunjuk, pakai `NULL`, yang dijelaskan di bawah.

## Tipenya harus cocok

`int *` menunjuk ke `int`, `double *` ke `double`. Tipe itu menentukan
berapa byte yang dicakup `*p` dan cara membacanya, jadi GCC tidak
membiarkanmu mencampurnya. Dengan `double *p = &score;` di
`exercises/26/02-first-pointer.c`, pesan pertamanya:

    exercises/26/02-first-pointer.c: In function 'main':
    exercises/26/02-first-pointer.c:10:17: error: initialization of 'double *' from incompatible pointer type 'int *' [-Wincompatible-pointer-types]
       10 |     double *p = &score;
          |                 ^

GCC versi lama hanya memberi warning di sini. Sejak GCC 14 ini error,
dan program tidak dibuat. Lewat `double *`, `*p` akan membaca 8 byte
sebagai `double` padahal yang tersimpan hanya `int` 4 byte.

## Mengubah variabel milik pemanggil

Bab 21 menunjukkan bahwa fungsi menerima salinan setiap argumen. Fungsi
yang harus menukar dua variabel milik pemanggilnya tidak bisa
melakukannya dengan salinan. Dengan alamatnya bisa: alamat mengarah ke
variabel pemanggil itu sendiri. Ini `exercises/26/03-swap.c`:

```c
// Chapter 26 example: swap two of the caller's variables. The first
// version gets copies and changes nothing; the second gets addresses.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o swap exercises/26/03-swap.c
// Run:     ./swap

#include <stdio.h>

void swap_copies(int a, int b) {
    int temp = a;
    a = b;
    b = temp;
    printf("Inside swap_copies: a = %d, b = %d\n", a, b);
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int main(void) {
    int x = 1;
    int y = 2;

    swap_copies(x, y);
    printf("After swap_copies: x = %d, y = %d\n", x, y);

    swap(&x, &y);
    printf("After swap:        x = %d, y = %d\n", x, y);
    return 0;
}
```

Output:

    Inside swap_copies: a = 2, b = 1
    After swap_copies: x = 1, y = 2
    After swap:        x = 2, y = 1

`swap_copies` menukar salinannya sendiri, dan `x` serta `y` tidak
tersentuh. `swap` bekerja dengan cara lain:

1. Pemanggilan `swap(&x, &y)` mengirim alamat `x` dan `y`.
2. Parameter `int *a` dan `int *b` menerima alamat-alamat itu.
   Keduanya tetap salinan, tapi salinan alamat: `a` menunjuk ke `x`,
   `b` ke `y`.
3. `*a` dan `*b` adalah `x` dan `y` itu sendiri, jadi tiga assignment
   itu menukar variabel milik pemanggil.

Penukarannya sama dengan tiga langkah penukaran di selection sort Bab
23, dengan `*a` dan `*b` sebagai ganti dua elemen array.

Kalau `&` di pemanggilan dihilangkan, `swap(x, y)` mengirim dua nilai
`int` di tempat yang mengharapkan alamat. GCC berhenti dengan error
untuk setiap argumen; yang pertama:

    exercises/26/03-swap.c: In function 'main':
    exercises/26/03-swap.c:28:10: error: passing argument 1 of 'swap' makes pointer from integer without a cast [-Wint-conversion]
       28 |     swap(x, y);
          |          ^
          |          |
          |          int
    exercises/26/03-swap.c:28:10: note: possible fix: take the address with '&'
       28 |     swap(x, y);
          |          ^
          |          &
    exercises/26/03-swap.c:15:16: note: expected 'int *' but argument is of type 'int'
       15 | void swap(int *a, int *b) {
          |           ~~~~~^

"Makes pointer from integer" berarti sebuah `int` diberikan di tempat
`int *` seharusnya, dan note-nya bahkan menyarankan `&`.

Bab 24 menulis ulang sebuah toko tanpa variabel global: fungsinya hanya
menghitung, dan `main` yang mengubah `gold`. Fungsi seperti
`void earn(int *gold, int amount)` sekarang bisa mengubah `gold` milik
`main` secara langsung. Kedua gaya itu bisa dipakai. Mengembalikan
nilai membuat setiap perubahan terlihat di pemanggil
(`gold = earn(gold, 30);`); parameter pointer adalah alatnya kalau ada
lebih dari satu hal yang diubah, seperti di `swap`.

::: try-this
Di `exercises/26/03-swap.c`, tambahkan fungsi
`void make_positive(int *n)` yang mengubah bilangan negatif menjadi
positif, dan panggil untuk variabel berisi `-5`. Lalu hapus `&` dari
pemanggilanmu dan baca error-nya.
:::

## `&` di `scanf` dan `sscanf`

Sekarang `&` dari Bab 15 bisa dijelaskan. `scanf("%d", &age)` harus
menyimpan angka di `age`. Seperti fungsi lain, `scanf` menerima salinan
argumennya, jadi nilai `age` tidak ada gunanya baginya. Ia butuh alamat
`age`, dan menyimpan angkanya lewat pointer itu, seperti `swap`
menyimpan lewat `a` dan `b`. Warning di Bab 15,
`format '%d' expects argument of type 'int *'`, mengatakan persis itu.

`sscanf(line, "%d %d", &total, &people)` dari Bab 16 melakukan hal yang
sama dengan dua pointer: ia punya dua hasil untuk diserahkan, dan nilai
kembalian yang menyatakan berapa yang ditemukan. Fungsimu sendiri bisa
mengikuti pola itu: **nilai kembalian menyatakan berhasil atau tidak,
dan hasilnya keluar lewat pointer.**

`read_in_range` di Bab 21 mengembalikan `low - 1` untuk menyatakan
"input habis", karena satu-satunya nilai kembaliannya harus membawa
angka sekaligus tanda akhir input. Dengan parameter pointer, keduanya
terpisah. Ini `exercises/26/04-read-int.c`:

```c
// Chapter 26 example: read_in_range from Chapter 21 with a pointer
// parameter. The return value says whether a number was read; the
// number itself goes to the caller's variable.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-int exercises/26/04-read-int.c
// Run:     ./read-int

#include <stdbool.h>
#include <stdio.h>

bool read_in_range(const char prompt[], int low, int high, int *result) {
    char line[50] = "";
    int number = 0;

    printf("%s", prompt);
    while (true) {
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n");
            return false;
        }
        if (sscanf(line, "%d", &number) == 1 && number >= low && number <= high) {
            *result = number;
            return true;
        }
        printf("Enter a number from %d to %d: ", low, high);
    }
}

int main(void) {
    int level = 0;
    int lives = 0;

    if (!read_in_range("Level (1 to 99): ", 1, 99, &level)) {
        puts("No level given.");
        return 1;
    }
    if (!read_in_range("Lives (1 to 5): ", 1, 5, &lives)) {
        puts("No lives given.");
        return 1;
    }

    printf("Starting at level %d with %d lives\n", level, lives);
    return 0;
}
```

Satu kali jalan:

    Level (1 to 99): 0
    Enter a number from 1 to 99: 150
    Enter a number from 1 to 99: 12
    Lives (1 to 5): three
    Enter a number from 1 to 5: 4
    Starting at level 12 with 4 lives

Dan satu kali jalan yang mengakhiri input dengan Ctrl+D di pertanyaan
kedua:

    Level (1 to 99): 7
    Lives (1 to 5): 
    No lives given.

- **`int *result`** adalah tempat angkanya disimpan. Fungsi menulis
  `*result` hanya kalau angkanya valid; di akhir input ia membiarkan
  variabel pemanggil dan mengembalikan `false`.
- **Pemanggilannya** enak dibaca di dalam `if`: "kalau level tidak bisa
  dibaca, berhenti".
- **Tidak ada nilai yang dicadangkan sebagai tanda.** Versi lama tidak
  bisa menerima `low - 1` sebagai jawaban; versi ini bisa menerima
  rentang apa pun.

## `NULL`: pointer ke ketiadaan

Kadang sebuah pointer tidak punya apa pun untuk ditunjuk. C punya nilai
pointer khusus untuk itu: **`NULL`**, didefinisikan di `<stdio.h>`,
`<stdlib.h>`, `<string.h>`, dan beberapa header lain. Nilainya alamat
0, yang tidak pernah dimiliki variabel mana pun. Di Bab 25, output
preprocessor menampilkan `NULL` sebagai `((void *)0)`: angka 0 yang
di-cast menjadi pointer.

`NULL` dipakai ke dua arah:

- **Fungsi mengembalikan `NULL` untuk menyatakan "tidak ada hasil".**
  `fgets` mengembalikan pointer ke array yang diisinya kalau ia membaca
  satu baris, dan `NULL` kalau tidak ada lagi yang bisa dibaca. Karena
  itulah `fgets(...) == NULL` berarti "akhir input" sejak Bab 18.
- **Pemanggil mengirim `NULL` untuk menyatakan "aku tidak butuh ini".**
  `time` dari Bab 12 bisa menyimpan waktu sekarang lewat parameter
  pointer selain mengembalikannya. `time(NULL)` berarti "jangan simpan
  di mana pun, cukup kembalikan".

Fungsi yang menerima `NULL` harus memeriksanya sebelum memakai `*`. Ini
`exercises/26/05-null.c`:

```c
// Chapter 26 example: NULL is a pointer that points to nothing. A
// function can accept NULL for a result the caller does not want, and
// must check for it before using the pointer.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o null exercises/26/05-null.c
// Run:     ./null

#include <stdio.h>

// Returns the number of words. When longest is not NULL, the length of
// the longest word is stored there.
size_t count_words(const char text[], size_t *longest) {
    size_t words = 0;
    size_t length = 0;
    size_t max_length = 0;

    for (size_t i = 0; text[i] != '\0'; i++) {
        if (text[i] == ' ') {
            length = 0;
        } else {
            if (length == 0) {
                words++;
            }
            length++;
            if (length > max_length) {
                max_length = length;
            }
        }
    }

    if (longest != NULL) {
        *longest = max_length;
    }
    return words;
}

int main(void) {
    const char text[] = "the quick brown fox jumped";
    size_t longest = 0;
    int *nowhere = NULL;

    printf("Words: %zu\n", count_words(text, NULL));

    size_t words = count_words(text, &longest);
    printf("Words: %zu, longest: %zu letters\n", words, longest);

    if (nowhere == NULL) {
        puts("nowhere points to nothing.");
    }
    return 0;
}
```

Output:

    Words: 5
    Words: 5, longest: 6 letters
    nowhere points to nothing.

- **Pemanggilan pertama** hanya ingin jumlah kata, jadi ia mengirim
  `NULL`. `count_words` melihat bahwa `longest` bernilai `NULL` dan
  melewati penyimpanannya.
- **Pemanggilan kedua** mengirim `&longest` dan mendapat kedua hasil.
- **`int *nowhere = NULL;`** adalah cara mendeklarasikan pointer yang
  belum punya apa pun untuk ditunjuk. Berbeda dengan pointer yang tidak
  diinisialisasi, nilainya diketahui, dan `nowhere == NULL` bisa
  mengujinya.

Dereference `NULL` adalah kesalahan yang sama dengan dereference
sampah. `*nowhere = 5;` yang ditambahkan sebelum `return 0;` bisa
di-compile tanpa warning, dan program mencetak tiga barisnya lalu
berhenti dengan:

    Segmentation fault (core dumped)

Periksa sebelum memakai: `if (p != NULL)`, seperti yang dilakukan
`count_words`. Fungsi yang bisa mengembalikan `NULL`, seperti `fgets`,
selalu diperiksa sebelum hasilnya dipakai.

::: try-this
Panggil `count_words` di `exercises/26/05-null.c` dengan teks kosong,
`""`. Apa kedua hasilnya? Lalu keluarkan `if (longest != NULL)` dari
`count_words` dan jalankan programnya lagi.
:::

## `const` dan pointer

Parameter pointer membuat fungsi bisa mengubah variabel milik
pemanggil. Kalau fungsi hanya boleh membacanya, nyatakan dengan
`const`, seperti untuk parameter array di Bab 22. Pada pointer, `const`
bisa berada di dua tempat, dan artinya berbeda. Ini
`exercises/26/06-const.c`:

```c
// Chapter 26 example: const with pointers. A pointer to const int can
// read but not change the variable; a const pointer cannot be moved.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o const exercises/26/06-const.c
// Run:     ./const

#include <stdio.h>

void show(const int *value) {
    printf("Value: %d\n", *value);
}

int main(void) {
    int health = 100;
    int mana = 40;

    const int *reader = &health;    // may not change health through reader
    printf("reader sees %d\n", *reader);
    reader = &mana;                 // may point somewhere else
    printf("reader sees %d\n", *reader);

    int *const fixed = &health;     // always points to health
    *fixed = 80;                    // may change health
    printf("health is %d\n", health);

    show(&health);
    show(&mana);
    return 0;
}
```

Output:

    reader sees 100
    reader sees 40
    health is 80
    Value: 80
    Value: 40

| Deklarasi | `*p = ...` | `p = ...` |
|---|---|---|
| `const int *p` | tidak boleh | boleh |
| `int *const p` | boleh | tidak boleh |

Baca deklarasinya dari nama ke kiri: `reader` adalah pointer (`*`) ke
`int` yang `const`; `fixed` adalah pointer `const` (`*`) ke `int`.
Mencoba yang dilarang menghasilkan error. `*reader = 0;`:

    exercises/26/06-const.c: In function 'main':
    exercises/26/06-const.c:18:13: error: assignment of read-only location '*reader'
       18 |     *reader = 0;
          |             ^

dan `fixed = &mana;`:

    exercises/26/06-const.c: In function 'main':
    exercises/26/06-const.c:22:11: error: assignment of read-only variable 'fixed'
       22 |     fixed = &mana;
          |           ^

Bentuk pertama yang akan kamu pakai: **`const int *` di parameter
berjanji bahwa fungsi hanya membaca lewat pointer itu**, seperti `show`
di atas. Itu tipe yang disebut GCC di warning `sizeof` Bab 22,
`'const int *'`: parameter array `const int values[]` sebenarnya adalah
pointer ini, seperti yang dijelaskan bab berikutnya. `int *const`
jarang dipakai; ia ditampilkan di sini supaya kamu bisa membacanya.

## Beberapa hasil lewat parameter pointer

Fungsi mengembalikan satu nilai. Untuk menyerahkan dua, pemanggil
mengirim dua alamat. Ini `exercises/26/07-min-max.c`:

```c
// Chapter 26 example: a function with two results. The lowest and the
// highest value go to the caller's variables through two pointers.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o min-max exercises/26/07-min-max.c
// Run:     ./min-max

#include <stdio.h>

// count must be at least 1.
void min_max(const int values[], size_t count, int *min, int *max) {
    *min = values[0];
    *max = values[0];
    for (size_t i = 1; i < count; i++) {
        if (values[i] < *min) {
            *min = values[i];
        }
        if (values[i] > *max) {
            *max = values[i];
        }
    }
}

int main(void) {
    int temps[7] = {21, 25, 19, 28, 22, 17, 24};
    size_t count = sizeof(temps) / sizeof(temps[0]);
    int lowest = 0;
    int highest = 0;

    min_max(temps, count, &lowest, &highest);
    printf("Lowest %d, highest %d, range %d\n", lowest, highest, highest - lowest);
    return 0;
}
```

Output:

    Lowest 17, highest 28, range 11

Ini loop min-max dari Bab 20, tapi nilai terendah dan tertinggi
sementara disimpan di variabel milik pemanggil, lewat `*min` dan
`*max`. Parameter yang ada untuk menerima hasil disebut **parameter
output**. Beri nama yang menyatakan apa yang keluar, dan tulis input
lebih dulu dan output terakhir, seperti di sini.

::: try-this
Tambahkan parameter output ketiga, `double *average`, ke `min_max` di
`exercises/26/07-min-max.c`, dan cetak rata-ratanya dengan satu desimal.
:::

## Pointer ke jumlah elemen

`insert_at` dan `remove_at` di Bab 23 mengembalikan jumlah elemen yang
baru, dan pemanggil harus menulis `count = insert_at(...)`. Lupa menulis
`count =` bisa di-compile tanpa warning dan membuat `count` salah.
Dengan pointer ke jumlah elemen, fungsinya memperbaruinya sendiri, dan
nilai kembaliannya bebas dipakai untuk menyatakan apakah ada yang
terjadi. Ini `exercises/26/08-count-pointer.c`:

```c
// Chapter 26 example: insert_at and remove_at from Chapter 23, with a
// pointer to the count. The functions update the caller's count
// themselves and return whether they did anything.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o count-pointer exercises/26/08-count-pointer.c
// Run:     ./count-pointer

#include <stdbool.h>
#include <stdio.h>

void print_list(const int values[], size_t count) {
    printf("[");
    for (size_t i = 0; i < count; i++) {
        if (i > 0) {
            printf(", ");
        }
        printf("%d", values[i]);
    }
    printf("] (%zu used)\n", count);
}

bool insert_at(int values[], size_t *count, size_t capacity, size_t pos, int value) {
    if (*count == capacity || pos > *count) {
        return false;
    }
    for (size_t i = *count; i > pos; i--) {
        values[i] = values[i - 1];
    }
    values[pos] = value;
    (*count)++;
    return true;
}

bool remove_at(int values[], size_t *count, size_t pos) {
    if (pos >= *count) {
        return false;
    }
    for (size_t i = pos; i + 1 < *count; i++) {
        values[i] = values[i + 1];
    }
    (*count)--;
    return true;
}

int main(void) {
    int list[5] = {0};
    const size_t CAPACITY = sizeof(list) / sizeof(list[0]);
    size_t count = 0;

    insert_at(list, &count, CAPACITY, count, 30);
    insert_at(list, &count, CAPACITY, count, 50);
    insert_at(list, &count, CAPACITY, 0, 10);
    print_list(list, count);

    remove_at(list, &count, 1);
    print_list(list, count);

    for (int value = 60; value <= 100; value += 10) {
        if (!insert_at(list, &count, CAPACITY, count, value)) {
            printf("No room for %d\n", value);
        }
    }
    print_list(list, count);

    if (!remove_at(list, &count, 7)) {
        puts("Nothing at position 7");
    }
    return 0;
}
```

Output:

    [10, 30, 50] (3 used)
    [10, 50] (2 used)
    No room for 90
    No room for 100
    [10, 50, 60, 70, 80] (5 used)
    Nothing at position 7

- **`size_t *count`** menunjuk ke jumlah elemen milik pemanggil. Di
  dalam fungsi, `*count` adalah jumlah itu: `*count == capacity`,
  `values[*count]`, `i + 1 < *count`.
- **Pemanggilannya** mengirim `&count`. Pemanggilan tanpa `&` tidak bisa
  di-compile, jadi jumlahnya tidak bisa lagi terlupa.
- **Nilai kembaliannya** `true` atau `false`. Pemanggil yang tidak
  peduli mengabaikannya, seperti pemanggilan-pemanggilan pertama; loop
  memakainya untuk melaporkan daftar yang penuh.

Perhatikan kurung di **`(*count)++;`**. Tanpa kurung, `*count++` berarti
`*(count++)`: `++` milik `count`, jadi ia memajukan *pointer*-nya satu
langkah dan membaca nilai yang tadi ditunjuknya, tanpa mengubahnya.
GCC memberi warning:

    exercises/26/08-count-pointer.c: In function 'insert_at':
    exercises/26/08-count-pointer.c:29:5: warning: value computed is not used [-Wunused-value]
       29 |     *count++;
          |     ^~~~~~~~

dan program mencetak `[] (0 used)` tiga kali: setiap penyisipan menaruh
nilainya di indeks 0 dan membiarkan jumlah milik pemanggil tetap 0. Hal
yang sama berlaku untuk `--`, sedangkan `*count += 1` bekerja tanpa
kurung karena `*` diikat lebih dulu daripada `+=`. Kalau ragu, tulis
kurungnya.

::: warn
`++` dan `--` diikat lebih kuat daripada `*` di depannya. Untuk menambah
1 ke variabel yang ditunjuk pointer, tulis `(*p)++`, jangan pernah
`*p++`.
:::

## Jangan pernah mengembalikan alamat variabel lokal

Bab 24 menjelaskan bahwa variabel lokal berakhir saat fungsinya
selesai. Alamatnya masih ada sebagai angka, tapi memori di baliknya
tidak lagi milik variabel itu. Fungsi yang mengembalikan alamat seperti
itu memberi pemanggilnya pointer ke sesuatu yang tidak valid. Misalkan
fungsi ini ditambahkan ke `exercises/26/07-min-max.c`:

```c
int *lowest_of(const int values[], size_t count) {
    int lowest = values[0];
    for (size_t i = 1; i < count; i++) {
        if (values[i] < lowest) {
            lowest = values[i];
        }
    }
    return &lowest;
}
```

dengan `int *p = lowest_of(temps, count);` dan
`printf("lowest_of: %d\n", *p);` di `main`. GCC memberi warning:

    exercises/26/07-min-max.c: In function 'lowest_of':
    exercises/26/07-min-max.c:29:12: warning: function returns address of local variable [-Wreturn-local-addr]
       29 |     return &lowest;
          |            ^~~~~~~

Tetap dijalankan, program tidak mencetak apa pun dan berhenti dengan
`Segmentation fault (core dumped)`. GCC tahu alamat itu tidak berguna
dan mengembalikan `NULL` sebagai gantinya, jadi `*p` langsung crash.
Tanpa penggantian itu, program akan membaca apa pun yang kebetulan ada
di memori itu saat itu. Bagaimanapun juga, hasilnya salah.

Ada tiga cara yang benar:

- **Kembalikan nilainya, bukan alamatnya**: `int lowest_of(...)` dengan
  `return lowest;`. Ini yang dilakukan Bab 21.
- **Biarkan pemanggil memiliki variabelnya** dan mengirim alamatnya,
  seperti `min_max` dengan `&lowest`.
- **Kembalikan alamat sesuatu yang hidup lebih lama dari fungsinya**,
  seperti elemen array milik pemanggil (Bab 27), atau memori dari
  `malloc`, yang diperkenalkan Bab 29.

## PR

File PR ada di `exercises/26/homework/`. Setiap starter bisa langsung
di-compile dan dijalankan, kecuali Soal 4. Ganti bagian `TODO` dengan
kodemu sendiri.

::: homework
### Soal 1 — Gandakan

Buka `exercises/26/homework/01-double-it.c`. Tulis
`void double_it(int *value)`, yang menggandakan variabel milik
pemanggil, dan `void add_to(int *total, int amount)`, yang menambahkan
`amount` ke variabel itu. Pakai keduanya supaya program mencetak:

    coins: 7
    coins after double_it: 14
    coins after double_it: 28
    total: 25

### Soal 2 — Urutkan tiga

Buka `exercises/26/homework/02-sort-three.c`. Tulis
`void sort_three(int *a, int *b, int *c)`, yang mengurutkan tiga
variabel milik pemanggil, `*a <= *b <= *c`, dengan fungsi `swap` di
file itu:

    3 1 2 -> 1 2 3
    9 8 7 -> 7 8 9
    5 5 1 -> 1 5 5

### Soal 3 — Bagi dengan sisa

Buka `exercises/26/homework/03-divide.c`. Tulis
`bool divide(int dividend, int divisor, int *quotient, int *remainder)`.
Fungsi ini menyimpan kedua hasil dan mengembalikan `true`, atau
mengembalikan `false` kalau pembaginya 0. Program membaca dua angka per
baris sampai input habis:

    Two numbers: 17 5
    17 / 5 = 3 remainder 2
    Two numbers: 8 0
    Cannot divide by zero.

### Soal 4 — Perbaiki pointer-nya

Buka `exercises/26/homework/04-fix-the-pointers.c`. File ini tidak bisa
di-compile. Perbaiki setiap error dan warning, compile lagi setelah
setiap perbaikan, sampai file bisa di-compile tanpa warning dan
mencetak:

    Health 100, gold 50
    Health 70, gold 65
    Potions: 2

### Tantangan — Stack angka

Buka `exercises/26/homework/05-stack.c`. Sebuah **stack** menambahkan
nilai di ujung dan mengambilnya juga dari ujung. Tulis
`bool push(int values[], size_t *count, size_t capacity, int value)`
dan `bool pop(int values[], size_t *count, int *value)`, lalu tangani
perintah `push N`, `pop`, dan `show`:

Input:

```text
pop
push 3
push 8
show
pop
```

Output:

    A stack of up to 4 numbers.
    > pop
    Stack is empty.
    > push 3
    > push 8
    > show
    Stack: 3 8 (2)
    > pop
    Popped 8
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](26-pointers-solutions.html).
