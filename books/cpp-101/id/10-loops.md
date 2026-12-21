# 10. Loop

Loop mengulang satu blok kode. C++ punya dua jenis utama: `while`, kalau
kamu tidak tahu berapa kali, dan `for`, kalau kamu tahu.

Tanpa loop, mencetak angka 1 sampai 100 butuh 100 baris, dan program
yang harus terus bertanya sampai jawabannya valid sama sekali tidak
bisa ditulis. Dengan loop, beberapa baris saja sudah cukup, dan jumlah
putarannya bisa bergantung pada data.

## while

Dari `exercises/10/01-while.cpp`:

```cpp
int count = 3;
while (count > 0) {
    std::cout << count << "\n";
    --count;
}
std::cout << "Lift off\n";
```

    3
    2
    1
    Lift off

Kondisinya diperiksa sebelum setiap putaran. Kalau salah, program lanjut
setelah kurung kurawal penutup. Kalau sejak awal sudah salah, bloknya
tidak pernah dijalankan.

Ada gunanya mengikuti sebuah loop dengan tangan sekali, sambil mencatat
variabel-variabelnya sebelum setiap pemeriksaan. Tabel seperti itu
disebut **trace** (jejak):

| Pemeriksaan | `count` | `count > 0` | Apa yang terjadi |
|---|---|---|---|
| 1 | 3 | true | cetak 3, `count` menjadi 2 |
| 2 | 2 | true | cetak 2, `count` menjadi 1 |
| 3 | 1 | true | cetak 1, `count` menjadi 0 |
| 4 | 0 | false | keluar dari loop, cetak `Lift off` |

Kondisinya diperiksa empat kali untuk tiga putaran. Pemeriksaan
terakhir itulah yang mengakhiri loop.

Sesuatu di dalam loop harus bergerak menuju akhir. Tanpa `--count`,
kondisinya tetap benar dan loop tidak pernah berhenti. Itu disebut
**infinite loop** (loop tanpa akhir). Tekan **Ctrl + C** di terminal
untuk menghentikan programnya.

::: note
Infinite loop yang mencetak sesuatu akan cepat memenuhi terminal. Yang
tidak mencetak apa pun terlihat seperti macet: kursornya menunggu dan
tidak terjadi apa-apa. Kalau program yang seharusnya selesai dalam
sekejap tidak melakukan keduanya, curigai loop yang kondisinya tidak
pernah menjadi salah, lalu tekan Ctrl + C.
:::

## for

Loop yang menghitung punya awal, kondisi, dan langkah. `for` menaruh
ketiganya di satu baris. Dari `exercises/10/02-for.cpp`:

```cpp
for (int i = 1; i <= 5; ++i) {
    std::cout << i << " ";
}
std::cout << "\n";

for (int i = 10; i >= 0; i -= 5) {
    std::cout << i << " ";
}
std::cout << "\n";

std::string word = "code";
for (char letter : word) {
    std::cout << letter << "-";
}
std::cout << "\n";
```

    1 2 3 4 5
    10 5 0
    c-o-d-e-

`for (int i = 1; i <= 5; ++i)` berarti: mulai dengan `i` bernilai 1;
sebelum setiap putaran periksa `i <= 5`; setelah setiap putaran jalankan
`++i`. Variabel `i` hanya ada di dalam loop.

Loop `for` adalah loop `while` yang ketiga bagiannya dikumpulkan di
satu tempat. Dua kode ini melakukan hal yang sama:

```cpp
for (int i = 1; i <= 5; ++i) {
    std::cout << i << " ";
}

int i = 1;
while (i <= 5) {
    std::cout << i << " ";
    ++i;
}
```

Di bentuk `while`, awal, pemeriksaan, dan langkahnya tersebar di tiga
baris, dan langkah di bagian bawah mudah terlupa. Di bentuk `for`, kamu
langsung melihat berapa putarannya. Loop kedua di contoh tadi menghitung
mundur dengan langkah 5. Langkah berapa pun bisa, asalkan bergerak
menuju akhir.

