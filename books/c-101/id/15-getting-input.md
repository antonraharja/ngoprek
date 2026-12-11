# 15. Mendapatkan input

Sejauh ini setiap nilai di programmu ditulis langsung di kode. Bab ini
membaca apa yang diketik pengguna di terminal, sehingga program yang sama
bisa bekerja dengan nilai yang berbeda setiap kali dijalankan.

C punya dua alat utama untuk ini. `scanf` membaca nilai langsung ke dalam
variabel, dan `fgets` membaca satu baris teks utuh. Keduanya ada di
`<stdio.h>`. Bab ini dimulai dengan `scanf`, menunjukkan di mana ia
bermasalah, lalu diakhiri dengan pola yang dipakai di sisa buku ini.

## Membaca angka dengan `scanf`

Ini program lengkapnya, dari `exercises/15/01-read-age.c`:

```c
// Chapter 15 example: read a whole number with scanf.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-age exercises/15/01-read-age.c
// Run:     .\read-age.exe

#include <stdio.h>

int main(void) {
    int age = 0;

    printf("How old are you? ");
    scanf("%d", &age);

    printf("Next year you will be %d.\n", age + 1);
    return 0;
}
```

Compile dan jalankan. Program mencetak pertanyaan lalu menunggu. Ketik `14`
dan tekan **Enter**:

    How old are you? 14
    Next year you will be 15.

`14` di baris pertama adalah apa yang kamu ketik. Program tidak
mencetaknya; terminal menampilkan ketikanmu saat kamu mengetik.

Ada tiga hal baru:

- **Prompt-nya tidak punya `\n`.** `printf("How old are you? ")`
  membiarkan kursor di akhir pertanyaan, jadi jawabannya diketik di baris
  yang sama. Spasi sebelum tanda kutip penutup menjaga jarak antara jawaban
  dan tanda tanya.
- **`scanf("%d", &age)`** menunggu sampai pengguna menekan Enter, lalu
  membaca satu bilangan bulat dan menyimpannya di `age`. Namanya singkatan
  dari "scan formatted". Format string-nya memakai penanda yang sama dengan
  `printf`, tapi ke arah sebaliknya: `%d` di `printf` mencetak angka, `%d`
  di `scanf` membacanya.
- **`&` sebelum `age`.** `printf` hanya butuh nilai `age`. `scanf` harus
  mengubah `age`, jadi ia perlu tahu *di mana* `age` disimpan. `&age`
  memberi tahu `scanf` di mana nilainya harus disimpan. Bab 26 menjelaskan
  apa yang sebenarnya dilakukan `&`; untuk sekarang, tulis `&` sebelum
  variabel angka yang kamu berikan ke `scanf`.

Lupa `&` adalah kesalahan yang umum. GCC memberi warning:

    exercises/15/01-read-age.c:11:13: warning: format '%d' expects argument of type 'int *', but argument 2 has type 'int' [-Wformat=]

`int *` adalah tipe untuk "tempat sebuah int disimpan", yang dibahas di
Bab 26. Jangan jalankan program dengan warning ini: `scanf` akan menyimpan
angkanya di tempat acak di memori, dan program bisa crash.

Untuk `double`, `scanf` butuh `%lf`, bukan `%f` seperti di `printf`.
Dengan `%f`, GCC memberi warning `format '%f' expects argument of type
'float *', but argument 2 has type 'double *'` dan bahkan menyarankan
`%lf` di bawah kodenya.

::: note
**Mengapa prompt muncul sebelum program menunggu.** `printf` tidak selalu
langsung mengirim teks ke layar. Ia bisa mengumpulkannya di tempat
penampungan, yang disebut *buffer*, dan mengirimnya nanti, biasanya saat
ada `\n`. Prompt tidak punya `\n`. Di terminal PowerShell di VS Code, dan
di terminal Linux, prompt tetap muncul sebelum program menunggu input,
jadi buku ini menulis prompt dengan `printf` biasa saja. Kalau kamu
menjalankan program di tempat yang pertanyaannya baru muncul setelah kamu
mengetik jawaban (jendela terminal MSYS2 bisa begitu), taruh
`fflush(stdout);` di baris setelah prompt. Perintah itu langsung mengirim
apa pun yang sedang ditahan `printf` ke layar.
:::

