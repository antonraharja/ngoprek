# 34. Linked list — Solusi PR

File solusi `.c` ada di `exercises/34/homework/solutions/`. Setiap
jalan di bawah dibuat dengan `-g -fsanitize=address` dan berakhir tanpa
laporan kecuali ada laporan yang ditampilkan; bagian shadow bytes tidak
ditampilkan, dan alamat serta process ID berbeda di setiap kali jalan.

## Soal 1 — Panjang, jumlah dan terbesar

**Soal.** Tiga fungsi yang menelusuri list tanpa mengubahnya, dan satu
yang mencetak hasilnya.

**Cara berpikir.** Masing-masing adalah loop penelusuran dengan badan
yang berbeda: menghitung, menjumlahkan, membandingkan. Semuanya hanya
membaca, jadi parameternya `const struct node *`.

`list_largest` yang butuh pemikiran. Memulai nilai terbesar dari 0 akan
salah untuk list yang isinya negatif semua, jadi ia mulai dari nilai
pertama, yang berarti ia harus lebih dulu memeriksa bahwa nilai itu
ada. Dan list kosong sama sekali tidak punya nilai terbesar, jadi
fungsinya butuh dua jawaban: ada atau tidak, dan berapa nilainya. Itu
pola Bab 26: kembalikan `bool`, serahkan nilainya lewat
`int *largest`.

List test-nya berisi angka negatif, dan list kosong juga di-test.

**Solusi yang dikerjakan.**

```c
// Homework 34, problem 1 -- solution.
//
// All three functions only read the list, so they take a
// const struct node * and use the same for loop. list_largest cannot
// start from 0 (all values could be negative), so it starts from the
// first node's value, and it needs a way to say "empty": it returns
// false and hands the value back through a pointer.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

struct node {
    int value;
    struct node *next;
};

bool push_front(struct node **head, int value) {
    struct node *n = malloc(sizeof *n);
    if (n == NULL) {
        return false;
    }
    n->value = value;
    n->next = *head;
    *head = n;
    return true;
}

void free_list(struct node *head) {
    struct node *n = head;
    while (n != NULL) {
        struct node *next = n->next;
        free(n);
        n = next;
    }
}

size_t list_length(const struct node *head) {
    size_t length = 0;
    for (const struct node *n = head; n != NULL; n = n->next) {
        length++;
    }
    return length;
}

int list_sum(const struct node *head) {
    int sum = 0;
    for (const struct node *n = head; n != NULL; n = n->next) {
        sum += n->value;
    }
    return sum;
}

// Stores the largest value in *largest. Returns false for an empty list.
bool list_largest(const struct node *head, int *largest) {
    if (head == NULL) {
        return false;
    }
    *largest = head->value;
    for (const struct node *n = head->next; n != NULL; n = n->next) {
        if (n->value > *largest) {
            *largest = n->value;
        }
    }
    return true;
}

void print_stats(const struct node *head) {
    int largest = 0;
    printf("Length %zu, sum %d, ", list_length(head), list_sum(head));
    if (list_largest(head, &largest)) {
        printf("largest %d\n", largest);
    } else {
        printf("no largest\n");
    }
}

int main(void) {
    struct node *head = NULL;
    print_stats(head);

    const int values[5] = {-4, 12, 8, -20, 5};
    for (size_t i = 0; i < 5; i++) {
        if (!push_front(&head, values[i])) {
            puts("Not enough memory.");
            free_list(head);
            return 1;
        }
    }
    print_stats(head);

    free_list(head);
    return 0;
}
```

    Length 0, sum 0, no largest
    Length 5, sum 1, largest 12

**Kesalahan umum.**

- `int largest = 0;` sebagai nilai awal. Dengan `-4 -> -20`, jawabannya
  0, nilai yang tidak ada di list.
- Membaca `head->value` sebelum memeriksa `head != NULL`. Untuk list
  kosong itu membaca lewat `NULL` dan crash dengan
  `Segmentation fault`.
