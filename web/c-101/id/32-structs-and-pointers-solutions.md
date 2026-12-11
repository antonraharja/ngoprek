# 32. Struct dan pointer — Solusi PR

File solusi `.c` ada di `exercises/32/homework/solutions/`.

## Soal 1 — Rekening bank

**Soal.** Tulis fungsi-fungsi yang mengubah rekening lewat pointer, dan
menolak penarikan yang tidak tertutup saldo.

**Cara berpikir.** Setiap fungsi yang mengubah rekening menerima
`struct account *`; `account_print` hanya membaca, jadi menerima
`const struct account *`. `account_withdraw` harus mengecek sebelum
mengubah apa pun: kalau ia mengurangi dulu lalu mengecek, penarikan
yang ditolak harus membatalkan perubahannya. `account_transfer` adalah
penarikan dari satu rekening dan setoran ke rekening lain, dan
setorannya hanya terjadi kalau penarikannya berhasil.

**Solusi yang dikerjakan.**

```c
// Homework 32, problem 1 -- solution.
//
// Functions that change an account take struct account *, and
// account_print, which only reads, takes const struct account *.
// account_withdraw checks before it changes anything, so a refused
// withdrawal leaves the balance as it was. account_transfer is built
// from the other two: it can only deposit what it could withdraw.

#include <stdbool.h>
#include <stdio.h>

struct account {
    char owner[20];
    int balance;
};

void account_print(const struct account *a) {
    printf("%-6s %5d\n", a->owner, a->balance);
}

void account_deposit(struct account *a, int amount) {
    a->balance += amount;
}

// Takes amount out of the account. Returns false, and changes nothing,
// when the balance is too small.
bool account_withdraw(struct account *a, int amount) {
    if (amount > a->balance) {
        return false;
    }
    a->balance -= amount;
    return true;
}

// Moves amount from one account to the other. Returns false, and
// changes nothing, when from has too little.
bool account_transfer(struct account *from, struct account *to, int amount) {
    if (!account_withdraw(from, amount)) {
        return false;
    }
    account_deposit(to, amount);
    return true;
}

int main(void) {
    struct account ana = {.owner = "Ana", .balance = 500};
    struct account budi = {.owner = "Budi", .balance = 120};

    account_deposit(&budi, 80);
    if (!account_withdraw(&ana, 700)) {
        puts("Ana cannot withdraw 700.");
    }
    if (account_transfer(&ana, &budi, 300)) {
        puts("Ana sent 300 to Budi.");
    }
    if (!account_transfer(&budi, &ana, 900)) {
        puts("Budi cannot send 900.");
    }

    account_print(&ana);
    account_print(&budi);
    return 0;
}
```

    Ana cannot withdraw 700.
    Ana sent 300 to Budi.
    Budi cannot send 900.
    Ana      200
    Budi     500

Budi punya 120, mendapat 80 lalu 300, jadi ia punya 500 dan tidak bisa
mengirim 900. `account_transfer` meneruskan pointer-nya apa adanya:
`from` sudah bertipe `struct account *`, jadi pemanggilannya
`account_withdraw(from, amount)`, tanpa `&`.

**Kesalahan umum.**

- `account_withdraw(&from, amount)` di dalam `account_transfer`. `from`
  sudah pointer; `&from` adalah `struct account **`, dan GCC melaporkan
  `incompatible pointer type`.
- `a.balance` alih-alih `a->balance`. GCC mengatakan
  `'a' is a pointer; did you mean to use '->'?`.
- Menyetor dulu di `account_transfer`, lalu menarik. Kalau penarikannya
  gagal, uangnya sudah tercipta.

## Soal 2 — Fungsi daftar tambahan

**Soal.** Tambahkan penjumlahan, pencarian dan penghapusan ke
`struct int_list`.

