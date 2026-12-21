# 06. Angka dan matematika

C++ menghitung dengan operator yang biasa, tetapi pembagian dan ukuran
angka punya aturan yang perlu kamu ketahui.

Sebagian besar aturan ini berasal dari perangkat kerasnya. Prosesor
punya instruksi terpisah untuk bilangan bulat dan untuk bilangan
desimal, dan menyimpan masing-masing dalam jumlah byte yang tetap. C++
memberimu akses langsung ke instruksi-instruksi itu, dan karena itulah
C++ cepat. Harganya, kamu harus tahu apa yang dilakukan instruksi itu di
batas-batasnya: saat pembagian punya sisa, saat angka menjadi terlalu
besar, dan saat bilangan desimal tidak bisa disimpan dengan persis.

Gagasan yang kamu perlukan untuk sisa buku adalah: operator dan
urutannya, pembagian bilangan bulat dan `static_cast`, kegunaan `%`,
bentuk singkat seperti `+=`, fungsi-fungsi `<cmath>`, dan batas `int`
dan `double`. Beberapa paragraf hanya menjelaskan asal sebuah aturan:
bit (angka 0 dan 1 yang menyimpan sebuah bilangan) di balik `^`, di
balik `int` terbesar dan di balik kesalahan pada
`double`, dan apa yang terjadi pada overflow saat optimisasi
dinyalakan.
Paragraf-paragraf itu diberi tanda; lewati saja pada bacaan pertama
kalau bab ini terasa berat. PR-nya tidak memerlukannya.

## Operator

Dari `exercises/06/01-arithmetic.cpp`:

```cpp
std::cout << 7 + 2 << "\n";
std::cout << 7 - 2 << "\n";
std::cout << 7 * 2 << "\n";
std::cout << 7 / 2 << "\n";
std::cout << 7 % 2 << "\n";
std::cout << 7.0 / 2 << "\n";
std::cout << 2 + 3 * 4 << "\n";
std::cout << (2 + 3) * 4 << "\n";
```

Output:

    9
    5
    14
    3
    1
    3.5
    14
    20

- `*` adalah perkalian dan `/` adalah pembagian.
- `%` adalah **sisa bagi** dari pembagian bilangan bulat, juga disebut
  *modulo*. 7 dibagi 2 adalah 3, sisa 1.
- `*`, `/`, dan `%` dikerjakan sebelum `+` dan `-`. Pakai tanda kurung
  kalau urutannya tidak jelas.

### Urutan dan tanda

Operator di tingkat yang sama dikerjakan dari kiri ke kanan. Dari
`exercises/06/05-order-and-signs.cpp`:

```cpp
std::cout << 10 - 4 - 3 << "\n";
std::cout << 100 / 10 / 2 << "\n";
std::cout << 2 * 3 % 4 << "\n";
std::cout << -7 / 2 << "\n";
std::cout << -7 % 2 << "\n";
std::cout << 7 % -2 << "\n";
```

Output:

    3
    5
    2
    -3
    -1
    1

| Ekspresi | Dikerjakan sebagai | Hasil |
|---|---|---|
| `10 - 4 - 3` | `(10 - 4) - 3` | 3 |
| `100 / 10 / 2` | `(100 / 10) / 2` | 5 |
| `2 * 3 % 4` | `(2 * 3) % 4` | 2 |
| `-7 / 2` | -3.5, dipotong ke arah nol | -3 |
| `-7 % 2` | -7 - (-3 * 2) | -1 |
| `7 % -2` | 7 - (-3 * -2) | 1 |

Tiga baris terakhir tabel itu penting. Pembagian bilangan bulat memotong ke
arah nol, seperti konversi dari `double` ke `int` di Bab 5. Sisa baginya
lalu punya tanda yang sama dengan angka di sebelah kiri. Jadi untuk
bilangan ganjil negatif, `n % 2` bernilai -1, bukan 1. Pemeriksaan
seperti "`n % 2` bernilai 1" melewatkan bilangan ganjil negatif.
"`n % 2` tidak bernilai 0" benar untuk semuanya.

## Pembagian bilangan bulat

Baris keempat mencetak `3`, bukan `3.5`. Kalau kedua sisinya bilangan
bulat, hasilnya bilangan bulat dan sisanya dibuang. Kalau salah satu
sisinya `double`, hasilnya `double`.

