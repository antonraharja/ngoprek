# 11. Pola loop — Solusi PR

File solusinya ada di `exercises/11/homework/solutions/`. Percobaan
yang salah di halaman ini ada di `exercises/11/`, bernomor mulai dari
13.

## Soal 1 — Menghitung huruf vokal

**Cara memikirkannya.** Pola menghitung dengan sebuah kondisi.
Membandingkan dengan sepuluh huruf terlalu panjang. Sebagai gantinya,
cari hurufnya di dalam string yang berisi semua huruf vokal.

Beri nama polanya lebih dulu: "berapa banyak" berarti menghitung. Jadi
ada penghitung sebelum loop, range-based `for` yang menelusuri teks,
dan `if` yang memutuskan apakah karakter ini dihitung. Satu-satunya
pertanyaan yang sebenarnya adalah cara menulis "adalah huruf vokal".

```cpp
const std::string vowels = "aeiouAEIOU";
int count = 0;
for (char letter : text) {
    if (vowels.find(letter) != std::string::npos) {
        ++count;
    }
}
```

Input:

```text
Programming In C++
```

Output:

    Text: Programming In C++
    4 vowels

`vowels.find(letter)` membalik pertanyaannya. Alih-alih bertanya
"apakah hurufnya salah satu dari sepuluh ini", ia bertanya "di mana
huruf ini ada di daftar huruf vokal". Kalau jawabannya `npos`, huruf itu
tidak ada di daftar. Input-nya dibaca dengan `std::getline`, jadi spasi
termasuk bagian dari teks dan ikut diperiksa. Spasi bukan huruf vokal,
jadi tidak dihitung.

**Percobaan yang salah: rangkaian or.**

```cpp
for (char letter : text) {
    if (letter == 'a' || 'e' || 'i' || 'o' || 'u') {
        ++count;
    }
}
```

    6 vowels in rhythm

"rhythm" tidak punya huruf vokal dari daftar, tetapi hitungannya 6,
satu untuk setiap huruf. Hanya `letter == 'a'` yang merupakan
perbandingan. `'e'` sendirian adalah sebuah karakter, kodenya 101, dan
angka apa pun selain 0 dianggap benar. Jadi seluruh kondisinya selalu
benar. g++ tidak memberi warning untuk ini, karena `'e'` sebagai
kondisi itu sah. Bentuk panjang yang benar mengulang perbandingannya
setiap kali: `letter == 'a' || letter == 'e' || ...`.

**Kesalahan umum.**

- `letter == 'a' || 'e' || 'i'`. Hanya bagian pertama yang merupakan
  perbandingan. `'e'` saja dianggap benar, jadi setiap huruf menjadi
  vokal.
- Melupakan huruf vokal besar. `"In"` lalu punya 0 huruf vokal.
- `std::cin >> text` alih-alih `std::getline`. Hanya kata pertama yang
  terbaca.

## Soal 2 — Papan catur

**Cara memikirkannya.** Beri nomor baris dan kolom mulai dari 0, lalu
lihat sudut pertamanya. (0,0) adalah `#`, (0,1) adalah `.`, (1,0) adalah
`.`, (1,1) adalah `#`. Kotaknya `#` kalau baris ditambah kolom hasilnya
genap.

Dua nested loop memberi setiap pasangan (baris, kolom), seperti di
contoh tabel. Yang tersisa hanya aturan yang menentukan karakter mana
yang ada di sebuah kotak. Menuliskan beberapa kotak lalu mencari
kesamaannya adalah cara menemukan aturan seperti itu:

| baris | kolom | baris + kolom | kotak |
|---|---|---|---|
| 0 | 0 | 0 | `#` |
| 0 | 1 | 1 | `.` |
| 1 | 0 | 1 | `.` |
| 1 | 1 | 2 | `#` |
| 2 | 3 | 5 | `.` |

