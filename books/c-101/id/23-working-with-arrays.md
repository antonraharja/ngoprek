# 23. Bekerja dengan array

Bab 22 menunjukkan cara mendeklarasikan array, membuat loop atasnya, dan
mengirimnya ke fungsi. Bab ini membahas pekerjaan yang biasa dilakukan
program dengan array, masing-masing ditulis sebagai fungsi yang bisa
dipakai ulang:

1. **Mencari**: di mana sebuah nilai, kalau memang ada?
2. **Menghitung, menjumlah, terendah dan tertinggi**: pola loop dari
   Bab 20, atas sebuah array.
3. **Membalik** urutan elemen di tempat.
4. **Menyisipkan dan menghapus** di array yang hanya terpakai sebagian.
5. **Mengurutkan** dari kecil ke besar.

Lalu tiga cara menyusun data yang lebih banyak: **array dua dimensi**
untuk tabel, **array berisi string** untuk daftar nama, dan **array
paralel** untuk data dengan beberapa kolom. Setiap contoh adalah program
lengkap di `exercises/23/`.

## Mencari: indeks atau -1

Fungsi pencarian menjawab dua pertanyaan sekaligus: apakah nilainya ada,
dan di mana? Di Bab 20 itu butuh dua variabel, flag found dan posisi.
Fungsi hanya mengembalikan satu nilai, jadi ia memakai nilai yang tidak
mungkin menjadi posisi untuk berarti "tidak ditemukan": `-1`. Ini
`exercises/23/01-search.c`:

```c
// Chapter 23 example: search an array, returning the index or -1.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o search exercises/23/01-search.c
// Run:     ./search

#include <stdbool.h>
#include <stdio.h>

int find_index(const int values[], size_t count, int target) {
    for (size_t i = 0; i < count; i++) {
        if (values[i] == target) {
            return (int) i;         // first match: stop here
        }
    }
    return -1;                      // no element matched
}

bool contains(const int values[], size_t count, int target) {
    return find_index(values, count, target) != -1;
}

int main(void) {
    int tickets[6] = {104, 233, 87, 410, 233, 56};
    size_t count = sizeof(tickets) / sizeof(tickets[0]);
    int wanted[3] = {233, 999, 56};

    for (size_t i = 0; i < 3; i++) {
        int index = find_index(tickets, count, wanted[i]);
        if (index != -1) {
            printf("%d is at index %d\n", wanted[i], index);
        } else {
            printf("%d is not in the list\n", wanted[i]);
        }
    }

    bool has_87 = contains(tickets, count, 87);
    printf("Contains 87: %d\n", has_87);
    return 0;
}
```

Output:

    233 is at index 1
    999 is not in the list
    56 is at index 5
    Contains 87: 1

- **`return (int) i;`** keluar dari fungsi, dan sekaligus dari loop-nya,
  pada kecocokan pertama (Bab 21). `233` muncul dua kali; pencariannya
  berhenti di indeks 1 dan tidak pernah melihat indeks 4.
- **`return -1;`** setelah loop hanya tercapai kalau tidak ada elemen
  yang cocok.
- **Tipe kembaliannya `int`**, bukan `size_t`, karena `size_t` tidak bisa
  menampung `-1`. Cast `(int)` (Bab 12) mengubah indeksnya menjadi
  `int`; array di buku ini jauh lebih kecil dari `int` terbesar.
- **Pemanggil** harus memeriksa `-1` sebelum memakai hasilnya sebagai
  indeks. `tickets[-1]` ada di luar batas.

`contains` hanya menjawab "apakah ada?" dan ditulis dengan `find_index`,
jadi loop-nya hanya ada sekali. Daftar angka yang dicari, `wanted`, juga
sebuah array, dan `main` membuat loop atasnya.

::: try-this
Tambahkan fungsi `count_matches` ke `exercises/23/01-search.c` yang
mengembalikan berapa elemen yang sama dengan target, lalu cetak untuk
233. Kemudian cari angka yang menjadi elemen pertama: hasilnya `0` atau
`-1`?
:::

## Menghitung, menjumlah, terendah dan tertinggi

Pola-pola dari Bab 20 bekerja dengan cara yang sama atas sebuah array,
dan masing-masing muat di satu fungsi pendek. Ini
`exercises/23/02-statistics.c`:

```c
// Chapter 23 example: count, sum, average, lowest and highest of an array.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o statistics exercises/23/02-statistics.c
// Run:     ./statistics

#include <stdio.h>

size_t count_at_least(const int values[], size_t count, int limit) {
    size_t matches = 0;
    for (size_t i = 0; i < count; i++) {
        if (values[i] >= limit) {
            matches++;
        }
    }
    return matches;
}

int sum(const int values[], size_t count) {
    int total = 0;
    for (size_t i = 0; i < count; i++) {
        total += values[i];
    }
    return total;
}

// count must be at least 1.
int lowest(const int values[], size_t count) {
    int result = values[0];
    for (size_t i = 1; i < count; i++) {
        if (values[i] < result) {
            result = values[i];
        }
    }
    return result;
}

// count must be at least 1.
size_t index_of_highest(const int values[], size_t count) {
    size_t best = 0;
    for (size_t i = 1; i < count; i++) {
        if (values[i] > values[best]) {
            best = i;
        }
    }
    return best;
}

int main(void) {
    int scores[8] = {72, 95, 60, 88, 95, 41, 79, 83};
    size_t count = sizeof(scores) / sizeof(scores[0]);

    int total = sum(scores, count);
    size_t best = index_of_highest(scores, count);

    printf("Scores:      %zu\n", count);
    printf("80 or more:  %zu\n", count_at_least(scores, count, 80));
    printf("Total:       %d\n", total);
    printf("Average:     %.1f\n", (double) total / count);
    printf("Lowest:      %d\n", lowest(scores, count));
    printf("Highest:     %d (index %zu)\n", scores[best], best);
    return 0;
}
```

Output:

    Scores:      8
    80 or more:  4
    Total:       613
    Average:     76.6
    Lowest:      41
    Highest:     95 (index 1)

- **`count_at_least`** dan **`sum`** adalah pola menghitung dan
  mengakumulasi: variabel yang diisi sebelum loop, diperbarui di
  dalamnya, dan dikembalikan sesudahnya.
- **`lowest`** mulai dari elemen pertama, `values[0]`, bukan dari angka
  karangan, dengan alasan yang ditunjukkan di Bab 20. Loop-nya lalu
  mulai dari indeks 1. Komentar di atas fungsi menyebutkan apa yang
  dibutuhkannya: kalau `count` bernilai 0, `values[0]` tidak ada.
  Sebuah fungsi tidak bisa memeriksa semua cara ia bisa dipakai dengan
  salah, tapi ia bisa menyebutkan apa yang diharapkannya.
- **`index_of_highest`** mengembalikan *posisi* nilai tertinggi, bukan
  nilainya. Dari posisi, pemanggil bisa mendapatkan nilainya,
  `scores[best]`, dan lebih: di array paralel (nanti di bab ini) indeks
  yang sama memberi nama pemainnya. Dengan `>`, yang pertama dari dua
  nilai yang sama yang menang: `95` ada di indeks 1 dan 4, dan hasilnya
  1.

`main` menyimpan `sum(...)` di `total` dan memakainya dua kali, untuk
total dan rata-rata, daripada memanggil `sum` dua kali.

## Membalik di tempat

Untuk membalik array tanpa array kedua, tukar elemen pertama dengan yang
terakhir, yang kedua dengan yang kedua dari akhir, dan seterusnya,
sampai keduanya bertemu di tengah. **Menukar** butuh variabel sementara:
setelah `a = b;` nilai lama `a` sudah hilang, jadi harus disimpan dulu.
Ini `exercises/23/03-reverse.c`:

```c
// Chapter 23 example: reverse an array in place by swapping pairs.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o reverse exercises/23/03-reverse.c
// Run:     ./reverse

#include <stdio.h>

void print_values(const int values[], size_t count) {
    for (size_t i = 0; i < count; i++) {
        if (i > 0) {
            printf(" ");
        }
        printf("%d", values[i]);
    }
    printf("\n");
}

void reverse(int values[], size_t count) {
    for (size_t i = 0; i < count / 2; i++) {
        size_t j = count - 1 - i;   // the partner from the other end
        int temp = values[i];
        values[i] = values[j];
        values[j] = temp;
    }
}

int main(void) {
    int odd[5] = {1, 2, 3, 4, 5};
    int even[6] = {10, 20, 30, 40, 50, 60};

    reverse(odd, 5);
    print_values(odd, 5);

    reverse(even, 6);
    print_values(even, 6);
    return 0;
}
```