**Cara berpikir.** Ini fungsi-fungsi array dari Bab 23, dengan
`list->data` dan `list->count` sebagai pengganti array dan parameter
count. Dua yang hanya membaca menerima `const struct int_list *`.
`list_remove_at` adalah `remove_at` dari Bab 23: cek indeksnya, geser
setiap elemen sesudahnya satu tempat ke depan, dan kurangi count-nya
satu. Ia mengubah daftar, jadi menerima `struct int_list *`, dan
mengembalikan `bool` alih-alih count baru, karena count-nya ada di
struct.

**Solusi yang dikerjakan.**

```c
// Homework 32, problem 2 -- solution.
//
// list_sum and list_contains only read, so they take a const pointer.
// list_remove_at is remove_at from Chapter 23 on the struct: check the
// index first, move every later element one place forward, and make
// the count one smaller. The capacity stays; the block does not shrink.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

struct int_list {
    int *data;
    size_t count;
    size_t capacity;
};

// Makes the list empty. Call once before the first list_append.
void list_init(struct int_list *list) {
    list->data = NULL;
    list->count = 0;
    list->capacity = 0;
}

// Adds value at the end, growing the block when it is full. Returns
// false, and changes nothing, when there is not enough memory.
bool list_append(struct int_list *list, int value) {
    if (list->count == list->capacity) {
        size_t new_capacity = 4;
        if (list->capacity > 0) {
            new_capacity = list->capacity * 2;
        }
        int *bigger = realloc(list->data, new_capacity * sizeof *bigger);
        if (bigger == NULL) {
            return false;
        }
        list->data = bigger;
        list->capacity = new_capacity;
    }
    list->data[list->count] = value;
    list->count++;
    return true;
}

void list_print(const struct int_list *list) {
    printf("[");
    for (size_t i = 0; i < list->count; i++) {
        if (i > 0) {
            printf(", ");
        }
        printf("%d", list->data[i]);
    }
    printf("] (%zu used, capacity %zu)\n", list->count, list->capacity);
}

// Frees the block and makes the list empty again.
void list_free(struct int_list *list) {
    free(list->data);
    list_init(list);
}

long long list_sum(const struct int_list *list) {
    long long total = 0;
    for (size_t i = 0; i < list->count; i++) {
        total += list->data[i];
    }
    return total;
}

bool list_contains(const struct int_list *list, int value) {
    for (size_t i = 0; i < list->count; i++) {
        if (list->data[i] == value) {
            return true;
        }
    }
    return false;
}

// Removes the element at index. Returns false, and changes nothing,
// when index is not in the list.
bool list_remove_at(struct int_list *list, size_t index) {
    if (index >= list->count) {
        return false;
    }
    for (size_t i = index; i + 1 < list->count; i++) {
        list->data[i] = list->data[i + 1];
    }
    list->count--;
    return true;
}

int main(void) {
    const int DIGITS[8] = {3, 1, 4, 1, 5, 9, 2, 6};
    struct int_list list;
    list_init(&list);
    for (size_t i = 0; i < 8; i++) {
        if (!list_append(&list, DIGITS[i])) {
            puts("Not enough memory.");
            list_free(&list);
            return 1;
        }
    }
    list_print(&list);

    printf("Sum: %lld\n", list_sum(&list));
    bool has_9 = list_contains(&list, 9);
    bool has_7 = list_contains(&list, 7);
    printf("Contains 9: %d\n", has_9);
    printf("Contains 7: %d\n", has_7);

    bool removed = list_remove_at(&list, 0);
    printf("Removed index 0: %d\n", removed);
    removed = list_remove_at(&list, 99);
    printf("Removed index 99: %d\n", removed);
    list_print(&list);

    list_free(&list);
    return 0;
}
```

    [3, 1, 4, 1, 5, 9, 2, 6] (8 used, capacity 8)
    Sum: 31
    Contains 9: 1
    Contains 7: 0
    Removed index 0: 1
    Removed index 99: 0
    [1, 4, 1, 5, 9, 2, 6] (7 used, capacity 8)

