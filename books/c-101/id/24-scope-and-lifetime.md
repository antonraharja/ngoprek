# 24. Scope dan masa hidup

Bab 16 mendeklarasikan variabel di dalam `if` dan tidak bisa memakainya
sesudah kurung kurawal penutup. Bab 18 mengalami hal yang sama dengan
penghitung `for`, dan Bab 21 mencatat bahwa setiap fungsi punya
variabelnya sendiri. Ketiganya adalah satu aturan, dan bab ini
membahasnya secara lengkap. Setiap variabel punya dua sifat:

- **Scope**: bagian kode sumber tempat namanya bisa dipakai.
- **Masa hidup** (*lifetime*): rentang waktu, selama program berjalan,
  ketika variabel itu ada dan menyimpan nilainya.

Untuk sebagian besar variabel, keduanya berjalan bersama: variabel ada
selama program berada di dalam bloknya. Bab ini juga membahas
pengecualiannya: variabel global dan variabel `static`. Setiap contoh
adalah program lengkap di `exercises/24/`.

## Block scope

**Blok** adalah kode di antara `{` dan `}` pasangannya: badan fungsi,
sebuah `if`, sebuah loop. Variabel yang dideklarasikan di dalam blok bisa
dipakai dari deklarasinya sampai akhir blok itu, dan tidak di tempat
lain. Ini disebut **block scope**, dan variabel seperti itu adalah
**variabel lokal**. Ini `exercises/24/01-blocks.c`:

```c
// Chapter 24 example: each variable exists from its declaration to the
// end of the block it is declared in.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o blocks exercises/24/01-blocks.c
// Run:     ./blocks

#include <stdio.h>

int main(void) {
    int total = 0;                      // until the end of main

    for (int i = 1; i <= 3; i++) {      // i: the whole for loop
        int doubled = i * 2;            // doubled: one round of the body
        total += doubled;
        printf("i = %d, doubled = %d, total = %d\n", i, doubled, total);
    }

    if (total > 10) {
        int extra = total - 10;         // extra: this if block only
        printf("%d over ten\n", extra);
    }

    printf("total = %d\n", total);
    return 0;
}
```

Output:

    i = 1, doubled = 2, total = 2
    i = 2, doubled = 4, total = 6
    i = 3, doubled = 6, total = 12
    2 over ten
    total = 12

Komentarnya menandai setiap scope:

- **`total`** dideklarasikan di blok `main`, jadi bisa dipakai di mana
  saja di `main` sesudah deklarasinya, termasuk di dalam loop dan `if`.
  Blok dalam bisa melihat variabel dari blok-blok di sekitarnya.
- **`i`** dideklarasikan di kepala `for`. Scope-nya seluruh loop:
  kondisi, langkah, dan badannya. Sesudah loop, `i` tidak dikenal
  (Bab 18).
- **`doubled`** dideklarasikan di badan loop. Setiap putaran masuk lagi
  ke blok itu, jadi setiap putaran membuat `doubled` lagi, dengan nilai
  awal yang baru. Nilainya tidak terbawa ke putaran berikutnya.
- **`extra`** hanya ada di dalam blok `if`. Sesudah `}`, namanya tidak
  dikenal lagi (Bab 16).

Memakai nama di luar scope-nya adalah error, bukan warning: GCC berhenti
dengan `'extra' undeclared (first use in this function)`. Perbaikannya
selalu sama: kalau sebuah nilai dibutuhkan sesudah blok, deklarasikan
variabelnya **sebelum** blok dan di dalam blok cukup beri nilai.

Kebalikannya adalah kebiasaan yang baik: **deklarasikan setiap variabel
di blok terkecil yang cukup**. Variabel yang hanya dibutuhkan satu loop
tempatnya di dalam loop itu. Dengan begitu ia tidak bisa terubah tanpa
sengaja di tempat lain, dan pembaca tahu di mana mencari setiap
pemakaiannya.

