# 09. Keputusan

Program menjadi menarik ketika ia melakukan hal yang berbeda dalam
situasi yang berbeda. Mesin tiket menarik biaya lebih murah untuk anak
daripada untuk orang dewasa. Sebuah game bilang "terlalu tinggi" atau
"terlalu rendah". Kalkulator menolak membagi dengan nol. Masing-masing
adalah sebuah **keputusan**: program melihat sebuah nilai lalu memilih
salah satu dari beberapa jalan. Di C++, alat utama untuk itu adalah
`if`.

Sejauh ini setiap program di buku ini berjalan dari baris pertama
`main` sampai baris terakhir, berurutan. Dengan `if`, sebagian baris
dijalankan dan sebagian lain dilewati, tergantung datanya. Karena itu
testing menjadi lebih penting: program bisa benar untuk satu input dan
salah untuk input lain, jadi kamu harus mencoba input yang melewati
setiap jalan.

Bab ini punya banyak aturan kecil. Yang dipakai di sisa buku adalah:
rangkaian `if`, `else if`, `else` dan menguji tepinya, operator
perbandingan, `&&`, `||` dan `!` dengan short-circuit evaluation,
`switch` dengan `break`, dan operator kondisional. `if` dengan
variabelnya sendiri dipakai lagi di Bab 21. Tiga bagian hanya menambah
detail: catatan tentang membandingkan dua string literal, paragraf
tentang `if (count)`, dan bagian "Variabel di dalam case". Ketiganya
diberi tanda; lewati saja pada bacaan pertama kalau bab ini terasa
berat. PR-nya tidak memerlukan ketiganya.

## if, else if, else

Dari `exercises/09/01-ticket.cpp`:

```cpp
if (age < 0) {
    std::cout << "That is not an age.\n";
} else if (age < 12) {
    std::cout << "Child ticket: 20000\n";
} else {
    std::cout << "Adult ticket: 40000\n";
}
```

Input:

```text
9
```

Output:

    Age: 9
    Child ticket: 20000

Kondisinya diperiksa dari atas ke bawah. Kondisi pertama yang benar
menang, bloknya dijalankan, dan sisanya dilewati. `else` menangkap semua
yang tersisa. Bagian `else if` boleh sebanyak yang kamu mau, dan `else`
boleh tidak ada.

Karena urutannya berpengaruh, `age < 12` tidak perlu menyebut "dan tidak
di bawah 0". Kasus itu sudah ditangani sebelumnya. Saat program sampai
di `else if`, ia sudah tahu bahwa `age < 0` salah.

Rangkaian seperti ini selalu menjalankan tepat satu blok, atau tidak
ada sama sekali kalau tidak ada `else`. Itulah bedanya dengan beberapa
`if` terpisah, yang masing-masing diperiksa sendiri-sendiri. Halaman
solusi bab ini menunjukkan apa yang salah kalau `else`-nya dihilangkan.

### Uji bagian tepinya

Sebuah keputusan punya tepi: nilai-nilai tempat jawabannya berubah.
Untuk program tiket, tepinya adalah 0 dan 12. Kebanyakan kesalahan ada
tepat di tepi, misalnya `<` padahal yang dimaksud `<=`. Jadi uji nilai
tepi itu sendiri dan nilai di sebelahnya:

Input:

```text
12
```

Output:

    Age: 12
    Adult ticket: 40000

| Input | Harapan | Kenapa diuji |
|---|---|---|
| -3 | bukan umur | cabang pertama |
| 0 | anak | umur valid terkecil, sebuah tepi |
| 11 | anak | umur anak terakhir |
| 12 | dewasa | umur dewasa pertama, sebuah tepi |
| 40 | dewasa | nilai biasa |

Ada satu input lagi yang layak dicoba, dan program ini tidak
menanganinya dengan baik:

Input:

```text
abc
```

Output:

    Age: abc
    Child ticket: 20000

Pembacaannya gagal, jadi `std::cin` menyimpan 0 ke `age`, dan 0 adalah
anak. Bab 8 sudah menunjukkan kenapa pembacaan yang gagal menjadi
masalah. Bab 10 menunjukkan cara bertanya lagi sampai input-nya berupa
angka.

### Selalu tulis kurung kurawalnya