Kondisi loop `i + 1 < list->count` membaca `data[i + 1]` hanya selama
ia ada di daftar. Kalau ditulis `i < list->count - 1`, ia rusak untuk
daftar kosong, di mana `0 - 1` pada `size_t` adalah nilai terbesar;
pengecekan indeks sudah menghentikan kasus itu di sini, tapi bentuk
`+ 1` aman di mana saja. Kapasitasnya tetap 8 sesudah penghapusan:
daftarnya menyimpan bloknya untuk append berikutnya.

**Kesalahan umum.**

- `index < 0` sebagai pengecekan. `size_t` tidak pernah negatif;
  pengecekannya `index >= list->count`.
- Lupa `list->count--;`. Elemen terakhir lalu muncul dua kali.
- `list_sum(list)` di `main`, di mana `list` adalah struct, bukan
  pointer. Pemanggilannya butuh `&list`.

## Soal 3 — Perbaiki monster

**Soal.** Perbaiki satu error compile dan tiga bug memori di struct
dengan string heap.

**Cara berpikir.** Compile dulu:

    exercises/32/homework/03-fix-monster.c: In function 'monster_new':
    exercises/32/homework/03-fix-monster.c:39:25: warning: allocation of insufficient size '8' for type 'struct monster' with size '16' [-Walloc-size]
       39 |     struct monster *m = malloc(sizeof m);
          |                         ^~~~~~
    exercises/32/homework/03-fix-monster.c: In function 'monster_print':
    exercises/32/homework/03-fix-monster.c:51:37: error: 'm' is a pointer; did you mean to use '->'?
       51 |     printf("%s: %d HP\n", m->name, m.hp);
          |                                     ^
          |                                     ->

Error-nya adalah `m.hp`. Warning-nya sudah menunjuk ke bug memori
pertama. Sesudah `m->hp`, program bisa di-compile dengan dua warning:
warning ukuran yang sama dan `pointer 'm' used after 'free'` di
`monster_free`. Jalankan saja, untuk melihat bagaimana
AddressSanitizer melaporkan masing-masing (dipangkas):

    =================================================================
    ==264236==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x6f5d909e0018 at pc 0x653848ec53f9 bp 0x7fffc649b890 sp 0x7fffc649b880
    WRITE of size 4 at 0x6f5d909e0018 thread T0
        #0 0x653848ec53f8 in monster_new exercises/32/homework/03-fix-monster.c:48
        #1 0x653848ec55da in main exercises/32/homework/03-fix-monster.c:81
        ...
    0x6f5d909e0018 is located 0 bytes after 8-byte region [0x6f5d909e0010,0x6f5d909e0018)
    allocated by thread T0 here:
        #0 0x733d91b2b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x653848ec535d in monster_new exercises/32/homework/03-fix-monster.c:39
        ...
    SUMMARY: AddressSanitizer: heap-buffer-overflow exercises/32/homework/03-fix-monster.c:48 in monster_new

Baris 48 adalah `m->hp = hp;`, penulisan 4 byte tepat sesudah blok 8
byte: bloknya hanya cukup untuk `name` (sebuah pointer). Dengan
`malloc(sizeof *m)`, jalan berikutnya berhenti di `monster_free`:

    ==264270==ERROR: AddressSanitizer: heap-use-after-free on address 0x798aa8fe0010 at pc 0x55c64a7635a9 bp 0x7ffe20917920 sp 0x7ffe20917910
    READ of size 8 at 0x798aa8fe0010 thread T0
        #0 0x55c64a7635a8 in monster_free exercises/32/homework/03-fix-monster.c:77
        #1 0x55c64a763688 in main exercises/32/homework/03-fix-monster.c:97
        ...
    0x798aa8fe0010 is located 0 bytes inside of 16-byte region [0x798aa8fe0010,0x798aa8fe0020)
    freed by thread T0 here:
        #0 0x7d6aaa12a3ff in free ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:51
        #1 0x55c64a763587 in monster_free exercises/32/homework/03-fix-monster.c:76
        ...

