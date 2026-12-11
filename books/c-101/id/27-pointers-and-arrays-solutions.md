# 27. Pointer dan array — Solusi PR

File solusi `.c` ada di `exercises/27/homework/solutions/`.

## Soal 1 — Jumlah sebuah rentang

**Soal.** Jumlahkan elemen-elemen di antara dua pointer.

**Cara berpikir.** `start` menunjuk ke elemen pertama yang dijumlahkan,
`end` ke posisi satu setelah yang terakhir, seperti `end` di
`exercises/27/04-walk.c`. Loop memajukan `p` dari `start` selama
`p < end`, dan menambahkan `*p`. Kalau `start` dan `end` sama,
kondisinya langsung salah, dan jumlahnya 0: rentang kosong.

Pemanggilan di `main` adalah aritmetika pointer pada `week`:

- Seluruh minggu berjalan dari `week` sampai `week + count`.
- Hari 3 sampai 5 adalah `week[2]`, `week[3]`, dan `week[4]`, jadi
  rentangnya `week + 2` sampai `week + 5`. Ujungnya satu setelah hari 5.

**Solusi yang dikerjakan.**

```c
// Homework 27, problem 1 -- solution.
//
// end points one past the last element to add, so the loop runs while
// p < end. When start equals end, the loop does not run and the sum is
// 0. Days 3 to 5 are week[2] to week[4], so the range ends at week + 5.

#include <stdio.h>

int sum_range(const int *start, const int *end) {
    int total = 0;
    for (const int *p = start; p < end; p++) {
        total += *p;
    }
    return total;
}

int main(void) {
    int week[7] = {3, 5, 2, 8, 6, 4, 7};
    size_t count = sizeof(week) / sizeof(week[0]);

    printf("Whole week: %d\n", sum_range(week, week + count));
    printf("Days 3 to 5: %d\n", sum_range(week + 2, week + 5));
    printf("Empty range: %d\n", sum_range(week + 3, week + 3));
    return 0;
}
```

Output:

    Whole week: 35
    Days 3 to 5: 16
    Empty range: 0

Dua pointer adalah cara praktis untuk menyatakan sebagian array: jumlah
elemennya `end - start`, dan bagian yang kosong tidak butuh perlakuan
khusus.

**Kesalahan umum.**

- `p <= end`. Loop lalu juga menambahkan `*end`, satu setelah
  rentangnya; untuk seluruh minggu itu sudah di luar array.
- Mengakhiri hari 3 sampai 5 di `week + 4`. Hari 5 jadi tertinggal, dan
  jumlahnya 10.
- Menambahkan `p` alih-alih `*p`. GCC berhenti dengan error: alamat
  tidak bisa ditambahkan ke total bertipe `int`.

## Soal 2 — Membalik di tempat

**Soal.** Balik sebuah array dengan dua pointer.

**Cara berpikir.**

1. `left` mulai di elemen pertama, `values`.
2. `right` mulai di elemen terakhir, `values + count - 1`.
3. Selama `left < right`, tukar `*left` dan `*right`, lalu majukan
   `left` satu langkah dan mundurkan `right` satu langkah.

Untuk 5 elemen kedua pointer bertemu di elemen tengah, yang tetap di
tempatnya. Untuk 4 elemen keduanya bersilangan setelah dua penukaran,
dan `left < right` menjadi salah. Kedua kasus diakhiri loop yang sama.

Array kosong butuh penjaga: dengan `count` 0, `values + count - 1` akan
menunjuk ke sebelum array, yang tidak diizinkan meski tanpa
dereference.

**Solusi yang dikerjakan.**