Compiler memutuskan ini hanya dengan melihat tipe kedua nilai di sebelah
`/`. Compiler tidak melihat ke mana hasilnya akan disimpan. Setiap
operator dikerjakan sendiri-sendiri, satu langkah setiap kali.

Ini bug angka yang paling umum di C++. Dari `exercises/06/02-average.cpp`:

```cpp
int total = 250;
int count = 3;

double wrong = total / count;
double right = static_cast<double>(total) / count;

std::cout << "wrong: " << wrong << "\n";
std::cout << "right: " << right << "\n";
```

Output:

    wrong: 83
    right: 83.3333

`wrong` adalah `double`, tetapi itu tidak membantu. `total / count`
dihitung lebih dulu, dengan dua `int`, dan kerusakannya sudah terjadi
sebelum hasilnya disimpan.

| Langkah | Tipe | Nilai |
|---|---|---|
| `total / count` | `int / int` | 83, bagian .333 dibuang |
| disimpan di `double wrong` | `int` ke `double` | 83.0, dicetak sebagai 83 |

`static_cast<double>(total)` membuat `double` dengan nilai `total`.
Pembagiannya lalu mempertahankan desimalnya. `static_cast<int>(x)` bekerja
ke arah sebaliknya dan memotong desimalnya.

### Di mana cast-nya diletakkan

Cast harus mengubah sebuah nilai **sebelum** pembagian. Dari
`exercises/06/06-cast-placement.cpp`:

```cpp
std::cout << static_cast<double>(total / count) << "\n";
std::cout << static_cast<double>(total) / count << "\n";
std::cout << total / 3.0 << "\n";
std::cout << static_cast<int>(83.9) << "\n";
```

Output:

    83
    83.3333
    83.3333
    83

- Baris pertama mengonversi hasil `total / count`. Saat itu nilainya
  sudah 83, dan mengonversi 83 ke `double` menghasilkan 83.
- Baris kedua mengonversi `total` lebih dulu. `double` dibagi `int`
  adalah pembagian `double`.
- Baris ketiga memakai `3.0`. Angka yang ditulis dengan titik desimal
  adalah `double`, jadi ini juga pembagian `double`. Cara ini hanya
  berhasil kalau angkanya ditulis langsung di kode. Untuk variabel,
  pakai cast.
- Baris terakhir memotong 83.9 menjadi 83. Nilainya tidak dibulatkan.

::: note
Di kode yang lebih tua kamu akan melihat `(double)total`. Itu cast dari
bahasa C. Hasilnya sama di sini, tetapi cast ini juga bisa melakukan
konversi yang ditolak `static_cast`, dan sulit dicari. Buku ini memakai
`static_cast`.
:::

### Membagi dengan nol

Dari `exercises/06/15-divide-by-zero.cpp`:

```cpp
double cost = 120.0;
double nobody = 0.0;
std::cout << "120.0 / 0.0 = " << cost / nobody << "\n";

int total = 120;
int people = 0;
int share = total / people;
std::cout << "120 / 0 = " << share << "\n";
```

Output:

    120.0 / 0.0 = inf
    Floating point exception (core dumped)

- `double` yang dibagi nol memberi `inf`, singkatan dari infinity (tak
  hingga), dan programnya berjalan terus. Angka negatif memberi `-inf`,
  dan `0.0 / 0.0` memberi `nan`, "not a number" (bukan angka), yang
  dicetak g++ di Linux sebagai `-nan`. Setiap perhitungan berikutnya
  dengan nilai seperti itu memberi `inf` atau `nan` lagi, jadi nilai
  yang salah sampai ke output.
- Pembagian bilangan bulat dengan nol adalah undefined behaviour,
  seperti overflow yang dibahas nanti di bab ini. Di Linux programnya
  biasanya berhenti, seperti di sini, dan baris terakhir tidak pernah
  dicetak. Pesannya berasal dari shell. Walaupun namanya begitu, itulah
  yang dilaporkan Linux untuk kesalahan pembagian bilangan bulat. `%`
  dengan nol sama saja.