Pembacaan 8 byte, sebuah pointer, di awal struct 16 byte: itu
`m->name`, dibaca sesudah `free(m)` di baris sebelumnya. Dengan kedua
`free` ditukar, output-nya benar, dan laporan terakhir adalah leak:

    Slime: 12 HP
    Slime: 5 HP
    Big slime: 5 HP
    Big slime: 0 HP

    =================================================================
    ==264279==ERROR: LeakSanitizer: detected memory leaks

    Direct leak of 6 byte(s) in 1 object(s) allocated from:
        #0 0x797b0e92b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x60ae2da0d318 in copy_string exercises/32/homework/03-fix-monster.c:29
        #2 0x60ae2da0d37e in monster_new exercises/32/homework/03-fix-monster.c:43
        #3 0x60ae2da0d5da in main exercises/32/homework/03-fix-monster.c:81
        ...
    SUMMARY: AddressSanitizer: 6 byte(s) leaked in 1 allocation(s).

6 byte adalah `"Slime"` dan `'\0'`-nya, nama pertama. Ia disalin di
`monster_new` dan tidak pernah dibebaskan. `monster_free` membebaskan
nama yang dimiliki monster di akhir, `"Big slime"`, jadi nama lama
hilang lebih awal: di `monster_rename`, yang menimpa `m->name` tanpa
membebaskannya.

**Solusi yang dikerjakan.**

```c
// Homework 32, problem 3 -- solution.
//
// 1. m is a pointer, so its members are reached with ->: m->hp.
// 2. malloc(sizeof m) took the size of the pointer, 8 bytes, for a
//    16-byte struct. sizeof *m is the size of what m points to.
// 3. monster_rename lost the old name. It frees the old string after
//    the copy succeeded, then stores the new one.
// 4. monster_free read m->name after free(m). The strings go first,
//    then the struct that holds their addresses.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct monster {
    char *name;         // owned by the monster
    int hp;
};

// Returns a new copy of text, or NULL. The caller must free it.
char *copy_string(const char *text) {
    size_t size = strlen(text) + 1;
    char *copy = malloc(size);
    if (copy != NULL) {
        memcpy(copy, text, size);
    }
    return copy;
}

// Returns a new monster, or NULL. The caller must free it with
// monster_free.
struct monster *monster_new(const char *name, int hp) {
    struct monster *m = malloc(sizeof *m);
    if (m == NULL) {
        return NULL;
    }
    m->name = copy_string(name);
    if (m->name == NULL) {
        free(m);
        return NULL;
    }
    m->hp = hp;
    return m;
}

void monster_print(const struct monster *m) {
    printf("%s: %d HP\n", m->name, m->hp);
}

// Replaces the name with a copy of new_name. Returns false, and keeps
// the old name, when there is not enough memory.
bool monster_rename(struct monster *m, const char *new_name) {
    char *copy = copy_string(new_name);
    if (copy == NULL) {
        return false;
    }
    free(m->name);
    m->name = copy;
    return true;
}

// Takes damage away from the hit points, but not below 0.
void monster_hit(struct monster *m, int damage) {
    m->hp -= damage;
    if (m->hp < 0) {
        m->hp = 0;
    }
}

void monster_free(struct monster *m) {
    free(m->name);
    free(m);
}

int main(void) {
    struct monster *slime = monster_new("Slime", 12);
    if (slime == NULL) {
        puts("Not enough memory.");
        return 1;
    }

    monster_print(slime);
    monster_hit(slime, 7);
    monster_print(slime);
    if (!monster_rename(slime, "Big slime")) {
        puts("Not enough memory.");
    }
    monster_print(slime);
    monster_hit(slime, 7);
    monster_print(slime);

    monster_free(slime);
    return 0;
}
```

    Slime: 12 HP
    Slime: 5 HP
    Big slime: 5 HP
    Big slime: 0 HP

tanpa laporan. Empat perbaikannya:

1. **`m->hp`** di `monster_print`: `m` adalah pointer.
2. **`malloc(sizeof *m)`**: ukuran struct-nya, 16 byte, bukan ukuran
   pointer.