```c
// Homework 27, problem 2 -- solution.
//
// left and right point into the same array, so they can be compared.
// While left < right there is a pair to swap. For an odd count they
// meet on the middle element, which stays where it is. An empty array
// returns first: values + count - 1 would point before the array.

#include <stdio.h>

void print_values(const int *values, size_t count) {
    for (size_t i = 0; i < count; i++) {
        if (i > 0) {
            printf(" ");
        }
        printf("%d", values[i]);
    }
}

void reverse(int *values, size_t count) {
    if (count == 0) {
        return;
    }
    int *left = values;
    int *right = values + count - 1;
    while (left < right) {
        int temp = *left;
        *left = *right;
        *right = temp;
        left++;
        right--;
    }
}

void show(int *values, size_t count) {
    print_values(values, count);
    printf(" -> ");
    reverse(values, count);
    print_values(values, count);
    printf("\n");
}

int main(void) {
    int odd[5] = {1, 2, 3, 4, 5};
    int even[4] = {10, 20, 30, 40};
    int one[1] = {7};

    show(odd, sizeof(odd) / sizeof(odd[0]));
    show(even, sizeof(even) / sizeof(even[0]));
    show(one, sizeof(one) / sizeof(one[0]));
    return 0;
}
```

Output:

    1 2 3 4 5 -> 5 4 3 2 1
    10 20 30 40 -> 40 30 20 10
    7 -> 7

**Kesalahan umum.**

- `while (left != right)`. Untuk jumlah ganjil kedua pointer bertemu dan
  loop berhenti. Untuk jumlah genap keduanya saling melewati tanpa
  pernah sama, dan loop terus berjalan di luar array. Di sini program
  crash dengan `Segmentation fault`.
- `int *right = values + count;`. Itu posisi satu setelah ujung;
  penukaran pertama menulis di luar array.
- Menukar pointer-nya alih-alih nilainya: `int *temp = left;
  left = right; right = temp;`. Pointer-nya bertukar tempat, array-nya
  tidak.

## Soal 3 — Mengurutkan harga

**Soal.** Urutkan array `double` dengan `qsort`.

**Cara berpikir.** Fungsi pembandingnya adalah `compare_ints` dari
`exercises/27/06-qsort.c` dengan `double` sebagai ganti `int`:

1. Kembalikan setiap `const void *` ke tipe yang ditunjuknya,
   `(const double *)`, dan ambil nilainya dengan `*`.
2. Kembalikan -1, 1, atau 0 dengan `<` dan `>`.

Pemanggilannya mengirim array, jumlah elemennya, ukuran satu elemen,
`sizeof(prices[0])`, yaitu 8, dan nama fungsinya. Setelah diurutkan,
harga termurah ada di awal dan yang termahal di `prices[count - 1]`.

**Solusi yang dikerjakan.**

```c
// Homework 27, problem 3 -- solution.
//
// The comparison function receives two const void pointers. It turns
// them back into pointers to double and compares the doubles with < and
// >. It does not return x - y: that is a double, and turned into an int
// a difference such as 0.04 becomes 0, which says "equal".

#include <stdio.h>
#include <stdlib.h>

int compare_doubles(const void *a, const void *b) {
    double x = *(const double *) a;
    double y = *(const double *) b;
    if (x < y) {
        return -1;
    }
    if (x > y) {
        return 1;
    }
    return 0;
}

int main(void) {
    double prices[7] = {2.25, 0.99, 4.00, 1.20, 0.45, 3.80, 1.25};
    size_t count = sizeof(prices) / sizeof(prices[0]);

    qsort(prices, count, sizeof(prices[0]), compare_doubles);

    printf("Sorted:");
    for (size_t i = 0; i < count; i++) {
        printf(" %.2f", prices[i]);
    }
    printf("\n");

    printf("Cheapest three: %.2f %.2f %.2f\n", prices[0], prices[1], prices[2]);
    printf("Most expensive: %.2f\n", prices[count - 1]);
    return 0;
}
```

Output:

    Sorted: 0.45 0.99 1.20 1.25 2.25 3.80 4.00
    Cheapest three: 0.45 0.99 1.20
    Most expensive: 4.00

**Kesalahan umum.**

- `return x - y;`. Ini bisa di-compile tanpa warning, karena nilai
  kembalian `double` diam-diam diubah menjadi `int`. Setiap selisih
  yang lebih kecil dari 1 menjadi 0, "sama", dan hasilnya di sini
  `Sorted: 0.99 1.20 0.45 1.25 2.25 4.00 3.80`.