Output:

    5 4 3 2 1
    60 50 40 30 20 10

`j = count - 1 - i` adalah pasangan `i` dari ujung yang lain: untuk 6
elemen, 0 berpasangan dengan 5, 1 dengan 4, 2 dengan 3. Loop-nya berjalan
selama `i < count / 2`, yaitu 3 putaran untuk 6 elemen dan 2 putaran
untuk 5 (pembagian bilangan bulat). Dengan 5 elemen, yang di tengah,
`3`, tetap di tempatnya.

::: try-this
Ubah kondisi di `exercises/23/03-reverse.c` menjadi `i < count` lalu
jalankan. Kedua array keluar dengan urutan aslinya. Kenapa?
:::

## Kapasitas dan jumlah: menyisipkan dan menghapus

Ukuran array tetap, tapi banyaknya nilai yang harus disimpan program
sering berubah: daftar tugas bertambah dan berkurang. Jawaban yang biasa
di C adalah array yang cukup besar, ditambah variabel kedua yang
menghitung berapa elemen yang **terpakai**:

- **kapasitas** adalah ukuran array: berapa elemen yang muat,
- **jumlah** (*count*) adalah berapa di antaranya yang berisi nilai
  sungguhan, selalu di awal array, dari indeks 0 sampai `count - 1`.

Elemen mulai dari `count` tidak terpakai, dan setiap loop berjalan sampai
`count`, bukan sampai kapasitas. Ini `exercises/23/04-insert-remove.c`:

```c
// Chapter 23 example: a list with a fixed capacity and a count of used
// slots. Inserting shifts elements right, removing shifts them left.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o insert-remove exercises/23/04-insert-remove.c
// Run:     ./insert-remove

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

// Returns the new count. A full list or a position past the end is left
// unchanged, and the old count is returned.
size_t insert_at(int values[], size_t count, size_t capacity, size_t pos, int value) {
    if (count == capacity || pos > count) {
        return count;
    }
    for (size_t i = count; i > pos; i--) {
        values[i] = values[i - 1];
    }
    values[pos] = value;
    return count + 1;
}

// Returns the new count. A position that is not in use changes nothing.
size_t remove_at(int values[], size_t count, size_t pos) {
    if (pos >= count) {
        return count;
    }
    for (size_t i = pos; i + 1 < count; i++) {
        values[i] = values[i + 1];
    }
    return count - 1;
}

int main(void) {
    int list[5] = {0};
    const size_t CAPACITY = sizeof(list) / sizeof(list[0]);
    size_t count = 0;

    count = insert_at(list, count, CAPACITY, count, 30);    // add at the end
    count = insert_at(list, count, CAPACITY, count, 50);
    print_list(list, count);

    count = insert_at(list, count, CAPACITY, 0, 10);        // add at the front
    count = insert_at(list, count, CAPACITY, 2, 40);        // add in the middle
    print_list(list, count);

    count = remove_at(list, count, 1);                      // remove 30
    print_list(list, count);

    count = insert_at(list, count, CAPACITY, count, 60);
    count = insert_at(list, count, CAPACITY, count, 70);
    count = insert_at(list, count, CAPACITY, count, 80);    // full: ignored
    print_list(list, count);
    return 0;
}
```

Output:

    [30, 50] (2 used)
    [10, 30, 40, 50] (4 used)
    [10, 40, 50] (3 used)
    [10, 40, 50, 60, 70] (5 used)

**Menyisipkan** di posisi `pos` membuat tempat dengan menggeser setiap
elemen mulai dari `pos` satu tempat ke kanan. Loop-nya harus mulai dari
ujung: menggeser `values[pos]` lebih dulu akan menimpa `values[pos + 1]`
sebelum nilai itu sempat digeser. Menyisipkan `40` di indeks 2 ke
`[10, 30, 50]`:

| Langkah | Array (jumlah 3, kapasitas 5) |
|---|---|
| awal | `10 30 50 _ _` |
| `values[3] = values[2]` | `10 30 50 50 _` |
| `values[2] = 40` | `10 30 40 50 _` |