3. **`free(m->name);` di `monster_rename`**, sesudah penyalinannya
   berhasil dan sebelum pointer baru disimpan.
4. **`monster_free` membebaskan nama dulu**, baru struct-nya.

**Kesalahan umum.**

- Hanya memperbaiki yang dilaporkan GCC. Leak-nya tidak punya warning;
  hanya jalan dengan ASan yang menunjukkannya.
- Membebaskan nama lama sebelum menyalin yang baru di
  `monster_rename`. Kalau penyalinannya gagal, nama monster menunjuk ke
  blok yang sudah dibebaskan.
- `malloc(sizeof(struct monster *))`. Ditulis lengkap pun, itu
  kesalahan yang sama: ukuran sebuah pointer.

## Soal 4 — Nama terurut

**Soal.** Daftar string yang bisa membesar, dengan pemilik untuk setiap
string.

**Cara berpikir.** `struct string_list` adalah `struct int_list`
dengan elemen `char *`: `char **items`, dan satu elemen berukuran
`sizeof *bigger`, ukuran sebuah pointer. Buffer `fgets` dipakai ulang
untuk setiap baris, jadi daftarnya harus menyimpan salinan, yang
membuat daftar itu pemilik setiap string di dalamnya.
`string_list_free` membebaskan setiap string lalu array-nya, seperti
tantangan di Bab 29.

**Solusi yang dikerjakan.**

```c
// Homework 32, problem 4 -- solution.
//
// struct string_list is int_list with char * elements: one element is
// sizeof *list->items, the size of a pointer. string_list_append stores
// a copy of the text, so the list owns every string in it and the
// fgets buffer can be reused. string_list_free frees the strings, then
// the array of their addresses. qsort sorts the pointers, as in
// Chapter 28.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct string_list {
    char **items;
    size_t count;
    size_t capacity;
};

// Returns a new copy of text, or NULL. The caller must free it.
char *copy_string(const char *text) {
    size_t size = strlen(text) + 1;
    char *copy = malloc(size);
    if (copy != NULL) {
        memcpy(copy, text, size);
    }
    return copy;
}

void string_list_init(struct string_list *list) {
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}

// Adds a copy of text at the end. Returns false, and changes nothing,
// when there is not enough memory.
bool string_list_append(struct string_list *list, const char *text) {
    if (list->count == list->capacity) {
        size_t new_capacity = 4;
        if (list->capacity > 0) {
            new_capacity = list->capacity * 2;
        }
        char **bigger = realloc(list->items, new_capacity * sizeof *bigger);
        if (bigger == NULL) {
            return false;
        }
        list->items = bigger;
        list->capacity = new_capacity;
    }
    char *copy = copy_string(text);
    if (copy == NULL) {
        return false;
    }
    list->items[list->count] = copy;
    list->count++;
    return true;
}

// Frees every string, then the array, and makes the list empty again.
void string_list_free(struct string_list *list) {
    for (size_t i = 0; i < list->count; i++) {
        free(list->items[i]);
    }
    free(list->items);
    string_list_init(list);
}

int compare_strings(const void *a, const void *b) {
    const char *const *left = a;
    const char *const *right = b;
    return strcmp(*left, *right);
}

int main(void) {
    struct string_list names;
    string_list_init(&names);
    char line[50] = "";

    while (fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        if (line[0] == '\0') {
            continue;
        }
        if (!string_list_append(&names, line)) {
            puts("Not enough memory.");
            break;
        }
    }

    qsort(names.items, names.count, sizeof(names.items[0]), compare_strings);
    for (size_t i = 0; i < names.count; i++) {
        printf("%zu. %s\n", i + 1, names.items[i]);
    }
    printf("%zu names, capacity %zu\n", names.count, names.capacity);

    string_list_free(&names);
    return 0;
}
```

Dengan input `Mei`, `Budi`, satu baris kosong, `Keiko`, `Ana`, `Rina`:

    1. Ana
    2. Budi
    3. Keiko
    4. Mei
    5. Rina
    5 names, capacity 8

