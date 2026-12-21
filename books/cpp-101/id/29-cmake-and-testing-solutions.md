# 29. CMake dan testing — Solusi PR

Folder solusinya ada di `exercises/29/homework/solutions/`.

## Soal 1 — CMakeLists.txt pertamamu

**Cara memikirkannya.** Salin file dari bab ini. Ada dua hal yang
berubah: namanya, dan daftar source file-nya.

Lihat isi folder-nya dulu: `main.cpp`, `temperature.cpp`, dan
`temperature.h`. Hanya file `.cpp` yang masuk ke `add_executable`.
Header-nya ditemukan lewat `#include` di setiap file `.cpp`, jadi tidak
perlu dicantumkan.

```cmake
cmake_minimum_required(VERSION 3.22)
project(temperature LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(temperature main.cpp temperature.cpp)
target_compile_options(temperature PRIVATE -Wall -Wextra -pedantic)
```

Target-nya bernama `temperature`, jadi `target_compile_options` juga
harus menyebut `temperature`. Nama di `project` boleh berbeda dari nama
programnya. Nama itu menamai seluruh proyek, yang bisa punya beberapa
target.

```bash
cd exercises/29/homework/solutions/01-cmake
cmake -S . -B build
cmake --build build
```

Output perintah pertama tidak ditampilkan:

Output:

    [ 33%] Building CXX object CMakeFiles/temperature.dir/main.cpp.o
    [ 66%] Building CXX object CMakeFiles/temperature.dir/temperature.cpp.o
    [100%] Linking CXX executable temperature
    [100%] Built target temperature

```bash
./build/temperature
```

Output:

    212

```bash
cd ../../../../..
```

100 derajat Celsius sama dengan 212 derajat Fahrenheit, jadi programnya
bekerja.

**Kesalahan umum.**

- Lupa mencantumkan `temperature.cpp`. Akibatnya muncul
  `undefined reference` dari Bab 20.
- Mengetik `cmake` tanpa `-B build`. Akibatnya file yang dihasilkan
  tercampur dengan source file-mu.
- Menjalankan `cmake -S . -B build` di folder yang salah.

Berikut kesalahan pertama. Misalkan `CMakeLists.txt` yang kamu tulis
di folder PR sama dengan yang di atas, tetapi dengan
`add_executable(temperature main.cpp)`. Output di bawah ini berasal
dari folder `build` yang baru. Kalau masih ada folder sisa build
sebelumnya, `main.cpp` sudah di-compile dan baris pertama tidak muncul;
hapus folder itu dengan `rm -r build` agar baris-barisnya sama.
Lakukan configure dan build:

```bash
cd exercises/29/homework/01-cmake
cmake -S . -B build
cmake --build build
```

Build-nya gagal (output perintah pertama tidak ditampilkan):

Output:

    [ 50%] Building CXX object CMakeFiles/temperature.dir/main.cpp.o
    [100%] Linking CXX executable temperature
    /usr/bin/x86_64-linux-gnu-ld.bfd: CMakeFiles/temperature.dir/main.cpp.o: in function `main':
    main.cpp:(.text+0x15): undefined reference to `to_fahrenheit(double)'
    collect2: error: ld returned 1 exit status
    gmake[2]: *** [CMakeFiles/temperature.dir/build.make:101: temperature] Error 1
    gmake[1]: *** [CMakeFiles/Makefile2:87: CMakeFiles/temperature.dir/all] Error 2
    gmake: *** [Makefile:91: all] Error 2

```bash
cd ../../../..
```

Langkah compile berhasil: `main.cpp` bisa di-compile, karena header-nya
mendeklarasikan `to_fahrenheit`. Link-nya gagal, karena tidak ada object
file yang berisi fungsi itu. Baris-baris yang diawali `gmake` berasal
dari `make`, yang melaporkan bahwa langkah itu gagal. Di beberapa sistem
baris-baris itu diawali `make`, bukan `gmake`. Baca pesan linker di
atasnya, seperti di Bab 20.

Lalu kesalahan ketiga, di `exercises/29`, yang tidak punya
`CMakeLists.txt`:

```bash
cd exercises/29
cmake -S . -B build
```

Output:

    CMake Error: The source directory "/home/budi/Workspace/cpp/exercises/29" does not appear to contain CMakeLists.txt.
    Specify --help for usage, or press the help button on the CMake GUI.

```bash
cd ../..
```

CMake menyebutkan di mana ia mencari. Pindah ke folder yang berisi
`CMakeLists.txt` lalu coba lagi.

## Soal 2 — Temukan bug-nya

