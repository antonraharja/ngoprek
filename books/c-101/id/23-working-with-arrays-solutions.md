# 23. Bekerja dengan array — Solusi PR

File solusi `.c` ada di `exercises/23/homework/solutions/`.

## Soal 1 — Kecocokan terakhir

**Soal.** Kembalikan indeks elemen terakhir yang sama dengan target,
atau `-1`.

**Cara berpikir.** Ini `find_index` dari `exercises/23/01-search.c`,
berjalan ke arah sebaliknya. Kalau mencari dari ujung, kecocokan pertama
yang ditemui adalah yang terakhir di array, dan fungsi bisa langsung
kembali.

Menghitung mundur butuh kehati-hatian dengan `size_t`, yang tidak bisa
turun di bawah 0. Bentuk dari Bab 18 menghindari masalahnya: `i` berjalan
dari `count` turun sampai 1, dan elemen yang dilihat adalah
`values[i - 1]`, yang berjalan dari indeks terakhir turun sampai 0.

**Solusi yang dikerjakan.**

```c
// Homework 23, problem 1 -- solution.
//
// The loop counts down with a size_t from count to 1 and reads i - 1,
// so it never needs i >= 0, which is always true for a size_t. The
// first match met from the end is the last one in the array.

#include <stdio.h>

int last_index(const int values[], size_t count, int target) {
    for (size_t i = count; i > 0; i--) {
        if (values[i - 1] == target) {
            return (int) (i - 1);
        }
    }
    return -1;
}

int main(void) {
    int readings[8] = {4, 7, 2, 7, 9, 2, 7, 1};
    size_t count = sizeof(readings) / sizeof(readings[0]);
    int targets[3] = {7, 2, 5};

    for (size_t i = 0; i < 3; i++) {
        int index = last_index(readings, count, targets[i]);
        if (index != -1) {
            printf("Last %d at index %d\n", targets[i], index);
        } else {
            printf("No %d\n", targets[i]);
        }
    }
    return 0;
}
```

    Last 7 at index 6
    Last 2 at index 5
    No 5

Mencari maju juga bisa: telusuri seluruh array dan ingat indeks setiap
kecocokan, jadi yang terakhir diingat yang menang. Tapi cara itu selalu
melihat setiap elemen, sementara pencarian mundur berhenti di kecocokan
pertama yang ditemuinya.

**Kesalahan umum.**

- `for (size_t i = count - 1; i >= 0; i--)`. GCC memberi warning bahwa
  perbandingannya selalu benar, dan saat `i` melewati 0 nilainya berputar
  balik menjadi sangat besar dan loop-nya membaca jauh di luar array.
- Mengembalikan `i`, bukan `i - 1`. Setiap indeks keluar satu terlalu
  besar: `Last 7 at index 7`.
- Mulai dari `i = count` dan membaca `values[i]`. Putaran pertama membaca
  satu elemen melewati ujung.

## Soal 2 — Hapus semua yang cocok

**Soal.** Hapus setiap elemen yang sama dengan sebuah nilai dalam satu
kali jalan, jaga urutannya, dan kembalikan jumlah yang baru.

**Cara berpikir.** Pakai dua indeks dari pola menyusun teks di Bab 20.
`i` membaca setiap elemen. `kept` menghitung elemen yang sudah disimpan
sejauh ini dan juga indeks tempat elemen berikutnya ditaruh. Elemen yang
tetap disalin ke `values[kept]`; elemen yang tidak diinginkan dilewati.

`kept` tidak pernah lebih besar dari `i`, jadi penulisan tidak pernah
jatuh di elemen yang belum dibaca. Kalau belum ada yang dihapus, `kept`
sama dengan `i` dan setiap elemen disalin ke dirinya sendiri.

**Solusi yang dikerjakan.**