## Setiap fungsi punya variabelnya sendiri

Badan fungsi juga sebuah blok. Variabel lokalnya, dan parameternya,
milik fungsi itu. Ini `exercises/24/02-own-variables.c`:

```c
// Chapter 24 example: every function has its own local variables,
// and they start again on every call.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o own-variables exercises/24/02-own-variables.c
// Run:     ./own-variables

#include <stdio.h>

int sum_to(int n) {
    int total = 0;
    for (int i = 1; i <= n; i++) {
        total += i;
    }
    return total;
}

void visit(void) {
    int visits = 0;
    visits++;
    printf("Visit number %d\n", visits);
}

int main(void) {
    int total = sum_to(10);
    printf("1 + 2 + ... + 10 = %d\n", total);

    total = 99;
    printf("sum_to(4) = %d, main's total is still %d\n", sum_to(4), total);

    visit();
    visit();
    visit();
    return 0;
}
```

Output:

    1 + 2 + ... + 10 = 55
    sum_to(4) = 10, main's total is still 99
    Visit number 1
    Visit number 1
    Visit number 1

Dua hal yang terlihat:

- **Nama sama, variabel berbeda.** `main` dan `sum_to` sama-sama punya
  `total`. Keduanya tidak saling menyentuh: `sum_to` mengisi `total`
  miliknya dengan 0 lalu menambahinya, dan `total` milik `main` tetap
  99. Jadi kamu bisa memilih nama di dalam fungsi tanpa memeriksa setiap
  fungsi lain.
- **Variabel lokal mulai dari awal di setiap pemanggilan.** `visit`
  membuat `visits`, mengisinya dengan 0, menambah satu, dan mencetak 1.
  Saat fungsi selesai, `visits` hilang. Pemanggilan berikutnya membuat
  yang baru, lagi-lagi mulai dari 0. Variabel lokal tidak bisa mengingat
  apa pun dari satu pemanggilan ke pemanggilan berikutnya.

**Parameter adalah variabel lokal** yang mulai dengan nilai
argument-nya. Itu pass by value dari Bab 21, dilihat dari dalam: `n` di
`sum_to` adalah variabel lokal `sum_to`, diisi salinan argument saat
pemanggilan dimulai dan hilang saat fungsi selesai.

Fungsi juga tidak bisa melihat variabel lokal milik pemanggilnya.
`sum_to` tidak bisa membaca `total` milik `main`, dan `main` tidak bisa
membaca `i` milik `sum_to`. Kalau fungsi butuh sebuah nilai, ia
menerimanya sebagai parameter; kalau pemanggil butuh hasil, fungsi
mengembalikannya.

## Shadowing: nama yang sama di blok dalam

Sebuah blok boleh mendeklarasikan variabel dengan nama yang sama dengan
variabel di blok luar. Di dalam blok dalam, nama itu lalu berarti
variabel dalam, dan yang luar tersembunyi. Ini disebut **shadowing**, dan
hampir selalu merupakan kesalahan. Ini `exercises/24/03-shadowing.c`:

```c
// Chapter 24 example: a variable in an inner block hides one with the
// same name outside it. This compiles without warnings with the usual
// flags. Add -Wshadow to see the problem:
//   gcc -std=c17 -Wall -Wextra -pedantic -Wshadow -o shadowing exercises/24/03-shadowing.c
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o shadowing exercises/24/03-shadowing.c
// Run:     ./shadowing

#include <stdio.h>

int main(void) {
    int score = 72;
    int bonus = 0;

    if (score >= 60) {
        int bonus = 15;
        printf("Bonus inside the if: %d\n", bonus);
    }

    printf("Bonus after the if: %d\n", bonus);
    printf("Final score: %d\n", score + bonus);
    return 0;
}
```

Output:

    Bonus inside the if: 15
    Bonus after the if: 0
    Final score: 72

