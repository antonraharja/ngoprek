# 12. Angka dan matematika

Bab 11 menyimpan angka di variabel. Bab ini menghitung dengan angka-angka itu:
operator aritmetika, perbedaan pembagian bilangan bulat dan pembagian desimal,
konversi antara `int` dan `double`, cara singkat memperbarui variabel,
fungsi-fungsi di `<math.h>`, batas `int`, dan angka acak. Game membutuhkan
semua ini, dimulai dari proyek Tebak Angka di Bagian 4.

Contoh pendek lagi-lagi hanya menampilkan baris di dalam `main`.

## Operator aritmetika

| Operator | Arti | Contoh | Hasil |
|---|---|---|---|
| `+` | penjumlahan | `7 + 2` | `9` |
| `-` | pengurangan | `7 - 2` | `5` |
| `*` | perkalian | `7 * 2` | `14` |
| `/` | pembagian | `7 / 2` | `3` |
| `/` | pembagian | `7.0 / 2` | `3.5` |
| `%` | sisa bagi | `7 % 2` | `1` |

Operator ini bekerja dengan angka yang diketik langsung, dengan variabel, dan
dengan campuran keduanya:

```c
int width = 6;
int height = 4;
int area = width * height;
printf("Area: %d\n", area);
printf("Perimeter: %d\n", 2 * (width + height));
```

Output:

    Area: 24
    Perimeter: 20

Spasi di sekitar operator tidak wajib, `width*height` juga bisa, tapi spasi
membuat ekspresi lebih mudah dibaca.

## Pembagian bilangan bulat

`/` di antara dua nilai `int` menghasilkan `int`. Bagian di belakang titik
desimal **dibuang**, bukan dibulatkan: `7 / 2` adalah `3`, `9 / 10` adalah `0`.
Untuk bilangan negatif, pembuangannya ke arah nol, jadi `-7 / 2` adalah `-3`.

`%`, operator **sisa bagi** (juga disebut *modulo*), memberi sisa setelah
pembagian itu: `7 % 2` adalah `1`, karena 2 masuk ke 7 sebanyak tiga kali
dengan sisa 1. Kalau bilangan di kiri negatif, sisanya juga negatif: `-7 % 2`
adalah `-1`. `%` hanya bekerja untuk bilangan bulat. Di dalam format string,
`%` tetap ditulis `%%`, jadi mencetak ekspresi `7 % 2` dengan label terlihat
seperti ini:

```c
printf("7 %% 2 = %d\n", 7 % 2);
```

`/` dan `%` bersama-sama memecah sebuah besaran menjadi satuan yang lebih
besar dan lebih kecil:

```c
int minutes = 135;
printf("%d minutes = %d h %d min\n", minutes, minutes / 60, minutes % 60);
```

Output:

    135 minutes = 2 h 15 min

Dua pemakaian `%` lain yang umum: `n % 2` bernilai `0` untuk bilangan genap
dan `1` untuk bilangan ganjil positif, dan `n % 10` adalah digit terakhir
bilangan positif.

::: warn
Membagi `int` dengan nol, dengan `/` atau `%`, langsung menghentikan program,
dan shell melaporkan `Floating point exception` (mungkin diikuti
`(core dumped)`). GCC hanya memberi warning kalau nolnya terlihat di kode,
seperti `10 / 0`; dengan variabel yang kebetulan berisi `0`, GCC tidak bisa
melihatnya. Bab 16 menunjukkan cara memeriksa nilai sebelum membagi.
:::

## Urutan operasi

C mengikuti urutan dari matematika. `*`, `/`, dan `%` dikerjakan sebelum `+`
dan `-`. Operator dengan tingkat yang sama dikerjakan dari kiri ke kanan. Tanda
kurung mengalahkan keduanya:

```c
printf("2 + 3 * 4 = %d\n", 2 + 3 * 4);      // * before +
printf("(2 + 3) * 4 = %d\n", (2 + 3) * 4);  // brackets first
printf("10 - 4 - 3 = %d\n", 10 - 4 - 3);    // left to right
```

Output:

    2 + 3 * 4 = 14
    (2 + 3) * 4 = 20
    10 - 4 - 3 = 3

Kalau kamu tidak yakin dengan urutannya, tambahkan tanda kurung. Tanda kurung
tidak ada ruginya dan memberi tahu pembaca berikutnya apa maksudmu.

::: try-this
Buka `exercises/12/01-arithmetic.c`. Sebelum menjalankannya, tulis apa yang
kamu perkirakan dicetak setiap baris. Lalu compile, jalankan, dan bandingkan.
Tambahkan satu baris yang mencetak `-7 / 2` dan `-7 % 2`.
:::

## Mencampur `int` dan `double`

Kalau salah satu sisi operator adalah `double`, sisi lainnya dikonversi ke
`double` dulu, dan hasilnya `double`. Jadi `7.0 / 2` adalah `3.5`. Jebakannya,
C hanya melihat dua nilai dari setiap operator, bukan ke mana hasilnya
disimpan:

```c
int total = 7;
int count = 2;

double wrong = total / count;           // int / int: 3, then stored as 3.0
double right = (double)total / count;   // double / int: 3.5

printf("wrong: %.2f\n", wrong);
printf("right: %.2f\n", right);
```

Output:

    wrong: 3.00
    right: 3.50

Di baris pertama, `total / count` adalah `int / int`, jadi hasilnya `3`. Baru
setelah itu hasilnya disimpan di `double`, sebagai `3.0`. `.5`-nya sudah hilang
lebih dulu.

Perbaikan di baris kedua adalah **cast**: nama tipe di dalam tanda kurung di
depan sebuah nilai, `(double)total`. Cast menghasilkan nilai itu yang sudah
dikonversi ke tipe yang disebut. Sekarang pembagiannya `double / int`, yang
merupakan pembagian `double`. Cast hanya berlaku untuk `total`; `total` sendiri
tetap `int`.

Cast ke `int` bekerja ke arah sebaliknya dan membuang bagian desimalnya,
persis seperti saat kamu memberikan `double` ke `int`:

```c
double price = 3.99;
int whole = (int)price;                 // the decimal part is cut off
printf("(int)%.2f = %d\n", price, whole);
```

Output:

    (int)3.99 = 3

Contoh-contoh ini ada di `exercises/12/02-division-and-casts.c`.

::: note
Menulis cast lebih jelas daripada mengandalkan konversi otomatis, bahkan
ketika keduanya memberi hasil yang sama. `int whole = price;` bisa di-compile
tanpa warning dengan `-Wall -Wextra`, dan pembaca tidak bisa tahu apakah
desimal yang hilang itu disengaja. `(int)price` menyatakan bahwa itu disengaja.
:::

`%` sama sekali tidak menerima `double`. Seperti di Bab 11, bayangkan setiap
contoh dengan error berada di dalam `main` di sebuah file, kali ini bernama
`nums.c`:

```c
double price = 7.5;
printf("%d\n", price % 2);
```

    nums.c: In function 'main':
    nums.c:5:26: error: invalid operands to binary % (have 'double' and 'int')
        5 |     printf("%d\n", price % 2);
          |                          ^

*Operand* adalah nilai yang dikerjakan oleh operator. *Binary* di sini berarti
operatornya mengambil dua operand.

## Desimal itu perkiraan

`double` menyimpan sebagian besar bilangan desimal hanya secara perkiraan,
karena menyimpannya dalam bentuk biner. Biasanya kamu tidak melihatnya, karena
`%.2f` membulatkan output-nya:

```c
printf("%.2f\n", 0.1 + 0.2);
printf("%.20f\n", 0.1 + 0.2);
```

Output:

    0.30
    0.30000000000000004441