```c
// Homework 23, problem 2 -- solution.
//
// i reads every element; kept is the number of elements kept so far and
// also the index where the next one goes. kept never passes i, so a
// kept element is never written over before it has been read.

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

size_t remove_all(int values[], size_t count, int unwanted) {
    size_t kept = 0;
    for (size_t i = 0; i < count; i++) {
        if (values[i] != unwanted) {
            values[kept] = values[i];
            kept++;
        }
    }
    return kept;
}

int main(void) {
    int list[10] = {3, 0, 5, 0, 0, 8, 1, 0};
    size_t count = 8;

    print_list(list, count);
    count = remove_all(list, count, 0);
    print_list(list, count);
    return 0;
}
```

    [3, 0, 5, 0, 0, 8, 1, 0] (8 used)
    [3, 5, 8, 1] (4 used)

Elemen setelah indeks 3 masih berisi nilai lama, tapi dengan jumlah 4
elemen-elemen itu tidak terpakai lagi.

**Kesalahan umum.**

- Memanggil `remove_at` dari bab ini untuk setiap kecocokan di dalam loop
  dengan `i++`. Setelah sebuah penghapusan, elemen berikutnya bergeser ke
  posisi `i` dan loop-nya melompatinya. Dua nol berturut-turut
  meninggalkan satu: `[3, 5, 0, 8, 1] (5 used)`. Satu kali jalan dengan
  dua indeks menghindari ini, dan menggeser setiap elemen hanya sekali.
- Lupa menulis `count = ` di `main`. Elemennya tergeser, tapi daftarnya
  tetap dicetak dengan 8 elemen.
- Mengembalikan `count`, bukan `kept`.

## Soal 3 — Bubble sort

**Soal.** Urutkan dengan menukar tetangga, putaran demi putaran, sampai
satu putaran tidak menukar apa pun.

**Cara berpikir.** Satu putaran adalah loop atas pasangan `values[i]`
dan `values[i + 1]`. Pasangan terakhir mulai di `count - 2`, jadi
loop-nya berjalan selama `i + 1 < count`. Setiap putaran membawa nilai
terbesar yang tersisa ke ujung, seperti gelembung yang naik.

Berapa putaran? Tidak diketahui sebelumnya. Sebuah `bool swapped`
mencatat apakah putaran saat itu mengubah sesuatu; kalau tidak,
array-nya sudah terurut. Loop luarnya `while (swapped)`, dengan
`swapped` diisi `true` sebelumnya supaya putaran pertama berjalan.

**Solusi yang dikerjakan.**

```c
// Homework 23, problem 3 -- solution.
//
// Each pass compares values[i] with values[i + 1] for every i up to the
// second-to-last element. swapped records whether the pass changed
// anything; a pass without a swap means the array is sorted.

#include <stdbool.h>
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

void bubble_sort(int values[], size_t count) {
    int pass = 0;
    bool swapped = true;

    while (swapped) {
        swapped = false;
        for (size_t i = 0; i + 1 < count; i++) {
            if (values[i] > values[i + 1]) {
                int temp = values[i];
                values[i] = values[i + 1];
                values[i + 1] = temp;
                swapped = true;
            }
        }
        pass++;
        printf("Pass %d: ", pass);
        print_values(values, count);
    }
}

int main(void) {
    int numbers[6] = {29, 10, 14, 37, 13, 5};
    size_t count = sizeof(numbers) / sizeof(numbers[0]);

    printf("Before: ");
    print_values(numbers, count);
    bubble_sort(numbers, count);
    return 0;
}
```

    Before: 29 10 14 37 13 5
    Pass 1: 10 14 29 13 5 37
    Pass 2: 10 14 13 5 29 37
    Pass 3: 10 13 5 14 29 37
    Pass 4: 10 5 13 14 29 37
    Pass 5: 5 10 13 14 29 37
    Pass 6: 5 10 13 14 29 37

Putaran 5 sudah memberi urutan yang benar, tapi fungsi tidak bisa
mengetahuinya sampai ada putaran yang tidak menemukan apa pun untuk
ditukar. Itu putaran 6. Loop `do ... while` (Bab 18) juga cocok:
jalankan satu putaran, ulangi selama ada penukaran.

**Kesalahan umum.**

- Menjalankan loop dalam selama `i < count`. Putaran terakhir
  membandingkan `values[count - 1]` dengan `values[count]`, satu melewati
  ujung.
- Tidak mengisi `swapped = false` di awal setiap putaran. Begitu bernilai
  `true`, ia tetap `true`, dan loop-nya tidak pernah selesai. Hentikan
  programnya dengan Ctrl+C.