Kalau nolnya ditulis di kode, seperti `7 / 0`, g++ memberi warning
`division by zero [-Wdiv-by-zero]`. Biasanya nolnya berasal dari input,
dan saat itu tidak ada yang memperingatkanmu. Bab 9 menunjukkan cara
memeriksa sebuah nilai sebelum membagi dengannya.

## Kegunaan %

- `n % 2` bernilai 0 untuk bilangan genap.
- `n % 10` adalah digit terakhir, dan `n / 10` membuang digit terakhir.
- `seconds / 60` dan `seconds % 60` memecah detik menjadi menit dan detik
  yang tersisa.
- `(hour + 5) % 24` berputar kembali, seperti jam.

Dari `exercises/06/07-remainder-uses.cpp`:

```cpp
int number = 17;
std::cout << "17 % 2 = " << number % 2 << " (odd)\n";

int year = 2024;
std::cout << "last digit of 2024: " << year % 10 << "\n";
std::cout << "without it: " << year / 10 << "\n";

int seconds = 200;
std::cout << seconds / 60 << " min " << seconds % 60 << " s\n";

int hour = 22;
int later = (hour + 5) % 24;
std::cout << "5 hours after 22:00 is " << later << ":00\n";
```

Output:

    17 % 2 = 1 (odd)
    last digit of 2024: 4
    without it: 202
    3 min 20 s
    5 hours after 22:00 is 3:00

Ide di balik semuanya sama. `/` menjawab "berapa kelompok utuh yang
muat?", dan `%` menjawab "berapa yang tersisa?". 200 detik adalah 3
kelompok berisi 60, dengan sisa 20. 27 jam adalah 1 hari penuh, dengan
sisa 3 jam, dan karena itulah pukul 22:00 ditambah 5 jam menjadi 3:00.

`%` hanya bekerja dengan bilangan bulat. `7.5 % 2` adalah error saat
compile. `<cmath>` punya `std::fmod` untuk sisa bagi `double`.

## Bentuk singkat

| Singkat | Panjang |
|---|---|
| `score += 10;` | `score = score + 10;` |
| `score -= 10;` | `score = score - 10;` |
| `score *= 2;` | `score = score * 2;` |
| `++score;` | `score = score + 1;` |
| `--score;` | `score = score - 1;` |

`/=` dan `%=` juga ada.

Bentuk singkat tidak membuat program lebih cepat. Bentuk ini membuatnya
lebih pendek, dan nama variabelnya hanya disebut sekali, jadi kamu tidak
mungkin tanpa sengaja menulis `score = scroe + 10` dengan variabel lain
di sisi kanan.

`++` dan `--` bisa ditulis sebelum atau sesudah nama. Dalam satu baris
tersendiri, `++score;` dan `score++;` melakukan hal yang sama.
Perbedaannya terlihat saat hasilnya dipakai. Dari
`exercises/06/08-increment.cpp`:

```cpp
int a = 5;
int b = a++;
std::cout << "a " << a << ", b " << b << "\n";

int c = 5;
int d = ++c;
std::cout << "c " << c << ", d " << d << "\n";

int score = 10;
score += 5;
score *= 2;
score -= 1;
score /= 2;
std::cout << "score " << score << "\n";
```

Output:

    a 6, b 5
    c 6, d 6
    score 14

`a++` memberi nilai lamanya, 5, lalu menaikkan `a`. `++c` menaikkan `c`
lebih dulu dan memberi nilai barunya. Mencampur `++` ke dalam ekspresi
yang lebih panjang membuat kode sulit dibaca, jadi buku ini hanya
menulis `++x` sebagai pernyataan tersendiri.

Baris-baris terakhir memakai empat bentuk singkat berturut-turut.
Ikuti nilai `score`: 10, lalu 15, lalu 30, lalu 29, dan `29 / 2` adalah
14 dalam bilangan bulat.

## Fungsi matematika

`<cmath>` punya fungsi-fungsi kalkulator ilmiah, dan `<numbers>` punya
konstanta seperti pi. Dari `exercises/06/03-cmath.cpp`:

```cpp
double radius = 2.5;
std::cout << "area: " << std::numbers::pi * std::pow(radius, 2) << "\n";
std::cout << "sqrt: " << std::sqrt(2.0) << "\n";
std::cout << "round: " << std::round(2.6) << "\n";
std::cout << "floor: " << std::floor(2.6) << "\n";
std::cout << "abs: " << std::abs(-7) << "\n";
```