- Mengubah `head` di dalam fungsi untuk menelusuri
  (`head = head->next`). Itu berjalan, karena `head` adalah salinan,
  tapi `n` tersendiri membuat loop-nya sama di setiap fungsi.

## Soal 2 — List kata

**Soal.** List berisi salinan kata dengan urutan input, dibebaskan
seluruhnya di akhir.

**Cara berpikir.** Tiga keputusan:

- **Urutan.** Urutan input berarti menambah di akhir, jadi list-nya
  punya head dan tail, seperti di `exercises/34/03-append.c`.
- **Kepemilikan.** `line` ditimpa oleh `fgets` berikutnya, jadi node
  tidak boleh menunjuk ke dalamnya. Setiap node mendapat salinan
  sendiri dari `copy_string` dan memilikinya, seperti member
  `char *name` di Bab 32.
- **Dua blok per node.** `word_list_append` membuat node-nya, lalu
  salinannya. Kalau salinannya gagal, node-nya harus dibebaskan sebelum
  mengembalikan `false`, kalau tidak ia bocor. Hanya node dengan kedua
  bloknya yang disambung ke list.

Pembebasan berjalan dengan urutan terbalik dari pembangunan: simpan
`next`, bebaskan kata-nya, bebaskan node-nya.

**Solusi yang dikerjakan.**

```c
// Homework 34, problem 2 -- solution.
//
// Each node owns a copy of its word, made with copy_string, because line
// is reused for the next word. A node is only linked in when both of its
// blocks exist; if the copy fails, the node is freed before returning.
// Freeing goes in the opposite order of building: first the word inside
// a node, then the node, and next is saved before either.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct word_node {
    char *word;
    struct word_node *next;
};

struct word_list {
    struct word_node *head;
    struct word_node *tail;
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

// Adds a copy of word at the end. Returns false, and changes nothing,
// when there is not enough memory.
bool word_list_append(struct word_list *list, const char *word) {
    struct word_node *n = malloc(sizeof *n);
    if (n == NULL) {
        return false;
    }
    n->word = copy_string(word);
    if (n->word == NULL) {
        free(n);
        return false;
    }
    n->next = NULL;

    if (list->tail == NULL) {
        list->head = n;
    } else {
        list->tail->next = n;
    }
    list->tail = n;
    return true;
}

void word_list_free(struct word_list *list) {
    struct word_node *n = list->head;
    while (n != NULL) {
        struct word_node *next = n->next;
        free(n->word);
        free(n);
        n = next;
    }
    list->head = NULL;
    list->tail = NULL;
}

int main(void) {
    struct word_list words = {.head = NULL, .tail = NULL};
    char line[50] = "";

    while (fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        if (line[0] == '\0') {
            continue;
        }
        if (!word_list_append(&words, line)) {
            puts("Not enough memory.");
            word_list_free(&words);
            return 1;
        }
    }

    size_t number = 1;
    for (const struct word_node *n = words.head; n != NULL; n = n->next) {
        printf("%zu. %s\n", number, n->word);
        number++;
    }

    word_list_free(&words);
    return 0;
}
```

```bash
printf 'apple\nbanana\n\ncherry tree\n' | ./word-list
```

Output:

    1. apple
    2. banana
    3. cherry tree

**Kesalahan umum.**

- `n->word = line;` alih-alih salinan. Setiap node lalu menunjuk ke
  buffer yang sama, dan semua kata tercetak sebagai baris terakhir yang
  dibaca.
- Membebaskan node sebelum kata-nya: `free(n); free(n->word);` membaca
  node yang sudah dibebaskan, sebuah `heap-use-after-free`.
- Hanya membebaskan node-nya. LeakSanitizer melaporkan kata-katanya
  sebagai `Direct leak`, yang dialokasikan di `copy_string`.