Selisihnya kecil sekali, tapi inilah sebabnya uang di program sungguhan sering
dihitung dalam sen utuh dengan `int`, dan kenapa dua nilai `double` yang
"seharusnya" sama kadang tidak sama. Untuk mencetak, `%.2f` sudah cukup.

## Memperbarui variabel

Mengubah variabel berdasarkan nilainya sendiri begitu umum sehingga C punya
bentuk singkatnya. Pasangan-pasangan ini melakukan hal yang sama:

| Bentuk panjang | Bentuk singkat |
|---|---|
| `gold = gold + 50;` | `gold += 50;` |
| `gold = gold - 30;` | `gold -= 30;` |
| `gold = gold * 2;` | `gold *= 2;` |
| `gold = gold / 4;` | `gold /= 4;` |
| `gold = gold % 7;` | `gold %= 7;` |

Ini disebut **compound assignment** (assignment gabungan). Tidak ada spasi di
dalam operatornya: `+=`, bukan `+ =`.

Menambah atau mengurangi tepat satu lebih umum lagi, dan punya operatornya
sendiri, **increment** `++` dan **decrement** `--`:

```c
int lives = 3;
lives++;                    // one more
printf("lives = %d\n", lives);
lives--;                    // one less
lives--;
printf("lives = %d\n", lives);
```

Output:

    lives = 4
    lives = 2

::: note
`++` dan `--` juga bisa ditaruh di depan, `++lives`, dan bisa dipakai di dalam
ekspresi yang lebih besar, di mana kedua posisi itu berperilaku berbeda. Kode
seperti itu sulit dibaca dan mudah salah. Buku ini memakai `++` dan `--` hanya
secara mandiri, sebagai pernyataan seperti `lives++;`. Secara mandiri,
`lives++;` dan `++lives;` melakukan hal yang sama.
:::

::: try-this
Buka `exercises/12/03-updating.c`. File ini menjalankan `gold` melalui `+=`,
`-=`, `*=`, dan `/=`. Telusuri nilai `gold` dengan tangan dulu, lalu jalankan
untuk memeriksa. Ubah `gold /= 4;` menjadi `gold /= 3;` dan jelaskan hasil
barunya.
:::

## Library matematika: `<math.h>`

Untuk apa pun di luar lima operator tadi, library standar punya fungsi-fungsi
yang dideklarasikan di header `<math.h>`. Fungsi-fungsi ini menerima nilai
`double` dan mengembalikan `double`:

| Fungsi | Memberi | Contoh | Hasil |
|---|---|---|---|
| `sqrt(x)` | akar kuadrat | `sqrt(16)` | `4.0` |
| `pow(x, y)` | `x` pangkat `y` | `pow(2, 10)` | `1024.0` |
| `fabs(x)` | nilai mutlak | `fabs(-4.2)` | `4.2` |
| `round(x)` | bilangan bulat terdekat, setengah dibulatkan menjauhi nol | `round(2.5)` | `3.0` |
| `floor(x)` | bilangan bulat terdekat di bawahnya | `floor(2.5)` | `2.0` |
| `ceil(x)` | bilangan bulat terdekat di atasnya | `ceil(2.5)` | `3.0` |

```c
printf("sqrt(16)    = %.2f\n", sqrt(16));
printf("pow(2, 10)  = %.2f\n", pow(2, 10));
printf("fabs(-4.2)  = %.2f\n", fabs(-4.2));
printf("round(2.5)  = %.2f\n", round(2.5));
printf("floor(2.5)  = %.2f\n", floor(2.5));
printf("ceil(2.5)   = %.2f\n", ceil(2.5));
printf("round(-2.5) = %.2f\n", round(-2.5));
printf("floor(-2.5) = %.2f\n", floor(-2.5));
printf("ceil(-2.5)  = %.2f\n", ceil(-2.5));
```

