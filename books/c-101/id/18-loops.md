# 18. Loop

Bab 03 menggambar loop sebagai panah yang kembali naik di flowchart, dan
Bab 04 menelusurinya dengan tangan. Bab ini menuliskannya dalam C. C
punya tiga kata kunci loop: `while`, `for`, dan `do ... while`. Ketiganya
mengulang satu blok kode selama sebuah kondisi bernilai benar; bedanya
ada di kapan kondisi itu diperiksa dan seberapa banyak urusan menghitung
yang dikerjakan untukmu.

Bab ini juga menyelesaikan dua pekerjaan yang ditinggalkan Bab 15:
membaca input sampai habis, dan membuang sisa baris yang terlalu panjang
untuk array-nya.

## `while`: ulangi selama kondisinya benar

Ini `exercises/18/01-countdown.c`:

```c
// Chapter 18 example: a while loop that counts down.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o countdown exercises/18/01-countdown.c
// Run:     ./countdown

#include <stdio.h>

int main(void) {
    int count = 5;

    while (count > 0) {
        printf("%d\n", count);
        count--;
    }

    printf("Lift off!\n");
    return 0;
}
```

Output:

    5
    4
    3
    2
    1
    Lift off!

`while` mirip `if`: kondisi di dalam tanda kurung, lalu blok di dalam
kurung kurawal. Bedanya ada di akhir blok. `if` lanjut ke baris
berikutnya. `while` kembali ke atas dan memeriksa kondisinya lagi:

1. Periksa `count > 0`. `count` bernilai 5, jadi benar.
2. Jalankan bloknya: cetak `5`, lalu `count--` membuatnya 4.
3. Kembali ke langkah 1. Masih benar. Cetak `4`, `count` menjadi 3.
4. Begitu seterusnya, sampai `count` bernilai 0. Sekarang `count > 0`
   salah, bloknya dilewati, dan program lanjut setelah kurung kurawal
   penutup dengan `Lift off!`.

Satu kali jalan melewati blok disebut satu **putaran** (atau *iterasi*).
Kondisinya diperiksa sebelum setiap putaran, termasuk yang pertama. Kalau
`count` dimulai dari 0, bloknya sama sekali tidak dijalankan, dan program
hanya mencetak `Lift off!`.

Keempat bagian loop dari Bab 03 ada semua di sini: awal
(`int count = 5;`), pertanyaan (`count > 0`), pekerjaan (`printf`), dan
langkah menuju berhenti (`count--`).

::: try-this
Buka `exercises/18/01-countdown.c`. Buat program itu menghitung mundur
dari 10. Lalu ubah kondisinya menjadi `count >= 0` dan tebak angka
terakhirnya sebelum kamu menjalankannya.
:::

## `for`: counter dalam satu baris

Loop yang menghitung sangat umum, sehingga C punya bentuk yang menaruh
awal, pertanyaan, dan langkah di satu baris. Dua loop ini mencetak hal
yang sama:

```c
int i = 1;
while (i <= 5) {
    printf("Push-up %d\n", i);
    i++;
}
```

```c
for (int i = 1; i <= 5; i++) {
    printf("Push-up %d\n", i);
}
```

Output, untuk keduanya:

    Push-up 1
    Push-up 2
    Push-up 3
    Push-up 4
    Push-up 5

Tanda kurung setelah `for` berisi tiga bagian, dipisahkan titik koma:

| Bagian | Contoh | Kapan dijalankan |
|---|---|---|
| Awal | `int i = 1` | Sekali, sebelum putaran pertama |
| Kondisi | `i <= 5` | Sebelum setiap putaran; loop berhenti saat kondisinya salah |
| Langkah | `i++` | Setelah setiap putaran |

Bab 12 bilang buku ini menulis `++` dan `--` hanya sebagai pernyataan
tersendiri. Bagian langkah sebuah `for` termasuk itu: `i++` di sana
berjalan sendiri setelah setiap putaran, jadi boleh ditulis begitu, dan
hampir semua kode C menulisnya begitu.

Nama `i`, `j`, dan `k` adalah nama yang biasa untuk counter yang hanya
menghitung. Kalau angkanya punya arti, beri nama sesuai artinya: `seat`,
`day`, `row`.

