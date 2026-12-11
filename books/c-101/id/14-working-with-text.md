# 14. Bekerja dengan teks

Bab 13 menunjukkan apa itu string: char array dengan `'\0'` di akhir
teksnya. Mengubahnya satu posisi demi satu posisi memang bisa, tapi
menyalin sebuah nama dengan cara itu butuh satu baris per huruf. Bab ini
membahas fungsi yang bekerja pada string secara utuh: menyalin,
menggabungkan, dan membandingkan dari **`<string.h>`**, membangun teks
dengan **`snprintf`**, serta mengubah teks menjadi angka dan sebaliknya.

Contoh pendek hanya menampilkan baris yang masuk ke dalam `main`. Program
lengkapnya tetap butuh baris `#include`, `int main(void)`, kurung kurawal,
dan `return 0;` di sekelilingnya.

## Satu aturan untuk semua fungsi di halaman ini

Tidak satu pun fungsi ini tahu seberapa besar array-mu. Char array tidak
membawa ukurannya; hanya kamu, lewat `sizeof`, yang tahu. Fungsi yang
menulis ke array terus menulis sampai teksnya selesai, entah array-nya
cukup atau tidak. Menulis melewati ujung array disebut **buffer
overflow**: ia menimpa variabel lain, membuat program crash, dan termasuk
celah keamanan yang paling sering ditemukan di program C.

Jadi setiap kali kamu menulis teks ke array, tanyakan: **apakah ada tempat
untuk teksnya dan `'\0'`?** Bab ini menunjukkan fungsi mana yang bisa
diberi ukuran, dan mengutamakan fungsi-fungsi itu.

## Panjang: `strlen`

Bab 13 memperkenalkan `strlen`. Fungsi ini menghitung karakter sebelum
`'\0'`:

```c
#include <string.h>
```

```c
char name[20] = "Keiko";
printf("%zu\n", strlen(name));   // 5
```

`strlen` menyusuri string dari posisi 0 sampai menemukan `'\0'`. Kalau
`'\0'`-nya tidak ada, ia terus menyusuri melewati ujung array, itulah
sebabnya Bab 13 menekankan tempat untuknya.

## Menyalin: `strcpy`

`=` tidak bisa memasukkan teks baru ke array. `strcpy(destination,
source)` menyalin karakter-karakter `source` ke `destination`, termasuk
`'\0'`:

```c
char name[20] = "Ana";
strcpy(name, "Keiko");
printf("%s (%zu letters)\n", name, strlen(name));
```

Output:

    Keiko (5 letters)

Tujuannya ditulis pertama, urutan yang sama dengan `name = "Keiko"`.
`strcpy` aman di sini: 5 huruf dan sebuah `'\0'` muat di 20 `char`. Tapi
ia tidak punya cara untuk memeriksanya. Ini panggilan yang sama dengan
array yang terlalu kecil:

```c
char tag[6];
strcpy(tag, "Christopher");
```

    overflow.c: In function 'main':
    overflow.c:6:5: warning: '__builtin_memcpy' writing 12 bytes into a region of size 6 overflows the destination [-Wstringop-overflow=]
        6 |     strcpy(tag, "Christopher");
          |     ^~~~~~~~~~~~~~~~~~~~~~~~~~
    overflow.c:5:10: note: destination object 'tag' of size 6
        5 |     char tag[6];
          |          ^~~

GCC menangkapnya karena teks dan ukuran array sama-sama tertulis di kode.
(`__builtin_memcpy` adalah nama GCC sendiri untuk salinan yang ia buat
dari `strcpy`.) Begitu teksnya datang dari pengguna, seperti mulai Bab 15,
GCC tidak bisa tahu panjangnya dan diam saja. Program lalu menulis 12
`char` ke 6 tempat.

## Menyalin dengan aman: `snprintf`

`snprintf` bekerja seperti `printf`, tapi menulis ke array alih-alih ke
layar. Ia menerima dua argument tambahan di depan: array-nya dan
ukurannya.

```c
snprintf(destination, size, format, values...);
```

Ia tidak pernah menulis lebih dari `size` `char`, dan selalu mengakhiri
tulisannya dengan `'\0'`. Kalau teksnya terlalu panjang, teksnya dipotong
supaya muat. Untuk menyalin satu string, pakai format `"%s"`:

```c
char long_name[] = "Christopher";
char tag[6];

int wanted = snprintf(tag, sizeof(tag), "%s", long_name);
printf("tag:    %s\n", tag);
printf("wanted %d characters, kept %zu\n", wanted, strlen(tag));
```

Output:

    tag:    Chris
    wanted 11 characters, kept 5