## Soal 3 — Hapus setiap yang cocok

**Soal.** Hapus setiap node dengan nilai tertentu dan hitung jumlahnya.

**Cara berpikir.** Mulai dari `remove_value` dan ubah apa yang terjadi
sesudah ada yang cocok: alih-alih berhenti, lanjutkan dengan node
sesudah node yang dihapus. Dua detail mengikutinya:

- **Simpan `next` lebih dulu.** Sesudah `free(cur)`, `cur->next` sudah
  hilang, jadi loop mengambil `next = cur->next` di awal setiap putaran
  dan maju dengan `cur = next`.
- **`prev` hanya maju kalau `cur` tetap ada.** Sesudah penghapusan,
  node sebelum celahnya tetap `prev`; node yang sekarang mengikutinya
  belum diperiksa. Kalau `prev` pindah ke node yang dihapus, sambungan
  berikutnya akan dibuat dari node yang sudah dibebaskan.

Kasus node pertama tetap sama: `prev == NULL` berarti head-nya pindah.
Kalau beberapa node di depan cocok, head pindah beberapa kali, dan
`prev` tetap `NULL` sepanjang waktu.

**Solusi yang dikerjakan.**

```c
// Homework 34, problem 3 -- solution.
//
// The walk is the one from remove_value, but it does not stop at the
// first match. After a removal, prev stays where it is: the node after
// it is now the one that came after cur, and it has not been checked
// yet. Only when cur is kept does prev move forward.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

struct node {
    int value;
    struct node *next;
};

bool push_front(struct node **head, int value) {
    struct node *n = malloc(sizeof *n);
    if (n == NULL) {
        return false;
    }
    n->value = value;
    n->next = *head;
    *head = n;
    return true;
}

void print_list(const struct node *head) {
    for (const struct node *n = head; n != NULL; n = n->next) {
        printf("%d -> ", n->value);
    }
    printf("NULL\n");
}

void free_list(struct node *head) {
    struct node *n = head;
    while (n != NULL) {
        struct node *next = n->next;
        free(n);
        n = next;
    }
}

// Removes and frees every node that holds value. Returns how many.
size_t remove_all(struct node **head, int value) {
    size_t removed = 0;
    struct node *prev = NULL;
    struct node *cur = *head;

    while (cur != NULL) {
        struct node *next = cur->next;
        if (cur->value == value) {
            if (prev == NULL) {
                *head = next;
            } else {
                prev->next = next;
            }
            free(cur);
            removed++;
        } else {
            prev = cur;
        }
        cur = next;
    }
    return removed;
}

// Builds a list with the count values in that order.
bool build(struct node **head, const int *values, size_t count) {
    for (size_t i = count; i > 0; i--) {
        if (!push_front(head, values[i - 1])) {
            return false;
        }
    }
    return true;
}

int main(void) {
    const int first[7] = {7, 7, 3, 7, 7, 5, 7};
    const int second[2] = {7, 7};
    struct node *a = NULL;
    struct node *b = NULL;

    if (!build(&a, first, 7) || !build(&b, second, 2)) {
        puts("Not enough memory.");
        free_list(a);
        free_list(b);
        return 1;
    }

    print_list(a);
    size_t removed = remove_all(&a, 7);
    printf("Removed %zu: ", removed);
    print_list(a);

    print_list(b);
    removed = remove_all(&b, 7);
    printf("Removed %zu: ", removed);
    print_list(b);

    removed = remove_all(&b, 7);
    printf("Removed %zu: ", removed);
    print_list(b);

    free_list(a);
    free_list(b);
    return 0;
}
```

    7 -> 7 -> 3 -> 7 -> 7 -> 5 -> 7 -> NULL
    Removed 5: 3 -> 5 -> NULL
    7 -> 7 -> NULL
    Removed 2: NULL
    Removed 0: NULL

