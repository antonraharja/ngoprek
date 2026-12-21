# 34. Linked list

Daftar yang bisa membesar dari Bab 29 dan 32 menyimpan nilai-nilainya
dalam satu blok, berdampingan, dan `realloc` memindahkan seluruh blok
saat penuh. Menyisipkan di depan berarti menggeser setiap nilai satu
tempat ke atas. **Linked list** menyimpan setiap nilai di bloknya
sendiri, sebuah **node**, dan setiap node menunjuk ke node berikutnya.
Tidak ada yang pernah berpindah: menambah atau menghapus node hanya
mengubah satu atau dua pointer.

Bab 32 diakhiri dengan tipe node-nya:

```c
struct node {
    int value;
    struct node *next;
};
```

Bab ini membangun semua yang dibutuhkan sebuah list dari tipe itu:

1. Node di heap, dan push di depan.
2. Menelusuri list, dan membebaskannya.
3. Bug saat membebaskan, seperti yang dilaporkan AddressSanitizer.
4. Menambah di akhir dengan pointer tail.
5. Menyisipkan secara berurutan.
6. Mencari dan menghapus, dengan pointer ke node sebelumnya, dan hal
   yang sama dengan pointer ke sebuah link.
7. Kapan list lebih baik dari array yang bisa membesar, dan kapan
   tidak.

Contoh-contohnya ada di `exercises/34/`. Setiap fungsi di bab ini
di-test dengan AddressSanitizer (Bab 30); compile dengan
`-g -fsanitize=address` saat kamu mencobanya.

## Node dan head

`struct node` menyimpan satu nilai dan alamat node berikutnya. Struct
boleh berisi pointer ke tipenya sendiri, karena ukuran pointer sama apa
pun yang ditunjuknya; struct tidak boleh berisi `struct node` utuh,
yang harus berisi dirinya sendiri.

List dikenal lewat satu pointer, **head**: alamat node pertama. `next`
node terakhir bernilai `NULL`, dan list kosong adalah head yang bernilai
`NULL`. List berisi 10, 20 dan 30 terlihat seperti ini:

    head
     |
     v
    +----+---+    +----+---+    +----+------+
    | 10 | --+--->| 20 | --+--->| 30 | NULL |
    +----+---+    +----+---+    +----+------+

Setiap kotak adalah blok terpisah dari `malloc`, di mana saja di heap.
Panah-panahnya satu-satunya hal yang membuat mereka menjadi list.

## Push di depan

Cara paling sederhana membangun list adalah menaruh setiap node baru di
depan head yang lama. Ini `exercises/34/01-push-front.c`:

```c
// Chapter 34 example: a linked list built by pushing at the front. Each
// node is a separate block from malloc, and holds a value and a pointer
// to the next node. The last node points to NULL.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o push-front exercises/34/01-push-front.c
// Run:     ./push-front

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

struct node {
    int value;
    struct node *next;
};

// Adds value in a new node at the front of the list. Returns false, and
// changes nothing, when there is not enough memory.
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

// Frees every node. The list must not be used afterwards.
void free_list(struct node *head) {
    struct node *n = head;
    while (n != NULL) {
        struct node *next = n->next;    // save it: n is gone after free
        free(n);
        n = next;
    }
}

int main(void) {
    struct node *head = NULL;           // the empty list
    print_list(head);

    const int values[3] = {30, 20, 10};
    for (size_t i = 0; i < 3; i++) {
        if (!push_front(&head, values[i])) {
            puts("Not enough memory.");
            free_list(head);
            return 1;
        }
        print_list(head);
    }

    free_list(head);
    return 0;
}
```

Output:

    NULL
    30 -> NULL
    20 -> 30 -> NULL
    10 -> 20 -> 30 -> NULL

Nilai-nilainya di-push sebagai 30, 20, 10, dan list menyimpannya
terbalik: setiap push menaruh nilainya di depan semua yang lain.

**`push_front`, langkah demi langkah.** Push 10 ke list `20 -> 30`:

1. `malloc(sizeof *n)` membuat node, dengan `sizeof *n` seperti di
   Bab 32. Node ini belum terhubung ke apa pun.
2. `n->next = *head;` mengarahkan node baru ke node pertama yang lama,
   20. Sekarang node baru mengarah ke list, tapi list belum mengarah ke
   node itu.