`tag` punya 6 tempat, jadi ia mendapat 5 huruf dan `'\0'`. Teks yang
terpotong tetap sebuah bug, tapi bug yang terlihat: program terus berjalan
dan memori lainnya tidak tersentuh.

Berikan ukurannya sebagai `sizeof(tag)`, bukan angka yang diketik. Kalau
nanti `tag` kamu perbesar, `sizeof` ikut berubah dan angka `6` yang
diketik tidak.

Hasil `snprintf`, di sini disimpan di `wanted`, adalah panjang yang
seharusnya dimiliki teks utuhnya. Kalau hasil itu sama dengan atau lebih
besar dari ukurannya, teksnya terpotong. Dengan `if` (Bab 16) program bisa
memeriksa itu dan bereaksi.

::: note
GCC memberi warning kalau ia bisa melihat bahwa `snprintf` akan memotong
teks, misalnya `snprintf(tag, sizeof(tag), "%s", "Christopher")` dengan
string yang ditulis langsung di panggilannya. Contoh ini menyimpan nama
panjangnya di sebuah variabel, seperti input sungguhan datang.
:::

::: try-this
Buka `exercises/14/01-copy.c`. Compile dan jalankan. Ubah `tag` menjadi 12
`char` dan jalankan lagi. Berapa ukuran terkecil yang menyimpan nama itu
secara utuh?
:::

## Membangun teks dengan `snprintf`

Karena `snprintf` menerima format string, semua yang ada di Bab 09 berlaku
di dalamnya: `%s`, `%d`, `%f` dan `%.2f`, `%c`, `%%`, lebar kolom, dan
`-`. Itu menjadikannya alat umum untuk membangun teks di dalam array,
bukan hanya untuk menyalin:

```c
char name[] = "Keiko";
int level = 7;
double hp = 95.5;
char grade = 'A';
int progress = 80;

char line[64];
snprintf(line, sizeof(line), "%-6s lvl %2d | %.1f HP | grade %c | %d%%",
         name, level, hp, grade, progress);
puts(line);
printf("(%zu characters)\n", strlen(line));
```

Output:

    Keiko  lvl  7 | 95.5 HP | grade A | 80%
    (39 characters)

Satu penanda lagi berguna untuk kode dan waktu: `0` sebelum lebar kolom
mengisi angka dengan nol, bukan spasi.

```c
char code[16];
snprintf(code, sizeof(code), "ID-%04d", 42);
puts(code);   // ID-0042
```

Barisnya dibangun sekali dan disimpan di `line`. Ia bisa dicetak, diukur
dengan `strlen`, atau nanti ditulis ke file (Bab 36).

::: try-this
Buka `exercises/14/02-build-line.c`. Compile dan jalankan. Ubah `line`
menjadi 20 `char` dan compile lagi. GCC sekarang memberi warning
`directive output truncated`, karena ia bisa menghitung bahwa teksnya
butuh paling sedikit 39 `char`. Tetap jalankan: barisnya terpotong di 19
karakter, dan tidak ada yang lain yang rusak. Lalu kembalikan `line` ke 64
dan ubah `%04d` menjadi `%06d`.
:::

## Menggabungkan: `strcat` dan `strncat`

`strcat(destination, source)` menambahkan `source` ke ujung teks yang
sudah ada di `destination`:

```c
char greeting[32] = "Hello, ";
strcat(greeting, "Keiko");
puts(greeting);   // Hello, Keiko
```

`strcat` mencari `'\0'` milik `greeting`, menulis `Keiko` dari sana, lalu
menambahkan `'\0'` baru. Masalahnya sama dengan `strcpy`: ia tidak tahu
ukuran `greeting`. Array-nya harus sudah punya tempat untuk kedua teks dan
`'\0'`.

`strncat(destination, source, n)` menambahkan batas, tapi batas itu mudah
salah. `n` adalah jumlah karakter terbanyak yang diambil dari `source`,
**bukan** ukuran `destination`. `strncat` selalu menambahkan `'\0'`
sesudahnya, dan teks yang sudah ada di array juga ikut dihitung. Batas
yang benar adalah sisa tempat yang kosong:

```c
char word[10] = "fire";
strncat(word, "fighter", sizeof(word) - strlen(word) - 1);
printf("%s (%zu letters)\n", word, strlen(word));
```

Output:

    firefight (9 letters)