`qsort` mendapat `names.items`, array of pointer, dan memindahkan
pointer; string-nya tetap di tempatnya. Fungsi pembandingnya menerima
alamat sebuah elemen, pointer ke `char *`, jadi tipenya
`const char *const *` seperti di Bab 28. `names` adalah struct di
`main`, jadi member-nya `names.items` dan `names.count`, dengan `.`; di
dalam fungsi-fungsinya mereka `list->items`, dengan `->`.

Di `string_list_append`, array-nya membesar sebelum salinannya dibuat.
Kalau penyalinannya lalu gagal, array-nya lebih besar tapi tidak ada
yang lain berubah, jadi "tidak mengubah apa-apa" tetap berlaku untuk
isinya.

**Kesalahan umum.**

- `list->items[list->count] = (char *) text;` tanpa salinan. Setiap
  elemen menunjuk ke `line`, dan semua nama tercetak sebagai yang
  terakhir.
- `free(list->items);` saja di `string_list_free`. Setiap nama bocor.
- `sizeof **bigger` sebagai ukuran elemen. Itu ukuran satu `char`, 1
  byte, dan array-nya 8 kali terlalu kecil.

## Tantangan — Menghitung kata

**Soal.** Hitung kata dengan array of struct yang bisa membesar, lalu
urutkan dengan `qsort`.

**Cara berpikir.** Proyek 5 butuh dua array paralel dan melakukan
pembesaran di `main`, karena fungsi akan butuh `char ***` untuk
mengubah `words`. Dengan struct, daftarnya satu nilai:
`struct word_list` berisi pointer ke array `struct word_count`,
ditambah count dan kapasitas. `word_list_add` mendapat pointer ke
daftarnya dan bisa membesarkannya.

Aturan kepemilikan menentukan bentuk `word_list_add`. Kata-nya datang
dari `lower_copy`, sebuah blok baru. Kalau kata itu sudah ada di
daftar, salinannya tidak dibutuhkan dan dibebaskan. Kalau baru,
daftarnya menyimpannya. Bagaimanapun, pemanggil menyerahkan kata-nya
dan tidak pernah membebaskannya sendiri, jadi fungsinya juga
membebaskannya saat gagal.

**Solusi yang dikerjakan.**

```c
// Homework 32, challenge -- solution.
//
// One struct word_count per different word, in one growable array
// inside struct word_list. word_list_add receives a pointer to the
// list, so it can grow the array itself; no char *** is needed. The
// list owns every word: word_list_add stores the copy it is given only
// for a new word, and frees it otherwise. qsort sorts the structs, so a
// word and its count always move together.

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct word_count {
    char *word;         // owned by the list
    int count;
};

struct word_list {
    struct word_count *entries;
    size_t count;
    size_t capacity;
};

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

// Returns a new lower-case copy of the length characters at start, or
// NULL. The caller must free it.
char *lower_copy(const char *start, size_t length) {
    char *word = malloc(length + 1);
    if (word == NULL) {
        return NULL;
    }
    for (size_t i = 0; i < length; i++) {
        word[i] = (char) tolower(start[i]);
    }
    word[length] = '\0';
    return word;
}

void word_list_init(struct word_list *list) {
    list->entries = NULL;
    list->count = 0;
    list->capacity = 0;
}

// Counts word. If it is already in the list, its count goes up and word
// is freed; otherwise the list takes word over with count 1. Returns
// false when there is not enough memory; word is freed then too.
bool word_list_add(struct word_list *list, char *word) {
    for (size_t i = 0; i < list->count; i++) {
        if (strcmp(list->entries[i].word, word) == 0) {
            list->entries[i].count++;
            free(word);
            return true;
        }
    }

    if (list->count == list->capacity) {
        size_t new_capacity = 8;
        if (list->capacity > 0) {
            new_capacity = list->capacity * 2;
        }
        struct word_count *bigger = realloc(list->entries, new_capacity * sizeof *bigger);
        if (bigger == NULL) {
            free(word);
            return false;
        }
        list->entries = bigger;
        list->capacity = new_capacity;
    }
    list->entries[list->count].word = word;
    list->entries[list->count].count = 1;
    list->count++;
    return true;
}

// Frees every word, then the array, and makes the list empty again.
void word_list_free(struct word_list *list) {
    for (size_t i = 0; i < list->count; i++) {
        free(list->entries[i].word);
    }
    free(list->entries);
    word_list_init(list);
}

// Highest count first; equal counts in alphabetical order.
int compare_word_counts(const void *a, const void *b) {
    const struct word_count *left = a;
    const struct word_count *right = b;
    if (left->count > right->count) {
        return -1;
    }
    if (left->count < right->count) {
        return 1;
    }
    return strcmp(left->word, right->word);
}

int main(void) {
    struct word_list words;
    word_list_init(&words);

    while (true) {
        char *line = read_line();
        if (line == NULL) {
            break;
        }
        const char *p = line;
        while (*p != '\0') {
            bool is_letter = isalpha(*p);
            if (!is_letter) {
                p++;
                continue;
            }
            const char *start = p;
            while (isalpha(*p)) {
                p++;
            }
            char *word = lower_copy(start, (size_t) (p - start));
            if (word == NULL || !word_list_add(&words, word)) {
                puts("Not enough memory.");
                free(line);
                word_list_free(&words);
                return 1;
            }
        }
        free(line);
    }

    qsort(words.entries, words.count, sizeof(words.entries[0]), compare_word_counts);
    for (size_t i = 0; i < words.count; i++) {
        printf("%-8s %d\n", words.entries[i].word, words.entries[i].count);
    }
    printf("%zu different words\n", words.count);

    word_list_free(&words);
    return 0;
}
```