Di sini loop-nya hanya berjalan sekali, untuk `i = 3`; `i > pos`
menghentikannya sebelum indeks 2. Menyisipkan di `count` tidak menggeser
apa pun dan menambahkan di akhir.

**Menghapus** di posisi `pos` menggeser setiap elemen sesudahnya satu
tempat ke kiri, mulai tepat setelah `pos`, jadi setiap nilai disalin
sebelum ditimpa. Elemen terpakai yang terakhir lalu tertinggal sebagai
salinan lama, tapi jumlahnya turun satu, jadi elemen itu tidak terpakai
lagi.

Kedua fungsi **mengembalikan jumlah yang baru**, dan pemanggil
menyimpannya: `count = insert_at(...)`. Fungsi tidak bisa mengubah
variabel `count` milik pemanggil, hanya salinannya sendiri (Bab 21);
Bab 26 menunjukkan cara lain. Kalau daftarnya penuh, atau posisinya
tidak valid, `insert_at` mengembalikan jumlah yang lama dan tidak
mengubah apa pun. Penyisipan `80` yang terakhir diabaikan dengan cara
ini.

`CAPACITY` adalah `const` yang dihitung dengan `sizeof` di tempat
array-nya dideklarasikan, jadi fungsi-fungsinya tidak pernah butuh
angka 5.

::: warn
Lupa menulis `count = ` di depan pemanggilan tetap bisa di-compile tanpa
warning. Fungsinya menggeser elemen, tapi `count` tetap bernilai lama:
setelah penyisipan, elemen terakhir tidak tercetak, dan setelah
penghapusan, salinan lama di ujung masih tercetak.
:::

## Mengurutkan

Banyak pekerjaan lebih mudah pada array yang terurut: nilai terendah di
depan, yang tertinggi di belakang, dan nilai yang sama bersebelahan.
**Selection sort** adalah cara sederhana untuk mengurutkan:

1. Cari elemen terkecil dan tukar ke posisi 0.
2. Cari yang terkecil dari sisanya dan tukar ke posisi 1.
3. Lanjutkan sampai tinggal elemen terakhir; elemen itu pasti yang
   terbesar.

Ini `exercises/23/05-selection-sort.c`. Program ini mencetak array
setelah setiap putaran, jadi kamu bisa mengikuti langkahnya:

```c
// Chapter 23 example: sort an array from low to high with selection sort.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o selection-sort exercises/23/05-selection-sort.c
// Run:     ./selection-sort

#include <stdio.h>

void print_values(const int values[], size_t count) {
    for (size_t i = 0; i < count; i++) {
        if (i > 0) {
            printf(" ");
        }
        printf("%d", values[i]);
    }
    printf("\n");
}

void selection_sort(int values[], size_t count) {
    for (size_t i = 0; i + 1 < count; i++) {
        // Find the smallest element from position i to the end.
        size_t smallest = i;
        for (size_t j = i + 1; j < count; j++) {
            if (values[j] < values[smallest]) {
                smallest = j;
            }
        }

        // Swap it into position i.
        int temp = values[i];
        values[i] = values[smallest];
        values[smallest] = temp;

        printf("After round %zu: ", i + 1);
        print_values(values, count);
    }
}

int main(void) {
    int numbers[6] = {29, 10, 14, 37, 13, 5};
    size_t count = sizeof(numbers) / sizeof(numbers[0]);

    printf("Before:        ");
    print_values(numbers, count);
    selection_sort(numbers, count);
    return 0;
}
```

Output:

    Before:        29 10 14 37 13 5
    After round 1: 5 10 14 37 13 29
    After round 2: 5 10 14 37 13 29
    After round 3: 5 10 13 37 14 29
    After round 4: 5 10 13 14 37 29
    After round 5: 5 10 13 14 29 37

Setelah putaran ke-`n`, `n` elemen pertama adalah `n` elemen terkecil,
berurutan. Di putaran 2, yang terkecil dari sisanya, `10`, sudah ada di
indeks 1, jadi penukarannya menukar elemen dengan dirinya sendiri dan
tidak ada yang bergerak.

Loop dalamnya adalah pola nilai terendah, mulai dari posisi `i`, dan ia
menyimpan *indeks* nilai terkecil, seperti `index_of_highest`. Loop
luarnya berjalan selama `i + 1 < count`, yang sama dengan
`i < count - 1` tapi tidak bisa salah saat `count` bernilai 0:
`count - 1` akan berputar balik menjadi nilai `size_t` terbesar.

