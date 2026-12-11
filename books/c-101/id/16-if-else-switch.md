# 16. if, else dan switch

Sejauh ini, program menjalankan baris yang sama setiap kali. Bab ini
menambahkan **kondisi**: pertanyaan yang jawabannya benar atau salah.
Jawaban itu menentukan baris mana yang dijalankan. Bab 03 menggambarnya
sebagai belah ketupat di flowchart; di sini ia menjadi C. Seperti
sebelumnya, contoh pendek hanya menunjukkan baris yang ada di dalam
`main`.

## Membandingkan nilai

Kondisi dibangun dari operator perbandingan. Masing-masing
membandingkan dua nilai.

| Operator | Arti                          |
|----------|-------------------------------|
| `==`     | sama dengan                   |
| `!=`     | tidak sama dengan             |
| `<`      | kurang dari                   |
| `>`      | lebih dari                    |
| `<=`     | kurang dari atau sama dengan  |
| `>=`     | lebih dari atau sama dengan   |

Perbandingan memberikan sebuah `int`: `1` kalau benar dan `0` kalau
salah. Ini `exercises/16/01-compare.c`:

```c
int a = 7;
int b = 8;

printf("7 == 7: %d\n", a == 7);
printf("7 == 8: %d\n", a == b);
printf("7 != 8: %d\n", a != b);
printf("7 <  8: %d\n", a < b);
printf("7 >  8: %d\n", a > b);
printf("7 <= 7: %d\n", a <= 7);
printf("7 >= 8: %d\n", a >= b);
printf("'a' == 'A': %d\n", 'a' == 'A');
```

Output:

    7 == 7: 1
    7 == 8: 0
    7 != 8: 1
    7 <  8: 1
    7 >  8: 0
    7 <= 7: 1
    7 >= 8: 0
    'a' == 'A': 0

`char` adalah angka kecil (Bab 13), jadi membandingkan dua karakter
berarti membandingkan kodenya. `'a'` adalah 97 dan `'A'` adalah 65, jadi
keduanya tidak sama. Bab 17 melihat `1` dan `0` ini lebih dekat.

## Pernyataan `if`

`if` menjalankan satu blok kode hanya kalau kondisinya benar.

```c
int age = 16;

if (age >= 18) {
    puts("You can vote.");
}
```

Baca dari kiri ke kanan: *kalau umurnya paling sedikit 18, cetak
pesannya*. Di sini `age` bernilai 16, jadi program tidak mencetak
apa-apa.

Bentuknya:

- Kondisinya ditulis di dalam **tanda kurung**. Tanda kurung ini wajib:
  `if age >= 18 {` berhenti dengan `expected '(' before 'age'`.
- **Kurung kurawal** `{ }` memuat baris yang dijalankan kalau kondisinya
  benar. Ini disebut *blok*. Tidak ada `;` setelah `)` atau setelah `}`
  penutup.
- Isi bloknya diberi indentasi 4 spasi, sama seperti isi `main`.

### Selalu tulis kurung kurawal

C membolehkan kurung kurawal dihilangkan kalau isinya hanya satu baris.
Kalau begitu, `if` hanya mengatur tepat satu pernyataan, yaitu yang
langsung setelahnya, apa pun kesan yang diberikan indentasinya.
`exercises/16/04-missing-braces.c` menunjukkan jebakannya:

```c
int gold = 5;

if (gold >= 10)
    puts("You buy a sword.");
    puts("Your gold goes down by 10.");

printf("Gold: %d\n", gold);
```

`puts` kedua terlihat seperti bagian dari `if`. Padahal bukan. GCC
memperhatikan indentasinya dan memberi warning:

    exercises/16/04-missing-braces.c: In function 'main':
    exercises/16/04-missing-braces.c:13:5: warning: this 'if' clause does not guard... [-Wmisleading-indentation]
       13 |     if (gold >= 10)
          |     ^~
    exercises/16/04-missing-braces.c:15:9: note: ...this statement, but the latter is misleadingly indented as if it were guarded by the 'if'
       15 |         puts("Your gold goes down by 10.");
          |         ^~~~

Output-nya menunjukkan bug-nya: tidak ada pedang, tapi ada pesan soal
membayarnya.

    Your gold goes down by 10.
    Gold: 5

Buku ini selalu menulis kurung kurawal, bahkan untuk satu baris. Baris
kedua yang ditambahkan belakangan lalu masuk ke dalam blok, tempat yang
memang dimaksud.