### Counter-nya milik loop

Variabel yang dideklarasikan di bagian awal, seperti `int i = 1`, hanya
ada di dalam loop. Memakainya setelah kurung kurawal penutup adalah
error:

```c
for (int i = 1; i <= 3; i++) {
    printf("%d\n", i);
}
printf("after: %d\n", i);
```

    scope.c:7:27: error: 'i' undeclared (first use in this function)

Bab 24 membahas di mana sebuah variabel bisa dipakai. Untuk sekarang:
kalau kamu butuh counter-nya setelah loop, deklarasikan sebelum loop dan
tulis bagian awalnya tanpa tipe, `for (i = 1; i <= 3; i++)`. Kalau
tidak, deklarasikan di dalam `for`, supaya tidak tertukar dengan apa pun
di luarnya.

### Langkah dan hitung mundur

Langkahnya boleh apa saja yang menggerakkan counter ke arah akhir. Ini
sisa dari `exercises/18/02-for-loops.c`:

```c
for (int i = 0; i <= 100; i += 25) {
    printf("%d ", i);
}
printf("\n");

for (int i = 10; i > 0; i--) {
    printf("%d ", i);
}
printf("\n");
```

Output:

    0 25 50 75 100
    10 9 8 7 6 5 4 3 2 1

`printf("%d ", i)` mencetak angka dan spasi tanpa baris baru, jadi
angka-angkanya berada di satu baris; `printf("\n")` setelah loop
mengakhiri baris itu. Ada spasi setelah angka terakhir, yang tidak
terlihat.

Langkahnya harus cocok dengan kondisinya. `for (int i = 10; i > 0; i++)`
mulai di atas 0 dan bergerak *naik*, jadi `i > 0` tetap benar dan loop
tidak berhenti saat yang kamu maksud. GCC tidak memberi warning untuk
itu.

::: try-this
Buka `exercises/18/02-for-loops.c`. Tambahkan loop yang mencetak
`5 10 15 ... 50` di satu baris, dan satu lagi yang mencetak
`50 45 40 ... 5`.
:::

## Kelebihan atau kekurangan satu

Bug loop yang paling umum adalah loop yang berjalan satu putaran
kebanyakan atau kekurangan satu (*off by one*). Bandingkan:

| Loop | Nilai `i` | Putaran |
|---|---|---|
| `for (int i = 1; i <= 10; i++)` | 1 sampai 10 | 10 |
| `for (int i = 1; i < 10; i++)` | 1 sampai 9 | 9 |
| `for (int i = 0; i < 10; i++)` | 0 sampai 9 | 10 |
| `for (int i = 0; i <= 10; i++)` | 0 sampai 10 | 11 |

Dua di antaranya berjalan sepuluh putaran. Pilih salah satu dari dua
bentuk ini dan pakai dengan sengaja:

- **Mulai dari 1, pakai `<=`** kalau angkanya untuk manusia: kursi 1
  sampai kursi 10, hari 1 sampai hari 7.
- **Mulai dari 0, pakai `<`** kalau angkanya adalah posisi di string
  atau array, yang dimulai dari 0 (Bab 13). `i < 10` lalu terbaca
  sebagai "sepuluh putaran".

Kalau ragu, periksa putaran pertama dan terakhir dengan tangan: berapa
`i` saat blok dijalankan pertama kali, dan berapa saat terakhir kali?

## Loop tanpa akhir

Loop yang kondisinya tidak pernah menjadi salah akan berjalan terus. Ini
disebut **infinite loop**. Program terlihat macet, atau memenuhi terminal
dengan output. Tekan **Ctrl + C** untuk menghentikannya.

Penyebab yang biasa:

- **Langkahnya hilang.** Hapus `count--;` dari
  `exercises/18/01-countdown.c`, dan `count` tetap 5: program mencetak
  `5` tanpa henti.
- **Langkahnya ke arah yang salah**, seperti `i++` dengan `i > 0` di
  atas.
