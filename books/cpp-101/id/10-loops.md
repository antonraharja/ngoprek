# 10. Loop

Loop mengulang satu blok kode. C++ punya dua jenis utama: `while`, kalau
kamu tidak tahu berapa kali, dan `for`, kalau kamu tahu.

## while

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

Sesuatu di dalam loop harus bergerak menuju akhir. Tanpa `--count`,
kondisinya tetap benar dan loop tidak pernah berhenti. Itu disebut
**infinite loop** (loop tanpa akhir). Tekan **Ctrl + C** di terminal
untuk menghentikan programnya.

## for

Loop yang menghitung punya awal, kondisi, dan langkah. `for` menaruh
ketiganya di satu baris:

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

## break dan continue

- `break` langsung keluar dari loop.
- `continue` melewati sisa putaran ini dan lanjut ke putaran berikutnya.

Keduanya membuat loop lebih sulit diikuti kalau terlalu sering dipakai.
Satu `break` di dalam loop `while (true)` itu wajar.

Ada juga `do { ... } while (condition);`, yang memeriksa kondisinya
setelah setiap putaran, jadi bloknya dijalankan setidaknya sekali.

## Membaca sampai input habis

`std::cin >> number` bisa dipakai sebagai kondisi. Nilainya benar kalau
pembacaannya berhasil:

```cpp
int sum = 0;
int number = 0;

std::cout << "Numbers, then Ctrl+D:\n";
while (std::cin >> number) {
    sum += number;
}
std::cout << "Sum: " << sum << "\n";
```

    Numbers, then Ctrl+D:
    4
    10
    6
    Sum: 20

**Ctrl + D** di baris kosong memberi tahu program bahwa tidak ada input
lagi. Loop itu juga berakhir pada teks pertama yang bukan angka.

## Bertanya lagi

Ini menyelesaikan masalah dari Bab 8, ketika satu jawaban salah merusak
semua pembacaan berikutnya:

```cpp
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
```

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

Kamu tidak perlu menghafal ini. Salin saja saat kamu membutuhkannya. Di
Bab 12 kode ini menjadi sebuah fungsi.

::: try-this
Di `exercises/10/02-for.cpp`, buat loop pertama hanya mencetak bilangan
ganjil dari 1 sampai 15. Ubah baris `for`-nya saja.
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

    Start: 6
    6 3 10 5 16 8 4 2 1
    8 steps, highest 16

Belum ada yang membuktikan bahwa proses ini selalu mencapai 1, dan belum
ada yang menemukan bilangan yang tidak.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](10-loops-solutions.html).