- Mulai dengan `bool swapped = false;` dan loop `while (swapped)`.
  Loop-nya tidak pernah berjalan, dan tidak ada yang diurutkan.

## Soal 4 — Tabel penjualan

**Soal.** Cetak tabel 2D dengan total baris, total kolom, dan total
keseluruhan.

**Cara berpikir.** Total baris datang bersama pencetakan: di dalam loop
baris, tambahkan setiap elemen baris itu ke `row_total`, lalu cetak di
akhir baris. Total kolom butuh elemen dari satu kolom di setiap baris,
jadi untuk baris terakhir loop-nya di-nest dengan arah sebaliknya: kolom
di luar, baris di dalam. Total keseluruhan adalah jumlah total-total
baris.

**Solusi yang dikerjakan.**

```c
// Homework 23, problem 4 -- solution.
//
// Row totals are summed inside the row loop. Column totals need a loop
// over the columns on the outside and the rows on the inside: the same
// two loops, nested the other way round.

#include <stdio.h>

int main(void) {
    int sales[3][4] = {
        {12, 15, 9, 20},
        {8, 11, 14, 10},
        {17, 6, 13, 18}
    };
    size_t rows = sizeof(sales) / sizeof(sales[0]);
    size_t cols = sizeof(sales[0]) / sizeof(sales[0][0]);
    int grand_total = 0;

    for (size_t row = 0; row < rows; row++) {
        int row_total = 0;
        printf("Shop %zu:", row + 1);
        for (size_t col = 0; col < cols; col++) {
            printf("%5d", sales[row][col]);
            row_total += sales[row][col];
        }
        printf("%5d\n", row_total);
        grand_total += row_total;
    }

    printf("Total: ");
    for (size_t col = 0; col < cols; col++) {
        int col_total = 0;
        for (size_t row = 0; row < rows; row++) {
            col_total += sales[row][col];
        }
        printf("%5d", col_total);
    }
    printf("%5d\n", grand_total);
    return 0;
}
```

    Shop 1:   12   15    9   20   56
    Shop 2:    8   11   14   10   43
    Shop 3:   17    6   13   18   54
    Total:    37   32   36   48  153

`row_total` dan `col_total` dideklarasikan di dalam loop luarnya, jadi
setiap baris dan setiap kolom mulai lagi dari 0.

**Kesalahan umum.**

- Mendeklarasikan `row_total` sekali saja sebelum loop. Nilainya terus
  bertambah: totalnya keluar sebagai 56, 99, dan 153.
- Menukar indeksnya: `sales[col][row]`. Dengan 3 baris dan 4 kolom, itu
  membaca `sales[3][...]`, di luar array.
- Memakai `%5d` juga untuk labelnya. Label adalah teks; hanya angka yang
  memakai lebar itu.

## Tantangan — Peringkat

**Soal.** Baca nama dan skor ke dalam array paralel, urutkan keduanya
berdasarkan skor, tertinggi lebih dulu, lalu cetak peringkatnya.

**Cara berpikir.** Tiga bagian.

1. **Membaca.** Loop sentinel dari Bab 20 dengan penghitung. Sebelum
   setiap pembacaan, periksa apakah array-nya sudah penuh. Satu `sscanf`
   membaca kedua nilai langsung ke elemen kosong berikutnya:
   `sscanf(line, "%19s %d", names[count], &scores[count])`.
   `names[count]` adalah array `char` dan tidak memakai `&`, seperti di
   Bab 15; `scores[count]` adalah elemen `int` dan memakai `&`, seperti
   variabel `int` lainnya. `%19s` menyisakan tempat untuk `'\0'` di baris
   berukuran 20. Hanya kalau `sscanf` mengembalikan 2 barulah `count`
   naik; baris yang salah tidak mengubah jumlahnya, dan baris berikutnya
   menimpa apa yang sempat terbaca separuh.
2. **Mengurutkan.** Selection sort dari
   `exercises/23/05-selection-sort.c`, dengan `>` supaya yang tertinggi
   di depan. Setiap kali dua skor ditukar, dua nama di indeks yang sama
   ikut ditukar. Nama adalah array, jadi tidak bisa ditukar dengan `=`;
   `swap_names` menyalin lewat array sementara dengan `snprintf`.