Untuk mengurutkan dari besar ke kecil, ganti `<` di perbandingannya
dengan `>`. PR-nya mengurutkan dengan metode lain, bubble sort.

::: note
Selection sort membandingkan setiap elemen dengan setiap elemen
sesudahnya: untuk 1000 elemen itu sekitar setengah juta perbandingan.
Itu tidak masalah untuk array kecil di buku ini. Library C punya fungsi
pengurut umum, `qsort`, yang jauh lebih cepat untuk array besar.
Memakainya butuh pointer ke fungsi, jadi `qsort` datang di Bab 27.
:::

## Array dua dimensi

Tabel angka, seperti poin per pemain per ronde, punya baris dan kolom. C
menuliskannya sebagai array berisi array:

```c
int points[3][4];
```

Itu 3 baris, masing-masing array berisi 4 `int`. `points[1]` adalah
baris kedua, dan `points[1][2]` adalah elemen ketiga dari baris itu.
Indeks pertama adalah baris, yang kedua kolom, dan keduanya mulai dari
0. Ini `exercises/23/06-grid.c`:

```c
// Chapter 23 example: a two-dimensional array, read with nested loops
// and passed to a function with its column count written in.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o grid exercises/23/06-grid.c
// Run:     ./grid

#include <stdio.h>

int row_total(int points[][4], size_t row) {
    int total = 0;
    for (size_t col = 0; col < 4; col++) {
        total += points[row][col];
    }
    return total;
}

int main(void) {
    // 3 players (rows), 4 rounds (columns)
    int points[3][4] = {
        {5, 3, 8, 2},
        {7, 7, 1, 6},
        {4, 9, 3, 5}
    };
    size_t rows = sizeof(points) / sizeof(points[0]);
    size_t cols = sizeof(points[0]) / sizeof(points[0][0]);

    printf("%zu rows, %zu columns\n", rows, cols);
    points[1][2] = 4;           // player 2, round 3

    for (size_t row = 0; row < rows; row++) {
        printf("Player %zu:", row + 1);
        for (size_t col = 0; col < cols; col++) {
            printf(" %2d", points[row][col]);
        }
        printf("  total %d\n", row_total(points, row));
    }
    return 0;
}
```

Output:

    3 rows, 4 columns
    Player 1:  5  3  8  2  total 18
    Player 2:  7  7  4  6  total 24
    Player 3:  4  9  3  5  total 21

- **Inisialisasinya** punya satu daftar dalam per baris. `= {0}` membuat
  setiap elemen array 2D bernilai 0, sama seperti array biasa.
- **`sizeof`** memberi kedua ukuran: seluruh array dibagi satu baris
  adalah jumlah baris, satu baris dibagi satu elemen adalah jumlah
  kolom.
- **Nested loop** (Bab 19) menelusuri tabelnya: loop luar atas baris,
  loop dalam atas kolom di baris saat itu.
- **Parameter `int points[][4]`** membiarkan jumlah baris terbuka,
  jadi pemanggil mengirimnya kalau fungsi membutuhkannya, tapi jumlah
  kolomnya harus disebutkan. Untuk menemukan `points[row][col]`, fungsi
  harus tahu panjang setiap baris. Fungsi dengan parameter ini hanya
  menerima tabel dengan tepat 4 kolom.

`row_total` hanya membaca tabelnya, jadi biasanya ia ditulis
`const int points[][4]`. Di C17 itu memberi warning di pemanggilan,
karena tabel `const` dan tabel bukan-`const` dianggap tipe yang berbeda:

    exercises/23/06-grid.c: In function 'main':
    exercises/23/06-grid.c:34:42: warning: invalid use of pointers to arrays with different qualifiers in ISO C before C23 [-Wpedantic]
       34 |         printf("  total %d\n", row_total(points, row));
          |                                          ^~~~~~

C23, versi standar berikutnya, membolehkannya. Di bawah C17, buku ini
tidak menulis `const` pada parameter dua dimensi.

::: try-this
Tambahkan fungsi `int round_total(int points[][4], size_t rows, size_t col)`
ke `exercises/23/06-grid.c` yang menjumlahkan satu kolom, lalu cetak
total setiap ronde di bawah tabel. Loop mana yang sekarang di luar?
:::

