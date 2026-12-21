# 05. Variabel dan tipe

**Variabel** adalah tempat bernama di memori yang menyimpan sebuah nilai.
Di C++ setiap variabel punya **tipe**, yang menentukan jenis nilai yang
disimpannya. Tipe ditetapkan saat variabel dibuat dan tidak pernah
berubah.

Kenapa tipe sepenting itu? Memori hanyalah deretan byte yang panjang,
dan satu byte hanyalah angka kecil dari 0 sampai 255. Empat byte yang
sama bisa berarti sebuah bilangan bulat, sebagian dari bilangan desimal,
atau empat huruf. Tipe memberi tahu compiler berapa byte yang dipakai
variabel itu, cara membacanya, dan operasi apa yang masuk akal. Karena
C++ mengetahui semua tipe saat meng-compile, compiler bisa menolak
program yang, misalnya, mengalikan sebuah nama dengan angka, sebelum
program itu sempat dijalankan.

Bab ini punya lima gagasan yang kamu perlukan untuk sisa buku: membuat
variabel dengan tipe dan nilai awal, assignment, `const`, `auto`, dan
apa yang terjadi saat tipe angka tidak cocok. Dua bagian hanya menambah
detail: bagian tentang berapa banyak memori yang dipakai sebuah tipe,
dan berhitung dengan `char` dan `bool`. Keduanya diberi tanda; lewati
saja pada bacaan pertama kalau bab ini terasa berat. PR-nya tidak
memerlukan keduanya.

## Membuat variabel

```cpp
#include <iostream>
#include <string>

int main() {
    std::string player = "Keiko";
    int lives = 3;
    double speed = 4.5;
    bool has_key = false;
    char grade = 'A';

    std::cout << player << " has " << lives << " lives\n";
    std::cout << "speed " << speed << ", grade " << grade << "\n";
    std::cout << "has key: " << has_key << "\n";

    lives = lives - 1;
    has_key = true;
    std::cout << player << " has " << lives << " lives\n";
    std::cout << "has key: " << std::boolalpha << has_key << "\n";
    return 0;
}
```

Output:

    Keiko has 3 lives
    speed 4.5, grade A
    has key: 0
    Keiko has 2 lives
    has key: true

Sebuah definisi terdiri dari tipe, nama, dan nilai awal:

```cpp
int lives = 3;
```

Baca dari kiri ke kanan: "buat sebuah `int` bernama `lives`, dan isi
dengan 3". Mulai baris itu, nama `lives` berarti tempat di memori
tersebut. Variabelnya ada sampai tanda `}` penutup dari blok tempat ia
dibuat. **Blok** adalah kode di antara sebuah `{` dan `}` pasangannya.
Di sini itu adalah akhir `main`.

Lima tipe ini mencukupi untuk sebagian besar buku:

| Tipe | Menyimpan | Contoh |
|---|---|---|
| `int` | bilangan bulat | `3`, `-40` |
| `double` | bilangan desimal | `4.5` |
| `bool` | benar atau salah | `true` |
| `char` | satu karakter, dalam tanda kutip tunggal | `'A'` |
| `std::string` | teks, dalam tanda kutip ganda | `"Keiko"` |

`std::string` membutuhkan `#include <string>`. Yang lain sudah menjadi
bagian dari bahasanya.

`bool` dicetak sebagai `0` atau `1`. Setelah `std::boolalpha` dikirim ke
`std::cout`, `bool` dicetak sebagai `false` atau `true`.
`std::boolalpha` mengubah `std::cout` itu sendiri, jadi setiap `bool`
yang dicetak setelahnya memakai kata, sampai program selesai. Karena
itulah file solusi di bab ini mengirimnya sekali, di dekat bagian atas.

## Berapa banyak memori yang dipakai sebuah tipe

*Detail; bagian ini boleh kamu lewati pada bacaan pertama.*