Selalu tulis kurung kurawalnya, bahkan untuk satu pernyataan saja. Tanpa
kurung kurawal, hanya pernyataan pertama yang menjadi bagian dari `if`,
apa pun kesan yang diberikan indentasinya. Compiler tidak membaca
indentasi. Berikut program yang indentasinya menipu, dari
`exercises/09/06-misleading-indent.cpp`:

```cpp
int age = 30;

if (age < 12)
    std::cout << "Child ticket: 20000\n";
    std::cout << "Children must come with a parent.\n";

std::cout << "Enjoy the show.\n";
```

    Children must come with a parent.
    Enjoy the show.

Umurnya 30, tetapi baris kedua tetap tercetak. Hanya `std::cout`
pertama yang menjadi bagian dari `if`. Yang kedua adalah pernyataan
biasa yang selalu dijalankan. Dengan `-Wall`, g++ menyadari bahwa
indentasinya tidak cocok dengan apa yang dilakukan kode:

    exercises/09/06-misleading-indent.cpp: In function ‘int main()’:
    exercises/09/06-misleading-indent.cpp:12:5: warning: this ‘if’ clause does not guard... [-Wmisleading-indentation]
       12 |     if (age < 12)
          |     ^~
    exercises/09/06-misleading-indent.cpp:14:9: note: ...this statement, but the latter is misleadingly indented as if it were guarded by the ‘if’
       14 |         std::cout << "Children must come with a parent.\n";
          |         ^~~

Warning dan catatannya dibaca sebagai satu kalimat: `if` itu "does not
guard" (tidak menjaga) pernyataan di baris 14. Baris itu tidak
dilindungi oleh `if`, walaupun indentasinya bilang begitu. Dengan kurung kurawal, tidak ada keraguan
di mana bloknya berakhir, dan menambah baris belakangan tidak bisa
merusaknya.

## Membandingkan

| Operator | Arti |
|---|---|
| `==` | sama dengan |
| `!=` | tidak sama dengan |
| `<` `>` | kurang dari, lebih dari |
| `<=` `>=` | paling banyak, paling sedikit |

Perbandingan menghasilkan `bool`: `true` atau `false`. Kamu bisa
menyimpannya di variabel seperti nilai lain, dan `if` hanya melihat
apakah nilainya benar. Dua bentuk ini sama saja:

```cpp
if (age < 12) { ... }

bool child = age < 12;
if (child) { ... }
```

### Membandingkan teks

Perbandingan juga bekerja pada string, kalau setidaknya salah satu
sisinya `std::string`. `<` lalu berarti "muncul lebih dulu di kamus",
diperiksa satu karakter demi satu karakter dari kiri. Dari
`exercises/09/08-compare-text.cpp`:

```cpp
std::string fruit = "apple";

std::cout << std::boolalpha;
std::cout << "apple < banana:  " << (fruit < "banana") << "\n";
std::cout << "apple < apricot: " << (fruit < "apricot") << "\n";
std::cout << "apple < Banana:  " << (fruit < "Banana") << "\n";
std::cout << "app < apple:     " << (std::string("app") < fruit) << "\n";
std::cout << "10 < 9 as text:  " << (std::string("10") < "9") << "\n";
std::cout << "'B' < 'a':       " << ('B' < 'a') << "\n";
std::cout << "apple == Apple:  " << (fruit == "Apple") << "\n";
```

    apple < banana:  true
    apple < apricot: true
    apple < Banana:  false
    app < apple:     true
    10 < 9 as text:  true
    'B' < 'a':       true
    apple == Apple:  false

`fruit` adalah `std::string`, jadi baris-baris yang memakai `fruit`
membandingkan teks. Baris `app` dan `10` tidak punya variabel.
`std::string("app")` membuat `std::string` dari literal itu di tempat:
sebuah nilai tanpa nama, yang hilang di akhir baris. Tanpa itu, kedua
sisinya adalah string literal, dan catatan di bawah menunjukkan kenapa
itu tidak berhasil.

- `apple` dan `apricot` sama-sama diawali `ap`. Di karakter ketiga, `p`
  muncul sebelum `r`, jadi `apple` lebih kecil.
- `app` adalah awal dari `apple`. Yang lebih pendek muncul lebih dulu.
- `apple < Banana` salah. Karakter dibandingkan menurut angkanya, dan
  semua huruf besar berada sebelum semua huruf kecil. `'B'` adalah 66,
  `'a'` adalah 97.