## Array berisi string

String adalah array `char`, jadi daftar string adalah array `char` dua
dimensi: satu baris per string, dan setiap baris cukup panjang untuk
string terpanjang ditambah `'\0'`-nya.

```c
char names[3][20];
```

menampung 3 nama dengan panjang sampai 19 karakter. `names[i]` adalah
satu baris, sebuah `char[20]`, dan bisa dipakai di mana pun string bisa
dipakai: dengan `%s`, `strlen`, `strcmp`, dan `fgets`. Ini
`exercises/23/07-names.c`:

```c
// Chapter 23 example: arrays of strings. Each row of a 2D char array
// holds one string.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o names exercises/23/07-names.c
// Run:     ./names

#include <stdio.h>
#include <string.h>

void print_menu(const char items[][9], size_t count) {
    for (size_t i = 0; i < count; i++) {
        printf("%zu. %s\n", i + 1, items[i]);
    }
}

int main(void) {
    const char moves[3][9] = {"rock", "paper", "scissors"};
    char names[3][20] = {""};
    size_t count = sizeof(names) / sizeof(names[0]);
    size_t longest = 0;

    print_menu(moves, 3);

    for (size_t i = 0; i < count; i++) {
        printf("Name %zu: ", i + 1);
        fgets(names[i], sizeof(names[i]), stdin);
        names[i][strcspn(names[i], "\n")] = '\0';
    }

    for (size_t i = 1; i < count; i++) {
        if (strlen(names[i]) > strlen(names[longest])) {
            longest = i;
        }
    }

    printf("Longest name: %s (%zu letters)\n", names[longest], strlen(names[longest]));
    printf("Its first letter: %c\n", names[longest][0]);
    return 0;
}
```

Satu kali jalan:

    1. rock
    2. paper
    3. scissors
    Name 1: Keiko
    Name 2: Anastasia
    Name 3: Budi
    Longest name: Anastasia (9 letters)
    Its first letter: A

- **`moves`** adalah daftar yang belum bisa dipakai di proyek
  Batu-Gunting-Kertas. `"scissors"` punya 8 huruf, jadi setiap baris
  butuh 9 `char`. Dengan langkah yang disimpan sebagai angka 0, 1, atau
  2, `moves[move]` adalah namanya, dan tidak perlu `switch` untuk
  mencetaknya.
- **`print_menu`** menerima `const char items[][9]`: jumlah kolomnya
  bagian dari tipe, sama seperti tabel `int`. `moves` sendiri
  dideklarasikan `const`, jadi parameter `const` tidak memberi warning.
- **`= {""}`** membuat nama pertama menjadi string kosong, dan sisa
  array menjadi `'\0'` seperti inisialisasi sebagian mana pun. Setiap
  baris mulai sebagai string kosong.
- **`fgets(names[i], sizeof(names[i]), stdin)`** membaca ke satu baris.
  Di `main`, `sizeof(names[i])` bernilai 20, ukuran satu baris.
- **`names[longest][0]`** adalah karakter pertama dari satu nama: lebih
  dulu barisnya, lalu posisi di dalamnya.

## Array paralel

Untuk menyimpan nama *dan* skor setiap pemain, pakai dua array dengan
panjang yang sama, di mana indeks `i` di satu array milik indeks `i` di
array yang lain. Ini disebut **array paralel**. Ini
`exercises/23/08-parallel.c`:

```c
// Chapter 23 example: parallel arrays. Index i in names and index i in
// scores belong to the same player.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o parallel exercises/23/08-parallel.c
// Run:     ./parallel

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char names[4][20] = {"Ana", "Budi", "Keiko", "Mei"};
    int scores[4] = {82, 67, 91, 74};
    size_t count = sizeof(scores) / sizeof(scores[0]);
    char line[50] = "";

    size_t best = 0;
    for (size_t i = 0; i < count; i++) {
        printf("%-6s %3d\n", names[i], scores[i]);
        if (scores[i] > scores[best]) {
            best = i;
        }
    }
    printf("Best: %s with %d\n", names[best], scores[best]);

    printf("Look up a player: ");
    fgets(line, sizeof line, stdin);
    line[strcspn(line, "\n")] = '\0';

    bool found = false;
    for (size_t i = 0; i < count; i++) {
        if (strcmp(names[i], line) == 0) {
            printf("%s has %d points\n", names[i], scores[i]);
            found = true;
            break;
        }
    }
    if (!found) {
        printf("No player called %s\n", line);
    }
    return 0;
}
```