Dengan input dari starter:

    The cat and the dog.
    The dog saw a cat, and the cat ran!
    A bird? The END.
    the      5
    cat      3
    a        2
    and      2
    dog      2
    bird     1
    end      1
    ran      1
    saw      1
    9 different words

Tiga baris input ditampilkan seperti diketik, sebelum Ctrl+D. Kalau
di-compile dengan `-g -fsanitize=address`, jalannya selesai tanpa
laporan, juga untuk input kosong dan untuk baris tanpa huruf.

- **`list->entries[i].count++`**: `list->entries` adalah array-nya,
  `[i]` satu struct di dalamnya, `.count` member-nya. `->` untuk
  pointer ke daftar, `.` untuk struct di dalam array.
- **`realloc(list->entries, new_capacity * sizeof *bigger)`**: satu
  elemen adalah satu `struct word_count` utuh, 16 byte (sebuah pointer
  dan sebuah `int`, dengan padding).
- **`compare_word_counts`** memakai `->` pada
  `const struct word_count *`, tanpa menyalin.
- **`word_list_free`** membebaskan setiap kata, lalu array of
  struct-nya.

**Kesalahan umum.**

- Membebaskan kata di `main` sesudah `word_list_add`. Kalau kata itu
  baru, daftarnya sekarang menyimpan pointer yang sudah dibebaskan, dan
  `strcmp` berikutnya membacanya.
- Tidak membebaskan kata yang sudah ada di daftar. ASan melaporkan satu
  leak per kata yang berulang, seperti di proyek 5.
- `qsort(words.entries, words.count, sizeof(struct word_count *), ...)`.
  Elemennya struct, bukan pointer; `sizeof(words.entries[0])` adalah
  cara aman menuliskannya.

## Selesai?

Sekarang kamu bisa mencapai member struct lewat pointer dengan `->`,
menulis fungsi yang mengubah struct atau hanya membacanya lewat pointer
`const`, menaruh struct di heap, memberi struct memori heap miliknya
sendiri dan membebaskannya dengan urutan yang benar, dan menyimpan
daftar yang bisa membesar dalam satu struct. Bab berikutnya, **enum,
typedef dan union**, memberi tipe nama pendek, memberi nama untuk
sekumpulan konstanta, dan menunjukkan struct yang member-nya berbagi
memori.
