# 11. Variabel dan tipe

Sejauh ini setiap nilai diketik langsung ke dalam panggilan `printf`. Cara itu
bisa dipakai, tapi nilai yang dibutuhkan di beberapa tempat harus diketik ulang
setiap kali, dan program tidak bisa mengingat apa pun dari satu baris ke baris
berikutnya. **Variabel** mengatasi keduanya. Variabel adalah tempat bernama di
memori yang menyimpan sebuah nilai. Kamu menulis nilainya sekali, memakai
namanya di mana pun kamu butuh, dan mengubahnya ketika program perlu.

Seperti di Bab 09, contoh pendek hanya menampilkan baris yang masuk ke dalam
`main`.

## Mendeklarasikan variabel

```c
int level = 7;
printf("Level: %d\n", level);
```

Output:

    Level: 7

Baris pertama adalah **deklarasi**. Baca dari kiri ke kanan:

- `int` adalah **tipe**: jenis nilai yang disimpan variabel itu. `int` berarti
  bilangan bulat.
- `level` adalah **nama**. Kamu yang memilihnya.
- `= 7` memberi variabel itu nilai pertamanya. Ini disebut **inisialisasi**
  variabel.
- `;` mengakhiri pernyataan, seperti biasa.

Setelah baris itu, `level` mewakili nilai `7`. Panggilan `printf` tidak
memakai tanda kutip di sekitar `level`: tanda kutip untuk teks yang kamu ketik,
nama tanpa tanda kutip berarti "nilai di dalam variabel ini".

Deklarasi juga boleh tanpa nilai, lalu nilainya diberikan belakangan:

```c
int level;
level = 7;
```

Ini bisa dipakai, tapi di antara kedua baris itu variabelnya belum punya nilai
yang benar. Bagian tentang variabel yang belum diinisialisasi di bawah
menunjukkan kenapa itu berisiko. Berikan nilai pada variabel di deklarasinya
kapan pun bisa.

Beberapa variabel dengan tipe yang sama bisa dideklarasikan dalam satu baris,
dipisahkan koma: `int x = 0, y = 0;`. Buku ini mendeklarasikan satu variabel
per baris, yang lebih mudah dibaca dan diberi komentar.

## Mengubah variabel

Nilai variabel bisa berubah. `=` biasa, tanpa tipe di depannya, menaruh nilai
baru ke variabel yang sudah ada. Ini disebut **assignment** (penugasan):

```c
int hit_points = 95;
printf("HP: %d\n", hit_points);
hit_points = 60;
printf("HP: %d\n", hit_points);
```

Output:

    HP: 95
    HP: 60

Nilai lamanya hilang; variabel menyimpan satu nilai pada satu waktu. `=` di C
**tidak** berarti "sama dengan" seperti dalam matematika. Artinya "taruh nilai
di kanan ke dalam variabel di kiri". Jadi baris ini, yang tidak masuk akal
dalam matematika, adalah C yang normal:

```c
hit_points = hit_points - 10;
```

C menghitung sisi kanan dulu, memakai nilai saat ini (`60 - 10`), lalu
menyimpan hasilnya, `50`, ke `hit_points`. Bab 12 punya cara yang lebih
pendek untuk menulis ini.

Tipe hanya ditulis sekali, di deklarasi. Menulisnya lagi berarti
mendeklarasikan variabel kedua dengan nama yang sama, dan itu error. Bayangkan
setiap contoh berada di dalam `main` di file bernama `vars.c`, mulai dari
baris 4:

```c
int score = 0;
int score = 50;
printf("%d\n", score);
```

    vars.c: In function 'main':
    vars.c:5:9: error: redefinition of 'score'
        5 |     int score = 50;
          |         ^~~~~
    vars.c:4:9: note: previous definition of 'score' with type 'int'
        4 |     int score = 0;
          |         ^~~~~

Kebalikannya, memakai variabel yang tidak pernah dideklarasikan:

```c
score = 50;
printf("%d\n", score);
```

    vars.c: In function 'main':
    vars.c:4:5: error: 'score' undeclared (first use in this function)
        4 |     score = 50;
          |     ^~~~~
    vars.c:4:5: note: each undeclared identifier is reported only once for each function it appears in

Variabel harus dideklarasikan sebelum baris yang pertama kali memakainya. C
membaca kode dari atas ke bawah.

::: try-this
Buka `exercises/11/01-variables.c`. Compile dan jalankan. Ubah nilai awal
`hit_points` menjadi `120` lalu jalankan lagi. Baris kedua output-nya berubah,
baris ketiga tetap mencetak `60`. Kenapa?
:::

## Tipe

Setiap variabel di C punya tipe, yang ditetapkan saat dideklarasikan. Tipe
menentukan nilai apa yang muat di variabel itu, berapa banyak memori yang
dipakainya, dan penanda `printf` mana yang mencetaknya. Empat tipe cukup untuk
bagian awal buku ini:

| Tipe | Menyimpan | Contoh | Penanda |
|---|---|---|---|
| `int` | bilangan bulat | `int level = 7;` | `%d` |
| `double` | angka dengan titik desimal | `double speed = 1.5;` | `%f`, `%.2f` |
| `char` | satu karakter, di antara tanda kutip tunggal | `char grade = 'A';` | `%c` |
| `bool` | `true` atau `false` | `bool alive = true;` | `%d` |

```c
#include <stdbool.h>
#include <stdio.h>

int main(void) {
    int level = 7;          // a whole number
    double speed = 1.5;     // a number with a decimal point
    char grade = 'A';       // one character, in single quotes
    bool alive = true;      // true or false

    printf("Level: %d\n", level);
    printf("Speed: %.2f\n", speed);
    printf("Grade: %c\n", grade);
    printf("Alive: %d\n", alive);   // a bool prints as 1 or 0
    return 0;
}
```

Output:

    Level: 7
    Speed: 1.50
    Grade: A
    Alive: 1

Ini adalah `exercises/11/02-types.c`. Beberapa detail:

- **`double`** adalah nama untuk angka dengan titik desimal. C juga punya tipe
  yang lebih kecil bernama `float`, dengan lebih sedikit digit yang tepat. Buku
  ini memakai `double`.
- **`char`** menyimpan tepat satu karakter, ditulis di antara tanda kutip
  tunggal. `'A'` adalah `char`; `"A"` adalah string. Bab 13 menunjukkan apa
  sebenarnya `char` itu dan bagaimana string disimpan.
- **`bool`** tidak tertanam di C seperti `int`. Tipe ini berasal dari header
  `<stdbool.h>`, yang juga mendefinisikan `true` dan `false`. Tanpa
  `#include`-nya, GCC berhenti dengan `unknown type name 'bool'` dan
  menyarankan baris yang hilang. `printf` tidak punya penanda untuk `bool`,
  jadi `bool` dicetak dengan `%d`: `true` tercetak sebagai `1` dan `false`
  sebagai `0`.

::: note
Urutan baris `#include` tidak penting. Buku ini mengurutkannya menurut abjad,
jadi `<stdbool.h>` datang sebelum `<stdio.h>`.
:::

## Variabel mempertahankan tipenya

Nilai variabel bisa berubah, tipenya tidak. `int` hanya menyimpan bilangan
bulat, dari deklarasinya sampai akhir program. Apa yang terjadi kalau kamu
memberinya sesuatu yang lain bergantung pada apa sesuatu itu.

Angka desimal **dikonversi** menjadi `int` dengan membuang semua yang ada di
belakang titik, tanpa warning apa pun:

```c
int level = 7.9;
printf("%d\n", level);
```

Output:

    7

Bukan `8`: `.9`-nya dibuang, bukan dibulatkan. GCC membangun ini tanpa
berkata apa-apa, karena C mengizinkannya. Bab 12 menunjukkan cara membulatkan
dengan benar.

String sama sekali tidak muat di `int`, dan GCC berhenti:

```c
int score = "fifty";
printf("%d\n", score);
```

    vars.c: In function 'main':
    vars.c:4:17: error: initialization of 'int' from 'char *' makes integer from pointer without a cast [-Wint-conversion]
        4 |     int score = "fifty";
          |                 ^~~~~~~

`char *` adalah cara GCC menamai tipe string literal; Bab 26 menjelaskan
`*`-nya. Bagian yang penting sekarang adalah `initialization of 'int' from
'char *'`: variabelnya `int`, nilainya bukan.

Penandanya juga harus cocok dengan tipenya. `%d` dengan variabel `double`
bisa di-compile, dengan warning, dan mencetak angka yang salah:

```c
double speed = 2;
printf("%d\n", speed);
```

    vars.c: In function 'main':
    vars.c:5:14: warning: format '%d' expects argument of type 'int', but argument 2 has type 'double' [-Wformat=]
        5 |     printf("%d\n", speed);
          |             ~^     ~~~~~
          |              |     |
          |              int   double
          |             %f

GCC bahkan menunjukkan perbaikannya: `%f` di bawah `%d`.

## Variabel yang belum diinisialisasi

Variabel yang dideklarasikan tanpa nilai **belum diinisialisasi**. C tidak
mengisinya dengan nol. Variabel itu berisi bit apa pun yang tertinggal di
bagian memori itu dari pekerjaan sebelumnya, yang sering disebut **sampah**
(*garbage*). Membacanya memberi angka yang tidak bisa ditebak.

::: try-this
Buka `exercises/11/04-uninitialized.c`. File ini mendeklarasikan `int score;`
lalu mencetaknya. Compile. GCC membangun programnya tapi memberi warning:

    exercises/11/04-uninitialized.c: In function 'main':
    exercises/11/04-uninitialized.c:13:5: warning: 'score' is used uninitialized [-Wuninitialized]
       13 |     printf("Score: %d\n", score);
          |     ^~~~~~~~~~~~~~~~~~~~~~~~~~~~
    exercises/11/04-uninitialized.c:11:9: note: 'score' was declared here
       11 |     int score;
          |         ^~~~~

Jalankan. Program mungkin mencetak `Score: 0`, atau angka besar yang tidak ada
hubungannya. Yang mana pun, nilainya kebetulan, dan bisa berbeda di komputer
lain atau setelah perubahan lain yang tidak berhubungan di program itu.
Perbaiki file-nya dengan mengubah deklarasinya menjadi `int score = 0;`, lalu
compile lagi: warning-nya hilang.
:::

GCC tidak menangkap setiap kasus. Di program yang lebih panjang, warning-nya
kadang muncul sebagai `may be used uninitialized [-Wmaybe-uninitialized]`, dan
kadang tidak muncul sama sekali. Kebiasaan yang bisa diandalkan adalah memberi
setiap variabel nilai di tempat kamu mendeklarasikannya.

## Variabel yang tidak dipakai

Variabel yang dideklarasikan tapi tidak pernah dibaca kemungkinan besar sebuah
kesalahan: sisa kode lama, atau salah ketik pada nama yang dipakai di tempat
lain. `-Wall` melaporkannya:

```c
int level = 7;
puts("hi");
```

    vars.c: In function 'main':
    vars.c:4:9: warning: unused variable 'level' [-Wunused-variable]
        4 |     int level = 7;
          |         ^~~~~

Variabel yang diberi nilai tapi tidak pernah dibaca mendapat warning serupa,
`set but not used`. Pakai variabelnya atau hapus barisnya. Inilah sebabnya
beberapa starter PR di bawah sudah mencetak variabelnya: variabel yang tidak
dipakai akan membuat starter itu di-compile dengan warning.

## Konstanta

Beberapa nilai tidak boleh berubah selama program berjalan: level tertinggi di
sebuah game, tarif pajak, jumlah kursi di sebuah ruangan. Taruh `const` di
depan deklarasinya:

```c
const int MAX_LEVEL = 99;
const double TAX_RATE = 0.11;
int level = 7;

printf("Level %d of %d\n", level, MAX_LEVEL);
printf("Tax rate: %.2f\n", TAX_RATE);
```

Output:

    Level 7 of 99
    Tax rate: 0.11

Variabel `const` harus mendapat nilainya di deklarasi, karena assignment
setelahnya tidak diizinkan:

```c
const int MAX_LEVEL = 99;
MAX_LEVEL = 100;
printf("%d\n", MAX_LEVEL);
```

    vars.c: In function 'main':
    vars.c:5:15: error: assignment of read-only variable 'MAX_LEVEL'
        5 |     MAX_LEVEL = 100;
          |               ^

*Read-only* (hanya-baca) adalah istilah GCC untuk `const`. Nama konstanta
ditulis dengan `HURUF_BESAR` dan garis bawah, supaya pembaca bisa melihat dari
namanya saja bahwa nilainya tidak pernah berubah. Nama seperti `MAX_LEVEL` juga
menjelaskan arti angka `99`, yang tidak bisa dijelaskan oleh `99` begitu saja
di tengah kode.

::: try-this
Buka `exercises/11/05-constants.c`. Compile dan jalankan. Lalu hapus `//` di
depan `MAX_LEVEL = 100;`, compile lagi, dan baca error-nya.
:::

## Seberapa besar sebuah tipe: `sizeof`

Setiap tipe memakai sejumlah **byte** memori yang tetap. `sizeof` memberi
angka itu, untuk sebuah tipe atau sebuah variabel. Hasilnya dicetak dengan
penanda `%zu`:

```c
int level = 7;

printf("int:    %zu bytes\n", sizeof(int));
printf("double: %zu bytes\n", sizeof(double));
printf("char:   %zu byte\n", sizeof(char));
printf("bool:   %zu byte\n", sizeof(bool));
printf("level:  %zu bytes\n", sizeof level);    // a variable works too
```

Output:

    int:    4 bytes
    double: 8 bytes
    char:   1 byte
    bool:   1 byte
    level:  4 bytes

Ini adalah `exercises/11/03-sizes.c`. Ukuran sebuah tipe membatasi apa yang
bisa disimpannya: 4 byte memberi `int` jangkauan sekitar plus atau minus dua
miliar. Bab 12 menunjukkan batas tepatnya dan apa yang terjadi kalau batas itu
terlewati. Standar C hanya menetapkan `sizeof(char)` sama dengan 1; ukuran yang
lain bergantung pada compiler dan komputernya, dan karena itulah `sizeof` ada.
Nilai di atas adalah yang diberikan GCC di Linux 64-bit, seperti di WSL.

::: note
`sizeof` terlihat seperti fungsi tapi sebenarnya operator, bagian dari bahasa
C itu sendiri. Tanda kurung wajib di sekitar nama tipe, `sizeof(int)`, dan
boleh tidak dipakai di sekitar variabel, `sizeof level`.
:::

## Nama variabel

Kamu yang memilih nama, dengan aturan berikut:

- Nama memakai huruf, angka, dan garis bawah `_`. Tanpa spasi, tanpa `-`,
  tanpa simbol lain.
- Nama tidak boleh **diawali** angka. `player2` boleh; `2player` tidak.
- Nama **membedakan huruf besar dan kecil**: `score`, `Score`, dan `SCORE`
  adalah tiga nama yang berbeda.
- Nama tidak boleh berupa **kata kunci**, kata yang merupakan bagian dari C
  itu sendiri. Yang sudah atau akan segera kamu temui: `int`, `double`,
  `char`, `float`, `const`, `return`, `sizeof`, `if`, `else`, `switch`,
  `case`, `default`, `while`, `do`, `for`, `break`, `continue`, `void`,
  `struct`, `enum`, `typedef`, `unsigned`, `long`, `short`. (`bool`, `true`,
  dan `false` berasal dari `<stdbool.h>`; perlakukan juga sebagai kata kunci.)