```cpp
constexpr int size = 8;
for (int row = 0; row < size; ++row) {
    for (int column = 0; column < size; ++column) {
        if ((row + column) % 2 == 0) {
            std::cout << "#";
        } else {
            std::cout << ".";
        }
    }
    std::cout << "\n";
}
```

Bergeser satu kotak ke kanan atau satu kotak ke bawah mengubah
`row + column` sebanyak 1, jadi nilainya berganti antara genap dan
ganjil. Itulah yang dilakukan papan catur: kotak yang bersebelahan
selalu berbeda warna.

**Percobaan yang salah: hanya kolom yang menentukan.**

```cpp
        if (column % 2 == 0) {
            std::cout << "#";
        } else {
            std::cout << ".";
        }
    }
    std::cout << "\n";
}
```

    #.#.#.#.
    #.#.#.#.
    #.#.#.#.
    #.#.#.#.
    #.#.#.#.
    #.#.#.#.
    #.#.#.#.
    #.#.#.#.

Setiap baris sama, karena nomor barisnya tidak dipakai. Hasilnya
garis-garis. Kalau output sebuah nested loop punya baris-baris yang
identik, kemungkinan besar loop dalamnya mengabaikan variabel loop
luar.

**Kesalahan umum.**

- Hanya memakai `column % 2`. Setiap baris lalu menjadi sama.
- Baris baru di dalam loop dalam. Akibatnya setiap kotak ada di
  barisnya sendiri.

## Soal 3 — Bilangan prima

**Cara memikirkannya.** Untuk satu bilangan, ini adalah pola mencari:
cari sebuah pembagi. Anggap bilangannya prima sampai kamu menemukan
pembagi. Lalu bungkus dengan loop untuk semua bilangan.

Selesaikan masalah kecilnya dulu: apakah 49 bilangan prima? Coba 2, 3,
4, 5, 6, 7. 7 membagi habis 49, jadi bukan. Apakah 47 bilangan prima?
Tidak ada bilangan dari 2 sampai 6 yang membaginya habis, jadi ya.
Menuliskan itu sebagai kode menghasilkan loop dalam. Loop luar hanya
mengulang pertanyaan itu untuk setiap bilangan sampai 50.

```cpp
for (int number = 2; number <= 50; ++number) {
    bool is_prime = true;
    for (int divisor = 2; divisor * divisor <= number; ++divisor) {
        if (number % divisor == 0) {
            is_prime = false;
            break;
        }
    }
    if (is_prime) {
        std::cout << number << " ";
    }
}
```

    2 3 5 7 11 13 17 19 23 29 31 37 41 43 47

Cukup mencoba pembagi sampai akar kuadratnya. Kalau 48 bisa dibagi 8, ia
juga bisa dibagi 6, yang sudah dicoba sebelumnya.
`divisor * divisor <= number` menyatakan hal ini tanpa menghitung akar
kuadrat.

Pembagi selalu berpasangan: 48 adalah 6 x 8, 4 x 12, 3 x 16, 2 x 24.
Di setiap pasangan, satu bilangan tidak lebih dari akar kuadrat 48,
sekitar 6.9. Jadi kalau ada pembagi, pasti ada yang tidak lebih dari 6,
dan loop-nya bisa berhenti di situ. Untuk 47, itu berarti 5 pembagi yang dicoba,
bukan 45.

`break` hanya keluar dari loop dalam, dan memang itu yang dibutuhkan di
sini: loop luar lanjut ke bilangan berikutnya. `is_prime` dibuat di
dalam loop luar, jadi setiap bilangan dimulai dengan `true` yang baru.

**Percobaan yang salah: penanda di luar.**

```cpp
bool is_prime = true;
for (int number = 2; number <= 50; ++number) {
    for (int divisor = 2; divisor * divisor <= number; ++divisor) {
        if (number % divisor == 0) {
            is_prime = false;
            break;
        }
    }
    if (is_prime) {
        std::cout << number << " ";
    }
}
```

    2 3