3. `*head = n;` menjadikan node baru sebagai yang pertama.

Urutannya penting. Kalau langkah 3 lebih dulu, `*head` sudah berisi
`n`, dan langkah 2 akan mengarahkan `n` ke dirinya sendiri; sisa list
hilang.

**Kenapa `struct node **head`.** `push_front` harus mengubah `head`
milik pemanggil, sebuah `struct node *` di `main`. Untuk mengubah
variabel pemanggil, fungsi butuh alamatnya (Bab 26), dan alamat sebuah
`struct node *` adalah `struct node **`. Sama seperti `int **data` di
`list_append` Bab 29. Di dalamnya, `*head` adalah pointer head milik
pemanggil. Pemanggilannya mengirim `&head`.

**Kehabisan memori.** `push_front` mengembalikan `false` dan membiarkan
list seperti semula, jadi `main` masih bisa membebaskan node yang sudah
dibuat. Ini pola dari Bab 26 dan 29: kembalikan `bool`, serahkan hasil
lewat pointer.

## Menelusuri list

Setiap fungsi yang melihat semua node punya loop yang sama:

```c
for (const struct node *n = head; n != NULL; n = n->next) {
    // use n->value
}
```

`n` mulai di node pertama, dan `n = n->next` memindahkannya ke node
berikutnya, sampai ia `NULL`, lewat dari node terakhir. List kosong
(`head` bernilai `NULL`) menjalankan loop nol kali, tanpa kasus khusus.
`print_list` hanya membaca, jadi parameternya dan `n` bertipe
`const struct node *`, seperti parameter `const struct x *` di Bab 32.

Bandingkan loop-nya dengan loop untuk array:

| Array | List |
|---|---|
| `size_t i = 0` | `const struct node *n = head` |
| `i < count` | `n != NULL` |
| `i++` | `n = n->next` |
| `values[i]` | `n->value` |

Tidak ada indeks. Untuk mencapai nilai kelima, list harus melewati
empat yang pertama; `values[4]` di array langsung melompat ke sana.

::: try-this
Tambahkan `printf("%p\n", (void *) n);` di dalam loop `print_list` di
`exercises/34/01-push-front.c` lalu jalankan. Apakah node-node itu
bersebelahan di memori? Apakah node pertama ada di alamat terendah?
:::

## Membebaskan list

Setiap node adalah bloknya sendiri, jadi setiap node butuh `free`
sendiri. Loop di `free_list` bukan loop `for` di atas, dan alasannya
ada di satu baris yang ditandai:

```c
void free_list(struct node *head) {
    struct node *n = head;
    while (n != NULL) {
        struct node *next = n->next;    // save it: n is gone after free
        free(n);
        n = next;
    }
}
```

Sesudah `free(n)`, node itu bukan milik program lagi, termasuk member
`next`-nya. Jadi alamat node berikutnya disalin keluar lebih dulu, ke
`next`, dan loop berlanjut dari salinan itu.

Loop penelusuran terlihat lebih pendek, dan merupakan bug sungguhan.
`exercises/34/02-free-bug.c` adalah program yang sama dengan
`free_list` ini:

```c
void free_list(struct node *head) {
    for (struct node *n = head; n != NULL; n = n->next) {
        free(n);                        // BUG: n->next is read after this
    }
}
```