Dua kali jalan:

    Ana     82
    Budi    67
    Keiko   91
    Mei     74
    Best: Keiko with 91
    Look up a player: Keiko
    Keiko has 91 points

    Ana     82
    Budi    67
    Keiko   91
    Mei     74
    Best: Keiko with 91
    Look up a player: keiko
    No player called keiko

`%-6s` mencetak nama rata kiri dalam 6 tempat (Bab 9), jadi skornya
sejajar. `best` adalah indeks, bukan skor, jadi ia menunjuk ke nama dan
skor sekaligus. Pencariannya memakai pola mencari dengan flag found;
`strcmp` membandingkan persis, jadi `keiko` tidak cocok dengan `Keiko`.

Array paralel punya satu titik lemah: tidak ada yang mengikat kedua
array selain ketelitianmu. Mengurutkan skor tanpa menggeser nama dengan
cara yang sama membuat skor tertukar pemiliknya. Tantangan PR
mengurutkan keduanya bersama. Bab 31 memperkenalkan **struct**, yang
menyimpan nama dan skor dalam satu nilai, sehingga cukup satu array
saja.

## PR

File PR ada di `exercises/23/homework/`. Setiap starter bisa langsung
di-compile dan dijalankan. Ganti bagian `TODO` dengan kodemu sendiri.

::: homework
### Soal 1 — Kecocokan terakhir

Buka `exercises/23/homework/01-last-index.c`. Tulis
`int last_index(const int values[], size_t count, int target)`, yang
mengembalikan indeks elemen **terakhir** yang sama dengan `target`, atau
`-1`. Cari dari ujung dan berhenti di kecocokan pertama. Untuk array di
file itu:

    Last 7 at index 6
    Last 2 at index 5
    No 5

### Soal 2 — Hapus semua yang cocok

Buka `exercises/23/homework/02-remove-all.c`. Tulis
`size_t remove_all(int values[], size_t count, int unwanted)`, yang
menghapus setiap elemen yang sama dengan `unwanted`, menjaga urutan
sisanya, dan mengembalikan jumlah yang baru. Pakai satu kali jalan dan
dua indeks. Menghapus `0`:

    [3, 0, 5, 0, 0, 8, 1, 0] (8 used)
    [3, 5, 8, 1] (4 used)

### Soal 3 — Bubble sort

Buka `exercises/23/homework/03-bubble-sort.c`. Tulis
`void bubble_sort(int values[], size_t count)`. Satu putaran
membandingkan setiap pasangan tetangga dan menukar pasangan itu kalau
urutannya salah. Ulangi putaran sampai satu putaran tidak menukar apa
pun, dan cetak array-nya setelah setiap putaran. Output-nya dimulai
dengan:

    Before: 29 10 14 37 13 5
    Pass 1: 10 14 29 13 5 37
    Pass 2: 10 14 13 5 29 37

### Soal 4 — Tabel penjualan

Buka `exercises/23/homework/04-sales-table.c`. Sebuah array 2D menyimpan
penjualan 3 toko dalam 4 kuartal. Cetak baris setiap toko dengan
totalnya, lalu satu baris dengan total setiap kuartal dan total
keseluruhan:

    Shop 1:   12   15    9   20   56
    Shop 2:    8   11   14   10   43
    Shop 3:   17    6   13   18   54
    Total:    37   32   36   48  153

### Tantangan — Peringkat

Buka `exercises/23/homework/05-ranking.c`. Baca baris seperti `Keiko 91`
sampai baris kosong atau akhir input, ke dalam array paralel untuk
paling banyak 5 pemain. Lewati baris tanpa nama dan skor dengan
`Skipped.`, dan berhenti dengan `List is full.` kalau tidak ada tempat
lagi. Lalu urutkan kedua array bersama, skor tertinggi lebih dulu, dan
cetak peringkatnya:

    1. Keiko 91
    2. Ana 82
    3. Mei 74

Kalau tidak ada pemain, cetak `No players.`.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](23-working-with-arrays-solutions.html).
