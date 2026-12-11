# 32. Struct dan pointer

Bab 31 mengirim struct ke fungsi by value: setiap pemanggilan menyalin
seluruh struct, dan fungsi yang ingin mengubah struct milik pemanggil
harus mengembalikan struct baru. Bab 26 punya jawabannya untuk `int`:
kirim alamatnya. Cara yang sama berlaku untuk struct, dan membuka
seluruh isi Bagian 6 untuknya: struct di heap, struct yang memiliki
memori heap, dan daftar yang bisa membesar dari Bab 29 sebagai satu
nilai.

Bab ini membahas:

1. Pointer ke struct, dan operator `->`.
2. Fungsi yang mengubah struct lewat pointer, dan pointer `const` untuk
   fungsi yang hanya membaca.
3. Struct di heap.
4. Struct dengan member pointer, dan siapa yang membebaskan apa.
5. Daftar yang bisa membesar sebagai struct.
6. Mengembalikan struct by value atau pointer ke struct di heap.
7. Struct yang menunjuk ke struct lain dengan tipe yang sama.

Contoh-contohnya ada di `exercises/32/`.

## Pointer ke struct

`&hero` adalah alamat sebuah struct, dan tipenya `struct player *`.
Ini `exercises/32/01-arrow.c`:

```c
// Chapter 32 example: a pointer to a struct. (*p).hp reads a member
// through the pointer; p->hp is the short way to write the same thing.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o arrow exercises/32/01-arrow.c
// Run:     ./arrow

#include <stdio.h>

struct player {
    char name[20];
    int hp;
    int level;
};

int main(void) {
    struct player hero = {.name = "Keiko", .hp = 30, .level = 2};
    struct player *p = &hero;

    printf("address of hero: %p\n", (void *) &hero);
    printf("value of p:      %p\n", (void *) p);

    printf("(*p).hp = %d\n", (*p).hp);
    printf("p->hp   = %d\n", p->hp);

    p->hp -= 8;
    p->level++;
    printf("%s: %d HP, level %d\n", hero.name, hero.hp, hero.level);
    return 0;
}
```

Output (alamatnya berbeda di setiap kali jalan):

    address of hero: 0x7ffe79c8d8e0
    value of p:      0x7ffe79c8d8e0
    (*p).hp = 30
    p->hp   = 30
    Keiko: 22 HP, level 3

- **`struct player *p = &hero;`** adalah pointer seperti di Bab 26: ia
  menyimpan alamat `hero`, dan `*p` adalah `hero` itu sendiri.
- **`(*p).hp`** adalah member `hp` dari struct yang ditunjuk `p`. Tanda
  kurungnya wajib. `.` mengikat lebih kuat dari `*`, jadi `*p.hp`
  berarti `*(p.hp)`: member `hp` dari `p`, yang adalah pointer dan
  tidak punya member. GCC mengatakannya dan menyarankan perbaikannya:

      exercises/32/01-arrow.c: In function 'main':
      exercises/32/01-arrow.c:21:32: error: 'p' is a pointer; did you mean to use '->'?
         21 |     printf("*p.hp   = %d\n", *p.hp);
            |                                ^
            |                                ->

- **`p->hp`** berarti persis `(*p).hp`. Operator **panah** `->`, tanda
  minus dan tanda lebih besar, adalah cara program C selalu
  menuliskannya. Aturannya singkat: `.` sesudah struct, `->` sesudah
  pointer ke struct. `p.hp` memberi error yang sama dengan `*p.hp`.
- **`p->hp -= 8;`** dan **`p->level++;`** mengubah `hero` lewat
  pointer. `->` mengikat lebih kuat dari `++`, jadi `p->level++`
  menambah 1 ke level, bukan ke `p`. Ini berbeda dengan `*count++` di
  Bab 29, yang butuh tanda kurung.

Member dari member berantai seperti sebelumnya: dengan pointer ke
`struct student` dari Bab 31, `s->born.year` adalah tahunnya (`->`
untuk pointer, lalu `.` untuk struct `born`), dan `s->scores[1]` nilai
kedua.

## Fungsi yang mengubah struct

Fungsi yang menerima `struct player *` bisa mengubah pemain milik
pemanggil, sama seperti `read_in_range` menyimpan hasil lewat `int *`
di Bab 26. Ini `exercises/32/02-update.c`:

```c
// Chapter 32 example: functions that receive a pointer to a struct.
// player_heal and player_hit change the caller's player through
// struct player *; player_print only reads, so it takes
// const struct player *. No struct is copied in any of the calls.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o update exercises/32/02-update.c
// Run:     ./update

#include <stdio.h>

struct player {
    char name[20];
    int hp;
    int max_hp;
    int level;
};

void player_print(const struct player *p) {
    printf("%-8s HP %2d/%2d  level %d\n", p->name, p->hp, p->max_hp, p->level);
}

// Adds amount to the hit points, but not above max_hp.
void player_heal(struct player *p, int amount) {
    p->hp += amount;
    if (p->hp > p->max_hp) {
        p->hp = p->max_hp;
    }
}

// Takes damage away from the hit points, but not below 0.
void player_hit(struct player *p, int damage) {
    p->hp -= damage;
    if (p->hp < 0) {
        p->hp = 0;
    }
}

int main(void) {
    struct player hero = {.name = "Keiko", .hp = 30, .max_hp = 30, .level = 2};

    player_print(&hero);
    player_hit(&hero, 12);
    player_print(&hero);
    player_heal(&hero, 5);
    player_print(&hero);
    player_heal(&hero, 50);
    player_print(&hero);
    player_hit(&hero, 99);
    player_print(&hero);

    printf("sizeof(struct player): %zu, sizeof(struct player *): %zu\n",
           sizeof(struct player), sizeof(struct player *));
    return 0;
}
```

Output:

    Keiko    HP 30/30  level 2
    Keiko    HP 18/30  level 2
    Keiko    HP 23/30  level 2
    Keiko    HP 30/30  level 2
    Keiko    HP  0/30  level 2
    sizeof(struct player): 32, sizeof(struct player *): 8

- **`player_heal(&hero, 5)`** mengirim alamat `hero`. Di dalamnya,
  `p->hp += amount;` mengubah `hero.hp`. Bandingkan dengan `heal_copy`
  di Bab 31, yang hanya mengubah salinannya.
- **`player_print(const struct player *p)`** hanya membaca. `const`
  menyatakan bahwa struct yang ditunjuk tidak diubah lewat `p`, janji
  yang sama dengan `const int *` di Bab 27. Menulis lewatnya adalah
  error; dengan `p->hp = 0;` ditambahkan ke `player_print`:

      exercises/32/02-update.c: In function 'player_print':
      exercises/32/02-update.c:18:11: error: assignment of member 'hp' in read-only object
         18 |     p->hp = 0;
            |           ^

- **Tanpa salinan.** Setiap pemanggilan mengirim 8 byte, ukuran sebuah
  pointer, berapa pun ukuran struct-nya. Untuk struct 32 byte ini
  bedanya kecil. Untuk struct dengan array seribu `int`, mengirim by
  value menyalin 4000 byte di setiap pemanggilan, dan pointer tetap 8.
- **Namanya diawali tipe**: `player_print`, `player_heal`,
  `player_hit`. Ini awalan modul dari Bab 25, dan parameter pertamanya
  selalu struct yang dikerjakan fungsi itu.

Mana yang dipakai, mulai sekarang:

| Fungsinya | Parameter |
|---|---|
| mengubah struct | `struct player *p` |
| hanya membaca struct besar, atau struct yang memiliki memori | `const struct player *p` |
| hanya membaca struct kecil berisi nilai biasa (titik, tanggal) | `struct point p` boleh |

Sebagian besar kode mengirim struct lewat pointer, `const` kalau hanya
membaca, dan buku ini melakukan hal yang sama mulai sekarang, kecuali
untuk tipe nilai kecil seperti `struct date`. Mengirim pointer punya
satu syarat lagi: ia harus menunjuk ke sebuah struct. Fungsi yang bisa
menerima `NULL` harus mengeceknya lebih dulu.

::: try-this
Tulis `void player_level_up(struct player *p)` untuk
`exercises/32/02-update.c`: satu level lebih tinggi, `max_hp` 5 lebih
tinggi, dan hit point kembali ke maksimum yang baru. Panggil untuk
`hero` lalu cetak.
:::

## Struct di heap

Struct bisa tinggal di heap seperti nilai lain. `malloc` butuh
ukurannya, dan `sizeof *p` memberikannya, seperti untuk `int` di
Bab 29. Ini `exercises/32/03-heap-struct.c`:

```c
// Chapter 32 example: a struct on the heap. player_new takes the
// memory with malloc(sizeof *p), fills every member and returns the
// pointer; the caller owns the struct and frees it with one free.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o heap-struct exercises/32/03-heap-struct.c
// Run:     ./heap-struct

#include <stdio.h>
#include <stdlib.h>

struct player {
    char name[20];
    int hp;
    int level;
};

// Returns a new player, or NULL. The caller must free it.
struct player *player_new(const char *name, int hp) {
    struct player *p = malloc(sizeof *p);
    if (p == NULL) {
        return NULL;
    }
    snprintf(p->name, sizeof(p->name), "%s", name);
    p->hp = hp;
    p->level = 1;
    return p;
}

void player_print(const struct player *p) {
    printf("%s: %d HP, level %d\n", p->name, p->hp, p->level);
}

int main(void) {
    struct player *team[3] = {NULL};
    const char *names[3] = {"Ana", "Budi", "Keiko"};

    for (size_t i = 0; i < 3; i++) {
        team[i] = player_new(names[i], 20 + 5 * (int) i);
        if (team[i] == NULL) {
            puts("Not enough memory.");
            for (size_t j = 0; j < i; j++) {
                free(team[j]);
            }
            return 1;
        }
    }

    team[1]->level = 4;
    for (size_t i = 0; i < 3; i++) {
        player_print(team[i]);
    }

    for (size_t i = 0; i < 3; i++) {
        free(team[i]);
    }
    return 0;
}
```

Output:

    Ana: 20 HP, level 1
    Budi: 25 HP, level 4
    Keiko: 30 HP, level 1

- **`malloc(sizeof *p)`** mengambil tempat untuk satu `struct player`:
  28 byte. `sizeof *p` adalah ukuran yang ditunjuk `p`. Kalau keliru
  menulis `sizeof p`, yang diambil 8 byte, ukuran pointer; GCC memberi
  warning `allocation of insufficient size` kalau ia bisa melihat
  kesalahannya, tapi tidak di setiap kasus.
- **`player_new` mengisi setiap member** sebelum mengembalikan
  pointer-nya. Memori dari `malloc` tidak diinisialisasi, jadi member
  yang tidak diisi berisi sampah.
- **`team` adalah array of pointer ke struct.** `team[1]->level` adalah
  level pemain kedua: `team[1]` bertipe `struct player *`, jadi
  diikuti `->`. Bandingkan dengan array of struct,
  `struct player team[3]`, di mana struct-nya sendiri ada di dalam
  array dan aksesnya `team[1].level`.
- **Satu `free` per `player_new`.** Struct-nya satu blok, jadi
  membebaskan pointer-nya membebaskan semua member-nya. Kalau
  `player_new` gagal di tengah jalan, pemain yang sudah dibuat
  dibebaskan sebelum `return 1;`.

Array of pointer berguna kalau struct-nya harus tetap di alamat yang
sama selama daftarnya berubah, atau kalau struct dibuat satu per satu
selama program berjalan. Untuk jumlah struct yang tetap, array of
struct lebih sederhana.

## Struct yang memiliki memori

Member `char name[20]` adalah bagian dari struct, tapi membatasi nama
sampai 19 karakter. Member `char *name` bisa menunjuk ke string heap
sepanjang apa pun. Maka struct-nya hanya berisi alamat, dan string-nya
adalah blok terpisah yang **dimiliki** struct itu: siapa pun yang
membebaskan struct-nya harus membebaskan string-nya juga. Ini
`exercises/32/04-owned-name.c`:

```c
// Chapter 32 example: a struct with pointer members that own heap
// strings. contact_new makes the struct and a copy of each string;
// contact_free frees the strings first, then the struct that holds
// their addresses.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o owned-name exercises/32/04-owned-name.c
// Run:     ./owned-name

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct contact {
    char *name;         // owned by the contact
    char *email;        // owned by the contact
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

// Frees the strings, then the contact. Accepts NULL.
void contact_free(struct contact *c) {
    if (c == NULL) {
        return;
    }
    free(c->name);
    free(c->email);
    free(c);
}

// Returns a new contact with its own copies of name and email, or NULL.
// The caller must free it with contact_free.
struct contact *contact_new(const char *name, const char *email) {
    struct contact *c = malloc(sizeof *c);
    if (c == NULL) {
        return NULL;
    }
    c->name = copy_string(name);
    c->email = copy_string(email);
    if (c->name == NULL || c->email == NULL) {
        contact_free(c);
        return NULL;
    }
    return c;
}

// Replaces the email with a copy of new_email. Returns false, and keeps
// the old email, when there is not enough memory.
bool contact_set_email(struct contact *c, const char *new_email) {
    char *copy = copy_string(new_email);
    if (copy == NULL) {
        return false;
    }
    free(c->email);
    c->email = copy;
    return true;
}

int main(void) {
    char line[50] = "keiko@example.com";
    struct contact *keiko = contact_new("Keiko", line);
    if (keiko == NULL) {
        puts("Not enough memory.");
        return 1;
    }

    snprintf(line, sizeof line, "%s", "something else");
    printf("%s <%s>\n", keiko->name, keiko->email);

    if (!contact_set_email(keiko, "keiko@example.org")) {
        puts("Not enough memory.");
    }
    printf("%s <%s>\n", keiko->name, keiko->email);

    contact_free(keiko);
    return 0;
}
```

Output:

    Keiko <keiko@example.com>
    Keiko <keiko@example.org>

- **`contact_new` membuat tiga blok**: struct-nya dan salinan setiap
  string, dengan `copy_string` dari Bab 29. Struct-nya menyimpan
  salinan, bukan pointer milik pemanggil: `main` menimpa `line` sesudah
  pemanggilan, dan contact-nya tetap punya email-nya.
- **Membebaskan berjalan dari dalam ke luar.** `contact_free`
  membebaskan `c->name` dan `c->email` dulu, baru `c`. Dengan urutan
  sebaliknya, struct-nya sudah hilang saat baris berikutnya membaca
  `c->name`: use after free. Sesudah `free(c)`, alamat string-string
  itu hilang.
- **`contact_free` menerima `NULL`**, seperti `free`. Itu membuat jalur
  error di `contact_new` sederhana: kalau salah satu salinan gagal, ia
  bernilai `NULL`, `free(NULL)` tidak melakukan apa-apa, dan
  `contact_free(c)` membersihkan apa pun yang sudah dibuat.
- **`contact_set_email`** menyalin teks baru dulu dan membebaskan yang
  lama hanya kalau penyalinannya berhasil. Kalau ia membebaskan dulu
  lalu penyalinannya gagal, contact-nya akan menunjuk ke blok yang
  sudah dibebaskan.
- **Satu fungsi membebaskan contact.** `main` memanggil
  `contact_free`, tidak pernah `free(keiko)` langsung, yang akan
  membuat kedua string bocor. Komentar di `contact_new` menyebutkan
  fungsi mana yang dipakai.

::: warn
`=` menyalin struct member demi member, dan untuk member pointer itu
menyalin alamatnya, bukan string-nya. Sesudah
`struct contact copy = *keiko;` kedua struct menunjuk ke dua string
yang sama. Membebaskan keduanya adalah double free; membebaskan satu
membuat yang lain menunjuk ke memori yang sudah dibebaskan. Struct yang
memiliki memori butuh fungsi salin yang menyalin apa yang dimilikinya,
seperti `contact_new(keiko->name, keiko->email)`.
:::

## Daftar yang bisa membesar sebagai struct

Bab 29 menyimpan daftarnya sebagai tiga variabel dan mengirim tiga
alamat ke setiap fungsi, salah satunya `int **`. Sebagai struct,
ketiganya menjadi satu dan berpindah sebagai satu pointer. Ini
`exercises/32/05-int-list.c`:

```c
// Chapter 32 example: the growable list of Chapter 29 as one struct.
// The three variables become three members, and every function takes
// one pointer to the list instead of three separate addresses.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o int-list exercises/32/05-int-list.c
// Run:     ./int-list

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

int main(void) {
    struct int_list squares;
    list_init(&squares);

    list_print(&squares);
    for (int n = 1; n <= 9; n++) {
        if (!list_append(&squares, n * n)) {
            puts("Not enough memory.");
            break;
        }
        if (n == 1 || n == 5 || n == 9) {
            list_print(&squares);
        }
    }

    list_free(&squares);
    list_print(&squares);
    return 0;
}
```