4 adalah bilangan pertama yang punya pembagi, jadi `is_prime` menjadi
salah di 4. Tidak ada yang mengembalikannya menjadi benar, jadi setiap
bilangan sesudahnya dianggap bukan prima. Variabel yang menjadi milik
satu putaran loop luar harus dibuat di dalamnya.

**Kesalahan umum.**

- Membuat `is_prime` sebelum loop luar. Setelah bilangan bukan prima
  yang pertama, nilainya tetap `false` untuk semua bilangan sesudahnya.
- Memulai pembaginya dari 1. Setiap bilangan bisa dibagi 1, jadi tidak
  ada yang prima.
- Memulai bilangannya dari 1. 1 bukan bilangan prima, tetapi loop dalam
  tidak berjalan untuknya, jadi `is_prime` tetap benar dan 1 ikut
  tercetak.

## Tantangan — Statistik dadu

**Cara memikirkannya.** Hitung dengan sebuah kondisi, lalu ubah
hitungannya menjadi persentase. Pakai `100.0` supaya pembagiannya tetap
punya desimal.

Setiap lemparan adalah dua panggilan `die(generator)`, satu per dadu.
Jumlahnya langsung dibandingkan dengan 7, jadi lemparannya tidak perlu
disimpan. Sesudah loop, hitungannya diubah menjadi persentase.

```cpp
int sevens = 0;
for (int i = 0; i < throws; ++i) {
    if (die(generator) + die(generator) == 7) {
        ++sevens;
    }
}
std::cout << std::format("{:.1f}%\n", 100.0 * sevens / throws);
```

Sekali dijalankan, program ini mencetak:

    16.7%

Di kertas: dua dadu punya 36 kombinasi, dan enam di antaranya
menghasilkan 7 (1+6, 2+5, 3+4, 4+3, 5+2, 6+1). 6 / 36 kira-kira 16.7%.
Hasil simulasinya mendekati angka itu.

Makin banyak lemparan, makin dekat hasilnya ke 16.7%. Dengan 100
lemparan, hasilnya bisa saja 12% atau 21%. Dengan 100000, biasanya
selisihnya hanya beberapa persepuluh persen. Jalankan beberapa kali
untuk melihat seberapa besar variasinya.

**Percobaan yang salah: satu dadu dari 2 sampai 12, dan pembagian
bilangan bulat.**

```cpp
std::uniform_int_distribution<int> two_to_twelve(2, 12);

int sevens = 0;
for (int i = 0; i < throws; ++i) {
    if (two_to_twelve(generator) == 7) {
        ++sevens;
    }
}
std::cout << "one die from 2 to 12: " << 100 * sevens / throws << "%\n";
```

Sekali dijalankan, program ini mencetak:

    one die from 2 to 12: 9%

Dua kesalahan sekaligus. Pertama, satu bilangan dari 2 sampai 12
membuat setiap jumlah punya peluang yang sama, 1 dari 11, sekitar 9.1%.
Dua dadu sungguhan menghasilkan 7 dengan 6 cara, tetapi 2 hanya dengan
satu cara (1+1), jadi 7 jauh lebih sering muncul. Kedua,
`100 * sevens / throws` hanya berisi `int`, jadi pembagiannya membuang
desimalnya, dan sekitar 9.1 tercetak sebagai 9.

**Kesalahan umum.**

- `std::uniform_int_distribution<int> die(2, 12)`. Dengan itu, setiap
  jumlah punya peluang yang sama, padahal dua dadu tidak berperilaku
  seperti itu.
- `100 * sevens / throws`. Hanya bilangan bulat, jadi desimalnya hilang.
- `2 * die(generator)` untuk dua dadu. Itu satu dadu yang dilempar
  sekali lalu dikali dua, jadi jumlahnya selalu genap dan 7 tidak
  pernah muncul.