::: try-this
Jalankan `exercises/15/01-read-age.c` lagi dan ketik `abc`, bukan angka.
Lalu jalankan dan ketik `14 years`. Bandingkan kedua output-nya dengan
peringatan di akhir bab ini.
:::

## Membaca satu kata dengan `%s`

`%s` membaca teks ke dalam array `char`. Ini
`exercises/15/02-read-word.c`:

```c
// Chapter 15 example: read one word with scanf and a width.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-word exercises/15/02-read-word.c
// Run:     .\read-word.exe

#include <stdio.h>

int main(void) {
    char name[20] = "";

    printf("What is your name? ");
    scanf("%19s", name);

    printf("Hello, %s!\n", name);
    return 0;
}
```

    What is your name? Keiko
    Hello, Keiko!

Dua hal berbeda dari `%d`:

- **Tidak ada `&` sebelum `name`.** Array `char` diberikan tanpa `&`.
  Bab 27 menjelaskan alasannya. Tulis `&` untuk variabel `int` dan
  `double`, dan jangan tulis untuk array `char`.
- **Angka `19` di `%19s`** adalah batas: baca paling banyak 19 karakter.
  Array-nya punya tempat untuk 20, dan satu tempat dibutuhkan untuk `'\0'`
  yang mengakhiri setiap string (Bab 13). Jadi lebarnya selalu satu kurang
  dari ukuran array.

Tanpa lebar, `scanf("%s", name)` menyalin semua yang diketik pengguna,
sepanjang apa pun, ke dalam array. Nama 30 karakter menulis 11 karakter
melewati ujung array, menimpa memori milik hal lain. Program bisa mencetak
sampah, crash, atau tampak baik-baik saja lalu gagal belakangan. GCC tidak
memberi warning untuk ini. Selalu beri `%s` sebuah lebar.

`%s` juga berhenti di spasi pertama:

    What is your name? Keiko Tanaka
    Hello, Keiko!

`Tanaka` tidak hilang. Ia masih menunggu untuk dibaca, seperti yang
dijelaskan bagian berikutnya.

## Tempat teks ketikan menunggu

Apa yang diketik pengguna tidak langsung masuk ke variabel. Ketikan itu
masuk ke sebuah antrean yang disebut **standard input**, atau `stdin`.
Menekan Enter menambahkan karakter baris baru `'\n'` ke antrean dan
mengizinkan program membaca. Setiap pembacaan mengambil karakter dari
depan antrean dan menyisakan sisanya untuk pembacaan berikutnya.

Saat kamu mengetik `Keiko Tanaka` lalu menekan Enter, antreannya berisi:

    K e i k o ␣ T a n a k a \n

(`␣` menandai spasi.) `scanf("%19s", name)` mengambil `Keiko` dan berhenti
di spasi. ` Tanaka\n` tetap di antrean. Program di atas selesai tanpa
membacanya, jadi di sana tidak ada masalah. Di program yang lebih panjang,
pembacaan berikutnya mendapatkannya sebelum pengguna sempat mengetik
apa-apa.

`%d` bekerja dengan cara yang sama: ia melewati spasi dan baris baru di
depan angka, membaca digitnya, lalu berhenti di karakter pertama yang bukan
digit. Enter yang mengakhiri angka itu tetap di antrean.

## Baris baru yang tertinggal

`'\n'` yang tertinggal itu menyebabkan bug input paling umum di C. Bug ini
muncul saat `scanf` diikuti `fgets`, yang membaca satu baris utuh dan
dibahas di bagian berikutnya. `exercises/15/03-leftover-newline.c` punya
bug ini dengan sengaja:

```c
// Chapter 15 example: the newline that scanf leaves behind.
// This program has a bug on purpose: it never waits for the city.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o leftover exercises/15/03-leftover-newline.c
// Run:     .\leftover.exe

#include <stdio.h>
#include <string.h>

int main(void) {
    int age = 0;
    char city[50] = "";

    printf("Age: ");
    scanf("%d", &age);

    printf("City: ");
    fgets(city, sizeof city, stdin);
    city[strcspn(city, "\n")] = '\0';

    printf("Age %d, city [%s]\n", age, city);
    return 0;
}
```

