# 29. Memori dinamis — Solusi PR

File solusi `.c` ada di `exercises/29/homework/solutions/`.

## Soal 1 — Salinan terbalik

**Soal.** Kembalikan array heap baru berisi angka-angkanya dengan
urutan terbalik.

**Cara berpikir.** Tiga langkah: ambil blok untuk `count` angka, isi,
kembalikan. Elemen `i` dari salinan datang dari ujung lain array asli,
`count - 1 - i`, indeks pasangan dari `reverse` di Bab 23. Array aslinya
hanya dibaca, jadi bertipe `const int *`. Pemanggil memiliki hasilnya.

**Solusi yang dikerjakan.**

```c
// Homework 29, problem 1 -- solution.
//
// The copy is filled from the other end: element i of the copy is
// element count - 1 - i of the original. The function only reads the
// original, so it takes a const int *. The caller owns the copy.

#include <stdio.h>
#include <stdlib.h>

void print_values(const char *label, const int *values, size_t count) {
    printf("%s:", label);
    for (size_t i = 0; i < count; i++) {
        printf(" %d", values[i]);
    }
    printf("\n");
}

// Returns a new array, or NULL. The caller must free it.
int *reversed_copy(const int *values, size_t count) {
    int *copy = malloc(count * sizeof *copy);
    if (copy == NULL) {
        return NULL;
    }
    for (size_t i = 0; i < count; i++) {
        copy[i] = values[count - 1 - i];
    }
    return copy;
}

int main(void) {
    int digits[8] = {3, 1, 4, 1, 5, 9, 2, 6};
    size_t count = sizeof(digits) / sizeof(digits[0]);

    print_values("Original", digits, count);

    int *reversed = reversed_copy(digits, count);
    if (reversed == NULL) {
        puts("Not enough memory.");
        return 1;
    }
    print_values("Reversed", reversed, count);
    free(reversed);
    return 0;
}
```

    Original: 3 1 4 1 5 9 2 6
    Reversed: 6 2 9 5 1 4 1 3

`print_values` menerima `const char *label` untuk teksnya, jadi satu
fungsi mencetak kedua baris.

**Kesalahan umum.**

- `malloc(count)`. Itu `count` byte, hanya cukup untuk 2 dari 8 `int`;
  loop-nya menulis melewati ujung blok.
- Array lokal `int copy[8];` yang dikembalikan dari fungsi. GCC memberi
  warning `function returns address of local variable`.
- Lupa `free(reversed);`. Output-nya sama; bloknya bocor.

## Soal 2 — Menggabungkan dengan ukuran tepat

**Soal.** Gabungkan kata-kata dengan pemisah menjadi string baru yang
ukurannya tepat.

**Cara berpikir.** Hitung sebelum menyalin. Hasilnya berisi setiap
kata, satu pemisah di antara setiap pasangan, dan `'\0'`. Dengan
`count` kata ada `count - 1` pemisah, tapi hanya kalau `count` paling
sedikit 1: untuk `size_t`, `0 - 1` adalah nilai terbesar yang mungkin.
Lalu salin dengan pointer `end` yang selalu menunjuk ke tempat potongan
berikutnya.

**Solusi yang dikerjakan.**

```c
// Homework 29, problem 2 -- solution.
//
// The size is the length of every word, plus one separator between each
// pair (count - 1 of them), plus 1 for the '\0'. With count 0 there is
// no separator, so the subtraction is skipped. The words are then copied
// with memcpy at a moving position, end.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns a new string, or NULL. The caller must free it.
char *join(const char *words[], size_t count, const char *separator) {
    size_t separator_length = strlen(separator);
    size_t size = 1;
    for (size_t i = 0; i < count; i++) {
        size += strlen(words[i]);
    }
    if (count > 0) {
        size += (count - 1) * separator_length;
    }

    char *result = malloc(size);
    if (result == NULL) {
        return NULL;
    }

    char *end = result;
    for (size_t i = 0; i < count; i++) {
        if (i > 0) {
            memcpy(end, separator, separator_length);
            end += separator_length;
        }
        size_t length = strlen(words[i]);
        memcpy(end, words[i], length);
        end += length;
    }
    *end = '\0';
    return result;
}

int main(void) {
    const char *moves[] = {"rock", "paper", "scissors"};
    size_t counts[3] = {3, 1, 0};

    for (size_t i = 0; i < 3; i++) {
        char *line = join(moves, counts[i], ", ");
        if (line == NULL) {
            puts("Not enough memory.");
            return 1;
        }
        printf("[%s] (%zu characters)\n", line, strlen(line));
        free(line);
    }
    return 0;
}
```

    [rock, paper, scissors] (21 characters)
    [rock] (4 characters)
    [] (0 characters)