`sizeof` memberi tahu berapa byte yang dipakai sebuah tipe. Dari
`exercises/05/05-sizes.cpp`:

    Size in bytes
    int:         4
    double:      8
    bool:        1
    char:        1
    std::string: 32

Ini adalah ukuran di sistem yang dipakai buku ini: Linux di prosesor
64-bit, dengan g++. Standar hanya menetapkan ukuran minimum, jadi sistem
lain bisa berbeda. Ada dua hal yang perlu diperhatikan:

- **Bit** adalah satu angka 0 atau 1, dan satu byte terdiri dari 8 bit.
  `int` berukuran 4 byte, yaitu 32 bit. Itu membatasi seberapa besar
  nilainya. Bab 6 menunjukkan nilai terbesarnya dan apa yang terjadi
  kalau melewatinya.
- `std::string` di sini selalu 32 byte, entah isinya satu huruf atau
  satu buku. Variabelnya sendiri hanya mengurus teksnya. Kalau
  teksnya panjang, karakternya disimpan di bagian memori terpisah yang
  diurus oleh string itu untukmu. Bab 22 menyebut memori itu heap.

## char adalah angka

`char` disimpan sebagai bilangan bulat kecil: kode karakternya. Di tabel
yang dipakai komputer untuk huruf Inggris, `'A'` adalah 65, `'B'` adalah
66, dan seterusnya. `std::cout` mencetak `char` sebagai huruf, tetapi di
dalam perhitungan ia menjadi angka.

### Berhitung dengan char dan bool

*Detail; bagian ini boleh kamu lewati pada bacaan pertama.*

Dari `exercises/05/06-char-and-bool.cpp`:

```cpp
char letter = 'A';
char next = letter + 1;
std::cout << letter << " " << next << "\n";
std::cout << letter + 1 << "\n";

bool from_five = 5;
bool from_zero = 0;
std::cout << from_five << " " << from_zero << "\n";
std::cout << true + true << "\n";
```

Output:

    A B
    66
    1 0
    2

- `next` adalah `char`, jadi dicetak sebagai huruf setelah `A`.
- `letter + 1` tidak disimpan di mana pun. Hasil perhitungannya adalah
  `int`, yaitu 66, dan `int` dicetak sebagai angka.
- Angka apa pun selain 0 menjadi `true` saat disimpan di `bool`. Hanya
  0 yang menjadi `false`.
- `true + true` bernilai 2, karena di dalam perhitungan `true` dihitung
  sebagai 1.

Kamu jarang akan sengaja menghitung dengan huruf. Tujuannya adalah
mengenali output-nya: kalau sebuah huruf berubah menjadi angka seperti
66, berarti ada `char` yang ikut dalam perhitungan.

## Mengubah variabel

`lives = lives - 1;` adalah **assignment** (pengisian nilai). Sisi kanan
dihitung lebih dulu, lalu hasilnya disimpan di variabel di sisi kiri. Jadi
`=` tidak berarti "sama dengan". Baca sebagai "menjadi".

Karena itulah `lives = lives - 1;` masuk akal, walaupun sebagai
persamaan matematika pernyataan itu salah. Langkah demi langkah, untuk
program di atas:

| Langkah | `lives` sebelum | Sisi kanan | `lives` sesudah |
|---|---|---|---|
| `int lives = 3;` | (belum ada) | 3 | 3 |
| `lives = lives - 1;` | 3 | 3 - 1 = 2 | 2 |

Assignment menyalin nilai **sekali**. Assignment tidak menghubungkan
kedua variabel, seperti rumus di spreadsheet. Dari
`exercises/05/07-not-a-formula.cpp`:

```cpp
int price = 2000;
int total = price * 3;
std::cout << "total " << total << "\n";

price = 5000;
std::cout << "price " << price << ", total " << total << "\n";

total = price * 3;
std::cout << "total " << total << "\n";
```

Output:

    total 6000
    price 5000, total 6000
    total 15000

Saat `price` berubah menjadi 5000, `total` tetap 6000. Nilainya dihitung
dari nilai `price` pada saat itu. Untuk memperbaruinya, program harus
menghitungnya lagi, dan itulah yang dilakukan assignment terakhir.