**Cara memikirkannya.** Satu-satunya test memakai tiga nilai yang sudah
urut. Komentarnya menjanjikan lebih: fungsi itu mengurutkan, dan
menangani jumlah nilai yang genap. Uji kedua janji itu:

```cpp
check(median({1, 2, 3}) == 2);
check(median({3, 1, 2}) == 2);     // not sorted
check(median({4, 1, 3, 2}) == 2.5);  // an even number
check(median({7}) == 7);
```

Pemeriksaan kedua dan ketiga gagal dengan fungsi aslinya. Fungsi itu tidak
mengurutkan dan tidak menghitung rata-rata. Tambahkan tiga pemeriksaan
baru di bawah pemeriksaan pertama di
`exercises/29/homework/02-find-the-bug/median_test.cpp`, sehingga
menjadi baris 8 sampai 10, dan biarkan `median.cpp` apa adanya. Lalu
lakukan configure, build, dan test:

```bash
cd exercises/29/homework/02-find-the-bug
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Output kedua perintah `cmake` tidak ditampilkan:

Output:

    Test project /home/budi/Workspace/cpp/exercises/29/homework/02-find-the-bug/build
        Start 1: median
    1/1 Test #1: median ...........................***Failed    0.00 sec
    /home/budi/Workspace/cpp/exercises/29/homework/02-find-the-bug/median_test.cpp:8: check failed
    /home/budi/Workspace/cpp/exercises/29/homework/02-find-the-bug/median_test.cpp:9: check failed


    0% tests passed, 1 tests failed out of 1

    Total Test time (real) =   0.00 sec

    The following tests FAILED:
    	  1 - median (Failed)
    Errors while running CTest

```bash
cd ../../../..
```

Telusuri versi aslinya, yang mengembalikan elemen di posisi `size / 2`
tanpa mengurutkan:

| Pemeriksaan | Nilai | `size / 2` | Dikembalikan | Diharapkan |
|---|---|---|---|---|
| baris 7 | `{1, 2, 3}` | 1 | 2 | 2 |
| baris 8 | `{3, 1, 2}` | 1 | 1 | 2 |
| baris 9 | `{4, 1, 3, 2}` | 2 | 3 | 2.5 |
| baris 10 | `{7}` | 0 | 7 | 7 |

Pemeriksaan pertama lulus karena kebetulan: nilainya sudah urut dan
jumlahnya ganjil. Versi yang sudah diperbaiki:

```cpp
#include "median.h"

#include <algorithm>
#include <cstddef>

double median(std::vector<double> values) {
    std::ranges::sort(values);
    const std::size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}