Programnya bermaksud mengisi bonus dengan 15. `int` di depan
`bonus = 15` mengubah assignment itu menjadi **deklarasi** `bonus` kedua,
yang hanya ada di dalam `if`. Variabel itulah yang mendapat 15, dicetak,
lalu hilang di `}`. `bonus` yang luar tidak pernah disentuh.

Ini perbaikan dari Bab 16 yang salah jalan: deklarasikan sebelum blok,
**beri nilai** di dalamnya. Satu kata tambahan, `int`, mengubah
assignment itu menjadi variabel baru.

`-Wall -Wextra` tidak melaporkan shadowing, karena itu C yang sah dan
kadang dilakukan dengan sengaja. GCC punya opsi tersendiri untuk itu,
`-Wshadow`:

    gcc -std=c17 -Wall -Wextra -pedantic -Wshadow -o shadowing exercises/24/03-shadowing.c

dan dengan opsi itu:

    exercises/24/03-shadowing.c: In function 'main':
    exercises/24/03-shadowing.c:16:13: warning: declaration of 'bonus' shadows a previous local [-Wshadow]
       16 |         int bonus = 15;
          |             ^~~~~
    exercises/24/03-shadowing.c:13:9: note: shadowed declaration is here
       13 |     int bonus = 0;
          |         ^~~~~

Warning-nya menunjuk ke deklarasi dalam, dan note-nya ke deklarasi yang
disembunyikannya. Hapus `int` di baris 16, dan skor akhirnya menjadi 87.

Aturan untuk kodemu sendiri: **jangan memakai ulang sebuah nama di blok
dalam**. Kalau program mencetak nilai yang seharusnya berubah tapi
tidak, variabel yang ter-shadow adalah salah satu hal pertama yang perlu
diperiksa. Menambahkan `-Wshadow` ke baris compile menemukan semuanya.

::: try-this
Perbaiki `exercises/24/03-shadowing.c` dengan menghapus `int` di dalam
`if`. Compile dengan `-Wshadow` sampai tidak ada warning, dan periksa
bahwa skor akhirnya 87.
:::

## Variabel global

Variabel yang dideklarasikan **di luar** semua fungsi adalah **variabel
global**. Scope-nya adalah sisa file, mulai dari deklarasinya, jadi
setiap fungsi di bawahnya bisa membaca dan mengubahnya. Ini
`exercises/24/04-global.c`:

```c
// Chapter 24 example: a global variable, which every function can read
// and change.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o global exercises/24/04-global.c
// Run:     ./global

#include <stdbool.h>
#include <stdio.h>

int gold = 0;

void earn(int amount) {
    gold += amount;
}

bool spend(int amount) {
    if (amount > gold) {
        return false;
    }
    gold -= amount;
    return true;
}

int main(void) {
    earn(30);
    if (spend(12)) {
        puts("Bought a potion.");
    }
    if (!spend(25)) {
        puts("Not enough gold for a sword.");
    }
    printf("Gold left: %d\n", gold);
    return 0;
}
```

Output:

    Bought a potion.
    Not enough gold for a sword.
    Gold left: 18

Program ini berhasil, dan tampak praktis: tanpa parameter, tanpa nilai
kembalian. Ini juga awal dari kebanyakan bug yang sulit dicari di
program yang lebih besar:

- **Fungsi mana pun bisa mengubahnya.** Kalau `gold` bernilai salah,
  pelakunya bisa fungsi mana saja di file itu. Dengan variabel lokal,
  pelakunya salah satu baris di bloknya sendiri.
- **Pemanggilannya menyembunyikan apa yang terjadi.** `earn(30);` tidak
  memperlihatkan bahwa ia mengubah `gold`. Kamu harus membaca badan
  `earn` untuk tahu.
- **Nama bisa bertabrakan.** Variabel lokal bernama `gold` di fungsi
  mana pun menyembunyikan yang global (shadowing lagi), dan `-Wshadow`
  melaporkan `shadows a global declaration`.
