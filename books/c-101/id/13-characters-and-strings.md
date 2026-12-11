# 13. Karakter dan string

Bab 11 memperkenalkan `char`, variabel yang menyimpan satu karakter, dan
sejak Bab 07 kamu sudah mencetak string seperti `"Hello, World!"`. Bab ini
melihat isi keduanya. Ternyata sebuah karakter adalah angka kecil, dan
sebuah string adalah deretan karakter dengan penanda di ujungnya. Memahami
hal itu menjelaskan sebagian besar perilaku C terhadap teks, termasuk
kesalahan yang dibiarkannya terjadi.

Contoh pendek hanya menampilkan baris yang masuk ke dalam `main`. Program
lengkapnya tetap butuh baris `#include`, `int main(void)`, kurung kurawal,
dan `return 0;` di sekelilingnya.

## `char` adalah angka kecil

Komputer menyimpan angka, bukan huruf. Untuk menyimpan teks, setiap
karakter diberi sebuah angka, yaitu **kode karakter**-nya. Tabel yang
dipakai C di semua sistem umum diawali dengan **ASCII**, yang memberi
nomor pada 128 karakter. Beberapa di antaranya:

| Karakter | Kode |
|---|---|
| `' '` (spasi) | 32 |
| `'0'` | 48 |
| `'7'` | 55 |
| `'A'` | 65 |
| `'B'` | 66 |
| `'Z'` | 90 |
| `'a'` | 97 |
| `'z'` | 122 |

Variabel `char` menyimpan angka itu. `%c` mencetaknya sebagai karakter,
`%d` mencetak nilai yang sama sebagai angka:

```c
char letter = 'A';
printf("%c is %d\n", letter, letter);
```

Output:

    A is 65

`'A'` di dalam kodemu hanyalah cara lain menulis `65`. Karena ia angka,
kamu bisa berhitung dengannya:

```c
printf("%c is %d\n", letter + 1, letter + 1);
```

Output:

    B is 66

Ini berhasil karena tabelnya berurutan: `'A'` sampai `'Z'` adalah 65
sampai 90 tanpa celah, `'a'` sampai `'z'` adalah 97 sampai 122, dan `'0'`
sampai `'9'` adalah 48 sampai 57. Dua fakta mengikuti dari situ:

- Huruf kecil bernilai 32 lebih besar dari pasangan huruf besarnya:
  `'a' - 'A'` adalah 32.
- **Karakter** `'7'` bukan **angka** 7. Kodenya 55. Untuk mendapatkan
  nilai sebuah karakter digit, kurangi dengan kode `'0'`: `'7' - '0'`
  adalah `55 - 48`, yaitu 7.

```c
char digit = '7';
printf("%c is %d\n", digit, digit);
printf("value of '7': %d\n", digit - '0');
```

Output:

    7 is 55
    value of '7': 7

::: note
Karakter di luar ASCII, seperti `é` atau `ü`, memakan lebih dari satu
`char` di dalam string dan tidak muat di satu variabel `char`. Buku ini
hanya memakai teks ASCII.
:::

## Escape sequence sebagai karakter

Bab 09 memakai escape sequence di dalam string: `\n`, `\t`, `\"`, `\\`.
Masing-masing adalah satu karakter, jadi masing-masing juga bisa ditulis
di antara tanda kutip tunggal, dan masing-masing punya kode:

| Tulis | Karakter | Kode |
|---|---|---|
| `'\n'` | baris baru | 10 |
| `'\t'` | tab | 9 |
| `'\''` | tanda kutip tunggal | 39 |
| `'\\'` | backslash | 92 |
| `'\0'` | **karakter null** | 0 |

Tanda kutip tunggal di antara tanda kutip tunggal butuh backslash,
`'\''`, sama seperti tanda kutip ganda di dalam string butuh `\"`. Yang
terakhir, `'\0'`, adalah karakter dengan kode 0. Ia tidak mencetak apa
pun, dan punya tugas khusus di dalam string, yang dibahas di bawah.

```c
printf("tab %d, newline %d, end of string %d\n", '\t', '\n', '\0');
```

Output:

    tab 9, newline 10, end of string 0

::: try-this
Buka `exercises/13/01-char-codes.c`. Compile dan jalankan. Lalu ubah
`letter` menjadi `'Y'` dan jalankan lagi. Apa yang dicetak `letter + 1`
sekarang? Coba juga `'Z'`: karakter setelah `'Z'` di tabel bukan huruf.
:::

