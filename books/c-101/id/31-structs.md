# 31. Struct

Seorang pemain dalam game punya nama, hit point dan level. Sejauh ini
masing-masing adalah variabel tersendiri, dan daftar pemain adalah satu
array per bagian: array paralel dari Bab 23, yang hanya dijaga tetap
sejalan oleh ketelitianmu. Proyek 4 menyimpan ruangannya dengan cara
itu, dan proyek 5 kata dan hitungannya, itu sebabnya `qsort` tidak bisa
mengurutkannya.

**Struct** menaruh beberapa nilai dengan tipe berbeda ke dalam satu
nilai dengan satu nama. Bab ini membahas:

1. Mendefinisikan tipe struct dan mendeklarasikan variabelnya.
2. Memberi struct nilai awal, dan membaca serta mengubah member dengan
   `.`.
3. Menyalin seluruh struct dengan `=`.
4. Struct yang berisi array dan struct lain, dan array of struct.
5. Mengirim struct ke fungsi dan mengembalikannya.
6. Membandingkan struct, dan ukurannya.
7. Mengurutkan array of struct dengan `qsort`.

Contoh-contohnya ada di `exercises/31/`.

## Mendefinisikan tipe struct

Ini `exercises/31/01-player.c`:

```c
// Chapter 31 example: a struct type, struct player, that keeps a name,
// hit points and a level together. Three ways to give a struct its
// first values, and the . operator to read and change one member.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o player exercises/31/01-player.c
// Run:     ./player

#include <stdio.h>

struct player {
    char name[20];
    int hp;
    int level;
};

int main(void) {
    struct player hero = {"Keiko", 30, 2};      // in member order
    struct player rival = {.level = 3, .name = "Budi", .hp = 25};
    struct player empty = {0};                  // every member 0

    printf("%s: %d HP, level %d\n", hero.name, hero.hp, hero.level);
    printf("%s: %d HP, level %d\n", rival.name, rival.hp, rival.level);
    printf("\"%s\": %d HP, level %d\n", empty.name, empty.hp, empty.level);

    hero.hp -= 12;
    rival.level++;
    printf("%s now has %d HP; %s is level %d\n", hero.name, hero.hp, rival.name, rival.level);
    return 0;
}
```

Output:

    Keiko: 30 HP, level 2
    Budi: 25 HP, level 3
    "": 0 HP, level 0
    Keiko now has 18 HP; Budi is level 4

Definisi di bagian atas:

```c
struct player {
    char name[20];
    int hp;
    int level;
};
```

- **Ia membuat tipe, bukan variabel.** Belum ada memori yang disiapkan.
  Ia menyatakan bahwa nilai bertipe `struct player` terdiri dari array
  `char` berisi 20, sebuah `int` dan sebuah `int` lagi, dengan urutan
  itu. Bagian-bagiannya disebut **member** (sebagian buku menyebutnya
  field).
- **Nama tipenya `struct player`**, dua kata. `player` saja adalah
  **tag**, bukan tipe, jadi variabel dideklarasikan sebagai
  `struct player hero;`. Bab 33 menunjukkan `typedef`, yang memberi
  tipe nama satu kata; sampai saat itu setiap deklarasi menulis
  `struct`.
- **Definisinya diakhiri `;`** sesudah kurung kurawal tutup, tidak
  seperti fungsi. Ini salah ketik yang paling sering dengan struct.
- **Ia ditaruh di atas fungsi yang memakainya**, biasanya tepat sesudah
  baris `#include`. Tipe struct yang dipakai beberapa file `.c` masuk
  ke header, dan itu sebabnya header punya include guard (Bab 25):
  definisi struct yang sama hanya boleh muncul sekali dalam satu file.

Setiap member punya tipenya sendiri, dan nama member hanya perlu
berbeda di dalam satu struct: dua tipe struct boleh sama-sama punya
member bernama `name`.