Assignment tidak punya tipe di depannya. Menulis `int lives = 2;` untuk
kedua kalinya adalah error, karena itu mencoba membuat variabelnya lagi.
Dari `exercises/05/08-redefine-error.cpp`:

    exercises/05/08-redefine-error.cpp: In function ‘int main()’:
    exercises/05/08-redefine-error.cpp:11:9: error: redeclaration of ‘int lives’
       11 |     int lives = 2;
          |         ^~~~~
    exercises/05/08-redefine-error.cpp:10:9: note: ‘int lives’ previously declared here
       10 |     int lives = 3;
          |         ^~~~~

"Redeclaration" berarti nama itu sudah dideklarasikan sebelumnya di blok
yang sama. Perbaikannya adalah menghapus `int`, sehingga baris itu
menjadi assignment.

## Selalu beri nilai awal

```cpp
int score;       // no starting value: its content is unpredictable
```

Tulis seperti ini:

```cpp
int score = 0;   // good
```

Variabel `int`, `double`, `char`, atau `bool` yang dibuat di dalam
fungsi tanpa nilai awal berisi apa pun yang sebelumnya ada di memori itu. Membacanya adalah
**undefined behaviour**: standar tidak menjanjikan apa pun tentang
hasilnya, dan hasilnya bisa berubah setiap kali dijalankan. Buku ini
selalu memberi nilai awal.

Kenapa C++ mengizinkannya? Mengisi memori butuh sedikit waktu, dan C++
dirancang agar tidak memakai waktu yang tidak kamu minta. Di program yang
membuat jutaan variabel lalu langsung mengisinya, hal itu penting.
Bagimu, ini hanyalah jebakan.

g++ sering menyadari masalahnya. `exercises/05/09-uninitialised.cpp`
mencetak `score` tanpa memberinya nilai:

    exercises/05/09-uninitialised.cpp: In function ‘int main()’:
    exercises/05/09-uninitialised.cpp:11:27: warning: ‘score’ is used uninitialized [-Wuninitialized]
       11 |     std::cout << score << "\n";
          |                           ^~~~
    exercises/05/09-uninitialised.cpp:10:9: note: ‘score’ was declared here
       10 |     int score;
          |         ^~~~~

Ini warning, jadi program tetap di-compile dan dijalankan, dan mencetak
apa pun yang kebetulan ada di empat byte itu. Jangan mengandalkan
warning ini. Di program yang lebih panjang g++ tidak selalu bisa melihat
masalahnya, dan saat itu compiler diam saja.

`std::string` tanpa nilai awal itu aman. Isinya kosong.

### Tiga cara menulis nilai awal

Dari `exercises/05/10-braces.cpp`:

```cpp
int a = 3;
int b{3};
int c{};
double d{};
bool e{};
std::string f{};

std::cout << a << " " << b << " " << c << " " << d << " " << e << "\n";
std::cout << "[" << f << "]\n";
```

Output:

    3 3 0 0 0
    []

| Ditulis sebagai | Nilai awal | Catatan |
|---|---|---|
| `int a = 3;` | 3 | gaya yang paling umum |
| `int b{3};` | 3 | menolak nilai yang akan kehilangan informasi |
| `int c{};` | 0 | kurung kurawal kosong memberi nol, `false`, atau teks kosong |

Kurung kurawal kosong adalah cara singkat untuk berkata "mulai dari nol"
untuk tipe apa pun. Variabelnya tidak pernah dibiarkan tanpa nilai awal.

## Nilai yang tidak berubah

Dari `exercises/05/02-const-and-auto.cpp`:

```cpp
constexpr int seconds_per_minute = 60;
const std::string title = "Space Run";
auto minutes = 3;
auto price = 2.5;

std::cout << title << "\n";
std::cout << minutes * seconds_per_minute << " seconds\n";
std::cout << "price " << price << "\n";
```