Output:

    sqrt(16)    = 4.00
    pow(2, 10)  = 1024.00
    fabs(-4.2)  = 4.20
    round(2.5)  = 3.00
    floor(2.5)  = 2.00
    ceil(2.5)   = 3.00
    round(-2.5) = -3.00
    floor(-2.5) = -3.00
    ceil(-2.5)  = -2.00

Ini adalah `exercises/12/04-math-functions.c`. Beberapa hal:

- Hasilnya `double`, bahkan ketika tidak ada apa-apa di belakang titik, jadi
  dicetak dengan `%f` atau `%.2f`. Untuk mendapat `int`, lakukan cast pada
  hasilnya: `int rounded = (int)round(x);`.
- `floor` selalu turun dan `ceil` selalu naik, yang untuk bilangan negatif
  berarti menjauhi dan mendekati nol: `floor(-2.5)` adalah `-3`.
- C tidak punya operator pangkat. `^` ada, tapi artinya lain sama sekali:
  operator ini menggabungkan bit-bit dari dua bilangan, yang tidak dipakai di
  buku ini. `2 ^ 10` bisa di-compile dan menghasilkan `8`, dengan warning dari
  GCC: `result of '2^10' is 8`. Pakai `pow`.
- Untuk nilai mutlak sebuah `int`, pakai `abs` dari `<stdlib.h>`. `fabs` untuk
  `double`.

`#include`-nya ditaruh di atas, di sebelah `<stdio.h>`:

```c
#include <math.h>
#include <stdio.h>
```

### Linking dengan `-lm`

Baris compile untuk program yang memakai `<math.h>` diakhiri dengan `-lm`:

    gcc -std=c17 -Wall -Wextra -pedantic -o mathfn exercises/12/04-math-functions.c -lm

`-lm` memberi tahu GCC untuk me-**link** library matematika, file yang berisi
kode `sqrt`, `pow`, dan yang lainnya. Header hanya menjelaskan fungsinya;
library-lah yang berisi fungsinya. Di Linux, library matematika adalah file
terpisah, dan tanpa `-lm` build-nya gagal di langkah terakhir:

    undefined reference to `sqrt'

`04-math-functions.c` adalah pengecualian yang bisa membingungkan: file itu
tetap bisa di-build tanpa `-lm`. Setiap panggilan di dalamnya memakai nilai
tetap, seperti `sqrt(16)`, dan GCC menghitung sendiri hasilnya saat
meng-compile, jadi programnya tidak pernah memanggil library. Panggilan pada
nilai yang baru diketahui saat program berjalan, seperti variabel, butuh
library-nya, dan saat itu `-lm` wajib. Baris `// Compile:` di buku ini selalu
diakhiri `-lm` kalau file-nya memakai `<math.h>`, jadi perintahnya bekerja
apa pun bentuk panggilannya. `-lm` harus datang **setelah** nama file `.c`.

## Seberapa besar `int` bisa menjadi?

Bab 11 menunjukkan bahwa `int` memakai 4 byte. Itu memberinya jangkauan yang
tetap, dan header `<limits.h>` menamai kedua ujungnya: `INT_MIN` dan
`INT_MAX`. Untuk bilangan bulat yang lebih besar ada `long long`, 8 byte,
dicetak dengan `%lld`, dengan batas `LLONG_MIN` dan `LLONG_MAX`:

```c
printf("int:       %d to %d\n", INT_MIN, INT_MAX);
printf("long long: %lld to %lld\n", LLONG_MIN, LLONG_MAX);
```

Output:

    int:       -2147483648 to 2147483647
    long long: -9223372036854775808 to 9223372036854775807

Sekitar plus atau minus 2,1 miliar untuk `int`, dan 9,2 miliar miliar untuk
`long long`. Kedua tipe ini punya ukuran tersebut di Linux maupun Windows.