Untuk tiga gerakan, ukurannya 4 + 5 + 8 huruf, 2 pemisah masing-masing
2, dan `'\0'`: 22 byte, dan `strlen` menghitung 21. Tanpa kata, bloknya
1 byte, hanya `'\0'`, yang tetap string kosong yang sah, bisa dicetak
dan dibebaskan.

Menyusun dengan `snprintf(end, size - (end - result), ...)` juga benar;
dengan ukuran yang dihitung lebih dulu, `memcpy` tidak bisa melewati
ujungnya.

**Kesalahan umum.**

- Tidak menulis `+ 1` untuk `'\0'` (`size_t size = 0;`). Byte terakhir
  ditulis satu sesudah blok: buffer overrun, yang mungkin tidak terlihat
  saat dicoba.
- `(count - 1) * separator_length` tanpa pemeriksaan `count > 0`.
  Dengan `count` 0 ukurannya berputar dan `malloc` menerima angka yang
  sangat besar.
- Menaruh pemisah sesudah setiap kata. Hasilnya berakhir dengan `, `.

## Soal 3 — Angka di atas rata-rata

**Soal.** Baca angka sampai akhir input ke daftar yang membesar, lalu
cetak angka-angka di atas rata-rata.

**Cara berpikir.** Rata-ratanya baru diketahui sesudah angka terakhir,
jadi setiap angka harus disimpan sampai saat itu. Itu daftar dari
`exercises/29/03-grow.c` dengan awal yang berbeda: kosong, jadi angka
pertama membesarkannya menjadi 2. Sisanya adalah rata-rata dari Bab 23
dan loop kedua atas daftarnya.

**Solusi yang dikerjakan.**

```c
// Homework 29, problem 3 -- solution.
//
// The list starts empty (NULL, count 0, capacity 0). realloc(NULL, size)
// works like malloc, so the first number needs no special case: the
// capacity goes 0 -> 2 -> 4 -> 8. The average needs every number, which
// is why they are kept, and why the list must be able to grow.

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";
    int *numbers = NULL;
    size_t count = 0;
    size_t capacity = 0;
    int value = 0;

    while (fgets(line, sizeof line, stdin) != NULL) {
        if (sscanf(line, "%d", &value) != 1) {
            puts("Skipped.");
            continue;
        }
        if (count == capacity) {
            size_t new_capacity = 2;
            if (capacity > 0) {
                new_capacity = capacity * 2;
            }
            int *bigger = realloc(numbers, new_capacity * sizeof *numbers);
            if (bigger == NULL) {
                puts("Not enough memory.");
                free(numbers);
                return 1;
            }
            numbers = bigger;
            capacity = new_capacity;
        }
        numbers[count] = value;
        count++;
    }

    if (count == 0) {
        puts("No numbers.");
        return 0;
    }

    long long total = 0;
    for (size_t i = 0; i < count; i++) {
        total += numbers[i];
    }
    double average = (double) total / count;

    printf("%zu numbers, capacity %zu\n", count, capacity);
    printf("Average: %.1f\n", average);
    printf("Above average:");
    for (size_t i = 0; i < count; i++) {
        if (numbers[i] > average) {
            printf(" %d", numbers[i]);
        }
    }
    printf("\n");

    free(numbers);
    return 0;
}
```

    12
    7
    x
    Skipped.
    30
    18
    3
    5 numbers, capacity 8
    Average: 14.0
    Above average: 30 18

Tanpa angka, program mencetak `No numbers.` dan kembali sebelum membagi
dengan nol; `numbers` saat itu masih `NULL`, jadi tidak ada yang perlu
dibebaskan. `total` bertipe `long long`, jadi banyak angka besar tidak
membuat `int` meluap.

**Kesalahan umum.**

- `numbers = realloc(numbers, ...)`. Berjalan di setiap percobaan, dan
  kehilangan daftarnya tepat di satu kasus yang menjadi tujuannya.