List pertama punya yang cocok di depan, bersebelahan, dan di akhir.
List kedua hanya berisi yang cocok, dan pemanggilan ketiga menghapus
dari list kosong.

**Kesalahan umum.**

- Memanggil `remove_value` dalam loop sampai mengembalikan `false`. Itu
  berjalan, tapi setiap pemanggilan menelusuri dari head lagi: untuk
  list panjang dengan banyak yang cocok, jumlah langkahnya tumbuh
  sebanding kuadrat panjangnya.
- `prev = cur;` sesudah setiap putaran, juga sesudah penghapusan. Maka
  `prev` adalah node yang sudah dibebaskan, dan penghapusan berikutnya
  menulis `prev->next` ke dalamnya. AddressSanitizer melaporkan WRITE
  `heap-use-after-free`.

## Soal 4 — Perbaiki list-nya

**Soal.** Tiga bug memori, ditemukan oleh compiler dan oleh
AddressSanitizer, satu per satu.

**Cara berpikir.** Compile dulu, dan baca warning-nya:

    exercises/34/homework/04-fix-list.c: In function 'push_front':
    exercises/34/homework/04-fix-list.c:29:22: warning: allocation of insufficient size '8' for type 'struct node' with size '16' [-Walloc-size]
       29 |     struct node *n = malloc(sizeof n);
          |                      ^~~~~~

**Bug 1, push_front.** `sizeof n` adalah ukuran `n`, sebuah pointer: 8
byte. Sebuah node 16 byte. `*`-nya hilang: `malloc(sizeof *n)`. Tanpa
perbaikan ini, `n->next = *head;` menulis melewati blok 8 byte; di
bawah AddressSanitizer itu `heap-buffer-overflow`, `WRITE of size 8`,
`0 bytes after 8-byte region`. Tanpa ASan program crash dengan
`Segmentation fault`. GCC 14 ke atas memberi warning untuk ini; versi
sebelumnya tidak, itulah sebabnya `sizeof *n` dijadikan kebiasaan.

Dengan perbaikan pertama, jalannya sampai ke penghapusan:

    5 -> 10 -> 15 -> 20 -> 25 -> 30 -> NULL
    Popped 5
    Popped 10
    15 -> 20 -> 25 -> 30 -> NULL
    =================================================================
    ==265789==ERROR: AddressSanitizer: heap-use-after-free on address 0x7807821e0070 at pc 0x6300fac47592 bp 0x7ffd3f5ffb00 sp 0x7ffd3f5ffaf0
    READ of size 4 at 0x7807821e0070 thread T0
        #0 0x6300fac47591 in remove_value exercises/34/homework/04-fix-list.c:55
        #1 0x6300fac479ab in main exercises/34/homework/04-fix-list.c:106
        #2 0x7be782e2a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #3 0x7be782e2a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #4 0x6300fac47224 in _start (/home/budi/c-work/fix-list+0x1224) (BuildId: 6b9db48fc0b5c9045f2fec24092f9baf5626a537)

    0x7807821e0070 is located 0 bytes inside of 16-byte region [0x7807821e0070,0x7807821e0080)
    freed by thread T0 here:
        #0 0x7be78332a3ff in free ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:51
        #1 0x6300fac47617 in remove_value exercises/34/homework/04-fix-list.c:66
        #2 0x6300fac4799a in main exercises/34/homework/04-fix-list.c:105
        #3 0x7be782e2a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x7be782e2a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x6300fac47224 in _start (/home/budi/c-work/fix-list+0x1224) (BuildId: 6b9db48fc0b5c9045f2fec24092f9baf5626a537)

    previously allocated by thread T0 here:
        #0 0x7be78332b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x6300fac47305 in push_front exercises/34/homework/04-fix-list.c:28
        #2 0x6300fac47821 in main exercises/34/homework/04-fix-list.c:89
        #3 0x7be782e2a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x7be782e2a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x6300fac47224 in _start (/home/budi/c-work/fix-list+0x1224) (BuildId: 6b9db48fc0b5c9045f2fec24092f9baf5626a537)

    SUMMARY: AddressSanitizer: heap-use-after-free exercises/34/homework/04-fix-list.c:55 in remove_value
    ...
    ==265789==ABORTING