- **Titik koma setelah tanda kurung.**

  ```c
  for (int i = 1; i <= 5; i++); {
      printf("Push-up\n");
  }
  ```

  `;` adalah pernyataan kosong, dan *itulah* yang diulang oleh loop.
  Blok di bawahnya bukan bagian dari loop; ia berjalan sekali sesudahnya,
  jadi kode ini mencetak satu `Push-up`. Dengan `while (count > 0);`,
  loop kosong itu tidak pernah mengubah `count`, dan program macet. GCC
  menyadari bahwa indentasinya tidak cocok:

      pushups.c:4:5: warning: this 'for' clause does not guard... [-Wmisleading-indentation]

  Kalimatnya diselesaikan di baris pesan berikutnya: *...this statement,
  but the latter is misleadingly indented as if it were guarded by the
  'for'*. Dengan kata lain: bloknya terlihat seperti di dalam loop,
  padahal tidak.

Sebagian loop memang sengaja tanpa akhir, dan berhenti dengan cara lain.
Itu bagian berikutnya.

## `break`: keluar dari loop sekarang

`break` langsung melompat keluar dari loop, ke baris pertama setelah
kurung kurawal penutupnya. `exercises/18/03-break.c` mencari bilangan
pertama yang kuadratnya lebih dari 200:

```c
int n = 1;

while (true) {
    if (n * n > 200) {
        break;
    }
    n++;
}

printf("The first number whose square is over 200 is %d.\n", n);
```

    The first number whose square is over 200 is 15.

`while (true)` tidak pernah berhenti sendiri; `true` berasal dari
`<stdbool.h>` (Bab 11). `break` satu-satunya jalan keluar. Bentuk ini
berguna kalau tes untuk berhenti ada di tengah pekerjaan, bukan di atas.
Di sini tesnya juga bisa masuk ke kondisi, `while (n * n <= 200)`, yang
lebih pendek. Pakai `while (true)` dengan `break` kalau itu membuat loop
lebih mudah dibaca, bukan sebagai kebiasaan.

Kamu juga akan melihat `for (;;)` di kode orang lain. `for` dengan ketiga
bagian kosong tidak punya kondisi, yang dianggap benar: sama dengan
`while (true)`.

::: warn
`break` di dalam `switch` (Bab 16) keluar dari `switch`, bukan dari loop
di sekitarnya:

```c
for (int i = 1; i <= 3; i++) {
    switch (i) {
    case 2:
        printf("break here\n");
        break;
    default:
        break;
    }
    printf("after the switch, i is %d\n", i);
}
```

    after the switch, i is 1
    break here
    after the switch, i is 2
    after the switch, i is 3

Loop-nya jalan terus setelah `break here`. Kalau sebuah pilihan di dalam
loop harus mengakhiri loop, tulis pilihan itu dengan `if`, atau isi
sebuah `bool` yang diperiksa oleh kondisi loop.
:::

## `continue`: lompat ke putaran berikutnya

`continue` mengakhiri putaran saat ini lebih awal dan lanjut ke putaran
berikutnya. Ini `exercises/18/04-continue.c`:

```c
for (int i = 1; i <= 20; i++) {
    if (i % 3 == 0) {
        continue;           // skip multiples of 3
    }
    printf("%d ", i);
}
printf("\n");
```

    1 2 4 5 7 8 10 11 13 14 16 17 19 20

Di `for`, langkahnya tetap berjalan setelah `continue`, jadi `i` terus
bergerak. Di `while`, langkahnya hanyalah baris biasa di dalam blok, dan
`continue` melompatinya kalau letaknya lebih bawah. Pastikan variabelnya
sudah berubah sebelum `continue`, atau loop mengulang putaran yang sama
selamanya.

Hasil yang sama selalu bisa ditulis dengan `if` yang membungkus
pekerjaannya. Pakai `continue` kalau itu membuat kasus "lewati yang ini"
terlihat jelas di atas blok.

## Menelusuri string

String adalah deretan `char` dengan `'\0'` di akhirnya (Bab 13). Posisi
dimulai dari 0, jadi loop bisa mengunjunginya satu per satu. Ini
`exercises/18/05-letters.c`:

```c
// Chapter 18 example: go through a string one character at a time.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o letters exercises/18/05-letters.c
// Run:     ./letters

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char word[50] = "";

    printf("Word: ");
    fgets(word, sizeof word, stdin);
    word[strcspn(word, "\n")] = '\0';

    // Stop at the '\0' that ends the string.
    for (size_t i = 0; word[i] != '\0'; i++) {
        printf("%zu: %c\n", i, word[i]);
    }

    // The same positions, with strlen worked out once before the loop.
    size_t length = strlen(word);
    for (size_t i = 0; i < length; i++) {
        word[i] = toupper(word[i]);
    }
    printf("%s\n", word);
    return 0;
}
```

    Word: Keiko
    0: K
    1: e
    2: i
    3: k
    4: o
    KEIKO

Dua cara untuk tahu kapan berhenti:

- **`word[i] != '\0'`**: terus jalan sampai karakter di posisi `i` adalah
  penanda akhir. Cara ini tidak butuh apa-apa selain string-nya sendiri.
- **`i < length`**, dengan `length` dari `strlen` (Bab 14). Hitung
  panjangnya sekali, sebelum loop. Menulis `i < strlen(word)` di kondisi
  juga bisa, tapi `strlen` lalu menelusuri seluruh string lagi sebelum
  setiap putaran.

Counter-nya bertipe `size_t`, tipe yang dikembalikan `strlen` dan
`sizeof` (Bab 13), dicetak dengan `%zu`. Dengan counter `int`, GCC
memberi warning saat counter itu dibandingkan dengan `strlen`:

```c
for (int i = 0; i < strlen(word); i++) {
```

    spell.c:6:23: warning: comparison of integer expressions of different signedness: 'int' and 'size_t' {aka 'long unsigned int'} [-Wsign-compare]

*Signedness* adalah apakah sebuah tipe bisa menyimpan bilangan negatif.
`int` bisa; `size_t` tidak, karena ukuran tidak pernah negatif. Bagian
di dalam kurung kurawal adalah tipe yang diwakili `size_t` di sistem
ini. Warning-nya muncul karena membandingkan keduanya bisa memberi
jawaban salah saat `int`-nya negatif. Counter `size_t` menghindari
masalah itu.

::: warn
`size_t` tidak bisa turun di bawah 0. Hitung mundur sampai 0 dengan
`i >= 0` karena itu tidak pernah berhenti:

```c
for (size_t i = strlen(word) - 1; i >= 0; i--) {
```

    reverse.c:6:41: warning: comparison of unsigned expression in '>= 0' is always true [-Wtype-limits]

Saat `i` bernilai 0, `i--` tidak menghasilkan -1; nilainya berputar ke
nilai `size_t` terbesar, dan loop membaca jauh di luar array. Untuk
mundur, berhenti *sebelum* 0 dan baca satu posisi lebih rendah:

```c
for (size_t i = length; i > 0; i--) {
    printf("%c", word[i - 1]);
}
```
:::

::: try-this
Tambahkan loop mundur di atas ke `exercises/18/05-letters.c`, setelah
loop huruf besar, diikuti `printf("\n");`. Mengetik `Keiko` seharusnya
diakhiri dengan `OKIEK`.
:::

## Membaca input sampai habis

Sejauh ini setiap program membaca jumlah jawaban yang tetap. Sebuah loop
bisa membaca baris sampai tidak ada lagi yang tersisa. Saat input sudah
habis, `fgets` tidak mengisi array-nya; ia mengembalikan nilai khusus,
`NULL`. Bab 26 menjelaskan apa itu `NULL`. Untuk sekarang, baca
`fgets(...) != NULL` sebagai "satu baris berhasil dibaca". Ini
`exercises/18/06-read-lines.c`:

```c
// Chapter 18 example: read lines until the input ends.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-lines exercises/18/06-read-lines.c
// Run:     ./read-lines
// End the input with Ctrl+D on a new line.

#include <stdio.h>
#include <string.h>

int main(void) {
    char line[50] = "";
    int number = 0;

    printf("Type some lines. End with Ctrl+D on a new line.\n");

    while (fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        number++;
        printf("%d: %s (%zu characters)\n", number, line, strlen(line));
    }

    printf("End of input after %d lines.\n", number);
    return 0;
}
```

