# 35. Merancang modul kecil — Solusi PR

Folder solusinya ada di `exercises/35/homework/solutions/`. Setiap
jalan di bawah dibuat dengan `-g -fsanitize=address` dan berakhir tanpa
laporan kecuali ada laporan yang ditampilkan; alamat dan process ID
berbeda di setiap kali jalan.

## Soal 1 — Kurung

**Soal.** Periksa tanda kurung setiap baris dengan modul stack, hanya
lewat header-nya.

**Cara berpikir.** Kurung tutup harus cocok dengan kurung buka
**terakhir** yang masih terbuka. "Terakhir" persis adalah puncak
stack. Jadi:

1. Kurung buka: push. Sebuah `char` muat di `int`.
2. Kurung tutup: pop. Kalau pop gagal, tidak ada yang terbuka:
   laporkan "has no opening bracket". Kalau nilai yang di-pop bukan
   kurung buka pasangan kurung tutup ini, laporkan "does not match".
3. Di akhir baris, nilai yang tersisa di stack tidak pernah ditutup.
   `stack_peek` memberi puncaknya, yaitu yang terakhir dibuka.

Karakter lain dilewati. Setiap baris mendapat stack baru, yang
dibebaskan sebelum setiap `return`; satu `return` awal tanpa
`stack_free` adalah kebocoran yang dilaporkan AddressSanitizer di akhir
jalannya program.

Kolomnya adalah indeks ditambah 1. Indeksnya `size_t`, jadi dicetak
dengan `%zu`.

**Solusi yang dikerjakan.** `stack.h` dan `stack.c` tidak berubah.

```c
// Homework 35, problem 1 -- solution.
//
// Every opening bracket is pushed. A closing bracket must match the most
// recent opening bracket that is still open, which is the top of the
// stack: pop it and compare. An empty stack at a closing bracket means
// there was no opening one; a stack that is not empty at the end of the
// line means a bracket was never closed, and the top is the last one
// opened. main.c uses only the functions in stack.h.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o brackets exercises/35/homework/solutions/01-brackets/main.c exercises/35/homework/solutions/01-brackets/stack.c
// Run:     ./brackets
// End the input with Ctrl+D on a new line.

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "stack.h"

// Returns the opening bracket that belongs to closer, or '\0' when
// closer is not a closing bracket.
static char opener_for(char closer) {
    switch (closer) {
    case ')':
        return '(';
    case ']':
        return '[';
    case '}':
        return '{';
    default:
        break;
    }
    return '\0';
}

// Checks the brackets of line and prints the result. Returns false only
// when there is not enough memory.
static bool check_line(const char *line) {
    struct stack *open = stack_new();
    if (open == NULL) {
        return false;
    }

    for (size_t i = 0; line[i] != '\0'; i++) {
        char c = line[i];
        if (c == '(' || c == '[' || c == '{') {
            if (!stack_push(open, c)) {
                stack_free(open);
                return false;
            }
        } else if (opener_for(c) != '\0') {
            int top = 0;
            if (!stack_pop(open, &top)) {
                printf("%s: '%c' at column %zu has no opening bracket\n", line, c, i + 1);
                stack_free(open);
                return true;
            }
            if (top != opener_for(c)) {
                printf("%s: '%c' at column %zu does not match '%c'\n", line, c, i + 1, top);
                stack_free(open);
                return true;
            }
        }
    }

    int last = 0;
    if (stack_peek(open, &last)) {
        printf("%s: '%c' is not closed\n", line, last);
    } else {
        printf("%s: balanced\n", line);
    }
    stack_free(open);
    return true;
}

int main(void) {
    char line[50] = "";

    while (fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        if (!check_line(line)) {
            puts("Not enough memory.");
            return 1;
        }
    }
    return 0;
}
```

```bash
printf '(a[1] + b) * c\n{[}]\nf(x))\nif (a[i] {\n' | ./brackets
```