Kalau `;` sesudah definisi lupa ditulis, error muncul di baris
berikutnya, karena compiler masih membaca struct-nya:

    exercises/31/01-player.c:15:1: error: expected ';', identifier or '(' before 'int'
       15 | int main(void) {
          | ^~~

Menulis `player` tanpa `struct` juga error, dan GCC menyebutkan apa
yang kurang:

    exercises/31/01-player.c: In function 'main':
    exercises/31/01-player.c:18:5: error: unknown type name 'player'; use 'struct' keyword to refer to the type
       18 |     player empty = {0};
          |     ^~~~~~
          |     struct 

(Beberapa error lagi menyusul dari error itu, untuk setiap pemakaian
`empty`. Perbaiki yang pertama lalu compile lagi, seperti di Bab 10.)

## Nilai awal

Struct diinisialisasi dengan daftar dalam kurung kurawal, seperti
array. Ada tiga bentuk:

- **Posisional**: `{"Keiko", 30, 2}` memberi nilai menurut urutan
  member: `name`, `hp`, `level`.
- **Designated**: `{.level = 3, .name = "Budi", .hp = 25}` menyebut
  setiap member dengan `.`. Urutannya tidak penting, dan kodenya
  menyatakan nilai mana untuk apa. Buku ini memakai bentuk ini mulai
  sekarang.
- **`{0}`**: setiap member nol. Untuk array `char` itu berarti string
  kosong.

Member yang tidak disebut di daftar diisi nol, dalam bentuk apa pun.
Dengan designated initializer itu terjadi diam-diam dan memang
disengaja: `{.name = "Ana"}` adalah pemain dengan 0 HP di level 0.
Dengan bentuk posisional, `-Wextra` memberi warning, karena nilai yang
terlupa kemungkinan besar sebuah kesalahan. Dengan `{"Keiko", 30}`:

    exercises/31/01-player.c: In function 'main':
    exercises/31/01-player.c:16:12: warning: missing initializer for field 'level' of 'struct player' [-Wmissing-field-initializers]
       16 |     struct player hero = {"Keiko", 30};
          |            ^~~~~~
    exercises/31/01-player.c:12:9: note: 'level' declared here
       12 |     int level;
          |         ^~~~~

Struct yang dideklarasikan tanpa daftar sama sekali,
`struct player hero;`, sama seperti variabel lokal lain yang belum
diinisialisasi: member-nya berisi apa pun yang ada di memori sebelumnya
(Bab 11). Beri setiap struct sebuah daftar, setidaknya `{0}`.

## Membaca dan mengubah member

`hero.name`, `hero.hp` dan `hero.level` adalah member dari `hero`.
Tanda `.` adalah operator **akses member**: di kirinya nilai struct, di
kanannya nama member. Hasilnya adalah variabel bertipe member itu, dan
bisa dipakai di mana pun variabel seperti itu bisa dipakai:

- `hero.hp -= 12;` mengubah satu `int`. Member lain tetap.
- `rival.level++;` menambah 1 ke level. `.` mengikat lebih kuat dari
  `++`, jadi yang berubah `rival.level`, bukan `rival`.
- `hero.name` adalah array `char`, jadi dikirim ke `printf` dengan `%s`
  seperti yang lain.

Karena `name` adalah array, aturan Bab 22 berlaku: ia tidak bisa
di-assign dengan `=`. `original.name = "Mei";` menghasilkan:

    exercises/31/02-copy.c: In function 'main':
    exercises/31/02-copy.c:20:19: error: assignment to expression with array type
       20 |     original.name = "Mei";
          |                   ^

Teks baru masuk ke member array `char` dengan `snprintf`, sama seperti
ke array `char` lainnya:

```c
snprintf(hero.name, sizeof(hero.name), "%s", "Mei");
```

`sizeof(hero.name)` adalah 20, ukuran member-nya.

::: try-this
Di `exercises/31/01-player.c`, tambahkan pemain keempat dengan
`{.name = "Ana", .level = 5}` lalu cetak. Berapa HP-nya? Lalu ganti ke
bentuk posisional `{"Ana", 5}`. Warning apa yang muncul, dan ke member
mana angka 5 masuk?
:::

## Menyalin struct dengan `=`

Array tidak bisa di-assign (Bab 22). Struct bisa, bahkan kalau berisi
array: `=` menyalin setiap member, byte demi byte. Ini
`exercises/31/02-copy.c`:

```c
// Chapter 31 example: = copies a whole struct, every member, including
// the char array inside it. The copy and the original are separate
// values afterwards.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o copy exercises/31/02-copy.c
// Run:     ./copy

#include <stdio.h>

struct player {
    char name[20];
    int hp;
    int level;
};

int main(void) {
    struct player original = {.name = "Keiko", .hp = 30, .level = 2};
    struct player saved = original;             // copies all 28 bytes

    original.hp = 5;
    original.name[0] = 'M';

    printf("original: %s, %d HP\n", original.name, original.hp);
    printf("saved:    %s, %d HP\n", saved.name, saved.hp);

    original = saved;                           // restore everything
    printf("restored: %s, %d HP\n", original.name, original.hp);
    return 0;
}
```

Output:

    original: Meiko, 5 HP
    saved:    Keiko, 30 HP
    restored: Keiko, 30 HP

- **`saved` adalah salinan**, bukan nama kedua untuk `original`.
  Mengubah `original.hp` dan huruf pertama `original.name` tidak
  mengubah `saved`. Seluruh array `name` ikut disalin, ke-20 `char`-nya.
- **`original = saved;`** mengembalikan setiap member dalam satu
  statement. Dengan array paralel, itu satu assignment per array dan
  sebuah `snprintf` untuk namanya.
- **`original.name[0]`** adalah elemen 0 dari array member: `.` dulu,
  lalu `[]`, dari kiri ke kanan.

Hanya `=` yang bekerja pada struct utuh. Aritmetika, `==` dan `printf`
bekerja pada member.

## Struct di dalam struct

Member boleh bertipe apa saja, termasuk array dan tipe struct lain yang
didefinisikan sebelumnya. Ini `exercises/31/03-nested.c`:

```c
// Chapter 31 example: a struct that holds an array and another struct.
// Member access chains from left to right: s.born.year, s.scores[1].
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o nested exercises/31/03-nested.c
// Run:     ./nested

#include <stdio.h>

struct date {
    int year;
    int month;
    int day;
};

struct student {
    char name[20];
    struct date born;
    int scores[3];
};

int main(void) {
    struct student ana = {
        .name = "Ana",
        .born = {.year = 2011, .month = 4, .day = 9},
        .scores = {78, 85, 91},
    };

    ana.scores[0] = 80;
    ana.born.day++;

    printf("%s, born %d-%02d-%02d\n", ana.name, ana.born.year, ana.born.month, ana.born.day);
    int total = 0;
    for (size_t i = 0; i < 3; i++) {
        printf("Test %zu: %d\n", i + 1, ana.scores[i]);
        total += ana.scores[i];
    }
    printf("Total: %d\n", total);
    return 0;
}
```

Output:

    Ana, born 2011-04-10
    Test 1: 80
    Test 2: 85
    Test 3: 91
    Total: 256

- **`ana.born` adalah `struct date`**, jadi `ana.born.year` adalah
  `year`-nya. Rantainya dibaca dari kiri: di `ana`, member `born`; di
  dalamnya, member `year`.
- **`ana.scores[i]`** adalah elemen `i` dari array member.
- **Initializer-nya bersarang dengan cara yang sama**: `.born` mendapat
  daftarnya sendiri dalam kurung kurawal, dan `.scores` daftar array.
  Koma sesudah item terakhir diperbolehkan, dan membuat penambahan
  member cukup satu baris.
- **`%02d`** mengisi bulan dan hari sampai dua digit dengan nol
  (Bab 9).

`struct date` harus didefinisikan sebelum `struct student`, karena
compiler butuh ukurannya untuk menyusun `struct student`.

## Array of struct

Array bisa menyimpan struct seperti tipe lain. Bab 23 menyimpan pemain
dalam dua array paralel, `names` dan `scores`, dan mengingatkan bahwa
tidak ada yang menjaga keduanya tetap bersama. Ini program yang sama
dengan satu array of struct, `exercises/31/04-array-of-structs.c`:

```c
// Chapter 31 example: exercises/23/08-parallel.c with one array of
// structs instead of two parallel arrays. players[i] is one player, and
// its name and score can no longer get out of step.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o array-of-structs exercises/31/04-array-of-structs.c
// Run:     ./array-of-structs

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

struct entry {
    char name[20];
    int score;
};

int main(void) {
    struct entry players[4] = {
        {"Ana", 82},
        {"Budi", 67},
        {"Keiko", 91},
        {"Mei", 74},
    };
    size_t count = sizeof(players) / sizeof(players[0]);
    char line[50] = "";

    size_t best = 0;
    for (size_t i = 0; i < count; i++) {
        printf("%-6s %3d\n", players[i].name, players[i].score);
        if (players[i].score > players[best].score) {
            best = i;
        }
    }
    printf("Best: %s with %d\n", players[best].name, players[best].score);

    printf("Look up a player: ");
    if (fgets(line, sizeof line, stdin) == NULL) {
        printf("\n");
        return 1;
    }
    line[strcspn(line, "\n")] = '\0';

    bool found = false;
    for (size_t i = 0; i < count; i++) {
        if (strcmp(players[i].name, line) == 0) {
            printf("%s has %d points\n", players[i].name, players[i].score);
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

Satu kali jalan:

    Ana     82
    Budi    67
    Keiko   91
    Mei     74
    Best: Keiko with 91
    Look up a player: Keiko
    Keiko has 91 points

- **`players[i]` adalah satu `struct entry`**, dan `players[i].score`
  skornya: `[]` dulu, lalu `.`.
- **Daftarnya punya satu pasang kurung kurawal per elemen.** Nilai
  posisional tidak masalah di sini: setiap elemen punya tepat dua
  member, jadi semua nilai diberikan dan `-Wextra` tidak memberi
  warning. Untuk struct yang lebih besar, tulis nama member-nya.
- **`sizeof(players) / sizeof(players[0])`** bekerja seperti untuk
  array apa pun: `sizeof(players[0])` adalah ukuran satu struct.
- **Memindahkan pemain memindahkan semua tentangnya.** Sort yang
  menukar `players[i]` dan `players[j]` dengan satu `struct entry`
  sementara menukar nama dan skor sekaligus, pekerjaan yang di tantangan
  Bab 23 butuh dua penukaran.

Mulai sekarang, daftar record adalah array of struct. Array paralel
hanya tetap berguna kalau bagian-bagiannya memang daftar terpisah.

::: try-this
Tambahkan selection sort ke `exercises/31/04-array-of-structs.c` yang
menaruh skor tertinggi di depan. Penukarannya cukup tiga baris dengan
satu `struct entry temp`. Cetak tabelnya sesudah sort.
:::

## Struct dan fungsi

Struct bisa menjadi parameter dan nilai kembalian. Keduanya adalah
**salinan**, seperti `int` dan tidak seperti array: fungsi mendapat
struct-nya sendiri, dan mengembalikan struct utuh. Ini
`exercises/31/05-functions.c`:

```c
// Chapter 31 example: structs as parameters and return values. Both
// are copies: a function that changes its parameter changes its own
// copy, and a function that builds a struct returns all of it.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o functions exercises/31/05-functions.c
// Run:     ./functions

#include <stdio.h>

struct player {
    char name[20];
    int hp;
    int level;
};

// Returns a new player at level 1 with full hit points.
struct player make_player(const char *name) {
    struct player p = {.hp = 20, .level = 1};
    snprintf(p.name, sizeof(p.name), "%s", name);
    return p;
}

void print_player(struct player p) {
    printf("%-8s HP %3d  level %d\n", p.name, p.hp, p.level);
}

// Does not work: p is a copy, and the copy ends when the function returns.
void heal_copy(struct player p, int amount) {
    p.hp += amount;
}

// Returns the player one level higher, with 5 more hit points.
struct player level_up(struct player p) {
    p.level++;
    p.hp += 5;
    return p;
}

int main(void) {
    struct player hero = make_player("Keiko");
    print_player(hero);

    heal_copy(hero, 10);
    print_player(hero);

    hero = level_up(hero);
    print_player(hero);
    return 0;
}
```

Output:

    Keiko    HP  20  level 1
    Keiko    HP  20  level 1
    Keiko    HP  25  level 2

- **`make_player` mengembalikan struct.** Ia mengisi `struct player`
  lokal dan mengembalikannya; pemanggil menerima salinan seluruh
  nilainya. Ini bukan kesalahan Bab 26: fungsinya mengembalikan
  struct-nya sendiri, bukan alamatnya, jadi tidak ada yang menunjuk ke
  panggilan yang sudah selesai. Fungsi yang harus menyerahkan beberapa
  nilai sekarang bisa mengembalikannya dalam satu struct.
- **`print_player`** adalah fungsi pembantu yang biasa untuk mencetak
  struct. `printf` tidak punya konversi untuk struct, jadi setiap
  program yang memakai struct menulis fungsi seperti ini sekali dan
  memanggilnya di mana-mana.
- **`heal_copy` tidak mengubah apa-apa.** `p` adalah salinan `hero`,
  dibuat saat pemanggilan. Menambah `p.hp` mengubah salinannya, dan
  salinan itu berakhir bersama fungsinya. Sama seperti parameter `int`
  (Bab 21).
- **`level_up` mengembalikan salinan yang sudah diubah**, dan
  `hero = level_up(hero);` menyimpannya. Itu satu cara mengubah struct
  lewat fungsi. Bab 32 menunjukkan cara lainnya: kirim pointer ke
  struct-nya.

Setiap pemanggilan menyalin seluruh struct: 28 byte di sini, biaya yang
tidak perlu dihitung. Struct dengan array 1000 elemen juga disalin
utuh di setiap pemanggilan. Bab 32 mengirim struct besar lewat pointer.

## Membandingkan struct

`=` bekerja pada struct utuh, `==` tidak. Dengan
`bool a_is_b = a == b;` di `exercises/31/06-compare.c`:

    exercises/31/06-compare.c: In function 'main':
    exercises/31/06-compare.c:26:21: error: invalid operands to binary == (have 'struct player' and 'struct player')
       26 |     bool a_is_b = a == b;
          |                     ^~

C tidak bisa tahu apa arti "sama" untuk sebuah struct. Dua pemain
dengan nama sama bisa berisi byte berbeda sesudah `'\0'` nama mereka,
jadi perbandingan byte demi byte akan menganggap mereka berbeda; dan
untuk nama, sama berarti `strcmp`, bukan array yang sama. Jadi program
yang menyatakan apa arti sama, dalam fungsi yang membandingkan member
satu per satu. Ini `exercises/31/06-compare.c`:

```c
// Chapter 31 example: C has no == for structs. Two structs are equal
// when every member is equal, so a function compares them one member
// at a time; strings with strcmp.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o compare exercises/31/06-compare.c
// Run:     ./compare

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

struct player {
    char name[20];
    int hp;
    int level;
};

bool same_player(struct player a, struct player b) {
    return strcmp(a.name, b.name) == 0 && a.hp == b.hp && a.level == b.level;
}

int main(void) {
    struct player a = {.name = "Keiko", .hp = 30, .level = 2};
    struct player b = a;
    struct player c = {.name = "Keiko", .hp = 30, .level = 3};

    bool a_is_b = same_player(a, b);
    bool a_is_c = same_player(a, c);
    printf("a and b: %d\n", a_is_b);
    printf("a and c: %d\n", a_is_c);
    return 0;
}
```

Output:

    a and b: 1
    a and c: 0

`&&` berhenti di member pertama yang berbeda (Bab 17). Fungsinya juga
bisa membandingkan hanya sebagian member, misalnya hanya nama, kalau
itu arti "pemain yang sama" di program tersebut. Kalau begitu, namanya
harus menyatakannya: `same_name`.

## Ukuran struct

`sizeof(struct player)` adalah jumlah byte yang dipakai satu nilai.
Paling sedikit jumlah semua member-nya, dan bisa lebih. Ini
`exercises/31/07-sizeof.c`:

```c
// Chapter 31 example: the size of a struct is at least the sum of its
// members, and can be more: the compiler adds padding so that each
// member starts at an address that suits its type.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o sizeof exercises/31/07-sizeof.c
// Run:     ./sizeof

#include <stddef.h>
#include <stdio.h>

struct player {
    char name[20];
    int hp;
    int level;
};

struct mixed {
    char tag;
    int value;
    char flag;
};

struct sorted {
    int value;
    char tag;
    char flag;
};

int main(void) {
    printf("struct player: %zu bytes\n", sizeof(struct player));
    printf("struct mixed:  %zu bytes\n", sizeof(struct mixed));
    printf("struct sorted: %zu bytes\n", sizeof(struct sorted));

    printf("mixed: tag at %zu, value at %zu, flag at %zu\n",
           offsetof(struct mixed, tag), offsetof(struct mixed, value),
           offsetof(struct mixed, flag));
    return 0;
}
```

Output:

    struct player: 28 bytes
    struct mixed:  12 bytes
    struct sorted: 8 bytes
    mixed: tag at 0, value at 4, flag at 8

`struct player` adalah 20 + 4 + 4 = 28 byte, tepat jumlahnya.
`struct mixed` berisi 1 + 4 + 1 = 6 byte data, tapi memakai 12.
Prosesor membaca `int` paling cepat dari alamat kelipatan 4, jadi
compiler menaruh `value` di offset 4 dan membiarkan byte 1 sampai 3
tidak terpakai. Celah itu disebut **padding**. Sesudah `flag`, 3 byte
padding lagi membuat ukurannya kelipatan 4, supaya di array of
`struct mixed` setiap `value` elemen juga tepat posisinya.
`offsetof(type, member)`, dari `<stddef.h>`, memberi posisi sebuah
member dalam byte dari awal struct.

`struct sorted` punya member yang sama dengan urutan berbeda, dan hanya
butuh 2 byte padding di akhir. Mengurutkan member dari yang terbesar ke
yang terkecil sering menghemat tempat. Untuk struct di buku ini
perbedaannya tidak sebanding dengan usahanya; yang penting:

- **Selalu pakai `sizeof`** untuk ukuran struct, jangan menjumlahkan
  member dengan tangan.
- **Padding adalah salah satu alasan tidak ada `==`**: byte padding
  berisi apa saja, dan dua struct yang sama bisa berbeda di situ.

## Mengurutkan struct dengan `qsort`

Proyek 5 tidak bisa memakai `qsort`, karena kata dan hitungannya ada di
dua array. Di array of struct, setiap elemen adalah sebuah kata **dan**
hitungannya, dan `qsort` memindahkan elemen utuh. Ini
`exercises/31/08-qsort.c`:

```c
// Chapter 31 example: qsort on an array of structs. Each element is a
// word and its count, so sorting moves both together. Highest count
// first; equal counts in alphabetical order.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o qsort-structs exercises/31/08-qsort.c
// Run:     ./qsort-structs

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct word_count {
    char word[20];
    int count;
};

// Negative when a comes first, positive when b comes first, 0 when equal.
int compare_word_counts(const void *a, const void *b) {
    struct word_count left = *(const struct word_count *) a;
    struct word_count right = *(const struct word_count *) b;
    if (left.count > right.count) {
        return -1;
    }
    if (left.count < right.count) {
        return 1;
    }
    return strcmp(left.word, right.word);
}

void print_word_counts(const struct word_count entries[], size_t count) {
    for (size_t i = 0; i < count; i++) {
        printf("%-6s %d\n", entries[i].word, entries[i].count);
    }
}

int main(void) {
    struct word_count words[6] = {
        {"night", 2},
        {"the", 5},
        {"cat", 2},
        {"and", 3},
        {"moon", 1},
        {"a", 3},
    };
    size_t count = sizeof(words) / sizeof(words[0]);

    qsort(words, count, sizeof(words[0]), compare_word_counts);
    print_word_counts(words, count);
    return 0;
}
```

Output:

    the    5
    a      3
    and    3
    cat    2
    night  2
    moon   1

- **`sizeof(words[0])`** adalah ukuran satu `struct word_count`, 24
  byte. `qsort` memindahkan blok sebesar itu, jadi kata dan hitungannya
  selalu ikut bersama.
- **Fungsi pembandingnya** mengikuti `compare_ints` dari Bab 27: ubah
  setiap `const void *` kembali ke tipe pointer sebenarnya,
  `const struct word_count *`, lalu ambil nilai yang ditunjuknya dengan
  `*`. Di sini itu menyalin setiap struct ke `left` dan `right`.
- **Dua kunci**: hitungan menentukan lebih dulu, dengan `>` dan `<`
  (tertinggi dulu, jadi `>` mengembalikan -1). Hanya kalau sama,
  `strcmp` yang menentukan; yang penting hanya tandanya.
- **`const struct word_count entries[]`** di `print_word_counts`:
  array of struct dikirim seperti array lain, sebagai pointer ke elemen
  pertamanya, dan `const` menyatakan fungsinya tidak mengubahnya.

Ini urutan proyek 5, dengan `qsort` sebagai pengganti selection sort
yang ditulis sendiri. Menyalin dua struct di setiap perbandingan tidak
masalah untuk 24 byte. Bab 32 menunjukkan cara membaca member lewat
pointer tanpa menyalin, dan cara menaruh kata-katanya sendiri di heap.

::: try-this
Tambahkan fungsi pembanding ke `exercises/31/08-qsort.c` yang
mengurutkan kata menurut abjad dan mengabaikan hitungannya. Panggil
`qsort` dengannya lalu cetak lagi.
:::

## PR

File PR ada di `exercises/31/homework/`. Setiap starter bisa langsung
di-compile dan dijalankan, kecuali Soal 3, yang berjenis "perbaiki
error".

::: homework
### Soal 1 — Persegi panjang

Buka `exercises/31/homework/01-rectangles.c`. Untuk
`struct rectangle { int width; int height; };`, tulis `area`,
`perimeter`, `scaled` (mengembalikan persegi panjang yang kedua sisinya
dikali sebuah faktor), `same_size` dan `print_rectangle`, masing-masing
menerima persegi panjangnya by value:

    3 x 4: area 12, perimeter 14
    6 x 8: area 48, perimeter 28
    small and big same size: 0
    big and other same size: 1

### Soal 2 — Nilai kelas

Buka `exercises/31/homework/02-class-scores.c`. Definisikan
`struct student` dengan nama dan array tiga nilai, isi array empat
siswa, dan tulis `student_average`. Cetak tabelnya dan siswa terbaik:

    Ana     78  85  91  average 84.7
    Budi    64  70  58  average 64.0
    Keiko   88  92  95  average 91.7
    Mei     90  72  81  average 81.0
    Best: Keiko

### Soal 3 — Perbaiki error struct

Buka `exercises/31/homework/03-fix-structs.c`. Program ini tidak bisa
di-compile. Temukan empat kesalahan dari bab ini dan perbaiki, tanpa
membuang fitur apa pun, sehingga ia mencetak:

    Lamp: 12 in stock
    Rope: 12 in stock
    Lamp and Rope are different items

### Soal 4 — Mengurutkan inventaris

Buka `exercises/31/homework/04-sort-items.c`. Urutkan array barang
dengan `qsort` dua kali: menurut harga, dengan harga sama diurutkan
menurut abjad, lalu menurut nilai stok (harga kali jumlah), terbesar
dulu. Output yang diharapkan ada di file-nya.

### Tantangan — Tanggal

Buka `exercises/31/homework/05-dates.c`. Definisikan `struct date` dan
tulis `is_leap_year`, `days_in_month`, `valid_date`, `next_day`,
`date_add` dan `print_date`. Baca sebuah tanggal dan jumlah hari, lalu
cetak tanggal sebanyak itu hari kemudian:

    Date (YYYY-MM-DD): 2023-12-30
    Days to add: 40
    2023-12-30 + 40 days = 2024-02-08
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](31-structs-solutions.html).