Output:

    area: 19.635
    sqrt: 1.41421
    round: 3
    floor: 2
    abs: 7

| Fungsi | Memberi | Contoh |
|---|---|---|
| `std::sqrt(x)` | akar kuadrat | `std::sqrt(9.0)` adalah 3 |
| `std::pow(x, y)` | x pangkat y | `std::pow(2, 10)` adalah 1024 |
| `std::abs(x)` | nilai tanpa tandanya | `std::abs(-7)` adalah 7 |
| `std::round(x)` | bilangan bulat terdekat | `std::round(2.5)` adalah 3 |
| `std::floor(x)` | bilangan bulat di bawahnya | `std::floor(2.6)` adalah 2 |
| `std::ceil(x)` | bilangan bulat di atasnya | `std::ceil(2.1)` adalah 3 |
| `std::trunc(x)` | desimalnya dipotong | `std::trunc(-2.6)` adalah -2 |
| `std::numbers::pi` | pi, 3.14159... | |

Fungsi-fungsi ini menerima dan memberi `double`. `std::abs` adalah
pengecualiannya: tipenya mengikuti nilai yang diberikan, jadi
`std::abs(-7)` adalah `int` 7. `std::round(2.6)`
adalah `double` 3.0, bukan `int` 3. Untuk menyimpannya di `int`, pakai
cast: `static_cast<int>(std::round(x))`.

### Membulatkan ke empat arah

Keempat fungsi pembulatan memberi hasil yang sama untuk bilangan positif
yang tidak tepat di tengah, dan berbeda untuk sisanya. Dari
`exercises/06/09-rounding.cpp`:

    value  round  floor  ceil  trunc
     2.4   2      2      3     2
     2.5   3      2      3     2
    -2.5  -3     -3     -2    -2
    two decimals: 12.35

- `std::round` menuju bilangan bulat terdekat. Nilai yang tepat di
  tengah menjauhi nol, jadi 2.5 menjadi 3 dan -2.5 menjadi -3.
- `std::floor` selalu turun. Untuk -2.5, turun berarti -3.
- `std::ceil` selalu naik. Pakai saat kamu butuh "cukup": 10 orang di
  mobil berisi 4 butuh `std::ceil(10 / 4.0)`, yaitu 3 mobil.
- `std::trunc` memotong desimalnya, seperti `static_cast<int>`.

Untuk membulatkan ke dua desimal, kalikan dengan 100, bulatkan, lalu
bagi lagi. Baris terakhir file itu melakukannya dengan 12.3456. Bab 8
menunjukkan cara membulatkan hanya saat mencetak, dan biasanya itulah
yang kamu inginkan.

### Tidak ada operator pangkat

C++ tidak punya operator pangkat. `x ^ 2` bisa di-compile untuk bilangan
bulat, tetapi melakukan hal lain yang tidak berhubungan pada bit angka
itu (bit adalah satu angka 0 atau 1; Bab 5 menghitungnya). Tulis
`x * x` atau `std::pow(x, 2)`. Dari
`exercises/06/10-caret.cpp`:

    x ^ 2:          7
    x * x:          25
    std::pow(x, 2): 25

*Detail; paragraf ini boleh kamu lewati pada bacaan pertama.* `^`
adalah "exclusive or" (atau-eksklusif) dari bit-bitnya. Bilangan biner
ditulis hanya dengan angka 0 dan 1, dan setiap posisi bernilai dua kali
posisi di sebelah kanannya: 101 adalah 4 + 0 + 1 = 5, dan 010 adalah 2.
`^` membandingkan kedua bilangan posisi demi posisi dan memberi 1 di
tempat yang hanya salah satunya bernilai 1. Jadi 101 ^ 010 adalah 111,
yaitu 4 + 2 + 1 = 7. Compiler tidak
memberi warning, karena ekspresinya sah. Artinya saja yang lain.

## Batas

Dari `exercises/06/04-limits.cpp`:

```cpp
std::cout << "largest int: " << std::numeric_limits<int>::max() << "\n";

std::int64_t people = 8'000'000'000;
std::cout << "people: " << people << "\n";

double sum = 0.1 + 0.2;
std::cout << std::boolalpha << "0.1 + 0.2 == 0.3: " << (sum == 0.3) << "\n";
```