- **Fungsinya tidak bisa dipakai ulang.** `earn` hanya bekerja pada
  satu `gold` itu. Pemain kedua dengan gold-nya sendiri butuh satu set
  fungsi lagi.

Toko yang sama, ditulis tanpa variabel global, ada di
`exercises/24/05-no-global.c`:

```c
// Chapter 24 example: the same shop without a global variable. gold
// belongs to main; the functions get it as a parameter and return
// what changes.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o no-global exercises/24/05-no-global.c
// Run:     ./no-global

#include <stdbool.h>
#include <stdio.h>

int earn(int gold, int amount) {
    return gold + amount;
}

bool can_afford(int gold, int price) {
    return price <= gold;
}

int main(void) {
    int gold = 0;

    gold = earn(gold, 30);
    if (can_afford(gold, 12)) {
        gold -= 12;
        puts("Bought a potion.");
    }
    if (!can_afford(gold, 25)) {
        puts("Not enough gold for a sword.");
    }
    printf("Gold left: %d\n", gold);
    return 0;
}
```

Output-nya sama. Sekarang `gold` milik `main`, dan setiap baris yang
mengubahnya ada di `main` dan diawali `gold =` atau `gold -=`. Fungsinya
hanya menghitung: menerima nilai lalu menyerahkan satu nilai kembali.
`spend` punya dua hasil, "berhasil atau tidak" dan "jumlah yang baru".
Fungsi mengembalikan satu nilai, jadi ia menjadi `can_afford`, dan
`main` yang melakukan pengurangannya. Bab 26 menunjukkan cara fungsi
mengubah variabel pemanggilnya secara langsung, dan Bab 31 cara
menyimpan nilai-nilai yang saling terkait bersama di dalam struct.

Dua perbedaan antara variabel global dan lokal, selain scope:

- **Variabel global hidup selama programnya hidup.** Ia sudah ada
  sebelum `main` mulai dan sampai program selesai.
- **Variabel global tanpa nilai awal mulai dari 0.** Variabel lokal
  tanpa nilai awal berisi nilai yang tidak bisa ditebak (Bab 11). Buku
  ini tetap memberi setiap variabel nilai awal.

Pegangan praktis: **hindari variabel global**. Berikan nilai sebagai
parameter dan kembalikan hasilnya. Konstanta global tidak masalah, karena
tidak ada yang bisa mengubahnya.

## Variabel lokal `static`: mengingat antar-pemanggilan

Kadang sebuah fungsi memang perlu mengingat sesuatu dari satu
pemanggilan ke pemanggilan berikutnya: sebuah penghitung, nomor terakhir
yang dibagikan. Variabel lokal biasa tidak bisa, seperti yang
diperlihatkan `visit`. Variabel global bisa, tapi lalu setiap fungsi bisa
mengubahnya. **Variabel lokal `static`** punya kedua sifat yang kamu
inginkan: scope variabel lokal dan masa hidup variabel global. Ini
`exercises/24/06-static-counter.c`:

```c
// Chapter 24 example: a static local variable keeps its value between
// calls.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o static-counter exercises/24/06-static-counter.c
// Run:     ./static-counter

#include <stdio.h>

void visit_plain(void) {
    int visits = 0;
    visits++;
    printf("plain:  visit %d\n", visits);
}

void visit_static(void) {
    static int visits = 0;
    visits++;
    printf("static: visit %d\n", visits);
}

int main(void) {
    for (int i = 0; i < 3; i++) {
        visit_plain();
        visit_static();
    }
    return 0;
}
```

Output:

    plain:  visit 1
    static: visit 1
    plain:  visit 1
    static: visit 2
    plain:  visit 1
    static: visit 3

Satu-satunya perbedaan adalah kata `static`. Kata itu mengubah dua hal:

- **Variabelnya dibuat sekali**, sebelum program mulai, dan hidup sampai
  program selesai. Kembali dari fungsi tidak menghancurkannya.
- **`= 0` berjalan sekali**, pada saat itu, bukan di setiap pemanggilan.
  Itu sebabnya pemanggilan kedua melihat 1 dan menjadikannya 2.

Scope-nya tidak berubah: nama `visits` tetap hanya bisa dipakai di dalam
`visit_static`. Tidak ada fungsi lain yang bisa menjangkaunya.

Karena nilai awalnya ditetapkan sebelum program berjalan, nilai itu harus
konstanta. Memakai parameter adalah error:

```c
int count_from(int start) {
    static int next = start;
    ...
```

    st.c: In function 'count_from':
    st.c:4:23: error: initializer element is not constant
        4 |     static int next = start;
          |                       ^~~~~

Pakai variabel lokal `static` seperlunya saja. Fungsi yang punya variabel
seperti itu memberi jawaban berbeda setiap kali dipanggil dengan
argument yang sama, sehingga lebih sulit diuji dan dipahami. Penghitung
tiket atau pemeriksaan "pemanggilan pertama" adalah pemakaian yang baik.
Total berjalan yang dibutuhkan bagian lain program bukan: kembalikan
nilainya, atau simpan di pemanggil.

## Masa hidup: kapan variabel lokal hilang

Saat fungsi selesai, semua variabel lokalnya hilang, dan memori yang
dipakainya dipakai ulang oleh pemanggilan berikutnya. Dua hal mengikuti
dari situ.

**Fungsi tidak bisa menyerahkan array lokalnya sendiri.** Di C, fungsi
sama sekali tidak bisa mengembalikan array. Tulis fungsinya sehingga
pemanggil yang memiliki array-nya, dan fungsi yang mengisinya. Array
diberikan tanpa disalin (Bab 22), jadi fungsi bekerja pada elemen milik
pemanggil. Ini `exercises/24/07-array-owner.c`:

```c
// Chapter 24 example: the caller owns the array, the function fills it.
// A function cannot return an array, and its own local array is gone
// when it returns.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o array-owner exercises/24/07-array-owner.c
// Run:     ./array-owner

#include <stdio.h>

void fill_squares(int a[], size_t n) {
    for (size_t i = 0; i < n; i++) {
        int k = i + 1;
        a[i] = k * k;
    }
}

int main(void) {
    int squares[6] = {0};
    size_t count = sizeof(squares) / sizeof(squares[0]);

    fill_squares(squares, count);

    for (size_t i = 0; i < count; i++) {
        printf("%d ", squares[i]);
    }
    printf("\n");
    return 0;
}
```

Output:

    1 4 9 16 25 36 

`squares` adalah variabel lokal `main`, jadi ia hidup sampai `main`
selesai. `fill_squares` hanya bekerja padanya selama pemanggilan, dan
hasilnya tetap ada sesudahnya. `= {0}` memulai setiap elemen dari 0,
jadi array-nya berisi nilai yang diketahui bahkan sebelum diisi.

**Fungsi tidak boleh membagikan alamat variabel lokalnya.** Bab 26
memperkenalkan alamat. Kalau fungsi mengembalikan alamat salah satu
variabel lokalnya, pemanggil mendapat alamat memori yang sudah bukan
milik siapa pun. GCC memberi warning `function returns address of local
variable`, dan programnya membaca sampah atau crash. Bab 26 dan 29
kembali ke soal ini, dengan cara-cara yang benar.

## `static` di luar fungsi: privat untuk file itu

`static` punya arti kedua, di tingkat teratas file. Di depan variabel
global atau fungsi, artinya "hanya file ini yang bisa memakai nama ini":

```c
static int calls = 0;

static int twice(int n) {
    calls++;
    return n * 2;
}
```