Output:

    [] (0 used, capacity 0)
    [1] (1 used, capacity 4)
    [1, 4, 9, 16, 25] (5 used, capacity 8)
    [1, 4, 9, 16, 25, 36, 49, 64, 81] (9 used, capacity 16)
    [] (0 used, capacity 0)

Bandingkan dengan `exercises/29/04-list-functions.c`:

- **`list_append(&squares, n * n)`** alih-alih
  `list_append(&squares, &count, &capacity, n * n)`. Fungsi tidak bisa
  lupa salah satu dari ketiganya atau mengirimnya dengan urutan salah.
- **Tanpa `int **`.** Fungsinya mengubah `list->data`, member dari
  struct milik pemanggil, lewat satu pointer `list`. `(*data)[*count]`
  menjadi `list->data[list->count]`: `->` dulu, lalu `[]`.
- **`list_init`** mengisi member daftar kosong. Struct-nya ada di stack
  di `main`, belum diinisialisasi sampai `list_init(&squares)`;
  `struct int_list squares = {0};` akan sama hasilnya, karena member
  pointer yang nol adalah `NULL`.
- **`list_free`** membebaskan bloknya dan memanggil `list_init`, jadi
  daftarnya kosong dan bisa dipakai lagi, dan `list_free` kedua tidak
  berbahaya. Struct-nya sendiri tidak dibebaskan: ia variabel lokal
  `main`.
- **`sizeof *bigger`** adalah ukuran satu `int`; `bigger` bertipe sama
  dengan data-nya.

Struct-nya tinggal di `main`, dan angka-angkanya tinggal di heap. Hanya
`data` yang menunjuk ke memori heap, jadi hanya `data` yang dibebaskan.
Inilah daftar yang dipakai di sisa buku, dan pola untuk daftar apa pun:
`struct string_list` dengan `char **items` dan `struct word_list`
dengan array of struct ada di PR.

## Mengembalikan struct atau pointer

Fungsi yang membuat struct bisa mengembalikannya dengan dua cara:

```c
struct player make_player(const char *name);     // Chapter 31: a copy
struct player *player_new(const char *name, int hp);    // a heap block
```

| | Kembali by value | Kembali sebagai pointer ke heap |
|---|---|---|
| Siapa yang membebaskan | tidak ada: pemanggil punya salinan | pemanggil, dengan `free` atau fungsi `_free` |
| Kegagalan | butuh cara lain, seperti `bool` dan parameter pointer | `NULL` |
| Biaya | menyalin struct | menyalin 8 byte, ditambah `malloc` |
| Alamat struct | berubah di setiap salinan | tetap sampai dibebaskan |

Untuk struct kecil berisi nilai biasa, seperti tanggal atau persegi
panjang, kembalikan by value: tidak ada yang perlu dibebaskan. Kalau
struct-nya memiliki memori, besar, atau harus tetap di satu alamat
karena bagian lain program menunjuk ke sana, kembalikan pointer ke
struct di heap, dan tulis di komentarnya siapa yang membebaskan.

Mengembalikan alamat struct lokal adalah kesalahan dari Bab 26, dan GCC
memberi warning:

    local.c: In function 'player_new':
    local.c:11:12: warning: function returns address of local variable [-Wreturn-local-addr]
       11 |     return &p;
          |            ^~

Cara ketiga umum untuk struct yang tinggal di stack: pemanggil memiliki
struct-nya dan mengirim alamatnya, dan fungsinya mengisinya.
`list_init(&squares)` termasuk jenis ini.

## `qsort` dengan `->`

Fungsi pembanding di Bab 31 menyalin setiap struct dari
`const void *`-nya. Dengan `->`, ia bisa membaca member di tempatnya:

```c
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
```

`const void *` berubah menjadi `const struct word_count *` tanpa cast,
sama seperti versi string di Bab 28. Tidak ada yang disalin, yang
penting untuk struct besar. Ini bentuk yang dipakai mulai sekarang.

## Struct yang menunjuk ke jenisnya sendiri

Member boleh berupa pointer ke tipe struct yang sedang didefinisikan.
Ini `exercises/32/06-node.c`:

```c
// Chapter 32 example: a struct with a pointer to its own type. Each
// node holds a value and the address of the next node; the last one
// holds NULL. Chapter 34 builds whole lists from this.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o node exercises/32/06-node.c
// Run:     ./node

#include <stdio.h>

struct node {
    int value;
    struct node *next;
};

int main(void) {
    struct node third = {.value = 30, .next = NULL};
    struct node second = {.value = 20, .next = &third};
    struct node first = {.value = 10, .next = &second};

    for (const struct node *n = &first; n != NULL; n = n->next) {
        printf("%d at %p, next %p\n", n->value, (void *) n, (void *) n->next);
    }
    return 0;
}
```

Output (alamatnya berbeda di setiap kali jalan):

    10 at 0x7fffd7c307b0, next 0x7fffd7c307a0
    20 at 0x7fffd7c307a0, next 0x7fffd7c30790
    30 at 0x7fffd7c30790, next (nil)

- **`struct node *next;`** boleh ada di dalam `struct node` karena ia
  pointer: compiler tahu ukuran pointer sebelum tahu ukuran struct-nya.
  Member `struct node next;` tidak boleh, karena satu node harus berisi
  satu node utuh, yang berisi satu node utuh, tanpa akhir:

      exercises/32/06-node.c:11:17: error: field 'next' has incomplete type
         11 |     struct node next;
            |                 ^~~~

- **Setiap node menunjuk ke node berikutnya**, dan yang terakhir berisi
  `NULL`. glibc mencetak pointer `NULL` sebagai `(nil)`.
- **Loop-nya mengikuti rantai**: mulai di node pertama, `n = n->next`
  pindah ke berikutnya, dan `NULL` mengakhirinya. `n` bertipe
  `const struct node *` karena loop-nya hanya membaca.

Tiga node di sini adalah variabel lokal, ditulis satu per satu. Rantai
seperti ini, dengan node yang dibuat di heap seiring nilai datang,
adalah **linked list**, dan Bab 34 membahasnya.

## PR

File PR ada di `exercises/32/homework/`. Setiap starter bisa langsung
di-compile dan dijalankan, kecuali Soal 3, yang berjenis "perbaiki
error".

::: homework
### Soal 1 — Rekening bank

Buka `exercises/32/homework/01-account.c`. Tulis `account_print`,
`account_deposit`, `account_withdraw` dan `account_transfer`,
masing-masing menerima pointer ke `struct account`. Penarikan atau
transfer yang tidak tertutup saldo mengembalikan `false` dan tidak
mengubah apa-apa:

    Ana cannot withdraw 700.
    Ana sent 300 to Budi.
    Budi cannot send 900.
    Ana      200
    Budi     500

### Soal 2 — Fungsi daftar tambahan

Buka `exercises/32/homework/02-list-more.c`. Tambahkan `list_sum`,
`list_contains` dan `list_remove_at` ke `struct int_list`:

    [3, 1, 4, 1, 5, 9, 2, 6] (8 used, capacity 8)
    Sum: 31
    Contains 9: 1
    Contains 7: 0
    Removed index 0: 1
    Removed index 99: 0
    [1, 4, 1, 5, 9, 2, 6] (7 used, capacity 8)

### Soal 3 — Perbaiki monster

Buka `exercises/32/homework/03-fix-monster.c`. Ada satu error compile
dan tiga bug memori: ukuran yang salah, leak, dan use after free.
Perbaiki error-nya, lalu pakai `-g -fsanitize=address` untuk menemukan
sisanya, satu laporan demi satu, sampai ia mencetak ini tanpa laporan:

    Slime: 12 HP
    Slime: 5 HP
    Big slime: 5 HP
    Big slime: 0 HP

### Soal 4 — Nama terurut

Buka `exercises/32/homework/04-name-list.c`. Tulis
`struct string_list` dengan `char **items`, dan fungsi-fungsinya
`string_list_init`, `string_list_append` (yang menyimpan salinan) dan
`string_list_free`. Baca nama sampai akhir input, lewati baris kosong,
urutkan dengan `qsort` lalu cetak:

    1. Ana
    2. Budi
    3. Keiko
    4. Mei
    5. Rina
    5 names, capacity 8

### Tantangan — Menghitung kata

Buka `exercises/32/homework/05-word-tally.c`. Hitung kata-kata di
input dengan `struct word_count { char *word; int count; }` dalam
`struct word_list` yang bisa membesar, lalu urutkan dengan `qsort` dan
cetak setiap kata dengan hitungannya. Input dan output-nya ada di
file-nya. Periksa dengan AddressSanitizer.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](32-structs-and-pointers-solutions.html).