`sizeof(word)` adalah 10, `strlen(word)` adalah 4, dan satu tempat
disisakan untuk `'\0'`, jadi paling banyak 5 karakter ditambahkan.
Memberikan `sizeof(word)` sebagai batas adalah kesalahan klasik, dan GCC
memberi warning untuk itu:

    join.c: In function 'main':
    join.c:6:5: warning: 'strncat' specified bound 10 equals destination size [-Wstringop-overflow=]
        6 |     strncat(word, "fighter", sizeof(word));
          |     ^~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

### Cara yang lebih sederhana: `snprintf`

Untuk menggabungkan string, `snprintf` biasanya lebih jelas: tulis seluruh
hasilnya sebagai satu format string, dan berikan ukurannya sekali.

```c
char first[] = "Keiko";
char last[] = "Tanaka";
char full[32];
snprintf(full, sizeof(full), "%s %s", first, last);
puts(full);   // Keiko Tanaka
```

Tidak ada hitungan sisa tempat, spasi di antara nama ada di format, dan
hasilnya tidak bisa melewati ujung `full`. Di buku ini, teks disalin dan
digabung dengan `snprintf`. `strcpy` dan `strcat` muncul di banyak kode C
yang sudah ada, jadi kamu perlu mengenalinya dan memeriksa ukuran di
sekitarnya.

::: try-this
Buka `exercises/14/03-join.c`. Compile dan jalankan. Tambahkan nama tengah
ke baris `snprintf`: array baru `middle` berisi `"Mei"`, dan format
`"%s %s %s"`. Lalu perkecil `full` menjadi 10 `char` dan lihat di mana
namanya terpotong.
:::

## Membandingkan: `strcmp`

`strcmp(a, b)` membandingkan dua string karakter demi karakter, memakai
kode karakternya, dan memberi sebuah `int`:

- **0** kalau kedua string sama,
- angka **negatif** kalau `a` datang lebih dulu,
- angka **positif** kalau `a` datang setelah `b`.

```c
char ana[] = "Ana";
char bo[] = "Bo";
char also_ana[] = "Ana";

printf("Ana vs Ana: %d\n", strcmp(ana, also_ana));
printf("Ana vs Bo:  %d\n", strcmp(ana, bo));
printf("Bo vs Ana:  %d\n", strcmp(bo, ana));
```

Output:

    Ana vs Ana: 0
    Ana vs Bo:  -1
    Bo vs Ana:  1

Yang dijanjikan hanya tandanya, bukan angka persisnya. Ketiga contoh ini
mencetak 0, -1, dan 1 di mana saja, karena kode `'A'` dan `'B'` berjarak
satu. `strcmp("Ana", "Anabel")` memberi angka negatif, tapi di Linux angka
itu -98 dan di sistem lain bisa -1. Anggap hasil negatif apa pun sebagai
"sebelum" dan hasil positif apa pun sebagai "sesudah".

"Datang lebih dulu" artinya menurut kode karakter, bukan urutan kamus.
Semua huruf besar (65 sampai 90) datang sebelum semua huruf kecil (97
sampai 122), jadi `strcmp("Zoe", "ana")` negatif: `Zoe` diurutkan sebelum
`ana`. Dan `"Ana"` dan `"ana"` tidak sama.

`strcmp` adalah cara C memeriksa apakah dua string sama. Dengan `if`
(Bab 16), hasil 0 itulah yang diuji program.

::: try-this
Buka `exercises/14/04-compare.c`. Compile dan jalankan. Tambahkan baris
yang membandingkan `"Ana"` dengan `"ana"`. Tebak tandanya sebelum
menjalankan.
:::

## Mencari: nanti

`<string.h>` juga punya fungsi untuk mencari: `strchr` mencari sebuah
karakter di dalam string, dan `strstr` mencari string di dalam string
lain. Keduanya mengembalikan **pointer**, tempat di memori di mana hasil
yang cocok berada. Pointer datang di Bab 26, dan kedua fungsi ini di
Bab 28, ketika hasilnya masuk akal.

## Teks menjadi angka: `atoi` dan `atof`

Teks `"42"` adalah dua karakter, `'4'` dan `'2'`, bukan angka 42. Untuk
menghitung dengannya, ubah dulu. `<stdlib.h>` punya dua fungsi sederhana:

- `atoi(text)` memberi `int` ("ASCII to integer").
- `atof(text)` memberi `double` ("ASCII to floating point").

```c
#include <stdlib.h>
```

```c
char age_text[] = "42";
char price_text[] = "3.75";

int age = atoi(age_text);
double price = atof(price_text);
printf("next year: %d\n", age + 1);
printf("two of them: %.2f\n", price * 2);
```

Output:

    next year: 43
    two of them: 7.50

Teks datang dengan bentuk seperti ini ketika program membaca input
(Bab 15) atau file (Bab 36), jadi konversi ini sering dipakai.