Output:

    Space Run
    180 seconds
    price 2.5

- `const` berarti variabel tidak bisa diubah setelah dibuat.
- `constexpr` juga mensyaratkan nilainya sudah diketahui saat
  di-compile. Pakai untuk angka tetap seperti 60 atau ukuran papan
  permainan.

Mencoba mengubah salah satunya adalah error, dan memang itu tujuannya.
`exercises/05/04-const-error.cpp` mencobanya:

```cpp
const int max_lives = 5;
max_lives = 6;
```

    exercises/05/04-const-error.cpp: In function ‘int main()’:
    exercises/05/04-const-error.cpp:11:15: error: assignment of read-only variable ‘max_lives’
       11 |     max_lives = 6;
          |     ~~~~~~~~~~^~~

"Read-only variable" (variabel yang hanya bisa dibaca) adalah cara g++
menyebut `const`. Variabelnya tidak diubah, dan programnya tidak di-build.

Pakai `const` setiap kali sebuah nilai seharusnya tetap sama. Ini memberi
tahu pembaca kode, dan compiler menegakkannya. Di program yang panjang,
`const` di depan sebuah nama adalah janji yang bisa kamu pegang: di mana
pun kamu membaca nama itu, nilainya adalah nilai yang diberikan di awal.

Perbedaan keduanya adalah **kapan** nilainya diketahui. Nilai
`constexpr` harus dihitung oleh compiler, jadi hanya bisa dibangun dari
nilai yang ditulis langsung dan nilai `constexpr` lain. Nilai `const`
boleh berasal dari apa saja, bahkan dari nilai yang baru diketahui
saat program berjalan, seperti sesuatu yang diketik pengguna. Bab 8
membaca nilai seperti itu. Di sini sebuah `constexpr` dihitung dari
variabel biasa, dari `exercises/05/11-constexpr-error.cpp`:

    exercises/05/11-constexpr-error.cpp: In function ‘int main()’:
    exercises/05/11-constexpr-error.cpp:11:31: error: the value of ‘lives’ is not usable in a constant expression
       11 |     constexpr int max_lives = lives * 2;
          |                               ^~~~~
    exercises/05/11-constexpr-error.cpp:10:9: note: ‘int lives’ is not const
       10 |     int lives = 3;
          |         ^~~~~

`lives` adalah variabel biasa. Nilainya bisa berubah sebelum baris ini
dijalankan, jadi compiler menolak menganggapnya tetap. Menjadikan
`lives` sendiri `constexpr` memperbaiki error-nya, begitu juga mengubah
`max_lives` menjadi `const`.

| Pakai | Kapan |
|---|---|
| `constexpr` | nilainya ditulis di program dan tidak pernah berubah: 60 detik, 9 kotak, tarif pajak |
| `const` | nilainya ditentukan sekali saat program berjalan, lalu tidak boleh berubah |
| tidak keduanya | nilainya berubah: skor, penghitung, total |

`constexpr` dipakai untuk angka, `char` dan `bool`. Teks yang tetap,
misalnya nama tokoh, ditulis sebagai `const std::string`. `constexpr
std::string hero = "Arif";` tidak bisa di-compile: g++ mencetak dua error
panjang yang sama-sama menyebut "is not a constant expression", karena sebuah
`std::string` tidak bisa dibawa dari waktu compile ke program yang
sedang berjalan. Buku ini menulis `const std::string` untuk setiap teks
yang tidak berubah.

## auto

Dengan `auto`, compiler mengambil tipe dari nilai awalnya. `auto
minutes = 3;` membuat sebuah `int`, dan `auto price = 2.5;` membuat sebuah
`double`. Tipenya tetap tidak bisa berubah. `auto` hanya membuatmu tidak
perlu menuliskannya.

Tipenya ditentukan oleh cara nilai itu ditulis. `3` adalah `int`, `3.0`
dan `2.5` adalah `double`, `'A'` adalah `char`, dan `true` adalah
`bool`. Jadi `auto count = 3.0;` membuat `double`, walaupun nilainya
bulat. Karena `auto` butuh nilai awal untuk dilihat, `auto score;`
sendirian adalah error.