Panggilan `fgets` ada di dalam kondisi. Setiap pemeriksaan membaca baris
berikutnya dan mengecek apakah itu berhasil, jadi membaca dan memeriksa
terjadi di satu tempat.

Bagaimana pengguna bilang "input sudah habis"? Bukan dengan baris
kosong: itu juga sebuah baris, hanya berisi baris baru. Keyboard punya
kombinasi tombol untuk itu, yang disebut **end of file**, atau **EOF**:
tekan **Ctrl + D** di awal baris baru. Terminal tidak menampilkan
apa-apa untuk itu, tapi program melihat input-nya berakhir.

Contoh sesi:

    Type some lines. End with Ctrl+D on a new line.
    hello
    1: hello (5 characters)
    Keiko Tanaka
    2: Keiko Tanaka (12 characters)

    3:  (0 characters)
    last one
    4: last one (8 characters)
    End of input after 4 lines.

Baris 3 adalah baris kosong: Enter saja. Loop-nya jalan terus, dan hanya
Ctrl + D yang mengakhirinya. Nama "end of file" berasal dari membaca
file, yang input-nya benar-benar berakhir; Bab 36 membaca file dengan
loop yang sama.

### Membaca satu karakter: `getchar` dan `EOF`

`getchar()` dari `<stdio.h>` membaca satu karakter dari antrean input.
Saat input sudah habis, ia mengembalikan `EOF`, konstanta dari
`<stdio.h>` yang berupa bilangan negatif dan bukan karakter apa pun.
Karena nilai tambahan itu, hasil `getchar` disimpan di `int`, bukan
`char`: `char` hanya punya tempat untuk karakter, dan `EOF` bisa tidak
muat atau tertukar dengan salah satunya.

```c
int c = getchar();
while (c != EOF) {
    printf("[%c]", c);
    c = getchar();
}
```

Kode ini mencetak setiap karakter yang diketik, termasuk baris baru,
masing-masing di dalam kurung siku, sampai Ctrl + D. Dua bagian
berikutnya memakai `getchar` untuk satu tugas kecil.

## Tanya lagi sampai jawabannya valid: `do ... while`

Sebuah pertanyaan harus diajukan dulu sebelum jawabannya bisa diperiksa.
`while` memeriksa lebih dulu, jadi kodenya butuh pertanyaan itu dua
kali: sekali sebelum loop dan sekali di dalamnya. `do ... while`
menjalankan bloknya dulu dan memeriksa di akhir:

```c
do {
    // the block runs at least once
} while (condition);
```

Perhatikan titik koma setelah tanda kurung penutup. Tanpa itu, GCC
berhenti dengan `expected ';' before 'return'` (atau sebelum apa pun
awal baris berikutnya).

Ini `exercises/18/07-ask-until-valid.c`:

```c
// Chapter 18 example: ask again until the answer is valid, with
// do ... while.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o ask exercises/18/07-ask-until-valid.c
// Run:     ./ask

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    char line[50] = "";
    int number = 0;
    bool valid = false;

    do {
        printf("Pick a number from 1 to 10: ");
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\nNo more input.\n");
            return 1;
        }
        valid = sscanf(line, "%d", &number) == 1 && number >= 1 && number <= 10;
        if (!valid) {
            printf("That is not a whole number from 1 to 10.\n");
        }
    } while (!valid);

    printf("You picked %d.\n", number);
    return 0;
}
```

    Pick a number from 1 to 10: abc
    That is not a whole number from 1 to 10.
    Pick a number from 1 to 10: 12
    That is not a whole number from 1 to 10.
    Pick a number from 1 to 10: 7
    You picked 7.

Bagian-bagiannya:

- **`valid`** adalah kondisi bernama, seperti di Bab 17. `sscanf`
  mengembalikan `1` kalau menemukan angka (Bab 16), dan pemeriksaan
  rentangnya memakai `&&`. Berkat short-circuit, rentangnya hanya
  diperiksa kalau angkanya ditemukan.
- **`while (!valid)`**: putar lagi selama jawabannya belum valid.
- **Pemeriksaan `NULL`.** Tanpa itu, menekan Ctrl + D membuat `fgets`
  gagal di setiap putaran. `line` tetap berisi teks lamanya yang tidak
  valid, `valid` tetap salah, dan loop mencetak pertanyaan dan pesan
  error-nya selamanya. Loop yang membaca input juga harus berhenti saat
  input-nya habis.