Output:

    (a[1] + b) * c: balanced
    {[}]: '}' at column 3 does not match '['
    f(x)): ')' at column 5 has no opening bracket
    if (a[i] {: '{' is not closed

`check_line` mengembalikan `bool` hanya untuk satu alasan: memori
habis. Baris dengan kurung yang tidak seimbang bukan kegagalan
fungsinya; itu hasil, dan hasil itu dicetak.

**Kesalahan umum.**

- Menghitung jumlah kurung alih-alih memakai stack. `{[}]` punya satu
  dari setiap pasangan, dan hitungan mengatakan semuanya baik. Hanya
  urutannya yang menunjukkan masalahnya.
- Lupa `stack_free` di `return` awal. Output-nya benar, dan
  LeakSanitizer melaporkan satu kebocoran per baris yang salah.
- Menjangkau ke dalam stack (`open->count`). Itu tidak bisa di-compile:
  struct-nya opaque. `stack_count` dan `stack_peek` adalah caranya.

## Soal 2 — Sembunyikan struct-nya

**Soal.** Ubah modul yang struct-nya publik menjadi modul yang
struct-nya opaque, tanpa mengubah output-nya.

**Cara berpikir.** Kerjakan dengan urutan yang diberikan soal, dan
biarkan compiler menemukan pekerjaannya. Begitu `account.h` hanya berisi
`struct account;`, setiap baris di `main.c` yang menyentuh member
menjadi error:

    exercises/35/homework/02-hide-account/main.c: In function 'main':
    exercises/35/homework/02-hide-account/main.c:45:8: error: invalid use of undefined type 'struct account'
       45 |     ana->balance += 500000;
          |        ^~
    exercises/35/homework/02-hide-account/main.c:46:53: error: invalid use of undefined type 'struct account'
       46 |     printf("%s deposits 500000: balance %lld\n", ana->owner, ana->balance);
          |                                                     ^~

Ada 24 error semuanya: daftar tempat yang harus diubah. Setiap jenis
akses menjadi sebuah fungsi:

| Yang dilakukan `main.c` | Fungsi |
|---|---|
| membaca `a->owner` | `account_owner(a)` |
| membaca `a->balance` | `account_balance(a)` |
| `a->balance += amount` sesudah memeriksa `amount > 0` | `account_deposit(a, amount)` |
| `a->balance -= amount` sesudah memeriksa saldonya | `account_withdraw(a, amount)` |

Pemeriksaannya ikut pindah bersama perubahannya. Sebelumnya, `main.c`
memeriksa `ana->balance >= 200000`, dan setiap program lain harus ingat
pemeriksaan yang sama. Sekarang `account_withdraw` yang menolak, dan
tidak ada pemanggil yang bisa membuat saldo negatif. Itulah inti
latihan ini.

Fungsi pembaca menerima `const struct account *`; kedua fungsi pengubah
mengembalikan `bool` dan tidak mengubah apa pun kalau gagal.
`account_owner` mengembalikan `const char *` ke dalam akun, dan
komentarnya mengatakan bahwa teks itu milik akun.

Dengan fungsi-fungsi ini, `main.c` mengulang pasangan `if` dan `printf`
yang sama. Dua fungsi pembantu `static` kecil, `deposit` dan
`withdraw`, masing-masing mencetak hasil satu pemanggilan.

**Solusi yang dikerjakan.** `account.h`:

```c
// Homework 35, problem 2 -- solution: the header. struct account is only
// declared here, so other files can hold a pointer to an account but
// cannot reach its members. Every change goes through a function, and
// the rule "never below 0" is kept in one place.

#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <stdbool.h>

struct account;

// Returns a new account with a copy of owner and a balance of 0, or
// NULL when there is not enough memory. The caller must free it with
// account_free.
struct account *account_new(const char *owner);

// Frees the account and its owner's name. Accepts NULL.
void account_free(struct account *a);

// Returns the owner's name. It belongs to the account: do not free it,
// and do not use it after account_free.
const char *account_owner(const struct account *a);

// Returns the balance in rupiah.
long long account_balance(const struct account *a);

// Adds amount to the balance. Returns false, and changes nothing, when
// amount is not above 0.
bool account_deposit(struct account *a, long long amount);

// Takes amount from the balance. Returns false, and changes nothing,
// when amount is not above 0 or is more than the balance.
bool account_withdraw(struct account *a, long long amount);

#endif
```

`account.c`:

```c
// Homework 35, problem 2 -- solution: the account module, now with the
// struct definition and the four new functions.

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "account.h"

struct account {
    char *owner;            // owned by the account
    long long balance;      // in rupiah, never below 0
};

// Returns a new copy of text, or NULL. The caller must free it.
static char *copy_string(const char *text) {
    size_t size = strlen(text) + 1;
    char *copy = malloc(size);
    if (copy != NULL) {
        memcpy(copy, text, size);
    }
    return copy;
}

struct account *account_new(const char *owner) {
    struct account *a = malloc(sizeof *a);
    if (a == NULL) {
        return NULL;
    }
    a->owner = copy_string(owner);
    if (a->owner == NULL) {
        free(a);
        return NULL;
    }
    a->balance = 0;
    return a;
}

void account_free(struct account *a) {
    if (a == NULL) {
        return;
    }
    free(a->owner);
    free(a);
}

const char *account_owner(const struct account *a) {
    return a->owner;
}

long long account_balance(const struct account *a) {
    return a->balance;
}

bool account_deposit(struct account *a, long long amount) {
    if (amount <= 0) {
        return false;
    }
    a->balance += amount;
    return true;
}

bool account_withdraw(struct account *a, long long amount) {
    if (amount <= 0 || amount > a->balance) {
        return false;
    }
    a->balance -= amount;
    return true;
}
```

`main.c`:

```c
// Homework 35, problem 2 -- solution: main.c uses only the functions in
// account.h. The checks moved into account_deposit and account_withdraw,
// so main.c only decides what to print.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o account exercises/35/homework/solutions/02-hide-account/main.c exercises/35/homework/solutions/02-hide-account/account.c
// Run:     ./account

#include <stdio.h>

#include "account.h"

// Deposits amount and prints the result.
static void deposit(struct account *a, long long amount) {
    if (account_deposit(a, amount)) {
        printf("%s deposits %lld: balance %lld\n",
               account_owner(a), amount, account_balance(a));
    } else {
        printf("%s cannot deposit %lld.\n", account_owner(a), amount);
    }
}

// Withdraws amount and prints the result.
static void withdraw(struct account *a, long long amount) {
    if (account_withdraw(a, amount)) {
        printf("%s withdraws %lld: balance %lld\n",
               account_owner(a), amount, account_balance(a));
    } else {
        printf("%s cannot withdraw %lld (balance %lld).\n",
               account_owner(a), amount, account_balance(a));
    }
}

int main(void) {
    struct account *ana = account_new("Ana");
    struct account *budi = account_new("Budi");
    if (ana == NULL || budi == NULL) {
        puts("Not enough memory.");
        account_free(ana);
        account_free(budi);
        return 1;
    }

    deposit(ana, 500000);
    deposit(budi, 120000);
    withdraw(ana, 200000);
    withdraw(budi, 150000);
    deposit(budi, -5000);

    printf("Total: %lld\n", account_balance(ana) + account_balance(budi));

    account_free(ana);
    account_free(budi);
    return 0;
}
```

Output-nya sama dengan sebelum perubahan.

**Kesalahan umum.**

- Membiarkan struct-nya di header dan menambahkan fungsi-fungsinya.
  Itu jalan, tapi `main.c` masih bisa menulis `ana->balance = -1;`.
  Struct-nya harus pindah.
- Lupa `#include <stdbool.h>` di `account.h`. Header-nya memakai
  `bool`, jadi ia meng-include apa yang dibutuhkannya (Bab 25).
- Menulis `account_withdraw` sehingga ia mengubah saldo dulu lalu
  memeriksanya. Kalau pemeriksaannya gagal, saldonya harus tetap
  seperti semula.
- `account_balance(struct account *a)` tanpa `const`. Di sini itu bisa
  di-compile, tapi pemanggil yang punya `const struct account *` tidak
  bisa memanggilnya.

## Soal 3 — Test antreannya

**Soal.** Tulis test yang belum ada untuk modul antrean, dan perbaiki
bug yang ditemukannya.

**Cara berpikir.** Dua test yang diberikan memeriksa jalur yang jelas:
push tiga, pop tiga, dan count sesudah push. Bug bersembunyi di tempat
yang tidak dilihat siapa pun, dan tiga test yang harus ditulis
masing-masing melihat satu tempat seperti itu:

- count sesudah pop, bukan hanya sesudah push;
- pop dari antrean kosong, termasuk antrean yang sebelumnya punya
  nilai;
- memakai antrean lagi sesudah dikosongkan.

Tulis dengan gaya Bab 35: satu fungsi untuk masing-masing, antrean baru
di setiap fungsi, dan antreannya dibebaskan di akhir.

**Menjalankannya.** Jalan-jalan di bawah adalah test dari solusi
terhadap `queue.c` milik starter. Test baru pertama langsung gagal:

    test-queue: exercises/35/homework/solutions/03-queue-test/test_queue.c:50: test_count_after_pop: Assertion `queue_count(q) == 2' failed.
    Aborted

`queue_count` sesudah satu pop masih 3. Di `queue_pop`, tidak ada yang
mengurangi count dengan 1: `q->count--;` tidak ada. Tambahkan sesudah
`free`. (Baris 50 ada di file solusi; di file-mu, nomornya tergantung
di mana kamu menulis test-nya.)

`test_pop_empty` lolos: `queue_pop` memeriksa `q->head == NULL`, dan
itu benar. Tetap simpan test-nya; ia menjaga kasus itu dari perubahan
di kemudian hari.

`test_reuse_after_empty` berhenti dengan laporan yang diawali:

    ==292411==ERROR: AddressSanitizer: heap-use-after-free on address 0x6fe0235e0118 at pc 0x646f6d67f6a9 bp 0x7ffde4ceae50 sp 0x7ffde4ceae40
    WRITE of size 8 at 0x6fe0235e0118 thread T0
        #0 0x646f6d67f6a8 in queue_push exercises/35/homework/solutions/03-queue-test/queue.c:55
        #1 0x646f6d67f11b in test_reuse_after_empty exercises/35/homework/solutions/03-queue-test/test_queue.c:83

    ...
    freed by thread T0 here:
        #0 0x73c02472a3ff in free ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:51
        #1 0x646f6d67f84b in queue_pop exercises/35/homework/solutions/03-queue-test/queue.c:69

Penulisan 8 byte, sebuah pointer, di `queue_push` pada
`q->tail->next = n;`, ke node yang sudah dibebaskan `queue_pop`. Ketika
node terakhir di-pop, `head` menjadi `NULL` tapi `tail` masih menunjuk
ke node yang sudah dibebaskan, jadi push berikutnya menulis ke node
itu. Ini bug dari Tantangan antrean di Bab 34. Perbaikannya: ketika
`head` menjadi `NULL`, jadikan `tail` `NULL` juga.

Kedua bug ini tidak muncul di program yang mengisi antrean sekali dan
mengosongkannya sekali, persis yang dilakukan test-test yang diberikan.
Keduanya ditemukan oleh test kasus tepi, yang kedua hanya dengan
AddressSanitizer: tanpa itu, penulisan ke memori yang sudah dibebaskan
bisa saja memberi nilai yang benar.

**Solusi yang dikerjakan.** `queue.h` tidak berubah. `queue_pop` di
`queue.c`:

```c
bool queue_pop(struct queue *q, int *value) {
    if (q->head == NULL) {
        return false;
    }
    struct node *first = q->head;
    *value = first->value;
    q->head = first->next;
    if (q->head == NULL) {
        q->tail = NULL;     // the queue is empty again
    }
    free(first);
    q->count--;
    return true;
}
```

Test-test-nya:

```c
// Homework 35, problem 3 -- solution: the tests.
//
// test_count_after_pop found the missing q->count-- in queue_pop with an
// assert. test_reuse_after_empty found the tail that still pointed to a
// freed node: AddressSanitizer reported a heap-use-after-free in
// queue_push. test_pop_empty passed at once; it stays, because it
// guards an edge case that a later change could break.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o test-queue exercises/35/homework/solutions/03-queue-test/test_queue.c exercises/35/homework/solutions/03-queue-test/queue.c
// Run:     ./test-queue

#include <assert.h>
#include <stdio.h>

#include "queue.h"

static void test_new_queue_is_empty(void) {
    struct queue *q = queue_new();
    assert(q != NULL);
    assert(queue_count(q) == 0);
    queue_free(q);
}

static void test_first_in_first_out(void) {
    struct queue *q = queue_new();
    assert(q != NULL);
    assert(queue_push(q, 10));
    assert(queue_push(q, 20));
    assert(queue_push(q, 30));
    assert(queue_count(q) == 3);

    int value = 0;
    assert(queue_pop(q, &value));
    assert(value == 10);
    assert(queue_pop(q, &value));
    assert(value == 20);
    assert(queue_pop(q, &value));
    assert(value == 30);
    queue_free(q);
}

static void test_count_after_pop(void) {
    struct queue *q = queue_new();
    assert(q != NULL);
    assert(queue_push(q, 1));
    assert(queue_push(q, 2));
    assert(queue_push(q, 3));

    int value = 0;
    assert(queue_pop(q, &value));
    assert(queue_count(q) == 2);
    assert(queue_pop(q, &value));
    assert(queue_pop(q, &value));
    assert(queue_count(q) == 0);
    queue_free(q);
}

static void test_pop_empty(void) {
    struct queue *q = queue_new();
    assert(q != NULL);

    int value = 99;
    assert(!queue_pop(q, &value));
    assert(value == 99);

    assert(queue_push(q, 5));
    assert(queue_pop(q, &value));
    assert(value == 5);
    assert(!queue_pop(q, &value));
    assert(value == 5);
    queue_free(q);
}

static void test_reuse_after_empty(void) {
    struct queue *q = queue_new();
    assert(q != NULL);
    assert(queue_push(q, 1));
    assert(queue_push(q, 2));

    int value = 0;
    assert(queue_pop(q, &value));
    assert(queue_pop(q, &value));

    assert(queue_push(q, 7));
    assert(queue_push(q, 8));
    assert(queue_pop(q, &value));
    assert(value == 7);
    assert(queue_pop(q, &value));
    assert(value == 8);
    assert(queue_count(q) == 0);
    queue_free(q);
}

int main(void) {
    test_new_queue_is_empty();
    test_first_in_first_out();
    test_count_after_pop();
    test_pop_empty();
    test_reuse_after_empty();
    puts("All queue tests passed.");
    return 0;
}
```

```bash
./test-queue
```

Output:

    All queue tests passed.

**Kesalahan umum.**

- Men-test pop dari antrean kosong hanya pada antrean baru. Antrean
  yang pernah berisi lalu dikosongkan adalah keadaan yang berbeda:
  `head`-nya sudah diubah oleh pop.
- Memperbaiki bug count lalu berhenti, karena tanpa test ketiga
  programnya sudah mencetak `All queue tests passed.`. Sekumpulan test
  hanya menemukan bug yang dicarinya.
- Menjalankan test tanpa `-fsanitize=address`. Use after free-nya bisa
  lolos tanpa ketahuan.

## Tantangan — Tally

**Soal.** Simpulkan interface dari kode yang memakainya, tulis
header-nya, lalu implementasikan.

**Cara berpikir.** Kumpulkan setiap pemakaian di `main.c` dan
`test_tally.c`, dan baca tipenya dari sana:

| Pemakaian | Artinya |
|---|---|
| `struct tally *votes = tally_new();` dan `votes == NULL` | constructor, mengembalikan `NULL` kalau gagal |
| `tally_free(votes);`, `tally_free(NULL);` | destructor, menerima `NULL` |
| `if (!tally_add(votes, line))` | mengembalikan `bool`; `line` adalah array `char`, jadi parameternya `const char *` |
| `printf("%zu", tally_get(votes, name))`, `tally_get(t, "Ana") == 0` | mengembalikan `size_t`, 0 untuk key yang tidak dikenal |
| `i < tally_size(votes)` | `size_t`, jumlah key yang berbeda |
| `const char *name = tally_key(votes, i);` | mengembalikan `const char *`, key dengan urutan pertama kali muncul |
| `tally_total(votes)` | `size_t`, semua penambahan |

Fungsi pembaca menerima `const struct tally *`. `test_keeps_a_copy`
mengubah buffer milik pemanggil sesudah penambahan dan mengharapkan key
lama tetap terhitung, jadi tally harus menyimpan salinan (Bab 32), dan
`tally_free` harus membebaskan setiap salinan.

Untuk implementasinya, sebuah kata dan hitungannya saling memiliki:
`struct entry { char *key; size_t count; }`, di array yang bisa
membesar, seperti di Bab 32. Mencari dari awal menjaga urutan pertama
kali muncul untuk `tally_key`. `total` bisa dihitung dengan menjumlahkan
semua hitungan, tapi member yang diperbarui `tally_add` lebih sederhana
dan tidak ada biayanya.

`tally_add` punya dua jalur. Untuk key yang sudah ada, tambah 1; tidak
ada yang bisa gagal. Untuk key baru, perbesar dulu kalau perlu, lalu
salin key-nya, dan baru sesudah itu ubah `size`: kalau penyalinan
gagal, tally-nya tidak berubah (kapasitas yang lebih besar bukan
perubahan yang terlihat).

**Solusi yang dikerjakan.** `tally.h`:

```c
// Homework 35, challenge -- solution: the header of the tally module. A
// tally counts how often each different key (a piece of text) was added.
// struct tally is defined in tally.c.

#ifndef TALLY_H
#define TALLY_H

#include <stdbool.h>
#include <stddef.h>

struct tally;

// Returns a new, empty tally, or NULL when there is not enough memory.
// The caller must free it with tally_free.
struct tally *tally_new(void);

// Frees the tally and its copies of the keys. Accepts NULL.
void tally_free(struct tally *t);

// Counts key once more. A new key is stored as a copy, so the caller may
// change or free its own text afterwards. Returns false, and changes
// nothing, when there is not enough memory.
bool tally_add(struct tally *t, const char *key);

// Returns how often key was added; 0 for a key never added. Keys are
// compared exactly, so "Ana" and "ana" are different keys.
size_t tally_get(const struct tally *t, const char *key);

// Returns the number of different keys.
size_t tally_size(const struct tally *t);

// Returns key number index, counting from 0 in the order the keys were
// first added; index must be below tally_size. The text belongs to the
// tally: do not free it, and do not use it after tally_free.
const char *tally_key(const struct tally *t, size_t index);

// Returns the number of tally_add calls that succeeded.
size_t tally_total(const struct tally *t);

#endif
```

`tally.c`:

```c
// Homework 35, challenge -- solution: the tally module. The entries are a
// growable array of structs (Chapter 32), searched from the start, so
// the keys stay in the order they were first added. Each entry owns a
// copy of its key, and tally_free frees the copies before the array.

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "tally.h"

struct entry {
    char *key;          // owned by the tally
    size_t count;
};

struct tally {
    struct entry *entries;
    size_t size;        // entries in use
    size_t capacity;
    size_t total;       // sum of all counts
};

// Returns a new copy of text, or NULL. The caller must free it.
static char *copy_string(const char *text) {
    size_t size = strlen(text) + 1;
    char *copy = malloc(size);
    if (copy != NULL) {
        memcpy(copy, text, size);
    }
    return copy;
}

// Returns the entry for key, or NULL when key was never added.
static struct entry *find_entry(const struct tally *t, const char *key) {
    for (size_t i = 0; i < t->size; i++) {
        if (strcmp(t->entries[i].key, key) == 0) {
            return &t->entries[i];
        }
    }
    return NULL;
}

// Makes room for one more entry: 4 at first, then twice as many.
// Returns false, and changes nothing, when there is not enough memory.
static bool grow(struct tally *t) {
    size_t new_capacity = 4;
    if (t->capacity > 0) {
        new_capacity = t->capacity * 2;
    }
    struct entry *bigger = realloc(t->entries, new_capacity * sizeof *bigger);
    if (bigger == NULL) {
        return false;
    }
    t->entries = bigger;
    t->capacity = new_capacity;
    return true;
}

struct tally *tally_new(void) {
    struct tally *t = malloc(sizeof *t);
    if (t == NULL) {
        return NULL;
    }
    t->entries = NULL;
    t->size = 0;
    t->capacity = 0;
    t->total = 0;
    return t;
}

void tally_free(struct tally *t) {
    if (t == NULL) {
        return;
    }
    for (size_t i = 0; i < t->size; i++) {
        free(t->entries[i].key);
    }
    free(t->entries);
    free(t);
}

bool tally_add(struct tally *t, const char *key) {
    struct entry *e = find_entry(t, key);
    if (e != NULL) {
        e->count++;
        t->total++;
        return true;
    }

    if (t->size == t->capacity) {
        if (!grow(t)) {
            return false;
        }
    }
    char *copy = copy_string(key);
    if (copy == NULL) {
        return false;
    }
    t->entries[t->size].key = copy;
    t->entries[t->size].count = 1;
    t->size++;
    t->total++;
    return true;
}

size_t tally_get(const struct tally *t, const char *key) {
    const struct entry *e = find_entry(t, key);
    if (e == NULL) {
        return 0;
    }
    return e->count;
}

size_t tally_size(const struct tally *t) {
    return t->size;
}

const char *tally_key(const struct tally *t, size_t index) {
    return t->entries[index].key;
}

size_t tally_total(const struct tally *t) {
    return t->total;
}
```

`find_entry` menerima `const struct tally *` dan mengembalikan
`struct entry *` yang dipakai `tally_add` untuk mengubah hitungan. Itu
bisa di-compile tanpa warning: `const` pada tally membuat member-nya
hanya-baca (`t->entries` tidak bisa diubah), tapi tidak entry-entry
yang ditunjuk `t->entries`. `const` tidak menembus pointer di dalam
member. Karena `find_entry` `static`, hal ini tetap di dalam modul.

```bash
printf 'Ana\nBudi\nAna\nKeiko\n\nBudi\nAna\n' | ./votes
```

Output:

    Ana      3
    Budi     2
    Keiko    1
    6 votes for 3 names

```bash
./test-tally
```

Output:

    All tally tests passed.

**Kesalahan umum.**

- Menyimpan pointer milik pemanggil alih-alih salinan. `main.c` memakai
  ulang `line` untuk setiap suara, jadi setiap key yang disimpan akan
  berubah bersama baris berikutnya yang dibaca. `test_keeps_a_copy`
  menangkapnya.
- `tally_free` yang membebaskan array-nya tapi tidak key-key-nya: satu
  kebocoran per key yang berbeda.
- `struct tally` dengan array tetap untuk 100 nama. Interface-nya tidak
  punya batas, jadi modulnya juga tidak boleh; dan `test_many_keys`
  menambahkan 100 key.
- Menaruh `struct entry` atau `struct tally` di header. Pemanggil tidak
  pernah membutuhkan keduanya.

## Selesai?

Sekarang kamu bisa merancang modul: menulis interface-nya dulu,
menyembunyikan struct di baliknya, memasangkan constructor dengan
destructor, melaporkan kegagalan dengan `bool` tanpa mengubah apa pun
ketika itu terjadi, menandai parameter yang hanya dibaca dengan
`const`, mendokumentasikan setiap fungsi, dan men-test modul itu
sendiri di bawah AddressSanitizer. Halaman berikutnya adalah proyek
[Inventaris](project-06-inventory.html), yang membangun modul yang
lebih besar dengan cara yang sama.