Setiap program sejauh ini adalah satu file `.c`, jadi ini belum mengubah
apa pun yang bisa kamu lihat. Bab 25 memecah program menjadi beberapa
file sumber. Di sana, fungsi tanpa `static` bisa dipanggil dari file
lain, dan fungsi `static` adalah pembantu privat milik file-nya sendiri.
Dua file lalu bisa masing-masing punya pembantu `static` dengan nama
yang sama tanpa bertabrakan.

## Ringkasan

| Jenis | Dideklarasikan | Scope | Masa hidup | Tanpa nilai awal |
|---|---|---|---|---|
| Variabel lokal | di dalam blok | sampai akhir blok | selama bloknya berjalan | tidak bisa ditebak |
| Parameter | di kepala fungsi | badan fungsi | satu pemanggilan | nilai argument-nya |
| Lokal `static` | di dalam blok, dengan `static` | sampai akhir blok | seluruh program | 0 |
| Variabel global | di luar semua fungsi | sisa file | seluruh program | 0 |

Dalam praktiknya:

- Deklarasikan variabel di blok terkecil yang cukup.
- Jangan memakai ulang nama di blok dalam; `-Wshadow` menemukan
  kasusnya.
- Berikan nilai sebagai parameter dan kembalikan hasilnya, alih-alih
  memakai variabel global.
- Pakai lokal `static` hanya untuk nilai yang harus disimpan satu fungsi
  antar-pemanggilan.

## PR

File PR ada di `exercises/24/homework/`. Soal 2 berjenis "perbaiki
error" dan tidak bisa di-compile apa adanya. Yang lain bisa di-compile
dan dijalankan.

::: homework
### Soal 1 — Tebak output-nya

Buka `exercises/24/homework/01-predict.c`. **Jangan jalankan dulu.**
Baca, lalu tulis lima baris yang dicetaknya, `A:` sampai `E:`, di
komentar di bagian atas. Lalu compile dan jalankan. Untuk setiap baris
yang tebakannya salah, cari aturan dari bab ini yang menjelaskannya.

### Soal 2 — Perbaiki error scope

Buka `exercises/24/homework/02-fix-scope.c`. File ini tidak bisa
di-compile: setiap error adalah variabel yang dipakai di luar scope-nya.
Perbaiki semuanya, sehingga program di-compile tanpa warning dan
mencetak:

    Checked 5 scores
    Best score: 90
    3 of 5 passed

### Soal 3 — Buang variabel global

Buka `exercises/24/homework/03-remove-global.c`. Programnya berhasil,
tapi keempat fungsinya memakai variabel global `lives`. Tulis ulang
tanpa variabel global: `lives` menjadi variabel lokal `main`, setiap
fungsi menerimanya sebagai parameter, dan fungsi yang mengubahnya
mengembalikan nilai yang baru. Output-nya harus tetap persis sama.

### Soal 4 — Tiket

Buka `exercises/24/homework/04-tickets.c`. Tulis `int next_ticket(void)`,
yang mengembalikan 1 di pemanggilan pertama, 2 di pemanggilan kedua, dan
seterusnya, dengan variabel lokal `static`. Di `main`, baca nama sampai
baris kosong atau akhir input, lalu cetak tiket untuk setiap nama:

    Name: Keiko
    Ticket 1: Keiko
    Name: Budi
    Ticket 2: Budi
    Name: 
    2 tickets given out.

### Tantangan — Berburu shadow

Buka `exercises/24/homework/05-shadow-hunt.c`. Program ini di-compile
tanpa warning, dan mencetak hasil yang salah. Compile dengan tambahan
`-Wshadow`, pakai warning-nya untuk menemukan kedua bug, lalu perbaiki,
sehingga program di-compile tanpa warning bahkan dengan `-Wshadow` dan
mencetak:

    New highest on day 2: 24
    New highest on day 4: 26
    Total 156, average 22.3, highest 26
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](24-scope-and-lifetime-solutions.html).