- Hindari nama yang diawali garis bawah. C mencadangkan banyak di antaranya
  untuk compiler dan library standar.

Selain aturan itu, ada kebiasaan dari Bab 05:

- **Pilih nama yang bermakna.** `hit_points` lebih jelas daripada `hp`, dan
  jauh lebih jelas daripada `x`. Nama pendek tidak masalah untuk nilai yang
  hanya dipakai sebentar di program pendek.
- **snake_case** untuk variabel: kata-kata huruf kecil yang disambung garis
  bawah, seperti `max_score` atau `enemy_count`. Buku ini memakainya di mana
  saja.
- **HURUF_BESAR** untuk konstanta: `MAX_LEVEL`, `TAX_RATE`.

## Mencetak variabel

Ringkasan apa saja yang sudah bisa kamu cetak:

| Untuk mencetak | Penanda | Contoh |
|---|---|---|
| `int` | `%d` | `printf("%d\n", level);` |
| `double` | `%f`, `%.2f`, `%8.2f` | `printf("%.2f\n", speed);` |
| `char` | `%c` | `printf("%c\n", grade);` |
| `bool` | `%d` | `printf("%d\n", alive);` |
| hasil `sizeof` | `%zu` | `printf("%zu\n", sizeof(int));` |
| string literal | `%s` | `printf("%s\n", "Keiko");` |

Lebar kolom dari Bab 09 bekerja dengan variabel persis seperti dengan nilai
yang diketik langsung: `printf("%-8s %5d\n", "Keiko", level);`.

Mungkin kamu memperhatikan bahwa tidak ada variabel string di bab ini.
Menyimpan teks di variabel membutuhkan array `char`, yang menjadi topik
Bab 13. Sampai saat itu, nama dan teks lain ditulis langsung di dalam
panggilan `printf` sebagai string literal.

## PR

File PR ada di `exercises/11/homework/`. Soal 1 dan 2 dimulai dari starter yang
bisa di-compile dan mencetak baris pengganti; ganti baris itu dengan kodemu
sendiri. Soal 3 tidak bisa di-compile sampai kamu memperbaikinya, dan starter
Tantangan bisa dijalankan tapi belum mengerjakan tugasnya.

::: homework
### Soal 1 — Sebelum dan sesudah

Buka `exercises/11/homework/01-before-and-after.c`. Deklarasikan `int` bernama
`gold` dengan nilai 100 dan `int` bernama `level` dengan nilai 1. Cetak
keduanya dalam bentuk ini:

    Gold: 100, level: 1

Lalu beri `gold` nilai 250 dan `level` nilai 2, dan cetak baris itu lagi
dengan panggilan `printf` yang sama.

### Soal 2 — Pilih tipenya

Buka `exercises/11/homework/02-choose-types.c`. Deklarasikan satu variabel
untuk setiap nilai, dengan tipe yang kamu pilih sendiri:

| Nama | Nilai |
|---|---|
| `students` | 32 |
| `height` | 1.65 |
| `row` | huruf C |
| `locked` | true |
| `SEATS` | 40, sebuah konstanta |

Lalu cetak semuanya, satu per baris, persis seperti ini:

    Students: 32
    Height: 1.65
    Row: C
    Locked: 1
    Seats: 40

### Soal 3 — Perbaiki error-nya

Buka `exercises/11/homework/03-fix-the-errors.c`. File ini tidak bisa
di-compile. Perbaiki, satu pesan demi satu pesan, sampai file ini bisa
di-compile tanpa error atau warning dan mencetak:

    HP: 80 of 100
    Alive: 1

HP maksimum tetap 100.

### Tantangan — Tukar dua variabel

Buka `exercises/11/homework/04-swap.c`. Dua variabel menyimpan `left = 3` dan
`right = 8`. Tukar nilai keduanya sehingga baris kedua mencetak
`left = 8, right = 3`. Jangan ketik angka 3 atau 8 lagi: pakai assignment
antar-variabel. Kamu boleh mendeklarasikan satu variabel lagi.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](11-variables-and-types-solutions.html).