`atoi` punya kelemahan. Ia membaca digit sampai bertemu karakter yang bukan
bagian dari angka, dan kalau tidak ada digit sama sekali, ia memberi 0:

```c
printf("%d %d %d\n", atoi("12abc"), atoi("abc"), atoi("0"));
```

Output:

    12 0 0

`atoi("abc")` dan `atoi("0")` sama-sama memberi 0, jadi program tidak bisa
membedakan teks yang salah dari nol yang sungguhan. Bab 38 mengganti
`atoi` dengan `strtol`, yang melaporkan apa yang salah. Sampai saat itu,
pakai `atoi` dan `atof` pada teks yang kamu tahu berisi angka.

## Angka menjadi teks: `snprintf`

Arah sebaliknya memakai `snprintf` lagi, dengan penanda angka:

```c
char year_text[8];
snprintf(year_text, sizeof(year_text), "%d", 2026);
printf("\"%s\" has %zu digits\n", year_text, strlen(year_text));
```

Output:

    "2026" has 4 digits

Sekarang angkanya berupa teks: digitnya bisa dihitung dengan `strlen`,
dibaca satu per satu dengan `year_text[0]`, atau digabung dengan teks
lain.

::: try-this
Buka `exercises/14/05-text-and-numbers.c`. Compile dan jalankan. Ubah
`price_text` menjadi `"3,75"`, dengan koma. Apa yang diberikan `atof`, dan
kenapa?
:::

## Alat mana untuk pekerjaan apa

| Pekerjaan | Pakai |
|---|---|
| Panjang teks | `strlen(s)` |
| Menyalin teks ke array | `snprintf(dst, sizeof(dst), "%s", src)` |
| Menggabungkan teks | `snprintf(dst, sizeof(dst), "%s %s", a, b)` |
| Membangun teks berisi angka | `snprintf(dst, sizeof(dst), format, ...)` |
| Membandingkan dua string | `strcmp(a, b)`: 0 berarti sama |
| Teks menjadi `int` / `double` | `atoi(s)` / `atof(s)`, `strtol` dari Bab 38 |
| Angka menjadi teks | `snprintf(dst, sizeof(dst), "%d", n)` |
| Satu karakter | `toupper`, `tolower`, `isalpha`, `isdigit` (Bab 13) |

## PR

File PR ada di `exercises/14/homework/`. Setiap starter bisa langsung
di-compile dan dijalankan, dan mencetak baris pengganti. Ganti baris itu
dengan kodemu sendiri.

::: homework
### Soal 1 — Nama lengkap

Buka `exercises/14/homework/01-full-name.c`. Bangun `"Keiko Tanaka"` di
array `full` dengan satu panggilan `snprintf`, dari `first` dan `last`.
Lalu cetak dengan tepat:

    Keiko Tanaka (12 characters)

dengan `strlen` untuk angkanya.

### Soal 2 — Label nama

Buka `exercises/14/homework/02-name-tag.c`. Sebuah label nama punya tempat
untuk 7 huruf. Salin `long_name` ke `tag` dengan `snprintf`, simpan
hasilnya di sebuah `int`, dan cetak dengan tepat:

    Christo
    wanted 11, kept 7

### Soal 3 — Sebelum atau sesudah

Buka `exercises/14/homework/03-compare.c`. Sebelum menjalankan apa pun,
tulis di komentar apakah `strcmp(cat, cat2)`, `strcmp(bat, cat)`, dan
`strcmp(dog, cat)` masing-masing memberi angka negatif, nol, atau positif.
Lalu cetak ketiga hasilnya, satu per baris, dalam bentuk `cat vs cat: 0`,
dan periksa tebakanmu.

### Soal 4 — Harga dari teks

Buka `exercises/14/homework/04-price-from-text.c`. Jumlah `"4"` dan harga
`"3.50"` datang sebagai teks. Ubah keduanya, kalikan, lalu cetak dengan
tepat:

    4 x 3.50 = 14.00

### Tantangan — Kode badge

Buka `exercises/14/homework/05-badge.c`. Dari `first` (`"keiko"`) dan
`number` (42), bangun di `badge` tiga huruf pertama nama dalam huruf
besar, sebuah tanda hubung, dan angkanya diisi nol sampai tiga digit,
dengan satu panggilan `snprintf`. Cetak dengan tepat:

    KEI-042 (7 characters)

Lalu ubah `first` menjadi `"amara"` dan `number` menjadi 7: kodenya harus
menjadi `AMA-007`.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](14-working-with-text-solutions.html).