Bentuk ketiga, `for (char letter : word)`, adalah **range-based for**.
Loop ini mengunjungi setiap elemen dari sesuatu, di sini setiap karakter
sebuah string. Baca titik duanya sebagai "di dalam". Pakai bentuk ini
setiap kali kamu tidak membutuhkan posisinya.

::: note
Programmer sering menghitung dari 0: `for (int i = 0; i < 5; ++i)`. Itu
juga lima putaran, dengan `i` dari 0 sampai 4, yang cocok dengan posisi
di dalam string. Pakai `<` dengan jumlahnya, atau `<=` dengan nilai
terakhirnya.
:::

### Variabel loop hilang sesudahnya

Karena `i` dibuat di baris `for`, variabel itu berakhir bersama
loop-nya. Dari `exercises/10/11-loop-scope.cpp`:

```cpp
for (int i = 0; i < 5; ++i) {
    std::cout << i << " ";
}
std::cout << "\nlast was " << i << "\n";
```

    exercises/10/11-loop-scope.cpp: In function ‘int main()’:
    exercises/10/11-loop-scope.cpp:13:35: error: ‘i’ was not declared in this scope
       13 |     std::cout << "\nlast was " << i << "\n";
          |                                   ^

Kalau kamu butuh nilainya sesudah loop, buat variabelnya sebelum loop
dan pakai bentuk `while`, atau simpan salinannya di variabel yang hidup
di luar loop.

### Titik koma yang berlebih

`;` yang langsung mengikuti `for (...)` adalah pernyataan kosong.
Pernyataan itu menjadi seluruh isi loop, dan blok di bawahnya dijalankan
sekali, sesudah loop selesai:

```cpp
int sum = 0;
for (int i = 1; i <= 5; ++i);
{
    sum += 1;
}
std::cout << "sum " << sum << "\n";
```

    sum 1