::: try-this
Buka `exercises/16/04-missing-braces.c`, compile, dan baca warning-nya.
Tambahkan `{` setelah kondisi dan `}` setelah `puts` kedua. Compile dan
jalankan lagi. Lalu ubah `gold` menjadi `15`.
:::

## `else` untuk kasus lainnya

`else` dijalankan kalau kondisinya salah. Bersama `if`, tepat satu dari
dua blok yang dijalankan:

```c
int age = 16;

if (age >= 18) {
    puts("You can vote.");
} else {
    puts("Not old enough to vote yet.");
}
```

Output:

    Not old enough to vote yet.

`} else {` dalam satu baris adalah gaya buku ini. C juga menerima `else`
di baris di bawah `}`.

## `else if` untuk rantai kondisi

Untuk lebih dari dua kasus, rangkai dengan `else if`. C menguji setiap
kondisi berurutan dan menjalankan blok dari kondisi pertama yang benar.
Sisanya dilewati. Ini `exercises/16/02-grade.c`:

```c
char line[50] = "";

printf("Score: ");
fgets(line, sizeof line, stdin);
int score = atoi(line);

if (score >= 90) {
    puts("Grade: A");
} else if (score >= 80) {
    puts("Grade: B");
} else if (score >= 70) {
    puts("Grade: C");
} else if (score >= 60) {
    puts("Grade: D");
} else {
    puts("Grade: F");
}
```

    Score: 73
    Grade: C

73 tidak `>= 90` dan tidak `>= 80`, tapi `>= 70`, jadi blok ketiga
dijalankan dan rantainya berhenti di situ. `73 >= 60` juga benar, tapi
tidak pernah diuji.

Urutan itu penting. Kalau `score >= 60` ditaruh paling atas, setiap
nilai lulus akan mendapat `D`, dan tidak ada yang melihat A, B, atau C.

::: try-this
Jalankan `exercises/16/02-grade.c` dengan nilai tepat di batas: 60, 70,
80, 90, dan juga 59 dan 100. Periksa bahwa `>=` ikut menghitung batasnya.
:::

## Variabel yang dibuat di dalam blok

Variabel yang dideklarasikan di dalam blok hanya ada sampai `}` penutup
blok itu. Kode ini terlihat benar, tapi tidak bisa di-compile:

```c
int score = 73;
if (score >= 60) {
    int bonus = 10;
}
printf("Bonus: %d\n", bonus);
```

GCC melaporkan dua masalah: `warning: unused variable 'bonus'` di dalam
blok, dan `error: 'bonus' undeclared (first use in this function)` di
`printf`. `bonus` di dalam kurung kurawal sudah hilang saat `printf`
dijalankan. Deklarasikan variabelnya *sebelum* `if`, dengan nilai awal,
dan di dalam blok cukup beri nilai:

```c
int score = 73;
int bonus = 0;
if (score >= 60) {
    bonus = 10;
}
printf("Bonus: %d\n", bonus);   // Bonus: 10
```

Bab 24 membahas aturan ini, yang disebut *scope*, secara lengkap.

## `=` bukan `==`

Operator kesamaan adalah `==`, dua tanda sama dengan. Satu `=` adalah
assignment: ia mengubah variabel. Di C, assignment di dalam kondisi
diperbolehkan, jadi kesalahan ini tetap bisa di-compile.
`exercises/16/03-assign-or-compare.c`:

```c
int lives = 3;

if (lives = 0) {
    puts("Game over.");
} else {
    puts("Keep playing.");
}
printf("Lives left: %d\n", lives);
```