**Bug 2, remove_value.** Baca ketiga tempatnya: node-nya dibebaskan
oleh `remove_value` di baris 66, dipanggil dari `main` di baris 105,
penghapusan 15. Lalu `remove_value` membacanya di baris 55,
`cur->value` di penelusuran, dipanggil dari baris 106, penghapusan 25.
15 adalah node pertama, jadi `prev` bernilai `NULL`, dan starter hanya
menyambung ulang kalau `prev` bukan `NULL`. `head` tetap menunjuk ke
node yang sudah dibebaskan, dan penelusuran kedua mulai dari sana.
Perbaikannya adalah kasus node pertama dari bab ini:
`if (prev == NULL) { *head = cur->next; } else { ... }`.

Dengan perbaikan kedua (dua baris lebih panjang, jadi `main` turun dua
baris), output-nya lengkap, dan pemeriksaan leak berjalan di akhir:

    =================================================================
    ==265800==ERROR: LeakSanitizer: detected memory leaks

    Direct leak of 16 byte(s) in 1 object(s) allocated from:
        #0 0x78786152b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x5f1bd50a4305 in push_front exercises/34/homework/04-fix-list.c:28
        #2 0x5f1bd50a487b in main exercises/34/homework/04-fix-list.c:91
        #3 0x78786102a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x78786102a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x5f1bd50a4224 in _start (/home/budi/c-work/fix-list+0x1224) (BuildId: b38f0fcebf6395d456004a6c57d919abc81e485a)

    Indirect leak of 16 byte(s) in 1 object(s) allocated from:
        #0 0x78786152b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x5f1bd50a4305 in push_front exercises/34/homework/04-fix-list.c:28
        #2 0x5f1bd50a487b in main exercises/34/homework/04-fix-list.c:91
        #3 0x78786102a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x78786102a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x5f1bd50a4224 in _start (/home/budi/c-work/fix-list+0x1224) (BuildId: b38f0fcebf6395d456004a6c57d919abc81e485a)

    SUMMARY: AddressSanitizer: 32 byte(s) leaked in 2 allocation(s).

**Bug 3, pop_front.** Dua node bocor, keduanya dibuat oleh
`push_front`. Dua node adalah jumlah yang di-pop: `pop_front` melepas
node pertama dari list dan tidak pernah membebaskannya. Node 5 masih
menunjuk ke node 10, jadi node 5 adalah direct leak dan node 10 yang
indirect (Bab 30). Perbaikannya `free(first);` sesudah nilai dan
`next`-nya dibaca.

**Solusi yang dikerjakan.**