- **`return 1;`** mengakhiri `main`, dan dengan itu programnya, saat itu
  juga. `printf` setelah loop tidak dijalankan. Mengembalikan nilai
  selain 0 memberi tahu siapa pun yang menjalankan program bahwa program
  itu tidak menyelesaikan tugasnya; Bab 38 memanfaatkan ini.

Mengakhiri input di pertanyaan pertama terlihat seperti ini:

    Pick a number from 1 to 10:
    No more input.

Ctrl + D tidak memindahkan kursor ke baris baru, jadi `\n` di awal
pesannya yang melakukannya; tanpa itu, pesannya akan tercetak tepat
setelah pertanyaan.

`do ... while` adalah loop yang paling jarang dipakai dari ketiganya.
Bertanya sampai jawabannya valid adalah satu tugas yang memang cocok
untuknya.

## Baris yang terlalu panjang

Bab 15 memperingatkan bahwa `fgets` memotong baris yang tidak muat di
array, dan menyisakan sisanya di antrean. Ini akibatnya, dengan array 6
`char` untuk kode paling panjang 5 karakter, diikuti pertanyaan nama.
Pengguna mengetik `ABCDEFGH`:

    Code (up to 5 characters): ABCDEFGH
    Name: Code [ABCDE], name [FGH]

`fgets` mengambil `ABCDE` dan menyisakan `FGH\n`. `fgets` kedua
menemukannya, jadi pertanyaan nama tidak pernah menunggu jawaban.

Perbaikannya: setelah membaca, cari baris barunya. Kalau ada, seluruh
baris muat; hapus seperti biasa. Kalau tidak ada, barisnya terpotong,
dan sisanya harus dibaca lalu dibuang, karakter demi karakter, sampai
dan termasuk baris barunya. Ini `exercises/18/08-discard-rest.c`:

```c
// Chapter 18 example: throw away the rest of a line that was too long
// for the array.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o discard exercises/18/08-discard-rest.c
// Run:     ./discard

#include <stdio.h>
#include <string.h>

int main(void) {
    char code[6] = "";
    char name[50] = "";

    printf("Code (up to 5 characters): ");
    fgets(code, sizeof code, stdin);

    size_t end = strcspn(code, "\n");
    if (code[end] == '\n') {
        code[end] = '\0';               // the whole line fit
    } else {
        int c = getchar();              // no newline: the line was cut
        while (c != '\n' && c != EOF) {
            c = getchar();
        }
    }

    printf("Name: ");
    fgets(name, sizeof name, stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("Code [%s], name [%s]\n", code, name);
    return 0;
}
```

    Code (up to 5 characters): ABCDEFGH
    Name: Keiko
    Code [ABCDE], name [Keiko]

`strcspn` memberikan posisi baris baru, atau posisi `'\0'` kalau tidak
ada baris baru (Bab 15). Melihat karakter di posisi itu membedakan kedua
kasus.

`while` di dalamnya membaca satu karakter setiap kali. Ia berhenti di
baris baru, yang mengakhiri baris ketikan pengguna, dan juga di `EOF`,
kalau input-nya berakhir tanpa baris baru; tanpa tes `EOF`, loop itu
tidak akan pernah berhenti dalam kasus tersebut, karena `getchar`
mengembalikan `EOF` di setiap panggilan setelah akhir input.

Kalau yang diketik tepat 5 karakter, kelimanya memenuhi array dan hanya
baris barunya yang tersisa. Cabang `else` berjalan, `getchar` membaca
baris baru itu, dan loop langsung berhenti. Tidak ada yang hilang.

::: note
Kode C lain sering menulis loop pembuang itu dalam satu baris:

```c
while ((c = getchar()) != '\n' && c != EOF) {}
```

Loop-nya sama: assignment di dalam tanda kurung membaca satu karakter,
lalu nilainya dibandingkan. Bentuk yang lebih panjang di atas
menunjukkan setiap langkah di barisnya sendiri.
:::

