# 05. Variabel dan tipe

**Variabel** adalah tempat bernama di memori yang menyimpan sebuah nilai.
Di C++ setiap variabel punya **tipe**, yang menentukan jenis nilai yang
disimpannya. Tipe ditetapkan saat variabel dibuat dan tidak pernah
berubah.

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

## Mengubah variabel

`lives = lives - 1;` adalah **assignment** (pengisian nilai). Sisi kanan
dihitung lebih dulu, lalu hasilnya disimpan di variabel di sisi kiri. Jadi
`=` tidak berarti "sama dengan". Baca sebagai "menjadi".

Assignment tidak punya tipe di depannya. Menulis `int lives = 2;` untuk
kedua kalinya adalah error, karena itu mencoba membuat variabelnya lagi.

## Selalu beri nilai awal

```cpp
int score;       // no starting value: its content is unpredictable
int score = 0;   // good
```

`int`, `double`, atau `bool` di dalam fungsi yang tidak punya nilai awal
berisi apa pun yang sebelumnya ada di memori itu. Membacanya adalah
**undefined behaviour**: standar tidak menjanjikan apa pun tentang
hasilnya, dan hasilnya bisa berubah setiap kali dijalankan. Buku ini
selalu memberi nilai awal.

`std::string` tanpa nilai awal itu aman. Isinya kosong.

## Nilai yang tidak berubah

```cpp
// Chapter 05 example: const, constexpr and auto.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o const-and-auto exercises/05/02-const-and-auto.cpp
// Run:     ./const-and-auto

#include <iostream>
#include <string>

int main() {
    constexpr int seconds_per_minute = 60;
    const std::string title = "Space Run";
    auto minutes = 3;
    auto price = 2.5;

    std::cout << title << "\n";
    std::cout << minutes * seconds_per_minute << " seconds\n";
    std::cout << "price " << price << "\n";
```

- `const` berarti variabel tidak bisa diubah setelah dibuat.
- `constexpr` juga mensyaratkan nilainya sudah diketahui saat
  di-compile. Pakai untuk angka tetap seperti 60 atau ukuran papan
  permainan.

Mencoba mengubah salah satunya adalah error, dan memang itu tujuannya.
Dari `exercises/05/04-const-error.cpp`:

    exercises/05/04-const-error.cpp: In function ‘int main()’:
    exercises/05/04-const-error.cpp:11:15: error: assignment of read-only variable ‘max_lives’
       11 |     max_lives = 6;
          |     ~~~~~~~~~~^~~

Pakai `const` setiap kali sebuah nilai seharusnya tetap sama. Ini memberi
tahu pembaca kode, dan compiler menegakkannya.

## auto

Dengan `auto`, compiler mengambil tipe dari nilai awalnya. `auto
minutes = 3;` membuat sebuah `int`, dan `auto price = 2.5;` membuat sebuah
`double`. Tipenya tetap tidak bisa berubah. `auto` hanya membuatmu tidak
perlu menuliskannya.

Buku ini memakai `auto` saat tipenya panjang atau jelas dari sisi kanan,
dan menuliskan tipenya di luar itu.

::: note
`auto name = "Keiko";` tidak membuat `std::string`. Teks di dalam tanda
kutip punya tipe yang lebih tua dan lebih mendasar. Tulis
`std::string name = "Keiko";`.
:::

## Saat tipenya tidak cocok

C++ mengonversi antar tipe angka, kadang dengan kehilangan sebagian nilai.
`exercises/05/03-conversions.cpp` memuat `int whole = 3.99;` dan
`double exact = 7;`:

    3
    7

`whole` bernilai 3. Bagian di belakang tanda desimal dipotong, bukan
dibulatkan, dan tidak ada warning. Menulis nilainya di dalam kurung
kurawal membuat compiler menolak kehilangan seperti itu:

```cpp
int whole{3.99};   // error: narrowing conversion
```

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

::: try-this
Di `exercises/05/01-variables.cpp`, tambahkan variabel untuk skor pemain
yang dimulai dari 0. Tambahkan 100 ke variabel itu dan cetak nilainya
sebelum dan sesudahnya.
:::

## PR

::: homework
### Soal 1 — Pilih tipenya

Buka `exercises/05/homework/01-pick-the-type.cpp`. Buat satu variabel
untuk setiap hal di daftarnya, dengan tipe dan nama yang sesuai, lalu
cetak semuanya.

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
seharga 30 emas, lalu menemukan peti yang menggandakan emasnya dan membuka
pintunya. Simpan keadaannya di variabel dan cetak di awal dan setelah
setiap kejadian:

    Arif: gold 50, potions 0, door open false
    Arif: gold 20, potions 1, door open false
    Arif: gold 40, potions 1, door open true
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](05-variables-and-types-solutions.html).