Output:

    largest int: 2147483647
    people: 8000000000
    0.1 + 0.2 == 0.3: false

`==` menanyakan apakah dua nilai sama. Tanda ini terdiri dari dua tanda
sama dengan: satu `=` saja adalah assignment dari Bab 5. Jawabannya
sebuah `bool`, jadi dengan `std::boolalpha` jawabannya dicetak sebagai
`true` atau `false`. Bab 7 membandingkan string dengannya, dan Bab 9
menunjukkan semua perbandingan.

**`int` punya nilai terbesar**, sekitar 2,1 miliar di sistem yang dipakai
buku ini. Melewatinya disebut **overflow**. Untuk `int` itu undefined
behaviour, jadi hasilnya tidak bisa dipercaya. Untuk angka yang lebih
besar pakai `std::int64_t` dari `<cstdint>`, yang mencapai sekitar 9
kuintiliun (angka 9 diikuti 18 nol). Tanda `'` di `8'000'000'000` hanya
membantu pembaca.

*Detail; paragraf ini boleh kamu lewati pada bacaan pertama.* Dari mana
angka 2,1 miliar itu? `int` punya 32 bit. Satu bit dipakai
untuk tanda, sehingga tersisa 31 untuk nilainya, dan 2 pangkat 31 adalah
2.147.483.648. Karena 0 juga butuh salah satu nilai itu, `int` terbesar
adalah 2.147.483.647. `std::int64_t` punya 64 bit, jadi batasnya 2
pangkat 63, dikurangi 1.

| Tipe | Byte | Rentang, kira-kira | Dipakai untuk |
|---|---|---|---|
| `int` | 4 | -2,1 miliar sampai 2,1 miliar | hitungan, skor, kebanyakan bilangan bulat |
| `std::int64_t` | 8 | -9,2 kuintiliun sampai 9,2 kuintiliun | jumlah penduduk, uang dalam satuan kecil, milidetik |
| `double` | 8 | sampai sekitar 10 pangkat 308, dengan 15 sampai 16 digit penting | ukuran, rata-rata, apa pun yang punya desimal |

Kalau compiler bisa melihat sebuah overflow, compiler memberi warning.
`exercises/06/11-overflow-warning.cpp` mencetak `2147483647 + 1`:

    exercises/06/11-overflow-warning.cpp: In function ‘int main()’:
    exercises/06/11-overflow-warning.cpp:10:29: warning: integer overflow in expression of type ‘int’ results in ‘-2147483648’ [-Woverflow]
       10 |     std::cout << 2147483647 + 1 << "\n";
          |                  ~~~~~~~~~~~^~~

Nilai yang disebutnya, -2147483648, adalah hasil yang akan diberikan
prosesor: angkanya berputar ke `int` yang paling negatif. Tetapi standar
tidak menjanjikan itu. Kebanyakan overflow terjadi pada nilai yang tidak
bisa dilihat compiler, seperti input, dan saat itu tidak ada warning.
Satu-satunya perlindungan yang sungguhan adalah memilih tipe yang cukup
besar.

*Detail; paragraf ini boleh kamu lewati pada bacaan pertama.* Karena
overflow tidak terdefinisi, compiler boleh menganggap overflow tidak
pernah terjadi dan mengoptimalkan program berdasarkan anggapan itu. Jadi
kalau optimisasi dinyalakan, perhitungan yang mengalami overflow bisa
memberi hasil yang sama sekali tidak masuk akal.

**`double` tidak persis.** Tipe ini punya sekitar 16 digit penting dan
tidak bisa menyimpan 0.1 dengan persis, sama seperti kamu tidak bisa
menulis 1/3 dengan persis dalam desimal. Jadi `0.1 + 0.2` tidak persis
`0.3`. Ada dua kebiasaan yang mengikutinya:

- Jangan membandingkan `double` dengan `==`.
- Simpan uang yang harus dijumlahkan dengan persis, seperti harga dan
  total di sebuah struk, sebagai bilangan bulat dari satuan terkecilnya:
  rupiah, atau sen. `double` boleh dipakai untuk perkiraan yang hanya
  dibulatkan saat dicetak, seperti biaya bahan bakar per orang di proyek di
  akhir bagian ini.