```

`values` adalah parameter yang diterima sebagai salinan, jadi
mengurutkannya tidak mengubah vector milik pemanggil.

Untuk `{4, 1, 3, 2}`, pengurutan menghasilkan `{1, 2, 3, 4}`. `middle`
bernilai 2, ukurannya genap, jadi hasilnya adalah rata-rata posisi 1 dan
2: `(2 + 3) / 2 = 2.5`. 2.5 tepat dalam `double`, jadi `==` di test-nya
aman di sini, berbeda dengan `0.1 + 0.2` di bab ini.

Test yang lolos hanya membuktikan apa yang diperiksanya.

**Kesalahan umum.**

- Hanya memperbaiki pengurutannya. Akibatnya pemeriksaan untuk
  `{4, 1, 3, 2}` tetap gagal, dan `check` menyebutkan barisnya.
- `values[middle - 1]` untuk ukuran ganjil. Elemen tengah dari 3 nilai
  ada di posisi 1, yaitu `3 / 2`, bukan `3 / 2 - 1`.
- `(values[middle - 1] + values[middle]) / 2` ditulis dengan `int`.
  Untuk `double`, pembagiannya mempertahankan pecahan. Dengan bilangan
  bulat, baris yang sama akan menghasilkan 2.

## Soal 3 — Uji fungsimu sendiri

Pemeriksaan yang berguna untuk `is_palindrome`: teks kosong, satu huruf,
panjang genap dan ganjil, dan kata yang hanya berbeda di pasangan
tengahnya. Untuk `trim`: tanpa spasi, hanya spasi, spasi di dalam teks,
dan teks kosong.

**Cara memikirkannya.** Folder-nya punya bentuk yang sama dengan
`exercises/29/tested/`: header berisi deklarasi, source file berisi
isinya, `check.h`, file test dengan `main` yang penuh pemeriksaan, dan
`CMakeLists.txt` dengan `add_library`, `add_executable`,
`target_link_libraries`, dan `add_test`. Salin `CMakeLists.txt` itu dan
ganti nama-namanya.

Lalu telusuri batas-batasnya satu per satu dan tuliskan jawabannya
sebelum kamu menulis pemeriksaannya. Untuk `trim`, putuskan: apakah
`"  "` dipangkas menjadi `""`? Apakah tab termasuk spasi? Apa pun
keputusanmu, sebuah pemeriksaan mencatatnya.

Latihan yang berguna: sebelum menjalankan test, rusak fungsinya dengan
sengaja dengan satu cara, misalnya memulai loop dari 1, bukan dari 0, lalu
lihat apakah salah satu pemeriksaanmu menyadarinya. Kalau tidak ada,
berarti ada pemeriksaan yang kurang.

## Tantangan — Test lebih dulu

Kasus yang baik adalah 1, 4, 9, 14, 40, 90, 400, 1994 (`MCMXCIV`), dan
2026. Salah satu cara menulis fungsinya: simpan daftar nilai dan simbol
dari besar ke kecil, termasuk 900, 400, 90, 40, 9, dan 4. Selama angkanya
paling tidak sebesar nilai itu, tambahkan simbolnya dan kurangkan
nilainya.

**Cara memikirkannya.** Setiap kasus di daftar itu menguji satu aturan:
1 simbol yang paling sederhana, 4 dan 9 aturan pengurangan, 14 pasangan
pengurangan setelah sebuah simbol, 40 dan 90 aturan pengurangan untuk
puluhan, 400 untuk ratusan, 1994 hampir semua aturan sekaligus, dan 2026
tahun biasa.

Ikuti caranya untuk 1994, dengan daftar 1000, 900, 500, 400, 100, 90,
50, 40, 10, 9, 5, 4, 1:

| Sisa angka | Nilai terbesar yang muat | Simbol yang ditambahkan | Teks sejauh ini |
|---|---|---|---|
| 1994 | 1000 | `M` | `M` |
| 994 | 900 | `CM` | `MCM` |
| 94 | 90 | `XC` | `MCMXC` |
| 4 | 4 | `IV` | `MCMXCIV` |
| 0 | | | selesai |

Tidak ada angka Romawi untuk 0. Mengembalikan teks kosong, melempar
`std::invalid_argument`, dan mengembalikan `std::optional` semuanya bisa
dipertanggungjawabkan. Yang penting, ada test yang mencatat keputusanmu.

Hal yang sama berlaku untuk bilangan negatif dan bilangan yang sangat
besar. Orang Romawi tidak punya simbol di atas `M` untuk pemakaian
sehari-hari, jadi 4000 akan menjadi `MMMM`. Kamu boleh mengizinkannya,
atau menolak semua yang di atas 3999. Putuskan, lalu tulis
pemeriksaannya.

Salah satu jawaban yang mungkin ada di
`exercises/29/homework/solutions/04-to-roman/`. Lihat setelah test
buatanmu sendiri berjalan. Jawaban itu menolak 0, bilangan negatif, dan
semua yang di atas 3999 dengan `std::invalid_argument`, dan mengujinya
dengan `refuses`, pola dari `exercises/29/test-first/`. Pemeriksaannya,
satu atau lebih untuk setiap aturan di atas:

```cpp
int main() {
    check(to_roman(1) == "I");  // the simplest symbol
    check(to_roman(4) == "IV");  // subtraction
    check(to_roman(9) == "IX");
    check(to_roman(14) == "XIV");  // X, then a subtraction pair
    check(to_roman(40) == "XL");  // tens
    check(to_roman(90) == "XC");
    check(to_roman(400) == "CD");  // hundreds
    check(to_roman(1994) == "MCMXCIV");  // almost every rule
    check(to_roman(2026) == "MMXXVI");  // a normal year
    check(to_roman(3999) == "MMMCMXCIX");  // the largest
    check(refuses(0));  // wrong input
    check(refuses(-5));
    check(refuses(4000));
    return failures == 0 ? 0 : 1;
}
```

```bash
cd exercises/29/homework/solutions/04-to-roman
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Test-nya lulus (output dua perintah `cmake` tidak ditampilkan):

Output:

    Test project /home/budi/Workspace/cpp/exercises/29/homework/solutions/04-to-roman/build
        Start 1: roman
    1/1 Test #1: roman ............................   Passed    0.00 sec

    100% tests passed, 0 tests failed out of 1

    Total Test time (real) =   0.00 sec

```bash
cd ../../../../..
```

Kalau test buatanmu memutuskan lain untuk 0 atau 4000, test itu tidak
salah. Test itu mencatat keputusan yang lain.