::: try-this
Jalankan `exercises/18/08-discard-rest.c` dan ketik kode yang panjangnya
tepat 5 karakter, lalu yang 6 karakter. Kemudian ubah `code[6]` menjadi
`code[3]` dan sesuaikan prompt-nya. Berapa panjang kode terpanjang yang
sekarang tetap utuh?
:::

## Loop mana yang dipakai

| Loop | Memeriksa | Pakai kalau |
|---|---|---|
| `for` | Sebelum setiap putaran | Kamu menghitung: jumlah putaran yang diketahui, atau posisi di string |
| `while` | Sebelum setiap putaran | Kamu mengulang sampai sesuatu terjadi: input habis, nilai ditemukan |
| `do ... while` | Setelah setiap putaran | Bloknya harus berjalan sekali sebelum diperiksa: tanya, lalu validasi |

Masing-masing bisa ditulis ulang sebagai salah satu yang lain, jadi ini
soal mudah dibaca, bukan soal apa yang mungkin. Bab 19 menaruh loop di
dalam loop, dan Bab 20 mengumpulkan tugas-tugas yang umum dikerjakan
loop: menghitung, menjumlahkan, mencari nilai terbesar, dan mencari.

## PR

File PR ada di `exercises/18/homework/`. Setiap starter bisa langsung
di-compile dan dijalankan. Soal 1, 3, 4, dan Tantangan mencetak satu
baris pengganti, yang kamu ganti dengan kodemu sendiri. Soal 2 adalah
program yang berjalan tapi punya bug untuk diperbaiki.

::: homework
### Soal 1 — Naik dan turun

Buka `exercises/18/homework/01-up-and-down.c`. Cetak bilangan genap dari
2 sampai 20 di satu baris dengan loop `for` yang menambah 2 setiap
putaran. Lalu cetak dari 20 turun ke 2 di baris berikutnya, dengan loop
`while`:

    2 4 6 8 10 12 14 16 18 20
    20 18 16 14 12 10 8 6 4 2

### Soal 2 — Kelebihan satu

Buka `exercises/18/homework/02-off-by-one.c`. Program ini seharusnya
mencetak tabel 7 dari `7 x 1 = 7` sampai `7 x 10 = 70`. Ia ter-compile
tanpa warning, tapi output-nya salah. Bandingkan baris pertama dan
terakhir dengan yang seharusnya, lalu perbaiki baris `for`-nya.

### Soal 3 — Huruf berjarak

Buka `exercises/18/homework/03-spaced-letters.c`. Program ini membaca
satu kata. Cetak kata itu dalam huruf besar, dengan satu spasi di antara
huruf-hurufnya dan tanpa spasi setelah huruf terakhir. Mengetik `Keiko`
mencetak:

    K E I K O

### Soal 4 — Pilih level

Buka `exercises/18/homework/04-pick-a-level.c`. Dengan `do ... while`,
tanyakan level dari 1 sampai 5 sampai jawabannya valid. Setelah jawaban
yang tidak valid, cetak `Levels go from 1 to 5.` dan tanya lagi. Lalu
cetak `Starting level 3.` dengan level yang dipilih. Kalau input-nya
habis sebelum ada jawaban valid, cetak `No more input.` dan akhiri dengan
`return 1;`.

    Level (1-5): 9
    Levels go from 1 to 5.
    Level (1-5): two
    Levels go from 1 to 5.
    Level (1-5): 3
    Starting level 3.

### Tantangan — Panjang baris

Buka `exercises/18/homework/05-line-lengths.c`. Baca baris sampai
input-nya habis, ke array 11 `char`, jadi paling banyak 10 karakter yang
muat. Untuk setiap baris, cetak nomornya, teksnya, dan panjangnya. Kalau
sebuah baris terlalu panjang, cetak bagian yang tersimpan diikuti
`(cut)`, dan buang sisa barisnya supaya tidak muncul sebagai baris
berikutnya. Baris yang panjangnya tepat 10 karakter tidak terpotong. Di
akhir, cetak jumlah barisnya:

    hello
    1: hello (5)
    Keiko Tanaka
    2: Keiko Tana (cut)
    2 lines
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](18-loops-solutions.html).