`n = n->next` berjalan sesudah badan loop, jadi ia membaca `next` dari
node yang baru saja dibebaskan. Di sini GCC melihatnya, karena `free`
dan pembacaannya ada di fungsi yang sama:

    exercises/34/02-free-bug.c: In function 'free_list':
    exercises/34/02-free-bug.c:35:46: warning: pointer 'n' used after 'free' [-Wuse-after-free]
       35 |     for (struct node *n = head; n != NULL; n = n->next) {
          |                                            ~~^~~~~~~~~
    exercises/34/02-free-bug.c:36:9: note: call to 'free' here
       36 |         free(n);                        // BUG: n->next is read after this
          |         ^~~~~~~

Dijalankan tanpa AddressSanitizer, program mencetak list-nya lalu
glibc menghentikannya:

    10 -> 20 -> 30 -> NULL
    free(): invalid pointer
    Aborted (core dumped)

glibc menyimpan catatannya sendiri di dalam blok yang sudah dibebaskan,
dan catatan itu menimpa byte-byte tempat `next` berada. Loop membaca
catatan itu sebagai alamat dan mengirimkannya ke `free`. Dengan
allocator lain, atau susunan node yang lain, bug yang sama bisa
berjalan tanpa tanda apa pun. Dengan AddressSanitizer:

```bash
gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o free-bug exercises/34/02-free-bug.c
./free-bug
```

Output:

    10 -> 20 -> 30 -> NULL
    =================================================================
    ==264568==ERROR: AddressSanitizer: heap-use-after-free on address 0x7bf945be0058 at pc 0x582588e1e4b8 bp 0x7ffeebc4dec0 sp 0x7ffeebc4deb0
    READ of size 8 at 0x7bf945be0058 thread T0
        #0 0x582588e1e4b7 in free_list exercises/34/02-free-bug.c:35
        #1 0x582588e1e76e in main exercises/34/02-free-bug.c:52
        #2 0x7fd94682a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #3 0x7fd94682a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #4 0x582588e1e224 in _start (/home/budi/c-work/free-bug+0x1224) (BuildId: 991a4b3d8e295b93487f3cbb64d8f06ce420bf48)

    0x7bf945be0058 is located 8 bytes inside of 16-byte region [0x7bf945be0050,0x7bf945be0060)
    freed by thread T0 here:
        #0 0x7fd946d2a3ff in free ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:51
        #1 0x582588e1e492 in free_list exercises/34/02-free-bug.c:36
        #2 0x582588e1e76e in main exercises/34/02-free-bug.c:52
        #3 0x7fd94682a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x7fd94682a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x582588e1e224 in _start (/home/budi/c-work/free-bug+0x1224) (BuildId: 991a4b3d8e295b93487f3cbb64d8f06ce420bf48)

    previously allocated by thread T0 here:
        #0 0x7fd946d2b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x582588e1e305 in push_front exercises/34/02-free-bug.c:17
        #2 0x582588e1e6b4 in main exercises/34/02-free-bug.c:44
        #3 0x7fd94682a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x7fd94682a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x582588e1e224 in _start (/home/budi/c-work/free-bug+0x1224) (BuildId: 991a4b3d8e295b93487f3cbb64d8f06ce420bf48)

    SUMMARY: AddressSanitizer: heap-use-after-free exercises/34/02-free-bug.c:35 in free_list
    ...
    ==264568==ABORTING

Baca seperti di Bab 30:

- **Jenis**: `heap-use-after-free`.
- **Akses**: `READ of size 8`, sebuah pointer, di `free_list` baris 35,
  kepala loop. Itulah `n->next`.
- **Bloknya**: `8 bytes inside of 16-byte region`. Sebuah node 16 byte,
  `value` (4), padding (4) dan `next` (8); offset 8 adalah `next`.
- **`freed by`**: baris 36, `free(n)`, satu statement sebelumnya.
- **`previously allocated by`**: `push_front`, baris 17. Node itu milik
  list ini sendiri.

Dibaca bersama: loop membebaskan sebuah node lalu membaca `next`-nya.
Perbaikannya adalah `free_list` di atas.

## Menambah di akhir

Push di depan membalik urutan. Supaya nilai tetap dalam urutan
datangnya, setiap node baru masuk sesudah node terakhir. Mencari node
terakhir berarti menelusuri seluruh list, setiap kali: untuk 10.000
nilai, total sekitar 50 juta langkah. Pointer kedua yang selalu
menunjuk node terakhir, **tail**, membuatnya satu langkah. Ini
`exercises/34/03-append.c`:

```c
// Chapter 34 example: appending at the end. A second pointer, tail, keeps
// the last node, so adding at the end does not need a walk through the
// whole list. The numbers come from the input and stay in that order.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o append exercises/34/03-append.c
// Run:     ./append
// End the input with Ctrl+D on a new line.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

struct node {
    int value;
    struct node *next;
};

struct list {
    struct node *head;
    struct node *tail;
};

// Adds value in a new node at the end. Returns false, and changes
// nothing, when there is not enough memory.
bool list_append(struct list *list, int value) {
    struct node *n = malloc(sizeof *n);
    if (n == NULL) {
        return false;
    }
    n->value = value;
    n->next = NULL;

    if (list->tail == NULL) {           // empty: n is the first node too
        list->head = n;
    } else {
        list->tail->next = n;
    }
    list->tail = n;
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
    struct list numbers = {.head = NULL, .tail = NULL};
    char line[50] = "";
    int value = 0;

    while (fgets(line, sizeof line, stdin) != NULL) {
        if (sscanf(line, "%d", &value) != 1) {
            continue;
        }
        if (!list_append(&numbers, value)) {
            puts("Not enough memory.");
            free_list(numbers.head);
            return 1;
        }
    }

    print_list(numbers.head);
    free_list(numbers.head);
    return 0;
}
```

```bash
printf '4\n8\nx\n15\n16\n' | ./append
```

Output:

    4 -> 8 -> 15 -> 16 -> NULL

- **`struct list`** menyatukan kedua pointer, seperti `struct int_list`
  di Bab 32 menyatukan data, count dan capacity. Fungsi yang mengubah
  list menerima `struct list *`, dan mengubah `list->head` serta
  `list->tail` lewat pointer itu; tidak perlu `**`.
- **Node baru adalah yang terakhir**, jadi `next`-nya `NULL`.
- **Dua kasus.** Di list kosong tidak ada node terakhir untuk
  disambung: node baru menjadi head. Selain itu, node terakhir yang
  lama, `list->tail`, menunjuk ke node baru. Di kedua kasus node baru
  menjadi tail.

Tail punya harga: setiap fungsi yang mengubah list harus menjaganya
tetap benar. Fungsi yang menghapus node terakhir harus memundurkan
tail; fungsi yang mengosongkan list harus mengisinya dengan `NULL`.
Sisa bab ini memakai list yang hanya punya head, supaya menyisipkan dan
menghapus hanya perlu menjaga satu pointer. Tantangan di PR, sebuah
antrean, menjaga keduanya.

## Menyisipkan secara berurutan

Untuk menjaga list tetap terurut, nilai baru masuk di depan node
pertama yang nilainya tidak lebih kecil. Penelusurannya butuh dua
pointer: `cur`, node yang sedang dilihat, dan `prev`, node sebelumnya,
karena node baru disambung sesudah `prev`. Ini
`exercises/34/04-insert-sorted.c`:

```c
// Chapter 34 example: inserting in order. The loop walks with two
// pointers: cur, the node being looked at, and prev, the node before it.
// The new node goes between prev and cur.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o insert-sorted exercises/34/04-insert-sorted.c
// Run:     ./insert-sorted

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

struct node {
    int value;
    struct node *next;
};

// Inserts value so that the list stays sorted from small to large.
// Returns false, and changes nothing, when there is not enough memory.
bool insert_sorted(struct node **head, int value) {
    struct node *n = malloc(sizeof *n);
    if (n == NULL) {
        return false;
    }
    n->value = value;

    struct node *prev = NULL;
    struct node *cur = *head;
    while (cur != NULL && cur->value < value) {
        prev = cur;
        cur = cur->next;
    }

    n->next = cur;
    if (prev == NULL) {                 // no node is smaller: n is the new head
        *head = n;
    } else {
        prev->next = n;
    }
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
    const int values[6] = {42, 7, 19, 3, 50, 19};

    for (size_t i = 0; i < 6; i++) {
        if (!insert_sorted(&head, values[i])) {
            puts("Not enough memory.");
            free_list(head);
            return 1;
        }
        printf("insert %2d: ", values[i]);
        print_list(head);
    }

    free_list(head);
    return 0;
}
```

Output:

    insert 42: 42 -> NULL
    insert  7: 7 -> 42 -> NULL
    insert 19: 7 -> 19 -> 42 -> NULL
    insert  3: 3 -> 7 -> 19 -> 42 -> NULL
    insert 50: 3 -> 7 -> 19 -> 42 -> 50 -> NULL
    insert 19: 3 -> 7 -> 19 -> 19 -> 42 -> 50 -> NULL

Menyisipkan 19 ke `7 -> 42`:

    prev = NULL, cur = 7     7 < 19: move on
    prev = 7,    cur = 42    42 < 19 is false: stop

    n->next = cur;           19 -> 42
    prev->next = n;          7 -> 19 -> 42

- **Kondisi `cur != NULL && cur->value < value`** berhenti di node
  pertama yang tidak lebih kecil, atau di ujung. Urutan kedua tes itu
  penting: `&&` hanya mengevaluasi sisi kanan kalau sisi kiri benar
  (Bab 17), jadi `cur->value` tidak pernah dibaca lewat `NULL`.
- **`prev == NULL`** sesudah loop berarti loop tidak pernah bergerak:
  nilai baru lebih kecil dari semua nilai, atau list-nya kosong. Maka
  tidak ada node sebelumnya, dan node baru menjadi head, lewat `*head`.
- **Empat tempat.** Test penyisipan ke list kosong, sebelum node
  pertama, di antara dua node, dan sesudah node terakhir. Output di atas
  punya keempatnya, ditambah satu nilai kembar.

## Mencari dan menghapus

Mencari adalah penelusuran yang berhenti lebih awal. Menghapus mirip
menyisipkan dari arah sebaliknya: cari node dan node sebelumnya,
sambungkan node sebelumnya melewati node itu, lalu bebaskan node itu.
Ini bagian baru dari `exercises/34/05-find-remove.c`; `push_front`,
`print_list` dan `free_list` sama seperti di contoh pertama:

```c
// Returns the first node that holds value, or NULL if there is none.
const struct node *find(const struct node *head, int value) {
    for (const struct node *n = head; n != NULL; n = n->next) {
        if (n->value == value) {
            return n;
        }
    }
    return NULL;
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

    if (cur == NULL) {                  // walked off the end: not found
        return false;
    }
    if (prev == NULL) {                 // cur is the first node
        *head = cur->next;
    } else {
        prev->next = cur->next;
    }
    free(cur);
    return true;
}

int main(void) {
    struct node *head = NULL;
    const int values[5] = {42, 25, 19, 7, 3};
    for (size_t i = 0; i < 5; i++) {
        if (!push_front(&head, values[i])) {
            puts("Not enough memory.");
            free_list(head);
            return 1;
        }
    }
    print_list(head);

    const int wanted[2] = {19, 8};
    for (size_t i = 0; i < 2; i++) {
        const struct node *found = find(head, wanted[i]);
        if (found != NULL) {
            printf("find %d: found, next is %d\n", wanted[i], found->next->value);
        } else {
            printf("find %d: not found\n", wanted[i]);
        }
    }

    const int doomed[4] = {3, 25, 42, 8};
    for (size_t i = 0; i < 4; i++) {
        bool removed = remove_value(&head, doomed[i]);
        printf("remove %2d (%d): ", doomed[i], removed);
        print_list(head);
    }

    free_list(head);
    return 0;
}
```

**`find`** mengembalikan pointer ke node, bukan indeks: list tidak punya
indeks. `NULL` berarti tidak ketemu, seperti `strchr` di Bab 28.
Pemanggil boleh membaca node-nya; ia tidak boleh membebaskannya, karena
list masih memilikinya. `found->next->value` aman di sini hanya karena
19 sudah pasti bukan yang terakhir.

**`remove_value`, langkah demi langkah.** Menghapus 25 dari
`7 -> 19 -> 25 -> 42`:

1. Penelusuran berhenti dengan `cur` di 25 dan `prev` di 19.
2. `prev->next = cur->next;` membuat 19 menunjuk ke 42. List-nya
   sekarang `7 -> 19 -> 42`; tidak ada lagi yang di list mengarah ke 25.
3. `free(cur);` membebaskan 25. `cur->next` dibaca di langkah 2,
   sebelum `free`, seperti di `free_list`.

Ada tiga kasus lain, dan masing-masing satu baris di fungsinya:

- **Tidak ketemu**: penelusuran mencapai `NULL`. Tidak ada yang
  berubah; kembalikan `false`.
- **Node pertama**: `prev` bernilai `NULL`, jadi tidak ada node yang
  diubah; head-nya sendiri yang harus pindah ke node kedua, lewat
  `*head`.
- **Node terakhir**: `cur->next` bernilai `NULL`, dan
  `prev->next = NULL` menjadikan `prev` node terakhir yang baru. Tidak
  ada kode tambahan.

Penghapusan di `main` mencakup keempatnya: node pertama (3), node di
tengah (25), node terakhir (42), dan nilai yang tidak ada (8). Jalan
yang bersih di bawah AddressSanitizer, tanpa laporan dan tanpa leak:

```bash
gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o find-remove exercises/34/05-find-remove.c
./find-remove
```

Output:

    3 -> 7 -> 19 -> 25 -> 42 -> NULL
    find 19: found, next is 25
    find 8: not found
    remove  3 (1): 7 -> 19 -> 25 -> 42 -> NULL
    remove 25 (1): 7 -> 19 -> 42 -> NULL
    remove 42 (1): 7 -> 19 -> NULL
    remove  8 (0): 7 -> 19 -> NULL

`(1)` dan `(0)` adalah `bool` yang dikembalikan `remove_value`.

::: warn
Lupa kasus node pertama adalah bug yang paling sering di kode list.
Tanpa cabang `prev == NULL`, menghapus 3 membebaskan node pertama
sementara `head` masih menunjuk ke sana. Penelusuran berikutnya membaca
node yang sudah dibebaskan. Output-nya bahkan bisa terlihat benar;
AddressSanitizer melaporkan `heap-use-after-free` di pemakaian `head`
berikutnya. Soal 4 di PR berisi bug ini.
:::

### Hal yang sama dengan pointer ke link

`remove_value` butuh dua pointer dan sebuah `if` untuk node pertama,
karena pointer yang mengarah ke `cur` bisa `*head` atau `prev->next`.
Cara kedua menuliskannya menyimpan pointer ke **pointer itu**, yang
mana pun. Ini `exercises/34/06-remove-link.c`:

```c
bool remove_value(struct node **head, int value) {
    struct node **link = head;
    while (*link != NULL && (*link)->value != value) {
        link = &(*link)->next;
    }

    if (*link == NULL) {
        return false;
    }
    struct node *doomed = *link;
    *link = doomed->next;
    free(doomed);
    return true;
}
```

Langkah demi langkah:

- **`link` bertipe `struct node **`**: alamat sebuah `struct node *`.
  Di awal ia bernilai `head`, alamat pointer head milik pemanggil.
- **`*link`** adalah pointer yang ditunjuk `link`, yaitu node saat ini.
  `(*link)->value` adalah nilai node itu; kurungnya diperlukan karena
  `->` mengikat lebih kuat daripada `*`.
- **`link = &(*link)->next;`** maju: mulai sekarang `link` menunjuk ke
  member `next` di dalam node saat ini, yaitu pointer yang mengarah ke
  node berikutnya.
- **`*link = doomed->next;`** mengubah pointer yang tadi mengarah ke
  node yang dihapus: head milik pemanggil kalau itu node pertama, atau
  `next` dari node sebelumnya. Satu penugasan mencakup keduanya, jadi
  tidak ada `prev` dan tidak ada kasus khusus.

Program ini mencetak penghapusan yang sama dengan `05-find-remove.c`,
dan lebih pendek. Buku ini memakai versi `prev`, karena setiap
variabelnya adalah node yang bisa kamu gambar di diagram, dan kasus
node pertama berupa `if` yang terlihat dan bisa di-test tersendiri;
versi link memintamu mengikuti pointer ke pointer di dalam sebuah node.
Keduanya benar, dan versi link umum di kode C sungguhan, jadi layak
dibaca sekali lagi pelan-pelan.

## List dan array yang bisa membesar

Linked list bukan array yang lebih baik. Ia lebih baik dalam beberapa
hal dan lebih buruk dalam hal lain:

| | Array yang bisa membesar (Bab 32) | Linked list |
|---|---|---|
| Mencapai elemen nomor `i` | satu langkah: `data[i]` | `i` langkah dari head |
| Menambah di akhir | satu langkah, kadang salinan `realloc` | satu langkah dengan pointer tail |
| Menambah atau menghapus di depan | menggeser setiap elemen | satu langkah |
| Menambah atau menghapus di tengah, sesudah ketemu | menggeser elemen sesudahnya | mengubah satu atau dua pointer |
| Memori per nilai | nilainya, ditambah kapasitas yang tidak terpakai | nilainya ditambah pointer, di bloknya sendiri |
| Blok dari `malloc` | satu | satu per nilai |
| Diurutkan dengan `qsort` | ya | tidak |
| Pointer ke elemen | tidak berlaku lagi sesudah `realloc` (Bab 30) | tetap berlaku sampai node-nya dibebaskan |

Untuk daftar beberapa ribu angka yang lebih banyak dibaca, array
biasanya menang, bahkan ketika tabelnya bilang sebaliknya:
nilai-nilainya berdampingan di memori, yang dibaca prosesor jauh lebih
cepat daripada node yang tersebar di heap. List adalah pilihan yang
lebih baik kalau nilai sering ditambah dan dihapus di depan atau di
tengah, kalau kode lain menyimpan pointer ke elemen, atau kalau
elemennya besar dan tidak boleh berpindah. Antrean (Tantangan) dan
daftar blok kosong di dalam `malloc` sendiri adalah linked list.

## Men-test fungsi list

Kode list punya beberapa kasus tepi yang sama di mana-mana: list
kosong, satu node, node pertama, node terakhir, nilai yang tidak ada.
Test setiap fungsi dengan masing-masing kasus itu, di bawah
AddressSanitizer, dan lihat seluruh jalannya:

- output-nya benar di setiap kasus,
- tidak ada laporan,
- jalannya berakhir tanpa laporan leak, jadi setiap node sudah
  dibebaskan.

Bug list biasanya pointer yang diubah dalam urutan yang salah, atau
yang sama sekali tidak diubah. AddressSanitizer mengubah sebagian
besarnya menjadi laporan dengan tiga tempat: di mana node dibuat, di
mana ia dibebaskan, dan di mana ia dipakai sesudahnya.

## PR

File PR ada di `exercises/34/homework/`. Setiap starter bisa di-compile
dan dijalankan; Soal 4 di-compile dengan satu warning, yang merupakan
bagian dari tugasnya. Test setiap solusi dengan `-g -fsanitize=address`.

::: homework
### Soal 1 — Panjang, jumlah dan terbesar

Buka `exercises/34/homework/01-list-stats.c`. Tulis `list_length`,
`list_sum` dan `list_largest`, yang hanya membaca list, dan
`print_stats`, yang mencetak ketiganya. `list_largest` mengembalikan
`false` untuk list kosong. Untuk list kosong, lalu
`5 -> -20 -> 8 -> 12 -> -4`:

    Length 0, sum 0, no largest
    Length 5, sum 1, largest 12

### Soal 2 — List kata

Buka `exercises/34/homework/02-word-list.c`. Baca baris-baris dan simpan
setiap baris yang tidak kosong di list, dengan urutan diketik, memakai
pointer tail. Setiap node memiliki salinan kata-nya sendiri
(`copy_string`). Cetak kata-katanya dengan nomor, lalu bebaskan setiap
kata dan setiap node:

```bash
printf 'apple\nbanana\n\ncherry tree\n' | ./word-list
```

Output:

    1. apple
    2. banana
    3. cherry tree

### Soal 3 — Hapus setiap yang cocok

Buka `exercises/34/homework/03-remove-all.c`. Tulis
`size_t remove_all(struct node **head, int value)`, yang menghapus dan
membebaskan setiap node berisi `value` dan mengembalikan jumlahnya.
Yang cocok bisa di awal, di akhir, bersebelahan, atau semuanya:

    7 -> 7 -> 3 -> 7 -> 7 -> 5 -> 7 -> NULL
    Removed 5: 3 -> 5 -> NULL
    7 -> 7 -> NULL
    Removed 2: NULL
    Removed 0: NULL

### Soal 4 — Perbaiki list-nya

Buka `exercises/34/homework/04-fix-list.c`. Ada tiga bug memori di
dalamnya. Perbaiki warning compiler lebih dulu, lalu jalankan di bawah
AddressSanitizer, perbaiki bug di laporan pertama, dan ulangi sampai
jalannya bersih. Catat jenis setiap bug:

    5 -> 10 -> 15 -> 20 -> 25 -> 30 -> NULL
    Popped 5
    Popped 10
    15 -> 20 -> 25 -> 30 -> NULL
    20 -> 30 -> NULL

### Tantangan — Antrean

Buka `exercises/34/homework/05-queue.c`. Tulis antrean sebagai list
dengan head, tail dan count: `enqueue` menambah di tail, `dequeue`
mengambil dari head, dan keduanya tidak menelusuri list. Angka di
sebuah baris masuk antrean; `next` melayani yang paling depan:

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
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](34-linked-lists-solutions.html).