- `"10" < "9"` benar. Sebagai teks, `1` muncul sebelum `9`, dan sisanya
  tidak berpengaruh. Untuk membandingkan angka, ubah dulu dengan
  `std::stoi` (Bab 7).
- `==` itu persis. `apple` dan `Apple` berbeda.

::: warn
*Detail; paragraf ini boleh kamu lewati pada bacaan pertama.*
`"apple" < "banana"` dengan dua string literal tanpa `std::string`
tidak membandingkan teksnya. Yang dibandingkan adalah tempat kedua
literal itu kebetulan disimpan di memori. g++ memberi warning soal ini
dengan `-Wall`, dan C++20 menandainya sebagai usang (deprecated).
Jadikan salah satu sisinya `std::string`.
:::

Bab 6 sudah menunjukkan kenapa dua `double` sebaiknya tidak
dibandingkan dengan `==`: `0.1 + 0.2` tidak persis `0.3`. `<` dan `>`
pada `double` tidak masalah.

### Satu = atau dua

Satu `=` adalah pengisian nilai, dua adalah perbandingan. Kode yang
tertukar tetap bisa di-compile. Dari
`exercises/09/05-single-equals.cpp`:

```cpp
int score = 0;
if (score = 10) {
    std::cout << "You win with " << score << "\n";
}
```