### Melihat kesalahan di dalam double

`std::cout` biasanya mencetak 6 digit penting, dan itu menyembunyikan
kesalahannya. `std::setprecision(17)` dari `<iomanip>` menampilkan lebih
banyak. Dari `exercises/06/12-precision.cpp`:

```cpp
std::cout << 0.1 << "\n";
std::cout << std::setprecision(17) << 0.1 << "\n";
std::cout << 0.1 + 0.2 << "\n";

double big = 10'000'000'000'000'000.0;
std::cout << std::boolalpha << "big + 1 == big: " << (big + 1 == big) << "\n";

int price_cents = 1999;
int count = 3;
int total_cents = price_cents * count;
std::cout << "total: " << total_cents / 100 << "." << total_cents % 100 << "\n";
```

Output:

    0.1
    0.10000000000000001
    0.30000000000000004
    big + 1 == big: true
    total: 59.97

Baris keempat menunjukkan batas sekitar 16 digit penting itu. 10
kuadriliun punya 17 digit. Menambahkan 1 akan mengubah digit ke-17,
yang tidak disimpan oleh `double`, jadi `big + 1` adalah angka yang sama
dengan `big`.

*Detail; paragraf ini boleh kamu lewati pada bacaan pertama.* `double`
menyimpan angka dalam biner. Dalam biner, 1/10 punya bagian yang
berulang tanpa akhir, seperti 1/3 = 0.333... dalam desimal. `double`
menyimpan 53 digit biner pertama dan membuang sisanya, jadi nilai yang
tersimpan sangat dekat dengan 0.1, tetapi tidak sama. Kesalahan kecil
di 0.1 dan 0.2 bertambah, dan jumlahnya mendarat di sebelah 0.3, bukan
tepat di atasnya.

Untuk uang, baris-baris terakhir menyimpan sen di `int`. 1999
sen dikali 3 tepat 5997 sen. `/ 100` memberi 59 dan `% 100` memberi 97.
Masih ada satu celah: 5 sen akan dicetak sebagai `.5`, bukan `.05`.
Bab 8 menunjukkan cara mencetak angka dengan jumlah digit yang tetap.

::: try-this
Di `exercises/06/11-overflow-warning.cpp`, simpan 2147483647 di variabel
`int` lebih dulu, lalu cetak variabel itu ditambah 1. Compile. Apakah
g++ masih memberi warning? Inilah arti "nilai yang tidak bisa dilihat
compiler": overflow-nya tetap ada, tetapi tidak ada yang memberitahumu.
:::

::: try-this
Di `exercises/06/12-precision.cpp`, ubah `big` menjadi
`1'000'000'000'000'000.0`, satu digit lebih pendek. Apakah
`big + 1 == big` masih true? Apa artinya tentang jumlah digit yang
disimpan `double`?
:::

::: try-this
Hitung `-17 / 5` dan `-17 % 5` di kertas, dengan aturan "dipotong ke
arah nol". Lalu periksa jawabanmu dengan menambahkannya ke
`exercises/06/05-order-and-signs.cpp`.
:::

## PR

::: homework
### Soal 1 — Menit

Buka `exercises/06/homework/01-minutes.cpp`. Ubah 135 menit menjadi
`2 h 15 min`. Programnya harus benar untuk jumlah menit berapa pun.

### Soal 2 — Persen

Buka `exercises/06/homework/02-percent.cpp`. 17 jawaban benar dari 20
seharusnya 85%, tetapi programnya mencetak 0%. Jelaskan sebabnya dan
perbaiki.

### Soal 3 — Digit terakhir

Buka `exercises/06/homework/03-last-digits.cpp`. Cetak digit-digit dari
4827 di baris terpisah, dimulai dari yang terakhir: 7, 2, 8, 4.

### Tantangan — Kembalian

Buka `exercises/06/homework/04-change.cpp`. Seorang pelanggan mendapat
kembalian 87500 rupiah. Uang kertas dan koinnya adalah 50000, 20000,
10000, 5000, 2000, 1000 dan 500. Cetak berapa lembar atau keping dari
masing-masing yang harus diberikan, dengan jumlah sesedikit mungkin.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](06-numbers-and-math-solutions.html).