- Cast ke tipe yang salah: `int x = *(const int *) a;`. Itu membaca 4
  dari 8 byte setiap `double` sebagai `int`, dan urutannya salah tanpa
  pesan apa pun: `Sorted: 0.45 2.25 4.00 1.25 1.20 3.80 0.99`.
- Mengirim `sizeof(int)` atau `4` sebagai ukuran elemen. `qsort` lalu
  memindahkan potongan 4 byte, separuh `double`, dan mengacak
  byte-byte-nya. Di sini baris pertamanya menjadi
  `Sorted: 2.25 0.99 0.00 1.20 0.45 3.80 1.25`, dengan harga yang tidak
  pernah ada di daftar.

## Soal 4 — Cari lalu ubah

**Soal.** Kembalikan pointer ke elemen pertama yang cocok, atau `NULL`.

**Cara berpikir.** Ini pencarian dari Bab 23, tapi hasilnya pointer
alih-alih indeks, dan `NULL` menggantikan `-1`.

1. Telusuri dengan `p` dari `values` sampai `values + count`.
2. Pada `*p == target` yang pertama, kembalikan `p`. Pointer itu
   menunjuk ke dalam array milik pemanggil, yang masih ada setelah
   fungsi selesai.
3. Setelah loop, tidak ada yang ditemukan: kembalikan `NULL`.

Pemanggil memeriksa `NULL` sebelum memakai pointer-nya. Dengan pointer
itu, ia bisa mengubah elemennya langsung, `*found = 0`, dan mendapat
indeksnya sebagai jarak dari awal, `found - scores`, dicetak dengan
`%td`. Parameternya `int *`, bukan `const int *`, karena pointer yang
dikembalikan dipakai untuk mengubah elemen.

**Solusi yang dikerjakan.**

```c
// Homework 27, problem 4 -- solution.
//
// find_first returns a pointer into the caller's array, which lives on
// after the function returns. NULL means "no such element", so the
// caller checks for it before using *. The index is the distance from
// the start of the array: found - scores.

#include <stdio.h>

void print_list(const int *values, size_t count) {
    printf("[");
    for (size_t i = 0; i < count; i++) {
        if (i > 0) {
            printf(", ");
        }
        printf("%d", values[i]);
    }
    printf("]\n");
}

int *find_first(int *values, size_t count, int target) {
    for (int *p = values; p < values + count; p++) {
        if (*p == target) {
            return p;
        }
    }
    return NULL;
}

int main(void) {
    int scores[6] = {70, 82, 64, 64, 58, 64};
    size_t count = sizeof(scores) / sizeof(scores[0]);

    int *found = find_first(scores, count, 64);
    if (found != NULL) {
        printf("64 found at index %td\n", found - scores);
        *found = 0;
    }

    found = find_first(scores, count, 100);
    if (found == NULL) {
        puts("100 not found");
    }

    print_list(scores, count);
    return 0;
}
```

Output:

    64 found at index 2
    100 not found
    [70, 82, 0, 64, 58, 64]

**Kesalahan umum.**

- Memakai hasilnya tanpa memeriksa `NULL`: `*found = 0;` setelah
  pencarian 100 menulis lewat `NULL`, dan program berhenti dengan
  `Segmentation fault`.
- Mencetak `found - scores` dengan `%d`. GCC memberi warning
  `format '%d' expects argument of type 'int', but argument 2 has type 'long int'`:
  di Ubuntu, `ptrdiff_t` adalah `long`. Pakai `%td`.
- Mengembalikan `values + count` untuk "tidak ditemukan". Itu pointer
  yang valid untuk dibandingkan, tapi pemanggil lalu harus tahu `count`
  untuk mengujinya. `NULL` tidak butuh pengetahuan tambahan.

## Tantangan — Mengurutkan kata

**Soal.** Urutkan baris-baris array `char` dua dimensi dengan `qsort`,
dengan dua urutan berbeda.