::: note
C juga punya tipe bernama `long`. Di Linux 64-bit, dan karena itu di WSL,
ukurannya 8 byte, sama dengan `long long`. Dengan compiler Windows ukurannya
4 byte, sama dengan `int`. Kode yang mengandalkan `long` untuk angka besar
akan rusak ketika dipindah ke Windows. Buku ini memakai `long long` kalau
`int` terlalu kecil, karena ukurannya 8 byte di keduanya.
:::

Melewati batas disebut **overflow**. Untuk `int`, standar C menyatakan hasil
overflow sebagai **undefined behavior** (perilaku yang tidak terdefinisi):
standar sama sekali tidak memberi aturan tentang apa yang dilakukan program.
GCC memberi warning kalau overflow-nya terlihat di kode:

```c
int coins = INT_MAX + 1;
printf("%d\n", coins);
```

    nums.c: In function 'main':
    nums.c:5:25: warning: integer overflow in expression of type 'int' results in '-2147483648' [-Woverflow]
        5 |     int coins = INT_MAX + 1;
          |                         ^

Kalau nilainya berasal dari variabel, tidak ada warning.
`exercises/12/05-limits.c` melakukan penjumlahan yang sama saat program
berjalan:

```c
long long big = INT_MAX;
big = big + 1;              // fits easily in a long long
printf("INT_MAX + 1 as long long: %lld\n", big);

int coins = INT_MAX;
coins = coins + 1;          // overflow: undefined behavior
printf("INT_MAX + 1 as int: %d\n", coins);
```

Output:

    INT_MAX + 1 as long long: 2147483648
    INT_MAX + 1 as int: -2147483648

Di PC pada umumnya, `int` **berputar** ke nilai paling negatif: pemain dengan
2147483647 koin menemukan satu koin lagi dan tiba-tiba berutang. Kata "pada
umumnya" itulah intinya: undefined behavior bisa memberi hasil ini hari ini
dan hasil lain dengan opsi compiler yang berbeda. Jangan mengandalkannya. Pilih
tipe yang cukup besar untuk nilai yang akan ditangani program.

## Angka acak

Game butuh angka yang tidak bisa ditebak: lemparan dadu, angka rahasia untuk
ditebak. Library standar punya `rand`, di `<stdlib.h>`. Setiap panggilan
mengembalikan bilangan bulat baru dari `0` sampai `RAND_MAX`.

Angka-angka ini tidak benar-benar acak. `rand` menghitung setiap angka dari
angka sebelumnya, dimulai dari nilai yang disebut **seed** (benih). Seed yang
sama memberi urutan yang sama setiap kali program dijalankan. Untuk mendapat
urutan yang berbeda di setiap run, beri seed sekali, di awal `main`, dengan
waktu saat ini:

```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    srand(time(NULL));          // seed once, at the start

    printf("rand():          %d\n", rand());
    printf("RAND_MAX:        %d\n", RAND_MAX);
    printf("die (1 to 6):    %d\n", rand() % 6 + 1);
    printf("1 to 100:        %d\n", rand() % 100 + 1);
    return 0;
}
```

Output (satu run):

    rand():          1305050472
    RAND_MAX:        2147483647
    die (1 to 6):    6
    1 to 100:        62

Ini adalah `exercises/12/06-random.c`. Apa yang dilakukan setiap bagian:

- `time(NULL)`, dari `<time.h>`, mengembalikan waktu saat ini sebagai jumlah
  detik. `NULL` berarti "tidak ada": `time` juga bisa menyimpan waktunya di
  tempat lain, dan `NULL` menyatakan jangan. Bab 26 menjelaskannya; sampai saat
  itu, tulis `time(NULL)` apa adanya.
- `srand(...)` mengatur seed. Panggil **sekali**, di awal. Memanggilnya sebelum
  setiap `rand()` mengulang urutannya setiap kali, dan dalam detik yang sama
  setiap panggilan lalu mengembalikan angka yang sama.