```c
// Homework 34, problem 4 -- solution.
//
// Three fixes, in the order the tools found them:
// 1. push_front: malloc(sizeof n) is the size of a pointer, 8 bytes, not
//    of a node, 16. GCC warned (-Walloc-size). Now malloc(sizeof *n).
// 2. remove_value: when the value is in the first node, prev is NULL and
//    nothing pointed head past the freed node. AddressSanitizer reported
//    a heap-use-after-free at the next walk. Now *head = cur->next.
// 3. pop_front: the node was unlinked but never freed. LeakSanitizer
//    reported it at the end. Now free(first), after its value and next
//    have been read.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

struct node {
    int value;
    struct node *next;
};

bool push_front(struct node **head, int value) {
    struct node *n = malloc(sizeof *n);
    if (n == NULL) {
        return false;
    }
    n->value = value;
    n->next = *head;
    *head = n;
    return true;
}

// Takes the first node off the list and stores its value in *value.
// Returns false for an empty list.
bool pop_front(struct node **head, int *value) {
    struct node *first = *head;
    if (first == NULL) {
        return false;
    }
    *value = first->value;
    *head = first->next;
    free(first);
    return true;
}

// Removes and frees the first node that holds value. Returns false if
// there is none.
bool remove_value(struct node **head, int value) {
    struct node *prev = NULL;
    struct node *cur = *head;
    while (cur != NULL && cur->value != value) {
        prev = cur;
        cur = cur->next;
    }

    if (cur == NULL) {
        return false;
    }
    if (prev == NULL) {
        *head = cur->next;
    } else {
        prev->next = cur->next;
    }
    free(cur);
    return true;
}

void print_list(const struct node *head) {
    for (const struct node *n = head; n != NULL; n = n->next) {
        printf("%d -> ", n->value);
    }
    printf("NULL\n");
}

void free_list(struct node *head) {
    struct node *n = head;
    while (n != NULL) {
        struct node *next = n->next;
        free(n);
        n = next;
    }
}

int main(void) {
    struct node *head = NULL;
    for (int value = 30; value > 0; value -= 5) {
        if (!push_front(&head, value)) {
            puts("Not enough memory.");
            free_list(head);
            return 1;
        }
    }
    print_list(head);

    int value = 0;
    for (int i = 0; i < 2; i++) {
        if (pop_front(&head, &value)) {
            printf("Popped %d\n", value);
        }
    }
    print_list(head);

    remove_value(&head, 15);
    remove_value(&head, 25);
    print_list(head);

    free_list(head);
    return 0;
}
```

    5 -> 10 -> 15 -> 20 -> 25 -> 30 -> NULL
    Popped 5
    Popped 10
    15 -> 20 -> 25 -> 30 -> NULL
    20 -> 30 -> NULL

**Kesalahan umum.**

- Mengabaikan warning karena programnya "hanya" punya warning. Itu bug
  pertama dari tiga.
- Di `pop_front`, membebaskan lebih dulu: `free(first);
  *head = first->next;` membaca node yang sudah dibebaskan. Baca semua
  yang kamu butuhkan dari sebuah node, lalu bebaskan.
- Memperbaiki use after free dengan menghapus `free(cur);` di
  `remove_value`. Laporannya hilang dan leak menggantikannya.

## Tantangan — Antrean

**Soal.** Antrean sebagai list dengan head, tail dan count, di mana
menambah maupun mengambil tidak menelusuri list.

**Cara berpikir.** Antrean menambah di satu ujung dan mengambil dari
ujung lain. Ujung yang mana? Menambah di tail satu langkah
(`list_append` dari bab ini). Mengambil dari head juga satu langkah
(node pertama dan `head = first->next`). Mengambil dari tail butuh node
sebelum tail, dan mencarinya berarti menelusuri. Jadi: enqueue di tail,
dequeue di head.

Tail harus tetap benar di setiap kasus:

- **enqueue ke antrean kosong**: node baru menjadi head dan tail.
- **dequeue node terakhir**: head menjadi `NULL`, dan tail juga harus
  menjadi `NULL`. Kalau tidak, tail menunjuk ke node yang sudah
  dibebaskan, dan `enqueue` berikutnya menulis `tail->next` ke
  dalamnya.

Input di soal men-test itu: sesudah `Queue is empty.`, 7 masuk ke
antrean kosong.

**Solusi yang dikerjakan.**