## Mengolah satu karakter: `<ctype.h>`

Header `<ctype.h>` berisi fungsi untuk satu karakter. Empat di antaranya
mencukupi sebagian besar kebutuhan:

| Fungsi | Hasilnya |
|---|---|
| `toupper(c)` | versi huruf besar dari `c`, atau `c` tanpa perubahan kalau bukan huruf kecil |
| `tolower(c)` | versi huruf kecil dari `c`, atau `c` tanpa perubahan kalau bukan huruf besar |
| `isalpha(c)` | "ya" kalau `c` adalah huruf |
| `isdigit(c)` | "ya" kalau `c` salah satu dari `'0'` sampai `'9'` |

```c
#include <ctype.h>
```

```c
printf("%c %c\n", toupper('k'), tolower('K'));
printf("%c %c\n", toupper('7'), toupper('!'));
```

Output:

    K k
    7 !

`toupper` tidak perlu diberi tahu apakah karakternya huruf. Apa pun yang
bukan huruf kecil dikembalikan tanpa perubahan, jadi aman dipanggil untuk
karakter apa saja.

`isalpha` dan `isdigit` menjawab pertanyaan ya-atau-tidak, tapi jawabannya
berupa angka: 0 untuk "tidak" dan angka lain untuk "ya". Angka lain yang
mana bergantung pada library C-nya: di Linux, `isdigit('7')` memberi 2048,
dan sistem lain memberi angka lain. Untuk mendapat jawaban yang bersih,
simpan hasilnya di `bool`. Mengubah angka apa pun yang bukan nol menjadi
`bool` menghasilkan `true`, yang dicetak sebagai 1:

```c
bool seven_is_digit = isdigit('7');
bool k_is_digit = isdigit('k');
printf("isdigit('7'): %d\n", seven_is_digit);
printf("isdigit('k'): %d\n", k_is_digit);
```

Output:

    isdigit('7'): 1
    isdigit('k'): 0

Fungsi-fungsi ini jadi lebih berguna bersama `if` (Bab 16), ketika program
bisa bertindak berdasarkan jawabannya.

::: warn
`toupper` mengembalikan `int`, bukan `char`. `printf("%c", toupper('k'))`
tidak masalah, karena `%c` mencetak `int` sebagai karakter. `%s` tidak
boleh: `toupper` memberi satu karakter, bukan string.
:::

::: try-this
Buka `exercises/13/02-ctype.c`. Compile dan jalankan. Tambahkan baris yang
mencetak `toupper('z')`, `tolower('Q')`, dan `isalpha(' ')` (disimpan di
`bool` dulu). Tebak setiap output-nya sebelum menjalankan.
:::

## String adalah deretan karakter

C tidak punya tipe string tersendiri. String adalah deretan nilai `char`,
satu setelah yang lain di memori, yang diakhiri karakter null `'\0'`.
`'\0'` itulah cara C tahu di mana teksnya berhenti. String `"Ana"` memakan
empat `char`:

| Posisi | 0 | 1 | 2 | 3 |
|---|---|---|---|---|
| Karakter | `'A'` | `'n'` | `'a'` | `'\0'` |
| Kode | 65 | 110 | 97 | 0 |

Ketika kamu menulis `"Ana"` di kode, compiler menambahkan `'\0'` untukmu.
Kamu tidak pernah mengetiknya di dalam string literal.

Untuk menyimpan string di sebuah variabel, deklarasikan **char array**:
variabel yang menampung sejumlah `char` yang tetap.

```c
char name[20] = "Ana";
```

Ini menyediakan 20 `char` bernama `name`. Empat yang pertama berisi
`'A'`, `'n'`, `'a'`, dan `'\0'`. Sisanya juga diisi `'\0'`. Array ini nanti
bisa menampung teks apa pun sampai 19 karakter, karena satu tempat harus
selalu tersisa untuk `'\0'`.

`printf` dengan `%s` dan `puts` mulai dari karakter pertama dan mencetak
sampai bertemu `'\0'`:

```c
puts(name);    // Ana
```

Kamu boleh mengosongkan ukurannya dan membiarkan compiler menghitung:

```c
char name[] = "Ana";    // 4 chars: 3 letters and the '\0'
```

Array-nya jadi pas untuk teks pertamanya, tanpa ruang untuk bertambah.

::: note
Char array adalah salah satu jenis **array**. Array untuk tipe lain
(`int`, `double`, ...) datang di Bab 22, dan hubungan array dengan alamat
memori di Bab 26 sampai 28. Bab ini hanya membahas yang kamu butuhkan
untuk menyimpan dan mengubah teks.
:::