g++ memberi warning:

    exercises/09/05-single-equals.cpp: In function ‘int main()’:
    exercises/09/05-single-equals.cpp:11:15: warning: suggest parentheses around assignment used as truth value [-Wparentheses]
       11 |     if (score = 10) {
          |         ~~~~~~^~~~

Program itu mencetak `You win with 10` padahal skornya 0: ia menyimpan
10 ke `score`, dan angka apa pun selain 0 dianggap benar. Warning itu
satu-satunya tanda, dan kamu hanya mendapatkannya dengan `-Wall`.

*Detail; paragraf ini boleh kamu lewati pada bacaan pertama.* Aturan
"angka apa pun selain 0 itu benar" lebih tua daripada `bool`,
dan C++ tetap mempertahankannya. Jadi `if (count)` berarti
`if (count != 0)`. Itu sah, tetapi bentuk panjangnya lebih jelas
menyatakan maksudmu.

## Menggabungkan kondisi

Dari `exercises/09/02-logic.cpp`:

```cpp
int age = 15;
bool with_parent = true;
bool banned = false;

bool old_enough = age >= 18 || (age >= 13 && with_parent);

if (old_enough && !banned) {
```

| Operator | Nama | Benar kalau |
|---|---|---|
| `a && b` | dan | keduanya benar |
| `a \|\| b` | atau | setidaknya satu benar |
| `!a` | bukan | `a` salah |

Memberi nama pada kondisi yang panjang, seperti `old_enough`, membuat
`if` terbaca seperti kalimat. Di sini bacaannya "cukup umur dan tidak
diblokir".

Keempat kombinasi untuk `&&` dan `||`:

| `a` | `b` | `a && b` | `a \|\| b` |
|---|---|---|---|
| false | false | false | false |
| false | true | false | true |
| true | false | false | true |
| true | true | true | true |

### Bagian mana yang dikerjakan dulu

`&&` dikerjakan sebelum `||`, sama seperti `*` dikerjakan sebelum `+`.
Jadi `a || b && c` berarti `a || (b && c)`. Program di atas akan tetap
berjalan tanpa tanda kurung, tetapi tetap menulisnya. Lakukan hal yang
sama: saat kamu mencampur `&&` dan `||`, tambahkan tanda kurung. g++
memberi warning kalau kamu tidak menulisnya, dan halaman solusi bab ini
menunjukkan warning tersebut.

`!` dikerjakan sebelum semua yang lain, jadi `!banned && old_enough`
berarti `(!banned) && old_enough`. Untuk membalik seluruh perbandingan,
tulis `!(age < 12)`, atau lebih baik, balik perbandingannya:
`age >= 12`.

### Berhenti lebih awal

Sisi kanan dilewati kalau sisi kiri sudah menentukan hasilnya. Kalau
sisi kiri `&&` salah, jawabannya pasti salah apa pun sisi kanannya,
jadi C++ tidak melihatnya. Hal yang sama berlaku untuk `||` dengan sisi
kiri yang benar. Ini disebut **short-circuit evaluation**, dan dengan
ini sisi kiri bisa melindungi sisi kanan. Dari
`exercises/09/09-short-circuit.cpp`:

```cpp
if (count != 0 && total / count > 5) {
    std::cout << "The average is above 5.\n";
} else if (count == 0) {
    std::cout << "No items, so no average.\n";
} else {
    std::cout << "The average is 5 or less.\n";
}
```

Input:

```text
30 0
```

Output:

    Total and count: 30 0
    No items, so no average.

Input:

```text
30 4
```

Output:

    Total and count: 30 4
    The average is above 5.

Dengan count 0, `count != 0` salah, jadi `total / count` tidak pernah
dihitung. Tukar kedua sisinya dan program akan membagi bilangan bulat
dengan nol. C++ tidak menentukan apa yang terjadi saat itu: di Linux
program biasanya berhenti dengan `Floating point exception`, tetapi
compiler juga boleh menghasilkan kode yang melakukan hal lain. Urutan
kedua sisi itu berpengaruh.

### Rentang

Rentang membutuhkan dua perbandingan. `0 <= x <= 10` kelihatannya
benar, bisa di-compile, dan tidak melakukan apa yang tertulis. Dari
`exercises/09/07-chained-range.cpp`:

```cpp
int x = 50;

if (0 <= x <= 10) {
    std::cout << x << " is from 0 to 10\n";
} else {
    std::cout << x << " is outside 0 to 10\n";
}
```

    50 is from 0 to 10

C++ membacanya sebagai `(0 <= x) <= 10`. Bagian pertama menghasilkan
`true`, yang dihitung sebagai 1, dan 1 lebih kecil dari 10. `x` apa pun
lolos. g++ menjelaskan kedua langkahnya:

    exercises/09/07-chained-range.cpp: In function ‘int main()’:
    exercises/09/07-chained-range.cpp:12:16: warning: comparison of constant ‘10’ with boolean expression is always true [-Wbool-compare]
       12 |     if (0 <= x <= 10) {
          |         ~~~~~~~^~~~~
    exercises/09/07-chained-range.cpp:12:11: warning: comparisons like ‘X<=Y<=Z’ do not have their mathematical meaning [-Wparentheses]
       12 |     if (0 <= x <= 10) {
          |         ~~^~~~

Tulis `0 <= x && x <= 10`. Dengan nilai terkecil di kiri, seperti di
sini, bentuknya mirip garis bilangan: 0, lalu `x`, lalu 10.

## Variabel di dalam if

Bab 7 menjanjikan pemeriksaan `npos`, nilai yang diberikan `find` saat
tidak menemukan apa-apa. Cara yang sederhana adalah menyimpan posisinya
di variabel dulu, lalu mengujinya:

```cpp
auto at_sign = email.find('@');
if (at_sign != std::string::npos) {
    std::cout << "user: " << email.substr(0, at_sign) << "\n";
} else {
    std::cout << "there is no @ in it\n";
}
```

Ini berjalan, tetapi `at_sign` tetap ada sesudah `if`, berisi posisi yang
mungkin `npos` dan mudah terpakai tanpa sengaja. C++ juga bisa membuat
variabelnya di dalam `if` itu sendiri. Variabel itu lalu hanya ada di
dalam `if` dan `else`-nya. Bentuk inilah yang ada di
`exercises/09/04-find-checked.cpp`:

```cpp
if (auto at_sign = email.find('@'); at_sign != std::string::npos) {
    std::cout << "user: " << email.substr(0, at_sign) << "\n";
} else {
    std::cout << "there is no @ in it\n";
}
```

Input:

```text
budi.example.com
```

Output:

    Email: budi.example.com
    there is no @ in it

Input:

```text
budi@example.com
```

Output:

    Email: budi@example.com
    user: budi

Bagian sebelum `;` membuat `at_sign`, dan bagian sesudahnya adalah
kondisinya. Kedua versi mencetak hal yang sama. Versi kedua mengakhiri
masa hidup `at_sign` di kurung kurawal penutup `else`. Membuat masa
hidup variabel sependek mungkin adalah kebiasaan yang baik.

## switch

Saat satu nilai dibandingkan dengan daftar nilai yang tetap, `switch`
lebih mudah dibaca daripada banyak `else if`. Dari
`exercises/09/03-switch.cpp`:

```cpp
switch (key) {
case 'w':
    std::cout << "up\n";
    break;
case 's':
    std::cout << "down\n";
    break;
case 'a':
case 'd':
    std::cout << "sideways\n";
    break;
default:
    std::cout << "unknown key\n";
    break;
}
```

Input:

```text
a
```

Output:

    Move (w/a/s/d): a
    sideways

Input:

```text
x
```

Output:

    Move (w/a/s/d): x
    unknown key

- Setiap `case` adalah satu nilai. `default` dijalankan kalau tidak ada
  yang cocok.
- `break` keluar dari `switch`. Tanpa itu, program lanjut ke case
  berikutnya. Di sini hal itu sengaja dipakai: `'a'` tidak punya kode
  sendiri dan berbagi kode dengan `'d'`.
- `switch` bekerja dengan bilangan bulat, `char`, dan enum (Bab 17),
  tidak dengan string.

Sebuah `case` adalah tujuan lompatan. `switch` melihat nilainya lalu
melompat ke label yang cocok. Dari situ, kode berjalan ke bawah sampai
bertemu `break` atau akhir `switch`. Label-labelnya sendiri tidak
menghentikan apa pun.

### break yang hilang

Berikut program yang sama dengan semua `break` dibuang. Dari
`exercises/09/10-fallthrough.cpp`:

```cpp
switch (key) {
case 'w':
    std::cout << "up\n";
case 's':
    std::cout << "down\n";
case 'a':
case 'd':
    std::cout << "sideways\n";
default:
    std::cout << "unknown key\n";
}
```

Input:

```text
w
```

Output:

    Move (w/a/s/d): w
    up
    down
    sideways
    unknown key

Lompatannya menuju `case 'w'`, lalu semua yang ada di bawahnya
dijalankan. Ini disebut **fall-through**. Ini hanya berguna kalau
beberapa case tidak punya kode sendiri, seperti `'a'` di atas.
`-Wextra` menyalakan warning untuk jenis yang lain (dipersingkat):

    exercises/09/10-fallthrough.cpp: In function ‘int main()’:
    exercises/09/10-fallthrough.cpp:16:22: warning: this statement may fall through [-Wimplicit-fallthrough=]
       16 |         std::cout << "up\n";
          |                      ^~~~~~

Warning-nya muncul sekali untuk setiap case yang berlanjut ke case
berikutnya, tiga kali di sini, jadi pesan lengkapnya lebih panjang. Nomor barisnya menunjuk pernyataan terakhir sebelum
`case` berikutnya, yaitu tempat `break`-nya hilang.

### Yang tidak bisa dilakukan switch

`switch` hanya bekerja pada nilai yang di dalamnya berupa bilangan
bulat. `std::string` bukan nilai seperti itu:

    exercises/09/11-switch-string.cpp: In function ‘int main()’:
    exercises/09/11-switch-string.cpp:13:13: error: switch quantity not an integer
       13 |     switch (command) {
          |             ^~~~~~~

Untuk string, pakai rangkaian `if` dan `else if` dengan `==`.

### Variabel di dalam case

*Detail; bagian ini boleh kamu lewati pada bacaan pertama.*

Variabel yang dibuat di dalam `case` adalah jebakan kedua. Label case
adalah tujuan lompatan, dan melompati baris yang memberi variabel nilai
awalnya tidak diizinkan. Dari `exercises/09/12-case-variable.cpp`:

```cpp
switch (level) {
case 1:
    int bonus = 10;
    std::cout << "bonus " << bonus << "\n";
    break;
case 2:
    std::cout << "no bonus\n";
    break;
}
```

    exercises/09/12-case-variable.cpp: In function ‘int main()’:
    exercises/09/12-case-variable.cpp:17:10: error: jump to case label
       17 |     case 2:
          |          ^
    exercises/09/12-case-variable.cpp:14:13: note:   crosses initialization of ‘int bonus’
       14 |         int bonus = 10;
          |             ^~~~~

Error-nya menunjuk `case 2`, dan catatan di bawahnya menjelaskan
alasannya: lompatan ke label itu melewati baris yang memberi nilai awal
pada `bonus`. Di `case 2`, `bonus` akan tetap ada, tetapi tidak pernah
diberi nilai. Perbaikannya adalah memberi case itu bloknya sendiri
dengan kurung kurawal, supaya `bonus` berakhir di kurung kurawal
penutup. Dari `exercises/09/13-case-braces.cpp`:

```cpp
case 1: {
    int bonus = 10;
    std::cout << "bonus " << bonus << "\n";
    break;
}
```

### switch atau if

| Situasi | Pakai |
|---|---|
| Satu `int`, `char`, atau enum, dibandingkan dengan nilai tetap | `switch` |
| Rentang, seperti `age < 12` | `if` / `else if` |
| String | `if` / `else if` |
| Kondisi pada beberapa variabel | `if` / `else if` |

## Operator kondisional

Untuk memilih antara dua nilai, ada bentuk pendeknya:

```cpp
std::string label = score >= 50 ? "pass" : "fail";
```

Bacalah sebagai "kalau skornya paling sedikit 50 maka pass, kalau tidak
fail". Bagian sebelum `?` adalah kondisinya. Nilai di antara `?` dan
`:` dipakai kalau kondisinya benar, nilai sesudah `:` kalau salah. Ini
disebut **operator kondisional**, atau operator ternary karena punya
tiga bagian.

Bedanya dengan `if`, operator ini menghasilkan nilai, jadi bisa dipakai
di tempat yang membutuhkan nilai. Dari `exercises/09/14-plural.cpp`:

```cpp
std::string word = apples == 1 ? "apple" : "apples";
std::cout << "You have " << apples << " " << word << ".\n";

std::cout << "That is " << (apples > 10 ? "a lot" : "not many") << ".\n";
```

Input:

```text
1
```

Output:

    Apples: 1
    You have 1 apple.
    That is not many.

Di dalam baris `std::cout`, bungkus semuanya dengan tanda kurung,
seperti di baris terakhir. Tanpa tanda kurung, C++ mengerjakan `<<`
sebelum `?`, dan barisnya tidak bisa di-compile atau tidak berarti
seperti yang kamu mau.

Pakai hanya untuk pilihan yang kecil. Kedua nilainya sebaiknya sejenis,
misalnya dua angka atau dua teks, dan tidak ada yang melakukan apa pun selain menjadi nilai. Kalau
ada yang harus dikerjakan selain memilih nilai, tulis `if`.

::: try-this
Tambahkan tiket lansia ke `exercises/09/01-ticket.cpp`: 30000 mulai umur
60. Pertahankan gaya rantainya, di mana setiap `else if` menguji batas
atas dengan `<`: tambahkan `else if (age < 60)` untuk tiket dewasa, dan
biarkan `else` mencetak tiket lansia. Uji 11, 12, 59, dan 60. Lalu
pindahkan cabang `age < 60` ke tempat yang salah, langsung sesudah
`if (age < 0)`, dan uji lagi. Umur berapa saja yang sekarang mendapat
tiket yang salah?
:::

::: try-this
Di `exercises/09/03-switch.cpp`, tombolnya hanya bekerja dengan huruf
kecil. Buat `W`, `A`, `S`, dan `D` juga bekerja, tanpa menyalin baris
`std::cout` mana pun.
:::

## PR

::: homework
### Soal 1 — Nilai huruf

Buka `exercises/09/homework/01-grade.cpp`. Ubah skor menjadi huruf: 90
ke atas adalah A, 80 ke atas adalah B, 70 ke atas adalah C, sisanya D.
Skor di bawah 0 atau di atas 100 tidak valid.

### Soal 2 — Tahun kabisat

Buka `exercises/09/homework/02-leap-year.cpp`. Sebuah tahun adalah tahun
kabisat kalau bisa dibagi 4. Tahun yang bisa dibagi 100 adalah
pengecualian: tahun itu kabisat hanya kalau juga bisa dibagi 400. Uji
2023, 2024, 1900, dan 2000.

### Soal 3 — Kalkulator

Buka `exercises/09/homework/03-calculator.cpp`. Program ini membaca
sesuatu seperti `7 / 2`. Cetak hasilnya untuk `+`, `-`, `*`, dan `/`.
Tangani pembagian dengan nol dan operasi yang tidak dikenal. Pakai
`switch` pada operasinya.

### Tantangan — Baris tic-tac-toe

Buka `exercises/09/homework/04-tic-tac-toe-line.cpp`. Program ini
membaca satu baris papan, misalnya `X.X`. Cetak `X wins` atau `O wins`
untuk tiga tanda yang sama, `still open` kalau masih ada `.`, dan
`nobody` untuk selain itu. Untuk input yang bukan tiga karakter `X`,
`O`, atau `.`, cetak `not a valid line`.

`line.find_first_not_of("XO.")` mencari karakter pertama yang bukan
salah satu dari ketiganya.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](09-decisions-solutions.html).