```c
// Homework 34, challenge -- solution.
//
// A queue adds at one end and takes from the other: enqueue at the tail,
// dequeue at the head, both without a walk. The one easy-to-miss step is
// in dequeue: when the last node leaves, head becomes NULL, and tail must
// become NULL too. Otherwise tail still points to the freed node, and the
// next enqueue writes into it (a heap-use-after-free under ASan).

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node {
    int value;
    struct node *next;
};

struct queue {
    struct node *head;
    struct node *tail;
    size_t count;
};

// Adds value at the back. Returns false, and changes nothing, when there
// is not enough memory.
bool enqueue(struct queue *q, int value) {
    struct node *n = malloc(sizeof *n);
    if (n == NULL) {
        return false;
    }
    n->value = value;
    n->next = NULL;

    if (q->tail == NULL) {
        q->head = n;
    } else {
        q->tail->next = n;
    }
    q->tail = n;
    q->count++;
    return true;
}

// Takes the value at the front and stores it in *value. Returns false
// when the queue is empty.
bool dequeue(struct queue *q, int *value) {
    struct node *first = q->head;
    if (first == NULL) {
        return false;
    }
    *value = first->value;
    q->head = first->next;
    if (q->head == NULL) {
        q->tail = NULL;
    }
    free(first);
    q->count--;
    return true;
}

void queue_free(struct queue *q) {
    struct node *n = q->head;
    while (n != NULL) {
        struct node *next = n->next;
        free(n);
        n = next;
    }
    q->head = NULL;
    q->tail = NULL;
    q->count = 0;
}

int main(void) {
    struct queue waiting = {.head = NULL, .tail = NULL, .count = 0};
    char line[50] = "";
    int value = 0;

    while (fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        if (strcmp(line, "next") == 0) {
            if (dequeue(&waiting, &value)) {
                printf("Serving %d\n", value);
            } else {
                puts("Queue is empty.");
            }
        } else if (sscanf(line, "%d", &value) == 1) {
            if (!enqueue(&waiting, value)) {
                puts("Not enough memory.");
                queue_free(&waiting);
                return 1;
            }
        }
    }

    printf("Left in queue (%zu):", waiting.count);
    for (const struct node *n = waiting.head; n != NULL; n = n->next) {
        printf(" %d", n->value);
    }
    printf("\n");

    queue_free(&waiting);
    return 0;
}
```

```bash
printf '5\n9\nnext\n2\nnext\nnext\nnext\n7\n4\nnext\n8\n' | ./queue
```

Output:

    Serving 5
    Serving 9
    Serving 2
    Queue is empty.
    Serving 7
    Left in queue (2): 4 8

Tanpa baris `q->tail = NULL;`, jalannya berhenti di `7` dengan laporan
yang diawali:

    ==266185==ERROR: AddressSanitizer: heap-use-after-free on address 0x75993bde0058 at pc 0x64661a33e512 bp 0x7ffc6acde450 sp 0x7ffc6acde440
    WRITE of size 8 at 0x75993bde0058 thread T0
        #0 0x64661a33e511 in enqueue exercises/34/homework/05-queue.c:38

`WRITE of size 8` di `enqueue`: `q->tail->next = n;` ke dalam node yang
dibebaskan `dequeue`.

**Kesalahan umum.**

- Enqueue di head dan dequeue di tail. Itu tetap antrean, tapi setiap
  dequeue menelusuri list untuk mencari node sebelum tail.
- Lupa `count` di salah satu fungsi. Jumlah yang dicetak di akhir lalu
  tidak cocok dengan nilai-nilai yang dicetak sesudahnya.
- Membebaskan node yang tersisa tapi tidak mengatur ulang `head`,
  `tail` dan `count` di `queue_free`. Di sini itu berjalan, karena
  antreannya tidak dipakai lagi, tapi antrean yang dibebaskan lalu
  dipakai lagi akan menunjuk ke node yang sudah dibebaskan.

## Selesai?

Sekarang kamu bisa membangun linked list di heap, menelusurinya,
menambah di depan, di akhir dan secara berurutan, mencari dan menghapus
node dengan semua kasus tepinya, membebaskannya tanpa use after free,
dan memilih antara list dan array yang bisa membesar. Bab berikutnya,
[Merancang modul kecil](35-designing-a-module.html), menaruh struktur
data seperti ini di balik sebuah header, sehingga sisa program hanya
memakainya lewat fungsi-fungsinya.