Ketik `14` dan tekan Enter. Program tidak menunggu nama kota:

    Age: 14
    City: Age 14, city []

Antreannya berisi `14\n`. `scanf` mengambil `14` dan menyisakan `\n`.
`fgets` membaca sampai dan termasuk baris baru berikutnya, menemukan satu
di depan antrean, dan langsung selesai dengan baris kosong. Kurung siku di
`printf` terakhir membuat string kosong itu terlihat.

Perbaikannya adalah tidak mencampur keduanya: baca setiap jawaban dengan
`fgets`. Sisa bab ini menunjukkan caranya.

## Membaca satu baris utuh dengan `fgets`

`fgets` membaca satu baris utuh, termasuk spasi. Ini
`exercises/15/04-read-line.c`:

```c
// Chapter 15 example: read a whole line with fgets and remove the newline.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-line exercises/15/04-read-line.c
// Run:     .\read-line.exe

#include <stdio.h>
#include <string.h>

int main(void) {
    char name[50] = "";

    printf("Full name: ");
    fgets(name, sizeof name, stdin);
    printf("Raw:   [%s]\n", name);

    name[strcspn(name, "\n")] = '\0';
    printf("Clean: [%s]\n", name);

    printf("Hello, %s!\n", name);
    return 0;
}
```

    Full name: Keiko Tanaka
    Raw:   [Keiko Tanaka
    ]
    Clean: [Keiko Tanaka]
    Hello, Keiko Tanaka!

`fgets(name, sizeof name, stdin)` menerima tiga argument:

- **`name`**: array yang diisi. Tanpa `&`, sama seperti `%s`.
- **`sizeof name`**: ukuran array, di sini 50. `fgets` membaca paling
  banyak 49 karakter dan selalu menambahkan `'\0'`, jadi tidak bisa menulis
  melewati ujung array. `sizeof` (Bab 11) memberikan angkanya, jadi tetap
  benar kalau nanti ukuran array-nya kamu ubah.
- **`stdin`**: tempat membaca, yaitu antrean keyboard.

`fgets` berhenti setelah baris baru dan **menyimpannya** di dalam string.
Baris `Raw` memperlihatkannya: `]` penutup jatuh ke baris berikutnya,
karena `name` diakhiri `'\n'`. Di Windows, Enter menghasilkan dua
karakter, `\r\n`, tapi C membaca keyboard dalam *text mode* dan
mengubahnya menjadi satu `'\n'` sebelum programmu melihatnya. Jadi `'\n'`
adalah satu-satunya karakter yang perlu dihapus, di Windows maupun di
Linux.

### Menghapus baris baru

Baris ini menghapusnya:

```c
name[strcspn(name, "\n")] = '\0';
```

Baca dari dalam ke luar:

1. `strcspn(name, "\n")` berasal dari `<string.h>`. Fungsi ini menghitung
   karakter di awal `name` yang **tidak** ada di string kedua. Di sini
   string kedua hanya berisi `'\n'`, jadi yang dihitung adalah karakter
   sebelum baris baru. Untuk `"Keiko Tanaka\n"` hasilnya 12, yang juga
   merupakan indeks `'\n'`.
2. `name[12] = '\0'` menaruh penanda akhir string di tempat baris baru
   tadi. String-nya sekarang berakhir satu karakter lebih awal:
   `"Keiko Tanaka"`.

Kalau tidak ada baris baru, `strcspn` menghitung sampai akhir string dan
mengembalikan panjangnya, yaitu indeks `'\0'` yang sudah ada. Menulis
`'\0'` di atas `'\0'` tidak mengubah apa-apa. Jadi baris ini aman di kedua
kasus. Tidak ada baris baru kalau input berakhir tanpa Enter, atau kalau
barisnya terlalu panjang untuk array-nya.

Baris yang terlalu panjang akan terpotong: dengan `name[50]`, `fgets`
mengambil 49 karakter pertama dan menyisakan sisanya di antrean, tempat
pembacaan berikutnya menemukannya. Membuang sisanya butuh loop, yang
datang di Bab 18. Untuk sekarang, buat array teks lebih besar dari jawaban
apa pun yang kamu perkirakan.