## Sisakan tempat untuk `'\0'`

Ukuran di dalam kurung siku harus ikut menghitung `'\0'`. `"Ana"` butuh 4
`char`, bukan 3. GCC memberi warning kalau kamu lupa:

```c
char name[3] = "Ana";
```

    name.c: In function 'main':
    name.c:4:20: warning: initializer-string for array of 'char' truncates NUL terminator but destination lacks 'nonstring' attribute (4 chars into 3 available) [-Wunterminated-string-initialization]
        4 |     char name[3] = "Ana";
          |                    ^~~~~

"NUL terminator" adalah `'\0'`. `4 chars into 3 available` berarti teksnya
butuh 4 dan array-nya punya 3. C mengizinkan kasus persis ini, jadi
hasilnya warning, bukan error: array-nya berisi `A`, `n`, `a` tanpa penanda
akhir. `printf("%s", name)` terus membaca melewati array ke memori apa pun
yang ada sesudahnya, lalu mencetak sampah atau menghentikan program.

::: note
GCC 14 dan yang lebih lama tidak berkata apa-apa untuk kasus persis ini,
ketika hanya `'\0'` yang tidak muat. Kalau teksnya lebih panjang lagi,
semua versi GCC memberi warning `initializer-string for array of 'char'
is too long`.
:::

## `sizeof` dan `strlen`

Dua pertanyaan yang berbeda:

- **`sizeof(name)`**: berapa banyak `char` yang ditampung array ini? Itu
  ukuran yang kamu deklarasikan, tetap sejak program di-compile.
- **`strlen(name)`**: berapa panjang teks di dalamnya sekarang? `strlen`
  menghitung karakter dari awal sampai `'\0'`, tanpa menghitung `'\0'`
  itu sendiri.

`strlen` berasal dari header `<string.h>`, yang dibahas di Bab 14.
Keduanya memberi ukuran, jadi keduanya dicetak dengan `%zu`.

```c
#include <string.h>
```

```c
char name[20] = "Ana";
printf("sizeof: %zu\n", sizeof(name));
printf("strlen: %zu\n", strlen(name));
```

Output:

    sizeof: 20
    strlen: 3

Angka 20 tidak pernah berubah. Angka 3 berubah setiap kali teksnya
berubah, seperti yang dilakukan bagian-bagian berikut.

## Membaca satu posisi

`name[0]` adalah `char` di posisi 0, yang pertama. Posisi, yang juga
disebut **index**, dimulai dari 0, jadi pada string sepanjang 3 hurufnya
ada di posisi 0, 1, dan 2, dan `'\0'` di posisi 3.

```c
printf("name[0]: %c (%d)\n", name[0], name[0]);
printf("name[1]: %c (%d)\n", name[1], name[1]);
printf("name[2]: %c (%d)\n", name[2], name[2]);
printf("name[3]: %d\n", name[3]);
```

Output:

    name[0]: A (65)
    name[1]: n (110)
    name[2]: a (97)
    name[3]: 0

Baris terakhir mencetak `'\0'` dengan `%d`, sebagai angka, karena sebagai
karakter ia tidak menampilkan apa pun.

::: try-this
Buka `exercises/13/03-string-layout.c`. Compile dan jalankan. Ubah teksnya
menjadi `"Bo"` dan jalankan lagi. Baris mana yang berubah, dan kenapa baris
`name[2]` sekarang mencetak `0`?
:::

## Mengubah satu posisi

Sebuah posisi juga bisa diberi nilai, seperti variabel biasa:

```c
char word[10] = "planet";
word[5] = '\0';                 // plane
word[0] = 'c';
word[1] = 'r';                  // crane
word[0] = toupper(word[0]);     // Crane
```

Setiap perubahan adalah satu `char`. Menulis `'\0'` di posisi 5 mengakhiri
teks di sana: huruf `t` masih ada di array, tapi `puts` dan `strlen`
berhenti sebelumnya. Contoh lengkapnya mencetak kata dan panjangnya
setelah setiap langkah:

    planet (6)
    plane (5)
    crane (5)
    Crane (5)