- `realloc(numbers, new_capacity)`, tanpa `* sizeof *numbers`. Bloknya
  mendapat byte, bukan `int`, dan daftarnya menulis melewati ujungnya
  mulai angka ketiga.
- Membesarkan sesudah menyimpan: `numbers[count] = value;` ketika
  `count` sama dengan `capacity` menulis satu elemen melewati blok.

## Soal 4 — Perbaiki kesalahan memori

**Soal.** Temukan dan perbaiki empat kesalahan dengan memori heap.

**Cara berpikir.** Compile dulu. GCC melaporkan satu kesalahan:

    exercises/29/homework/04-fix-memory.c: In function 'main':
    exercises/29/homework/04-fix-memory.c:55:5: warning: pointer 'scores' used after 'free' [-Wuse-after-free]
       55 |     printf("Scores: %d %d %d %d\n", scores[0], scores[1], scores[2], scores[3]);
          |     ^~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    exercises/29/homework/04-fix-memory.c:54:5: note: call to 'free' here
       54 |     free(scores);
          |     ^~~~~~~~~~~~

(Warning-nya diulang untuk setiap `scores[...]` lainnya.) Kalau tetap
dijalankan, baris skornya mencetak angka yang tidak pernah disimpan,
seperti `Scores: 1091437246 6 1103014482 73411862`, berbeda setiap kali
jalan.

Untuk tiga lainnya, ikuti setiap blok dari `malloc`-nya sampai
`free`-nya dan ajukan pertanyaan dari bab ini: apakah hasilnya
diperiksa? Apakah setiap blok dibebaskan? Apakah ia dipakai sesudah
`free`? Apakah `realloc` langsung menulis ke satu-satunya pointer?

**Solusi yang dikerjakan.**

```c
// Homework 29, problem 4 -- solution.
//
// 1. make_greeting checks malloc's result and passes NULL on.
// 2. Each greeting is freed after it is printed; before, every round of
//    the loop lost the block from the round before.
// 3. realloc's result goes into a temporary pointer. When it fails, the
//    old block is still in scores and is freed.
// 4. free comes after the last use of scores, not before it.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns a new greeting, or NULL. The caller must free it.
char *make_greeting(const char *name) {
    size_t size = strlen("Hello, !") + strlen(name) + 1;
    char *text = malloc(size);
    if (text == NULL) {
        return NULL;
    }
    snprintf(text, size, "Hello, %s!", name);
    return text;
}

int main(void) {
    const char *names[2] = {"Keiko", "Budi"};

    for (size_t i = 0; i < 2; i++) {
        char *greeting = make_greeting(names[i]);
        if (greeting == NULL) {
            return 1;
        }
        puts(greeting);
        free(greeting);
    }

    int *scores = malloc(2 * sizeof *scores);
    if (scores == NULL) {
        return 1;
    }
    scores[0] = 70;
    scores[1] = 85;

    int *bigger = realloc(scores, 4 * sizeof *scores);
    if (bigger == NULL) {
        free(scores);
        return 1;
    }
    scores = bigger;
    scores[2] = 90;
    scores[3] = 95;

    printf("Scores: %d %d %d %d\n", scores[0], scores[1], scores[2], scores[3]);
    free(scores);
    return 0;
}
```

    Hello, Keiko!
    Hello, Budi!
    Scores: 70 85 90 95

Empat perbaikannya:

1. **`malloc` yang tidak diperiksa** di `make_greeting`: `snprintf` ke
   `NULL` akan crash. Fungsinya sekarang mengembalikan `NULL`, yang
   sudah diperiksa `main`.
2. **Leak**: setiap putaran loop mengambil salam baru dan melepas
   pointer-nya di akhir putaran. `free(greeting);` sesudah `puts`.
3. **Use after free**: `free(scores);` dipindah ke sesudah `printf`.
4. **`realloc` ke satu-satunya pointer**: kalau gagal, blok pertama akan
   hilang. Hasilnya masuk ke `bigger`, dan kalau gagal blok lama
   dibebaskan sebelum kembali.

**Kesalahan umum.**

- Hanya memperbaiki warning-nya. Kesalahan 1, 2 dan 4 tidak mengubah
  apa pun saat jalan normal, dan justru itu yang membuatnya berbahaya.
- Membebaskan `greeting` sebelum `puts`. Itu use after free yang baru.
- Menulis `if (bigger == NULL) { return 1; }` tanpa `free(scores);`.
  Programnya memang berakhir di sini, tapi di fungsi yang kembali ke
  pemanggilnya ini adalah leak.