GCC memberi warning:

    exercises/16/03-assign-or-compare.c: In function 'main':
    exercises/16/03-assign-or-compare.c:13:9: warning: suggest parentheses around assignment used as truth value [-Wparentheses]
       13 |     if (lives = 0) {
          |         ^~~~~

Dan program mencetak:

    Keep playing.
    Lives left: 0

`lives = 0` mengisi `lives` dengan 0, dan nilai dari seluruh assignment
itu adalah 0, yang dihitung sebagai salah. Jadi pemain kehilangan semua
nyawanya tanpa disadari game-nya. Dengan `lives = 1`, kondisinya justru
selalu benar.

"Suggest parentheses" artinya: kalau kamu memang ingin assignment di
sini, tulis `if ((lives = 0))` untuk menyatakannya. Di buku ini itu
tidak pernah dimaksudkan. Kalau kamu melihat warning ini, yang kamu
maksud adalah `==`.

::: try-this
Compile `exercises/16/03-assign-or-compare.c`, baca warning-nya, lalu
jalankan. Ganti `=` dengan `==`, lalu jalankan dengan `lives` bernilai
`3` dan `0`.
:::

## Membandingkan nilai `double`

Bab 12 menunjukkan bahwa `double` menyimpan sebagian besar bilangan
desimal hanya secara perkiraan. `==` membandingkan setiap bit, jadi dua
nilai yang seharusnya sama bisa keluar berbeda.
`exercises/16/05-compare-doubles.c`:

```c
const double TOLERANCE = 0.000001;
double total = 0.1 + 0.2;

if (total == 0.3) {
    puts("== says: equal");
} else {
    puts("== says: not equal");
}

if (fabs(total - 0.3) < TOLERANCE) {
    puts("tolerance says: equal");
} else {
    puts("tolerance says: not equal");
}
```

Output:

    == says: not equal
    tolerance says: equal

Tes kedua menanyakan apakah kedua nilai *cukup dekat*: `fabs` dari
`<math.h>` (Bab 12) memberikan jarak di antara keduanya tanpa tanda, dan
tes itu memeriksa bahwa jaraknya di bawah batas kecil. Seberapa kecil
tergantung programnya; untuk uang dalam euro, setengah sen (`0.005`)
sudah masuk akal. File ini memakai `<math.h>`, jadi baris Compile-nya
diakhiri `-lm`.

`<`, `>`, `<=`, dan `>=` pada double tidak masalah, selama jawaban yang
tepat di batas tidak terlalu penting. `==` dan `!=` pada double butuh
toleransi.

## Membandingkan string: `strcmp`

`==` pada dua array `char` tidak membandingkan teksnya. Ia membandingkan
tempat di memori di mana array-nya disimpan, yang selalu berbeda. GCC
memberi warning untuk kedua bentuk:

- `if (answer == "swordfish")` memberikan `comparison with string
  literal results in unspecified behavior [-Waddress]`
- `if (answer == other)`, dengan dua array, memberikan `comparison
  between two arrays [-Warray-compare]`

Pakai `strcmp` dari Bab 14. Fungsi ini memberikan 0 kalau kedua string
sama, jadi tesnya `strcmp(...) == 0`. Ini
`exercises/16/06-compare-strings.c`:

```c
char answer[50] = "";

printf("Password: ");
fgets(answer, sizeof answer, stdin);
answer[strcspn(answer, "\n")] = '\0';

if (strcmp(answer, "swordfish") == 0) {
    puts("Welcome in.");
} else {
    puts("Wrong password.");
}
```

    Password: swordfish
    Welcome in.

    Password: Swordfish
    Wrong password.

Baris `strcspn` penting di sini. Tanpa baris itu, `answer` berisi
`"swordfish\n"`, yang tidak sama dengan `"swordfish"`, dan password yang
benar pun ditolak.

`strcmp(a, b) != 0` berarti kedua string berbeda. `strcmp(a, b) < 0`
berarti `a` datang lebih dulu menurut kode karakter; yang dijamin hanya
tandanya, jadi jangan pernah menguji `== -1`.

::: note
Bab 14 menyebutkan bahwa `snprintf` mengembalikan panjang teks yang
diinginkan, dan hasil yang sama dengan atau lebih besar dari ukurannya
berarti teksnya terpotong. Sekarang program bisa memeriksanya:

```c
int wanted = snprintf(tag, sizeof(tag), "%s", name);
if (wanted >= (int)sizeof(tag)) {
    puts("The name was cut.");
}
```

Cast `(int)` dibutuhkan karena `sizeof` memberikan tipe unsigned, yaitu
bilangan bulat yang tidak bisa negatif. Tanpa cast, GCC memberi warning
`comparison of integer expressions of different signedness`.
:::

## Memeriksa input

Bab 15 ditutup dengan janji: `scanf` dan `sscanf` mengembalikan jumlah
nilai yang berhasil diisi, dan `if` bisa memeriksa angka itu. Bab 12
memberi janji lain: membagi `int` dengan nol menghentikan program, jadi
periksa pembaginya lebih dulu. `exercises/16/07-divide.c` melakukan
keduanya:

```c
char line[50] = "";
int total = 0;
int people = 0;

printf("Coins and people: ");
fgets(line, sizeof line, stdin);

if (sscanf(line, "%d %d", &total, &people) != 2) {
    puts("Please type two whole numbers, such as 17 5.");
} else if (people == 0) {
    puts("Nobody to share with.");
} else {
    printf("Each gets %d, %d left over.\n", total / people, total % people);
}
```

    Coins and people: 17 5
    Each gets 3, 2 left over.

    Coins and people: 17
    Please type two whole numbers, such as 17 5.

    Coins and people: 17 0
    Nobody to share with.

Baca rantainya berurutan:

1. `sscanf` dijalankan sebagai bagian dari kondisi. Ia mengisi `total`
   dan `people` lalu mengembalikan berapa yang terisi. Apa pun selain
   `2` berarti barisnya bukan yang diminta program. (Untuk baris kosong
   ia mengembalikan `-1`, yang disebut `EOF`; itu juga bukan `2`.)
2. Hanya kalau kedua angka ada, rantainya sampai ke `people == 0`.
3. Hanya kalau `people` bukan nol, pembagiannya dijalankan.

Urutan ini membuat setiap tes aman: pembagian tidak pernah dicapai
dengan nol, dan `people` tidak pernah diperiksa kalau tidak terbaca.

`atoi` tidak bisa melaporkan masalah dengan cara ini: ia mengembalikan
`0` untuk `abc` maupun untuk `0`. Kalau perbedaannya penting, baca
angkanya dengan `sscanf(line, "%d", &n)` dan periksa bahwa hasilnya `1`.
Bab 38 menunjukkan `strtol`, yang melaporkan lebih banyak lagi.

::: try-this
Jalankan `exercises/16/07-divide.c` dan ketik `abc`, lalu `17 x`, lalu
`17 0`. Kemudian hapus blok `else if (people == 0)`, compile, dan ketik
`17 0` lagi. Program berhenti di pembagian tanpa mencetak baris
hasilnya, dan shell melaporkan `Floating point exception` (mungkin
diikuti `(core dumped)`). Meskipun namanya begitu, ini adalah pesan
untuk pembagian bilangan bulat dengan nol. Kembalikan bloknya.
:::

## `switch` untuk satu nilai dan banyak kasus

Kalau sebuah rantai membandingkan satu nilai dengan beberapa konstanta,
`switch` mengatakannya lebih langsung. Ini `exercises/16/08-switch.c`:

```c
char line[50] = "";

puts("n) New game");
puts("l) Load game");
puts("q) Quit");
printf("Choice: ");
fgets(line, sizeof line, stdin);
char choice = line[0];

switch (choice) {
case 'n':
case 'N':
    puts("Starting a new game.");
    break;
case 'l':
case 'L':
    puts("Loading.");
    break;
case 'q':
case 'Q':
    puts("Goodbye.");
    break;
case '\n':
    puts("Nothing chosen.");
    break;
default:
    printf("No option '%c'.\n", choice);
    break;
}
```

    n) New game
    l) Load game
    q) Quit
    Choice: L
    Loading.