::: warn
C tidak memeriksa posisi. `word` punya posisi 0 sampai 9; `word[10] =
'x';` menulis di luar array, ke memori milik sesuatu yang lain, dan GCC
meng-compile-nya tanpa komentar. Program bisa mencetak nilai yang salah,
crash, atau terlihat baik-baik saja sampai nanti. Bab 30 menunjukkan alat
untuk menangkap ini. Untuk sekarang: setiap posisi yang kamu pakai harus
lebih kecil dari ukuran di dalam kurung siku.
:::

## String tidak bisa diberi nilai dengan `=`

`char name[20] = "Ana";` terlihat seperti assignment, tapi sebenarnya
**initializer**: ia mengisi array sekali, saat array dibuat. Sesudahnya
`=` tidak berlaku untuk array secara utuh:

```c
char name[20] = "Ana";
puts(name);
name = "Bo";
```

    exercises/13/05-no-assign.c: In function 'main':
    exercises/13/05-no-assign.c:17:10: error: assignment to expression with array type
       17 |     name = "Bo";    // WRONG: a char array cannot be assigned with =
          |          ^

"Expression with array type" adalah `name`. Di C, array secara utuh tidak
bisa berada di sisi kiri `=`. Untuk memasukkan teks baru, karakternya harus
disalin satu per satu, diakhiri `'\0'`. Dengan yang kamu tahu sekarang,
artinya satu baris per posisi. Bab 14 menunjukkan `strcpy` dan `snprintf`,
yang melakukan penyalinan itu untukmu.

::: try-this
Buka `exercises/13/05-no-assign.c`. Compile dan baca error-nya. Lalu ganti
baris yang salah dengan tiga baris yang mengisi `name[0]`, `name[1]`, dan
`name[2]` supaya `puts` kedua mencetak `Bo`. Karakter apa yang harus
diberikan ke `name[2]`?
:::

## `'A'` dan `"A"` berbeda

Tanda kutip tunggal membuat satu karakter. Tanda kutip ganda membuat
string, meskipun isinya hanya satu huruf:

- `'A'` adalah angka 65.
- `"A"` adalah dua `char`: `'A'` dan `'\0'`.

`printf("%c", "A")` dan `printf("%s", 'A')` sama-sama salah, dan GCC
memberi warning untuk keduanya. Cocokkan tanda kutip dengan penandanya:
`%c` dengan tanda kutip tunggal, `%s` dengan tanda kutip ganda.

## PR

File PR ada di `exercises/13/homework/`. Setiap starter bisa langsung
di-compile dan dijalankan, dan mencetak baris pengganti. Ganti baris itu
dengan kodemu sendiri.

::: homework
### Soal 1 — Tetangga

Buka `exercises/13/homework/01-neighbours.c`. Variabel `letter` berisi
`'G'`. Hanya dengan `letter`, `+`, dan `-`, cetak dengan tepat:

    F G H
    G is 71

Lalu ubah `letter` menjadi `'p'` dan periksa bahwa kedua baris mengikutinya.

### Soal 2 — Nilai sebuah digit

Buka `exercises/13/homework/02-digit-value.c`. Variabel `digit` berisi
karakter `'7'`. Cetak dengan tepat:

    '7' has code 55 and value 7
    7 x 3 = 21

dengan menghitung setiap angka dari `digit`. Ubah `digit` menjadi `'4'` dan
periksa bahwa kedua baris mengikutinya.

### Soal 3 — Huruf kapital

Buka `exercises/13/homework/03-capitalize.c`. Array `name` berisi
`"keiko"`. Ubah huruf pertamanya menjadi huruf besar dengan `toupper`,
lalu cetak dengan tepat:

    Keiko
    5 letters in an array of 20

dengan `strlen` dan `sizeof` untuk kedua angkanya.

### Soal 4 — Tempat untuk penanda akhir

Buka `exercises/13/homework/04-room-for-the-end.c`. File ini di-compile
dengan dua warning. Perbaiki ukuran array-nya, tanpa mengubah teks di
dalam tanda kutip, supaya di-compile tanpa warning dan mencetak dengan
tepat:

    Jakarta (JKT)

### Tantangan — Inisial

Buka `exercises/13/homework/05-initials.c`. `first` berisi `"keiko"` dan
`last` berisi `"tanaka"`. Ubah huruf pertama masing-masing menjadi huruf
besar, lalu isi array `initials` posisi demi posisi supaya berisi string
`"KT"`. Cetak dengan tepat:

    Keiko Tanaka (KT)

Lalu ubah namanya menjadi `"bo"` dan `"lee"` dan periksa bahwa barisnya
menjadi `Bo Lee (BL)`.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](13-characters-and-strings-solutions.html).