Buku ini memakai `auto` saat tipenya panjang atau jelas dari sisi kanan,
dan menuliskan tipenya di luar itu.

::: note
`auto name = "Keiko";` tidak membuat `std::string`. Teks di dalam tanda
kutip punya tipe yang lebih tua dan lebih mendasar. Tulis
`std::string name = "Keiko";`.
:::

Apa yang terjadi kalau kamu lupa? `exercises/05/12-auto-text-error.cpp`
memakai `auto` lalu meminta panjang teksnya:

    exercises/05/12-auto-text-error.cpp: In function ‘int main()’:
    exercises/05/12-auto-text-error.cpp:11:23: error: request for member ‘size’ in ‘name’, which is of non-class type ‘const char*’
       11 |     std::cout << name.size() << "\n";
          |                       ^~~~

Pesannya menyebut tipe yang dipilih `auto`: `const char*`. Itu tipe teks
dasar dari bahasa C. **Class** adalah tipe yang membawa fungsinya
sendiri, yang dipanggil dengan titik seperti `name.size()`; Bab 18
menunjukkan cara menulisnya. `std::string` adalah class, tetapi
`const char*` bukan, dan itulah arti "non-class type": tipe itu tidak
punya `size()` untuk dipanggil. Bab 7 menunjukkan apa yang
bisa dilakukan `std::string` tetapi tidak bisa dilakukan tipe ini. Bab 21
menjelaskan tanda `*`.

## Saat tipenya tidak cocok

C++ mengonversi antar tipe angka, kadang dengan kehilangan sebagian nilai.
`exercises/05/03-conversions.cpp` memuat `int whole = 3.99;`,
`int negative = -3.99;`, dan `double exact = 7;`:

    3
    -3
    7

`whole` bernilai 3. Bagian di belakang tanda desimal dipotong, bukan
dibulatkan, dan tidak ada warning. Pemotongan bergerak ke arah nol, jadi
`-3.99` menjadi `-3`, bukan `-4`. Konversi dari `int` ke `double` aman:
7 menjadi 7.0, dan `std::cout` mencetaknya tanpa `.0`.

| Dari | Ke | Apa yang terjadi |
|---|---|---|
| `int` | `double` | tepat, untuk angka-angka di buku ini |
| `double` | `int` | desimalnya dipotong, ke arah nol |
| angka apa pun | `bool` | 0 menjadi `false`, selain itu `true` |
| `int` | `char` | angkanya menjadi kode karakter |

Menulis nilainya di dalam kurung kurawal membuat compiler menolak
kehilangan seperti itu:

```cpp
int whole{3.99};   // error: narrowing conversion
```

Konversi yang bisa kehilangan informasi disebut **narrowing**
(penyempitan). Dari `exercises/05/13-narrowing-error.cpp`:

```cpp
double price = 2.75;
int whole{3.99};
int whole_price{price};
```

    exercises/05/13-narrowing-error.cpp: In function ‘int main()’:
    exercises/05/13-narrowing-error.cpp:11:15: error: narrowing conversion of ‘3.9900000000000002e+0’ from ‘double’ to ‘int’ [-Wnarrowing]
       11 |     int whole{3.99};
          |               ^~~~
    exercises/05/13-narrowing-error.cpp:12:21: warning: narrowing conversion of ‘price’ from ‘double’ to ‘int’ [-Wnarrowing]
       12 |     int whole_price{price};
          |                     ^~~~~

Ada dua hal yang menonjol. Pertama, nilainya ditampilkan sebagai
`3.9900000000000002`, bukan `3.99`. `double` tidak bisa menyimpan
sebagian besar bilangan desimal dengan tepat. Bab 6 menjelaskan
alasannya. Kedua, nilai `3.99` yang ditulis langsung menghasilkan error,
tetapi `price` hanya menghasilkan warning. g++ memperlakukan narrowing
dari nilai yang ditulis di kode sebagai error, dan narrowing dari
variabel sebagai warning. Menurut standar, kedua baris itu salah, jadi
perlakukan warning-nya dengan cara yang sama: perbaiki.