`line[0]` adalah karakter pertama yang diketik pengguna. Kalau pengguna
menekan Enter tanpa mengetik apa-apa, isinya adalah `'\n'` yang disimpan
`fgets`, karena itulah kasus tersebut ada di daftar.

Cara kerjanya:

- `switch (choice)` mengambil nilainya sekali. Setiap `case` menyebut
  satu nilai konstan, diikuti titik dua.
- Program melompat ke `case` yang cocok dan menjalankan baris dari situ
  **sampai bertemu `break`**. `break` melompat keluar dari `switch`, ke
  baris setelah `}` penutupnya.
- Beberapa label `case` yang berurutan berbagi baris yang mengikutinya.
  `'n'` dan `'N'` sama-sama memulai game baru.
- `default` dijalankan kalau tidak ada kasus yang cocok. Ia opsional,
  tapi tulislah: di situlah input yang tidak terduga berakhir. `break`
  setelahnya tidak dibutuhkan, karena tidak ada lagi yang mengikutinya,
  tapi menulisnya membuat setiap kasus punya bentuk yang sama.
- Baris `case` berada di indentasi yang sama dengan `switch`, dan baris
  di bawahnya diberi indentasi satu tingkat lagi.

`switch` hanya bekerja pada tipe bilangan bulat: `int`, `char`,
`long long`. `double` atau string berhenti dengan `switch quantity not
an integer`. Nilai `case` harus berupa konstanta yang ditulis langsung,
seperti `3` atau `'n'`. Variabel `const` tidak cukup di C: `case TOP:`
berhenti dengan `case label does not reduce to an integer constant`.
Untuk string, pakai rantai `else if` dengan `strcmp`.

### Fallthrough: `break` yang terlupa

Tanpa `break`, program tidak berhenti di `case` berikutnya. Ia *jatuh
terus* (fallthrough) dan menjalankan baris dari kasus berikutnya juga.
`exercises/16/09-fallthrough.c` melupakan satu:

```c
switch (place) {
case 1:
    puts("Gold");
case 2:
    puts("Silver");
    break;
case 3:
    puts("Bronze");
    break;
default:
    puts("No medal");
    break;
}
```