## Tantangan — Baris terbalik

**Soal.** Simpan setiap baris, sepanjang apa pun, dan cetak dengan
urutan terbalik.

**Cara berpikir.** Dua lapis memori. Setiap baris adalah blok dari
`read_line`. Daftar barisnya adalah array yang bisa membesar dengan
elemen `char *`: kode pembesaran yang sama seperti untuk `int`, dengan
`char **lines` dan `sizeof *lines`, ukuran satu pointer. Daftar itu
memiliki setiap baris di dalamnya. Pembebasan berjalan dari dalam ke
luar: baris-barisnya dulu, lalu array yang menyimpan alamatnya.

**Solusi yang dikerjakan.**

```c
// Homework 29, challenge -- solution.
//
// lines is a growable array whose elements are pointers, so one element
// is sizeof *lines (the size of a char *) and the realloc pattern is the
// same as for int. Each line is its own block from read_line, so freeing
// takes two steps: every line first, then the array of pointers. Freeing
// lines first would lose the addresses of the lines.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// Returns the next line from stdin without its '\n', in a new block the
// caller must free. Returns NULL at the end of input (when no character
// was read) and when memory runs out.
char *read_line(void) {
    size_t capacity = 16;
    size_t length = 0;
    char *text = malloc(capacity);
    if (text == NULL) {
        return NULL;
    }

    int c = getchar();
    if (c == EOF) {
        free(text);
        return NULL;
    }
    while (c != '\n' && c != EOF) {
        if (length + 1 == capacity) {   // keep room for the '\0'
            char *bigger = realloc(text, capacity * 2);
            if (bigger == NULL) {
                free(text);
                return NULL;
            }
            text = bigger;
            capacity *= 2;
        }
        text[length] = (char) c;
        length++;
        c = getchar();
    }
    text[length] = '\0';
    return text;
}

int main(void) {
    char **lines = NULL;
    size_t count = 0;
    size_t capacity = 0;

    while (true) {
        char *line = read_line();
        if (line == NULL) {
            break;
        }
        if (count == capacity) {
            size_t new_capacity = 4;
            if (capacity > 0) {
                new_capacity = capacity * 2;
            }
            char **bigger = realloc(lines, new_capacity * sizeof *lines);
            if (bigger == NULL) {
                puts("Not enough memory.");
                free(line);
                break;
            }
            lines = bigger;
            capacity = new_capacity;
        }
        lines[count] = line;
        count++;
    }

    for (size_t i = count; i > 0; i--) {
        printf("%zu: %s\n", i, lines[i - 1]);
    }

    for (size_t i = 0; i < count; i++) {
        free(lines[i]);
    }
    free(lines);
    return 0;
}
```

    one
    two
    three
    3: three
    2: two
    1: one

Baris input ditampilkan seperti diketik, sebelum Ctrl+D. Loop pencetakan
menghitung mundur dengan `size_t` dari `count` sampai 1 dan membaca
`i - 1`, bentuk dari Bab 23. Kalau `realloc` gagal, baris yang baru
dibaca belum ada di daftar, jadi ia dibebaskan sendiri; baris yang sudah
tersimpan tetap dicetak dan dibebaskan.

**Kesalahan umum.**

- `free(lines);` saja. Setiap baris bocor.
- `free(lines);` sebelum loop atas `lines[i]`. Loop-nya lalu membaca
  array yang sudah dibebaskan: use after free.
- `sizeof *lines` ditulis `sizeof **lines`. Itu ukuran satu `char`,
  1 byte, dan array-nya hanya mendapat tempat untuk satu pointer per 8
  tempat yang dikiranya ada.
- Menyimpan buffer `fgets` alih-alih hasil `read_line`. Setiap elemen
  menunjuk ke array yang sama, dan semua baris tercetak sebagai baris
  terakhir.

## Selesai?

Sekarang kamu bisa mengambil memori saat program berjalan dengan
`malloc` dan `calloc`, membesarkannya dengan `realloc`,
mengembalikannya dengan `free`, mengembalikannya dari fungsi dengan
pemilik yang jelas, dan membaca input sepanjang apa pun. Bab berikutnya,
**Menemukan bug memori**, memakai AddressSanitizer untuk menemukan leak,
overrun dan use after free yang di bab ini hanya bisa disebut namanya.