3. **Mencetak.** Peringkatnya adalah `i + 1`.

**Solusi yang dikerjakan.**

```c
// Homework 23, challenge -- solution.
//
// names[i] and scores[i] belong together, so the sort swaps both at the
// same index. Names are swapped through a temporary char array with
// snprintf, because arrays cannot be assigned with =. The swap is
// skipped when best == i: snprintf must not copy a string onto itself.

#include <stdbool.h>
#include <stdio.h>

// a and b are rows of a char [][20] array, so both hold 20 chars, like temp.
void swap_names(char a[], char b[]) {
    char temp[20] = "";
    snprintf(temp, sizeof(temp), "%s", a);
    snprintf(a, sizeof(temp), "%s", b);
    snprintf(b, sizeof(temp), "%s", temp);
}

int main(void) {
    char names[5][20] = {""};
    int scores[5] = {0};
    const size_t CAPACITY = sizeof(scores) / sizeof(scores[0]);
    size_t count = 0;
    char line[50] = "";

    while (true) {
        if (count == CAPACITY) {
            puts("List is full.");
            break;
        }
        printf("Name and score: ");
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n");
            break;
        }
        if (line[0] == '\n') {
            break;
        }
        if (sscanf(line, "%19s %d", names[count], &scores[count]) != 2) {
            puts("Skipped.");
            continue;
        }
        count++;
    }

    if (count == 0) {
        puts("No players.");
        return 0;
    }

    // Selection sort, highest first, on both arrays.
    for (size_t i = 0; i + 1 < count; i++) {
        size_t best = i;
        for (size_t j = i + 1; j < count; j++) {
            if (scores[j] > scores[best]) {
                best = j;
            }
        }

        if (best != i) {
            int temp_score = scores[i];
            scores[i] = scores[best];
            scores[best] = temp_score;

            swap_names(names[i], names[best]);
        }
    }

    for (size_t i = 0; i < count; i++) {
        printf("%zu. %s %d\n", i + 1, names[i], scores[i]);
    }
    return 0;
}
```

    Name and score: Ana 82
    Name and score: Mei 74
    Name and score: Budi
    Skipped.
    Name and score: Keiko 91
    Name and score: 
    1. Keiko 91
    2. Ana 82
    3. Mei 74

`swap_names` menjadi fungsi tersendiri karena satu alasan lagi. Menyalin
`names[best]` ke `names[i]` dengan `snprintf` langsung di `main` membuat
GCC memberi warning `-Wrestrict` bahwa sumber dan tujuannya ada di array
yang sama, `names`: GCC tidak melacak baris-barisnya. Menyalin string ke
dirinya sendiri tidak diperbolehkan, jadi warning itu wajar. Di dalam
fungsi, kedua baris adalah parameter yang terpisah, dan pemeriksaan
`best != i` memastikan keduanya tidak pernah baris yang sama.

Pemain dengan skor yang sama tidak punya urutan tertentu: selection sort
bisa menukar mereka melewati satu sama lain.

**Kesalahan umum.**

- Hanya mengurutkan `scores`. Skornya keluar berurutan, tapi namanya
  tetap di tempat semula: `1. Ana 91`.
- Memeriksa daftar penuh setelah membaca. Baris keenam lalu dibaca ke
  `names[5]`, yang tidak ada.
- `%s` tanpa lebar. Nama yang lebih panjang dari 19 karakter menulis
  melewati ujung barisnya, ke nama berikutnya.
- Menaikkan `count` meskipun `sscanf` tidak mengembalikan 2. Baris
  `Budi` lalu tetap ada di daftar, dengan skor 0.

## Selesai?

Sekarang kamu bisa mencari, menghitung, mengurutkan, membalik,
menyisipkan ke, dan menghapus dari array, menyimpan tabel di array dua
dimensi, dan menyimpan daftar nama. Bab berikutnya, **Scope dan masa
hidup**, membahas di mana sebuah variabel bisa dipakai dan berapa lama
ia ada, yang menjelaskan kenapa variabel yang dideklarasikan di dalam
loop atau fungsi hilang sesudahnya.
