# 11. Pola loop

Sebagian besar loop yang akan kamu tulis adalah salah satu dari beberapa
pola. Belajarlah mengenalinya, dan kamu akan jarang memulai dari nol.

## Menghitung, menjumlah, terbesar, mencari

```cpp
int count = 0;
int sum = 0;
char largest = digits[0];
bool has_seven = false;

for (char digit : digits) {
    ++count;
    sum += digit - '0';
    if (digit > largest) {
        largest = digit;
    }
    if (digit == '7') {
        has_seven = true;
    }
}
```

    7 digits, sum 29, largest 9
    has a 7: true

| Pola | Sebelum loop | Di dalam loop |
|---|---|---|
| Menghitung | `count = 0` | tambah 1, mungkin setelah sebuah `if` |
| Menjumlah | `sum = 0` | tambahkan nilainya |
| Terbesar | mulai dengan nilai pertama | ganti kalau nilai baru lebih besar |
| Mencari | `found = false` | ubah menjadi `true` saat ada yang cocok |

Bentuknya selalu sama: buat variabel **sebelum** loop, perbarui **di
dalamnya**, pakai **sesudahnya**.

Pada `digit - '0'`, sebuah karakter menjadi angka. Karakter disimpan
sebagai angka, dan angka untuk `'0'` sampai `'9'` berurutan. Jadi
`'7' - '0'` adalah 7.

Pencarian bisa berhenti dengan `break` begitu menemukan yang cocok. Di
sini tidak bisa, karena loop yang sama juga menghitung.

## Loop di dalam loop

Tabel punya baris dan kolom. Satu loop menangani barisnya, dan di
dalamnya loop lain menangani kolomnya:

```cpp
for (int row = 1; row <= 4; ++row) {
    for (int column = 1; column <= 5; ++column) {
        std::cout << std::format("{:>4}", row * column);
    }
    std::cout << "\n";
}
```

       1   2   3   4   5
       2   4   6   8  10
       3   6   9  12  15
       4   8  12  16  20

Untuk **setiap** putaran loop luar, loop dalam berjalan sampai selesai.
Berarti 4 kali 5, atau 20 kali mencetak. Baris barunya milik loop luar,
karena dibutuhkan sekali per baris.

Loop dalam boleh memakai variabel loop luar di kondisinya:

```cpp
for (int row = 1; row <= 4; ++row) {
    for (int star = 0; star < row; ++star) {
        std::cout << "*";
    }
    std::cout << "\n";
}
```

    *
    **
    ***
    ****

`break` di dalam nested loop hanya keluar dari loop yang paling dalam.

## Angka random

Game butuh angka yang tidak bisa ditebak siapa pun. Header `<random>`
membagi pekerjaannya menjadi tiga bagian:

```cpp
std::random_device seed;
std::mt19937 generator(seed());
std::uniform_int_distribution<int> die(1, 6);

for (int i = 0; i < 5; ++i) {
    std::cout << die(generator) << " ";
}
```

Salah satu kemungkinan output:

    1 1 1 6 5

- `std::random_device` memberikan nilai awal, yaitu **seed**, dari
  sistem operasi.
- `std::mt19937` adalah generatornya. Ia mengubah seed menjadi deretan
  angka yang panjang. Buat **sekali saja**, jangan di dalam loop.
- `std::uniform_int_distribution<int> die(1, 6)` mengubah angka-angka
  itu menjadi nilai dari 1 sampai 6 dengan peluang yang sama. Kedua
  ujungnya termasuk.

Dengan seed yang tetap, misalnya `std::mt19937 generator(42);`, kamu
mendapat angka yang sama setiap kali program dijalankan. Itu berguna
saat mencari bug.

::: note
Kode lama memakai `rand() % 6 + 1`. Cara itu bekerja, tetapi kualitas
angkanya lebih rendah, dan seed-nya mudah terlupa.
:::

::: try-this
Buat `exercises/11/03-triangle.cpp` mencetak segitiganya terbalik: 4
bintang dulu, lalu 3, 2, 1. Ubah satu baris `for` saja.
:::

## PR

::: homework
### Soal 1 — Menghitung huruf vokal

Buka `exercises/11/homework/01-count-vowels.cpp`. Baca satu baris dan
hitung huruf vokal `a e i o u`, baik huruf besar maupun huruf kecil.

### Soal 2 — Papan catur

Buka `exercises/11/homework/02-chessboard.cpp`. Cetak papan 8 kali 8:

    #.#.#.#.
    .#.#.#.#
    #.#.#.#.
    .#.#.#.#
    #.#.#.#.
    .#.#.#.#
    #.#.#.#.
    .#.#.#.#

### Soal 3 — Bilangan prima

Buka `exercises/11/homework/03-primes.cpp`. Cetak semua bilangan prima
sampai 50. Bilangan prima adalah bilangan mulai dari 2 yang hanya bisa
dibagi 1 dan dirinya sendiri.

### Tantangan — Statistik dadu

Buka `exercises/11/homework/04-dice-statistics.cpp`. Lempar dua dadu
100000 kali. Cetak seberapa sering jumlahnya 7, sebagai persentase
dengan satu desimal. Hitung jawaban pastinya di kertas dan bandingkan.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](11-loop-patterns-solutions.html).