- `rand() % 6` adalah sisa bagi dengan 6, yang selalu `0` sampai `5`.
  Menambahkan `1` menggesernya menjadi `1` sampai `6`. Secara umum,
  **`rand() % n + 1`** memberi bilangan bulat dari `1` sampai `n`.

`RAND_MAX` adalah angka terbesar yang bisa dikembalikan `rand`. Dengan glibc,
library C di Ubuntu, nilainya 2147483647, sama dengan `INT_MAX`. Standar C hanya
menjamin paling sedikit 32767, dan sebagian library C berhenti di situ. Pola
`rand() % n + 1` bekerja dengan keduanya, selama `n` jauh lebih kecil daripada
`RAND_MAX`.

::: try-this
Compile dan jalankan `exercises/12/06-random.c` beberapa kali. Lalu taruh `//`
di depan baris `srand`, compile, dan jalankan beberapa kali lagi. Apa yang
berubah? Jalankan dua kali dalam detik yang sama dengan `srand` dikembalikan:
apa yang terjadi?
:::

::: note
`rand` cukup baik untuk game dan latihan. `rand` tidak cocok untuk apa pun di
mana penyerang tidak boleh bisa menebak angkanya, seperti password atau token
keamanan.
:::

## PR

File PR ada di `exercises/12/homework/`. Setiap starter bisa di-compile dan
mencetak baris pengganti; ganti dengan kodemu sendiri. Beberapa starter sudah
mencetak variabelnya, supaya bisa di-compile tanpa warning variabel yang tidak
dipakai. Soal 4 butuh dua baris `#include` lagi, dan Tantangan butuh
`<math.h>` dan `-lm`, seperti yang disebut komentar di atas file-nya.

::: homework
### Soal 1 — Dompet

Buka `exercises/12/homework/01-wallet.c`. `gold` dimulai dari 100. Dengan
`+=`, `-=`, dan `*=`, terapkan perubahan berikut secara berurutan, dan cetak
`gold` setelah setiap perubahan: kamu menemukan 40 gold, kamu membeli pedang
seharga 25, sebuah mantra menggandakan gold-mu. Output-nya harus persis:

    Start: 100
    Found 40: 140
    Bought a sword: 115
    Doubled: 230

### Soal 2 — Rata-rata

Buka `exercises/12/homework/02-average.c`. Tiga variabel `int` menyimpan nilai
7, 8, dan 8. Di bawah baris `Scores`, cetak rata-ratanya dengan dua digit di
belakang titik:

    Average: 7.67

Biarkan nilainya tetap `int`. Kalau kamu mendapat `7.00`, baca lagi
"Mencampur `int` dan `double`".

### Soal 3 — Jam, menit, detik

Buka `exercises/12/homework/03-time-split.c`. `total_seconds` bernilai 7384.
Dengan `/` dan `%`, cetak baris ini di bawah baris `Total`:

    7384 s = 2 h 3 min 4 s

Jangan ketik 2, 3, atau 4 sendiri. Programnya harus tetap benar ketika kamu
mengubah `total_seconds`; coba 3661 dan 59.

### Soal 4 — Lempar dua dadu

Buka `exercises/12/homework/04-two-dice.c`. Lempar dua dadu bersisi enam,
masing-masing ke variabelnya sendiri, lalu cetak hasil lemparan dan totalnya,
misalnya:

    Die 1: 4
    Die 2: 6
    Total: 10

Beri seed dengan `srand(time(NULL))` supaya setiap run berbeda.

### Tantangan — Sisi miring

Buka `exercises/12/homework/05-hypotenuse.c`. `a` dan `b` adalah dua sisi
pendek sebuah segitiga siku-siku, 5 dan 7. Sisi miring `c` adalah akar kuadrat
dari `a*a + b*b`. Cetak persis:

    a = 5, b = 7
    c = 8.60
    c rounded = 9

Nilai terakhir harus dicetak dari variabel `int`: bulatkan `c`, lalu lakukan
cast pada hasilnya.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](12-numbers-and-math-solutions.html).