Array di bab ini dimulai sebagai `""`. Kalau input berakhir sebelum
pengguna mengetik apa-apa, `fgets` membiarkan array-nya seperti semula,
jadi program bekerja dengan string kosong, bukan dengan isi memori yang
kebetulan ada di sana.

::: try-this
Ubah ukuran `name` di `exercises/15/04-read-line.c` menjadi `8`, lalu
compile, jalankan, dan ketik `Keiko Tanaka`. Hitung karakter di baris
`Raw`, dan perhatikan ke mana baris barunya pergi.
:::

## Angka dari sebuah baris: `atoi` dan `atof`

`fgets` selalu memberikan teks, bahkan saat pengguna mengetik digit. Untuk
mendapatkan angka, konversi teksnya dengan `atoi` atau `atof` dari
`<stdlib.h>` (Bab 14). Ini `exercises/15/05-line-to-number.c`:

```c
// Chapter 15 example: read lines with fgets, convert with atoi and atof.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o line-number exercises/15/05-line-to-number.c
// Run:     .\line-number.exe

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";

    printf("Quantity: ");
    fgets(line, sizeof line, stdin);
    int quantity = atoi(line);

    printf("Price:    ");
    fgets(line, sizeof line, stdin);
    double price = atof(line);

    printf("%d x %.2f = %.2f\n", quantity, price, quantity * price);
    return 0;
}
```

    Quantity: 3
    Price:    2.5
    3 x 2.50 = 7.50

Dua hal membuat program ini pendek:

- `atoi` dan `atof` berhenti di karakter pertama yang tidak bisa menjadi
  bagian angka, jadi `'\n'` di akhir `line` tidak mengganggu. Baris yang
  hanya dipakai untuk angka tidak perlu langkah `strcspn`.
- Satu array `line` cukup untuk kedua pertanyaan. Setiap jawaban
  dikonversi ke variabelnya sendiri sebelum `fgets` berikutnya menimpa
  `line`.

Spasi tambahan di `"Price:    "` membuat jawabannya sejajar di bawah satu
sama lain.

## Beberapa nilai di satu baris: `sscanf`

Kadang satu baris berisi beberapa nilai, seperti `4 5` untuk lebar dan
tinggi. `sscanf` bekerja seperti `scanf`, tapi membaca dari string, bukan
dari keyboard. Huruf `s` tambahan di depan berarti "string". Baca barisnya
dengan `fgets`, lalu ambil nilainya dengan `sscanf`. Ini
`exercises/15/06-sscanf.c`:

```c
// Chapter 15 example: read one line, then take two numbers from it with sscanf.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-size exercises/15/06-sscanf.c
// Run:     .\read-size.exe

#include <stdio.h>

int main(void) {
    char line[50] = "";
    int width = 0;
    int height = 0;

    printf("Width and height: ");
    fgets(line, sizeof line, stdin);
    sscanf(line, "%d %d", &width, &height);

    printf("A %d by %d room has an area of %d.\n", width, height, width * height);
    return 0;
}
```

    Width and height: 4 5
    A 4 by 5 room has an area of 20.

Argument pertama adalah string yang dibaca. Sisanya sama seperti `scanf`:
format string, lalu `&` sebelum setiap variabel angka. Spasi di
`"%d %d"` cocok dengan berapa pun spasi di antara kedua nilai.

Karena `sscanf` membaca dari `line` dan bukan dari antrean, tidak ada yang
tertinggal untuk pembacaan berikutnya: `fgets` sudah mengambil seluruh
baris, termasuk baris barunya.

Kalau pengguna hanya mengetik `4`, `sscanf` mengisi `width` dan
membiarkan `height` seperti semula:

    Width and height: 4
    A 4 by 0 room has an area of 0.

`height` mencetak `0` hanya karena diberi nilai `0` saat dideklarasikan.
Tanpa `= 0`, isinya adalah nilai apa pun yang ada di memori itu.

## Pola yang dipakai buku ini

Mulai dari sini, setiap program di buku ini membaca input dengan cara yang
sama:

1. Cetak prompt dengan `printf`, tanpa `\n`.
2. Baca seluruh baris dengan `fgets(line, sizeof line, stdin)`.
3. Lalu, tergantung jawabannya:
    - teks: hapus baris baru dengan `line[strcspn(line, "\n")] = '\0';`
    - satu angka: `atoi(line)` atau `atof(line)`
    - beberapa nilai di satu baris: `sscanf(line, ...)`

`scanf` sendirian tidak masalah untuk program uji cepat yang hanya membaca
angka. Jangan campur dengan `fgets`.

::: warn
Tidak satu pun dari alat ini menghentikan program saat input-nya salah.
`atoi("abc")` memberikan `0`, dan `atoi("14 years")` memberikan `14`,
karena berhenti di spasi. `scanf("%d", &age)` dengan `abc` tidak menyimpan
apa-apa, jadi `age` tetap bernilai seperti saat dideklarasikan, dan
`01-read-age.c` mencetak `Next year you will be 1.` Program berjalan terus
tanpa pesan.

`scanf` dan `sscanf` memang melaporkannya: keduanya mengembalikan jumlah
nilai yang berhasil diisi. `sscanf(line, "%d %d", &width, &height)`
mengembalikan `2` kalau kedua angka ditemukan, `1` kalau hanya lebarnya,
dan `0` kalau tidak ada. Memeriksa angka itu butuh `if`, yang datang di
Bab 16, dan bab itu memakainya. Untuk sekarang, ketik apa yang diminta
program, dan kalau hasilnya terlihat salah, periksa apa yang kamu ketik.
:::

## PR

File PR ada di `exercises/15/homework/`. Setiap starter bisa langsung
di-compile dan dijalankan. Soal 1, 2, 4, dan Tantangan mencetak satu baris
pengganti, yang kamu ganti dengan kodemu sendiri. Soal 3 adalah program
yang berjalan tapi punya bug untuk diperbaiki.

Untuk mencoba program, jalankan dan ketik jawabannya. Untuk memeriksa
baris output yang tepat, bandingkan dengan contoh di setiap soal.

::: homework
### Soal 1 — Sapa dengan nama

Buka `exercises/15/homework/01-greet-by-name.c`. Minta nama lengkap di
baris yang sama dengan pertanyaannya, baca dengan `fgets`, hapus baris
barunya, lalu cetak `Hello, <name>!`. Nama dengan spasi, seperti
`Keiko Tanaka`, harus keluar utuh.

### Soal 2 — Jumlah dua angka

Buka `exercises/15/homework/02-sum-of-two.c`. Minta dua bilangan bulat,
masing-masing dengan prompt-nya sendiri. Baca setiap baris dengan `fgets`,
konversi dengan `atoi`, lalu cetak jumlahnya seperti ini:

    a + b = c

dengan `a`, `b`, dan `c` adalah nilai sebenarnya.

### Soal 3 — Pertanyaan yang terlewat

Buka `exercises/15/homework/03-skipped-question.c`. Program ini menanyakan
level lalu nama, tapi tidak pernah menunggu nama. Jalankan untuk melihat
bug-nya. Ubah cara **level** dibaca supaya kedua pertanyaan menunggu
jawaban. Mengetik `7` dan `Keiko Tanaka` harus diakhiri dengan:

    Keiko Tanaka is level 7.

### Soal 4 — Persegi panjang

Buka `exercises/15/homework/04-rectangle.c`. Minta lebar dan tinggi
persegi panjang di satu baris, seperti `4 5`. Baca barisnya dengan
`fgets`, ambil dua bilangan bulat darinya dengan `sscanf`, lalu cetak:

    Area: 20
    Perimeter: 18

### Tantangan — BMI

Buka `exercises/15/homework/05-bmi.c`. Minta nama, tinggi badan dalam
meter (seperti `1.78`), dan berat badan dalam kilogram (seperti `72.5`),
masing-masing di barisnya sendiri. Hitung Body Mass Index:

    bmi = weight / (height * height)

lalu cetak satu baris dengan BMI satu angka di belakang titik:

    Keiko Tanaka, your BMI is 22.9
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](15-getting-input-solutions.html).