Kedua gaya, `int x = 3;` dan `int x{3};`, sama-sama umum. Kamu akan
melihat keduanya di kode orang lain.

## Nama

- Huruf, angka, dan garis bawah, tidak diawali angka.
- Huruf besar dan huruf kecil dibedakan: `score` dan `Score` adalah dua
  nama.
- Bukan kata yang menjadi bagian bahasa, seperti `int` atau `return`.

Buku ini menulis nama dalam `snake_case`: kata-kata berhuruf kecil yang
disambung garis bawah. Pilih nama yang menjelaskan arti nilainya.
`max_lives` tidak butuh komentar, `m` butuh.

| Nama | Boleh | Bagus |
|---|---|---|
| `lives_left` | ya | ya |
| `2nd_place` | tidak, diawali angka | |
| `second_place` | ya | ya |
| `max lives` | tidak, mengandung spasi | |
| `x` | ya | hanya untuk perhitungan singkat, seperti koordinat |
| `return` | tidak, bagian dari bahasa | |

Nama yang bagus menjawab "nilai apa ini?" tanpa perlu melihat bagian
program yang lain. Satuan juga membantu: `distance_km` dan
`duration_minutes` tidak mungkin tertukar dengan meter atau detik.

::: try-this
Di `exercises/05/01-variables.cpp`, tambahkan variabel untuk skor pemain
yang dimulai dari 0. Tambahkan 100 ke variabel itu dan cetak nilainya
sebelum dan sesudahnya.
:::

::: try-this
Yang ini melengkapi "Berhitung dengan char dan bool"; lewati kalau
bagian itu kamu lewati. Di `exercises/05/06-char-and-bool.cpp`, ganti `'A'` menjadi `'a'` lalu
jalankan. Huruf kecil punya kodenya sendiri. Berapa kode `'a'`? Lalu
coba `'0'`: angka itu tidak disimpan sebagai 0.
:::

::: try-this
Di `exercises/05/04-const-error.cpp`, hapus baris `max_lives = 6;`.
Sekarang programnya bisa di-compile. Lalu ganti `const` menjadi
`constexpr`. Apakah masih bisa di-compile, dan kenapa?
:::

## PR

::: homework
### Soal 1 — Pilih tipenya

Buka `exercises/05/homework/01-pick-the-type.cpp`. Buat satu variabel
untuk setiap hal berikut, dengan tipe dan nama yang sesuai: nama kota,
suhu seperti 31.5, jumlah siswa di satu kelas, apakah sedang hujan, dan
huruf kursi. Cetak masing-masing di barisnya sendiri dengan label.

### Soal 2 — Tukar

Buka `exercises/05/homework/02-swap.cpp`. Tukar nilai `left` dan `right`
tanpa mengetik ulang kedua teksnya.

### Soal 3 — Beri nama

Buka `exercises/05/homework/03-name-things.cpp`. Program itu menghitung
harga beberapa tiket, lalu mengurangi diskon. Beri semuanya nama yang
jelas, dan jadikan nilai yang tidak pernah berubah sebagai konstanta.

### Tantangan — Keadaan game

Buka `exercises/05/homework/04-game-state.cpp`. Arif mulai dengan 50 emas
dan tanpa ramuan, di depan pintu yang tertutup. Arif membeli ramuan
seharga 30 emas, lalu membuka peti. Membuka peti adalah satu kejadian:
emasnya menjadi dua kali lipat dan pintunya juga terbuka. Simpan keadaannya di variabel dan cetak di awal dan setelah
setiap kejadian:

    Arif: gold 50, potions 0, door open false
    Arif: gold 20, potions 1, door open false
    Arif: gold 40, potions 1, door open true
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](05-variables-and-types-solutions.html).