Loop-nya berjalan lima kali dan tidak melakukan apa-apa setiap kali.
Jumlahnya 1, bukan 5. g++ mengenali pola ini dari indentasinya:

    exercises/10/12-stray-semicolon.cpp: In function ‘int main()’:
    exercises/10/12-stray-semicolon.cpp:11:5: warning: this ‘for’ clause does not guard... [-Wmisleading-indentation]
       11 |     for (int i = 1; i <= 5; ++i);
          |     ^~~
    exercises/10/12-stray-semicolon.cpp:12:5: note: ...this statement, but the latter is misleadingly indented as if it were guarded by the ‘for’
       12 |     {
          |     ^

Kesalahan yang sama sesudah `while (...)` lebih parah: kondisinya tidak
pernah berubah, karena langkahnya ada di blok yang tidak pernah
dijalankan, jadi programnya macet.

## Posisi di dalam string

Range-based `for` memberimu setiap karakter, tetapi tidak posisinya.
Kalau kamu butuh posisinya, hitung sendiri:

```cpp
std::string word = "loop";
for (std::size_t i = 0; i < word.size(); ++i) {
    std::cout << i << ": " << word[i] << "\n";
}
```

    0: l
    1: o
    2: o
    3: p

`word.size()` tidak mengembalikan `int`. Yang dikembalikan adalah
`std::size_t`, tipe posisi dari Bab 7, yang tidak bisa negatif. Loop-nya
juga memakainya untuk `i`. Tipe ini berasal dari header `<cstddef>`,
yang di-include oleh `exercises/10/07-positions.cpp`. Membandingkan
`int` dengannya menghasilkan warning. Dari
`exercises/10/08-sign-compare.cpp`:

```cpp
for (int i = 0; i < word.size(); ++i) {
    std::cout << word[i];
}
```

    exercises/10/08-sign-compare.cpp: In function ‘int main()’:
    exercises/10/08-sign-compare.cpp:13:23: warning: comparison of integer expressions of different signedness: ‘int’ and ‘std::__cxx11::basic_string<char>::size_type’ {aka ‘long unsigned int’} [-Wsign-compare]
       13 |     for (int i = 0; i < word.size(); ++i) {
          |                     ~~^~~~~~~~~~~~~

Pesannya menyebut tipe `word.size()` dengan ejaan library-nya,
`size_type`, dan sesudah `aka` ("also known as", dikenal juga sebagai)
tipe biasa yang diwakilinya, `long unsigned int`. Di sistem ini itulah
`std::size_t`. "signedness" adalah soal apakah sebuah tipe bisa menyimpan bilangan
negatif. `int` bisa, `std::size_t` tidak. Membandingkan keduanya
biasanya tidak berbahaya untuk nilai positif yang kecil, tetapi dengan
`int` yang negatif hasilnya salah, karena nilai negatif itu diubah
menjadi bilangan positif yang sangat besar. Pakai `std::size_t` untuk
posisi, dan warning-nya hilang.

### Menghitung mundur

Menelusuri string dari belakang adalah tempat `std::size_t` menimbulkan
masalah. Loop yang terlihat jelas ternyata salah. Dari
`exercises/10/09-backwards-wrong.cpp`:

```cpp
for (std::size_t i = word.size() - 1; i >= 0; --i) {
    std::cout << word[i];
}
```

    exercises/10/09-backwards-wrong.cpp: In function ‘int main()’:
    exercises/10/09-backwards-wrong.cpp:14:45: warning: comparison of unsigned expression in ‘>= 0’ is always true [-Wtype-limits]
       14 |     for (std::size_t i = word.size() - 1; i >= 0; --i) {
          |                                           ~~^~~~

`std::size_t` tidak bisa di bawah 0, jadi `i >= 0` selalu benar. Saat
`i` bernilai 0 dan `--i` dijalankan, nilainya tidak menjadi -1.
Nilainya berputar ke nilai terbesar yang bisa disimpan tipe itu,
sekitar 18 juta triliun, dan loop-nya berlanjut dengan posisi yang jauh
di luar string. Jangan jalankan program yang satu ini.

Perbaikannya adalah membiarkan `i` berjalan dari ukuran string turun
sampai 1, dan memakai `i - 1` sebagai posisinya. Dari
`exercises/10/10-backwards.cpp`:

```cpp
std::string word = "stressed";
for (std::size_t i = word.size(); i > 0; --i) {
    std::cout << word[i - 1];
}
std::cout << "\n";
```

    desserts

| `i` | `i > 0` | Mencetak `word[i - 1]` |
|---|---|---|
| 8 | true | `word[7]`, `d` |
| 7 | true | `word[6]`, `e` |
| ... | ... | ... |
| 1 | true | `word[0]`, `s` |
| 0 | false | keluar dari loop |

`i` tidak pernah perlu turun di bawah 0, jadi nilainya tidak pernah
berputar.

## do-while

Loop `while` memeriksa kondisinya sebelum setiap putaran. Ada juga
`do { ... } while (condition);`, yang memeriksa kondisinya setelah
setiap putaran, jadi bloknya dijalankan setidaknya sekali. Dari
`exercises/10/05-do-while.cpp`:

```cpp
int count = 0;

std::cout << "while:\n";
while (count > 0) {
    std::cout << "  count is " << count << "\n";
    --count;
}

std::cout << "do-while:\n";
do {
    std::cout << "  count is " << count << "\n";
    --count;
} while (count > 0);

std::cout << "count is now " << count << "\n";
```

    while:
    do-while:
      count is 0
    count is now -1

Dengan `count` bernilai 0, loop `while` sama sekali tidak berjalan.
Loop `do`-`while` berjalan sekali, lalu memeriksa. Perhatikan `;`
sesudah kondisinya: di `do`-`while` titik koma itu wajib.

## while atau for

| Situasi | Pakai |
|---|---|
| Setiap karakter string, posisi tidak dibutuhkan | range-based `for` |
| Jumlah putaran yang diketahui, atau penghitung dengan langkah tetap | `for` |
| Sampai sesuatu terjadi: input valid, target tercapai, input habis | `while` |
| Setidaknya sekali, lalu periksa | `do`-`while` |

Kalau ragu, tanyakan: apakah aku tahu jumlah putarannya sebelum loop
dimulai? Kalau ya, `for`. Kalau tidak, `while`.

## break dan continue

- `break` langsung keluar dari loop.
- `continue` melewati sisa putaran ini dan lanjut ke putaran berikutnya.

Dari `exercises/10/06-break-continue.cpp`:

```cpp
for (int i = 1; i <= 20; ++i) {
    if (i % 3 == 0) {
        continue;
    }
    if (i > 10) {
        break;
    }
    std::cout << i << " ";
}
```

    1 2 4 5 7 8 10

Loop-nya ditulis untuk 1 sampai 20, tetapi berhenti lebih awal. 3, 6,
dan 9 dilewati oleh `continue`: sisa putarannya, termasuk pencetakan,
tidak dijalankan, tetapi `++i` tetap dijalankan. Di 11, `break`
mengakhiri loop, jadi 12 sampai 20 tidak pernah dicapai. 12 sebenarnya
akan dilewati juga, tetapi loop-nya tidak pernah sampai sejauh itu.

Keduanya membuat loop lebih sulit diikuti kalau terlalu sering dipakai.
Satu `break` di dalam loop `while (true)` itu wajar. Kalau sebuah loop
punya beberapa, lihat apakah kondisi di bagian atas bisa menyatakan hal
yang sama.

## Membaca sampai input habis

`std::cin >> number` bisa dipakai sebagai kondisi. Nilainya benar kalau
pembacaannya berhasil. Dari `exercises/10/03-sum-input.cpp`:

```cpp
int sum = 0;
int number = 0;

std::cout << "Numbers, then Ctrl+D:\n";
while (std::cin >> number) {
    sum += number;
}
std::cout << "Sum: " << sum << "\n";
```

Input:

```text
4
10
6
```

Output:

    Numbers, then Ctrl+D:
    4
    10
    6
    Sum: 20

**Ctrl + D** di baris kosong memberi tahu program bahwa tidak ada input
lagi. Loop itu juga berakhir pada teks pertama yang bukan angka:

Input:

```text
4 x 10
```

Output:

    Numbers, then Ctrl+D:
    4 x 10
    Sum: 4

Angka 4 terbaca, lalu `x` gagal, dan loop-nya berakhir dengan jumlah 4.
Angka 10 sesudahnya tidak pernah dibaca. Untuk program ini hal itu bisa
diterima: apa pun yang bukan angka berarti "selesai". Bagian berikutnya
menunjukkan apa yang harus dilakukan kalau hal itu tidak bisa diterima.

Satu kondisi melakukan dua pekerjaan di sini: membaca angka dan menguji
apakah pembacaannya berhasil. Karena itulah pembacaannya ada di dalam
`while (...)`, bukan di dalam isi loop. Membaca di dalam isi loop
berarti menguji sebelum membaca, jadi putaran yang pembacaannya gagal
tetap menambahkan sebuah angka. Dari
`exercises/10/17-read-inside-loop.cpp`, yang juga menghitung
putarannya:

```cpp
int count = 0;
int sum = 0;
int number = 0;

std::cout << "Numbers, then Ctrl+D:\n";
while (std::cin) {
    std::cin >> number;
    sum += number;
    ++count;
}
std::cout << "Count: " << count << ", sum: " << sum << "\n";
```

Input:

```text
4
10
6
```

Output:

    Numbers, then Ctrl+D:
    4
    10
    6
    Count: 4, sum: 26

Sesudah angka 6, `std::cin` masih baik, jadi putaran keempat dimulai.
Pembacaannya gagal, `number` masih menyimpan 6 dari sebelumnya, dan 6
ditambahkan untuk kedua kalinya. Hitungannya 4 untuk tiga angka.

## Bertanya lagi

Ini menyelesaikan masalah dari Bab 8, ketika satu jawaban salah merusak
semua pembacaan berikutnya. Dari `exercises/10/04-ask-again.cpp`:

```cpp
int level = 0;
while (true) {
    std::cout << "Level (1-5): ";
    if (std::cin >> level && level >= 1 && level <= 5) {
        break;
    }
    if (std::cin.eof()) {
        std::cout << "\nNo more input.\n";
        return 1;
    }
    std::cout << "Please type a number from 1 to 5.\n";
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}
std::cout << "Starting level " << level << "\n";
```

Input:

```text
nine
9
3
```

Output:

    Level (1-5): nine
    Please type a number from 1 to 5.
    Level (1-5): 9
    Please type a number from 1 to 5.
    Level (1-5): 3
    Starting level 3

Saat pembacaan gagal, `std::cin` berhenti bekerja sampai kamu
memperbaikinya:

1. `std::cin.clear()` menghapus status error-nya.
2. `std::cin.ignore(...)` membuang sisa baris, sampai baris baru. Nama
   panjang di dalamnya berarti "berapa pun jumlah karakternya", dan
   berasal dari `<limits>`.

Pemeriksaan `eof()` menangani kasus ketika input sudah berakhir. Tanpa
itu, loop akan bertanya selamanya.

Ikuti sesi di atas putaran demi putaran:

| Diketik | `std::cin >> level` | Dalam rentang | Apa yang terjadi |
|---|---|---|---|
| `nine` | gagal | tidak diperiksa | clear, abaikan barisnya, tanya lagi |
| `9` | berhasil | tidak | tanya lagi, tidak ada yang diperbaiki |
| `3` | berhasil | ya | `break` |

Kondisi `std::cin >> level && level >= 1 && level <= 5` bergantung pada
short-circuit evaluation dari Bab 9. Kalau pembacaannya gagal,
rentangnya tidak diperiksa. Untuk `9`, pembacaannya berhasil, jadi
`clear` tidak punya apa pun untuk dihapus, dan `ignore` membuang baris
baru yang tertinggal oleh pembacaan.

Kedua perbaikan itu dibutuhkan. Tanpa `clear`, setiap pembacaan
berikutnya langsung gagal. Tanpa `ignore`, pembacaan berikutnya melihat
`nine` yang sama lagi, gagal lagi, dan program mencetak "Please type a
number" selamanya.

Saat input berakhir, loop-nya juga berhenti. Di sini Ctrl + D ditekan
di pertanyaan pertama, tanpa mengetik apa pun:

Output:

    Level (1-5):
    No more input.

Kamu tidak perlu menghafal ini. Salin saja saat kamu membutuhkannya. Di
Bab 12 kode ini menjadi sebuah fungsi.

::: try-this
Di `exercises/10/02-for.cpp`, buat loop pertama hanya mencetak bilangan
ganjil dari 1 sampai 15. Ubah baris `for`-nya saja.
:::

::: try-this
Di `exercises/10/04-ask-again.cpp`, hapus baris yang berisi
`std::cin.ignore`, compile, lalu ketik `nine`. Tekan Ctrl + C untuk
menghentikannya. Setelah itu kembalikan baris tersebut.
:::

## PR

::: homework
### Soal 1 — Tabel perkalian

Buka `exercises/10/homework/01-times-table.cpp`. Cetak tabel perkalian
7, dari `7 x 1 = 7` sampai `7 x 10 = 70`.

### Soal 2 — Meleset satu

Buka `exercises/10/homework/02-off-by-one.cpp`. Program ini seharusnya
mencetak `1 2 3 4 5` dan jumlahnya, 15. Perbaiki baris `for`-nya saja.

### Soal 3 — Tabungan

Buka `exercises/10/homework/03-savings.cpp`. Kamu mulai dengan 500000.
Setiap bulan saldonya tumbuh 1 persen, lalu kamu menambahkan 150000.
Setelah berapa bulan kamu punya paling sedikit 2000000?

### Tantangan — Collatz

Buka `exercises/10/homework/04-collatz.cpp`. Ambil sebuah bilangan.
Kalau genap, bagi dua. Kalau ganjil, kalikan 3 dan tambah 1. Ulangi
sampai bilangannya 1. Cetak setiap bilangan, jumlah langkahnya, dan
nilai tertingginya:

Input:

```text
6
```

Output:

    Start: 6
    6 3 10 5 16 8 4 2 1
    8 steps, highest 16

Belum ada yang membuktikan bahwa proses ini selalu mencapai 1, dan belum
ada yang menemukan bilangan yang tidak.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](10-loops-solutions.html).