**Cara berpikir.** `qsort` melihat `words` sebagai array berisi 7
elemen, masing-masing satu baris berisi 12 `char`. Jadi:

- ukuran elemennya `sizeof(words[0])`, yaitu 12;
- setiap `const void *` yang diterima fungsi pembanding adalah alamat
  `char` pertama sebuah baris, yang merupakan string.

`void *` berubah menjadi tipe pointer lain mana pun tanpa cast, jadi
`const char *word_a = a;` menghasilkan pointer yang diterima fungsi
string.

1. **Menurut abjad:** `strcmp` sudah mengembalikan negatif, 0, atau
   positif, persis yang diinginkan `qsort`. Kembalikan hasilnya.
2. **Menurut panjang:** bandingkan `strlen` kedua kata dengan `<` dan
   `>`. Hanya kalau panjangnya sama, pakai `strcmp`, yang menjaga kata
   yang sama panjang tetap urut abjad.

**Solusi yang dikerjakan.**

```c
// Homework 27, challenge -- solution.
//
// Each element qsort moves is a row of 12 chars. The pointer the
// comparison function receives points to the first char of a row, so
// it can be used as a string: const char *word_a = a. strcmp already
// returns negative, 0 or positive, so compare_alphabetical returns it.
// compare_by_length compares the lengths and falls back on strcmp.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_words(const char label[], char words[][12], size_t count) {
    printf("%s:", label);
    for (size_t i = 0; i < count; i++) {
        printf(" %s", words[i]);
    }
    printf("\n");
}

int compare_alphabetical(const void *a, const void *b) {
    const char *word_a = a;
    const char *word_b = b;
    return strcmp(word_a, word_b);
}

int compare_by_length(const void *a, const void *b) {
    const char *word_a = a;
    const char *word_b = b;
    size_t length_a = strlen(word_a);
    size_t length_b = strlen(word_b);
    if (length_a < length_b) {
        return -1;
    }
    if (length_a > length_b) {
        return 1;
    }
    return strcmp(word_a, word_b);
}

int main(void) {
    char words[7][12] = {"plum", "apple", "fig", "mango", "kiwi", "lemon", "pear"};
    size_t count = sizeof(words) / sizeof(words[0]);

    qsort(words, count, sizeof(words[0]), compare_alphabetical);
    print_words("Alphabetical", words, count);

    qsort(words, count, sizeof(words[0]), compare_by_length);
    print_words("By length", words, count);
    return 0;
}
```

Output:

    Alphabetical: apple fig kiwi lemon mango pear plum
    By length: fig kiwi pear plum apple lemon mango

**Kesalahan umum.**

- Mengirim `sizeof(words)`, 84, sebagai ukuran elemen. `qsort` lalu
  mengira setiap elemen panjangnya 84 byte dan memindahkan memori jauh
  melewati array. Di sini glibc menyadarinya dan menghentikan program
  dengan `*** stack smashing detected ***: terminated`.
- Mendeklarasikan parameternya sebagai `const char *a, const char *b`.
  GCC berhenti dengan
  `passing argument 4 of 'qsort' from incompatible pointer type`,
  seperti untuk `compare_ints` di bab ini. Parameternya harus
  `const void *`; pengubahannya terjadi di dalam fungsi.
- Mengurutkan menurut panjang tanpa `strcmp` sebagai cadangan. `qsort`
  tidak menjaga urutan elemen-elemen yang sama, jadi `kiwi`, `pear`,
  dan `plum` bisa keluar dengan urutan apa pun.

## Selesai?

Sekarang kamu tahu apa sebenarnya nama array, bagaimana indeks dan
aritmetika pointer berhubungan, kenapa fungsi melihat array milik
pemanggil, dan cara menelusuri array dengan pointer. Dengan `qsort` kamu
bisa mengurutkan array apa pun dengan urutan apa pun. Bab berikutnya,
**String dan pointer**, menerapkan gagasan yang sama pada string: string
literal, `char *`, menelusuri string dengan pointer, dan fungsi pencari
`strchr` dan `strstr`.