`-Wextra` menyalakan warning untuk ini:

    exercises/16/09-fallthrough.c: In function 'main':
    exercises/16/09-fallthrough.c:20:9: warning: this statement may fall through [-Wimplicit-fallthrough=]
       20 |         puts("Gold");
          |         ^~~~~~~~~~~~
    exercises/16/09-fallthrough.c:21:5: note: here
       21 |     case 2:
          |     ^~~~

Pemenangnya mendapat dua medali:

    Medal place (1-3): 1
    Gold
    Silver

Warning ini hanya muncul kalau sebuah kasus punya baris sendiri lalu
berlanjut ke kasus berikutnya. Label yang ditumpuk tanpa apa-apa di
antaranya, seperti `case 'n':` dan `case 'N':` di atas, tidak diberi
warning: berbagi baris jelas memang maksudnya. Selain itu, buku ini
tidak pernah sengaja memakai fallthrough. Setiap kasus diakhiri `break`.

::: try-this
Compile `exercises/16/09-fallthrough.c`, baca warning-nya, lalu
jalankan dengan `1`, `2`, dan `7`. Tambahkan `break` yang hilang, lalu
jalankan dengan `1` lagi.
:::

## PR

File PR ada di `exercises/16/homework/`. Soal 1, 3, dan Tantangan bisa
di-compile, dijalankan, dan mencetak satu baris pengganti, yang kamu
ganti dengan kodemu sendiri. Soal 2 mencetak dua nilainya dan satu baris
pengganti. Soal 4 sengaja di-compile dengan warning.

::: homework
### Soal 1 — Genap atau ganjil

Buka `exercises/16/homework/01-even-or-odd.c`. Minta sebuah bilangan
bulat, baca barisnya dengan `fgets`, dan ambil angkanya dengan `sscanf`.
Kalau `sscanf` tidak menemukan angka, cetak `That is not a whole
number.` Kalau ketemu, cetak misalnya `14 is even.` atau `-3 is odd.`
Coba bilangan ganjil negatif.

### Soal 2 — Gerbang level

Buka `exercises/16/homework/02-level-gate.c`. Ada dua variabel di bagian
atas: `level` (sebuah `int`) dan `has_key` (sebuah `bool`). Cetak
`You can enter the dungeon.` hanya kalau level-nya paling sedikit 10
**dan** pemainnya punya kunci. Kalau tidak, cetak tepat satu dari:

- `Level too low.` (hanya level-nya yang bermasalah),
- `Missing the key.` (level-nya cukup tapi kuncinya tidak ada),
- `Level too low and missing the key.` (keduanya).

Pakai hanya `if` dan `else`; sebuah `if` boleh berada di dalam blok `if`
lain. Sebuah `bool` bisa menjadi seluruh kondisinya: `if (has_key)`.
Ubah kedua nilainya dan jalankan keempat kombinasinya.

### Soal 3 — Nilai dengan switch

Buka `exercises/16/homework/03-grade-switch.c`. Baca sebuah nilai. Kalau
di bawah 0 atau di atas 100, cetak `Score must be from 0 to 100.` Kalau
tidak, cetak hurufnya dengan batas dari bab ini, tapi pilih dengan
`switch` pada `score / 10`, bukan rantai `if`. Pembagian bilangan bulat
membantu: `73 / 10` adalah `7`.

### Soal 4 — Perbaiki toko

Buka `exercises/16/homework/04-fix-the-shop.c`. File ini di-compile
dengan empat warning dan tidak pernah menjual apa-apa. Perbaiki supaya
bisa di-compile tanpa warning dan:

    Item (potion, sword): sword
    Pay with (c)oins or (g)ems: g
    Price: 15
    Paid with gems.

Komentar di bagian atas file menyebutkan dua input lagi untuk diperiksa.

### Tantangan — Kalkulator

Buka `exercises/16/homework/05-calculator.c`. Baca perhitungan seperti
`12 / 4` dari satu baris dengan `sscanf(line, "%d %c %d", ...)`. Periksa
bahwa ketiga bagiannya ditemukan, lalu pakai `switch` pada operatornya
untuk menangani `+`, `-`, `*`, `/`, dan `%`. Tolak pembagian dengan nol,
dan laporkan operator yang tidak dikenal:

    Calculation: 12 / 4
    12 / 4 = 3

    Calculation: 7 % 0
    Cannot divide by zero.

    Calculation: 3 ^ 2
    Unknown operator '^'.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](16-if-else-switch-solutions.html).
