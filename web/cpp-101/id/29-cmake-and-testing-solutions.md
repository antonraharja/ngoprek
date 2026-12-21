# 29. CMake dan testing — Solusi PR

Folder solusinya ada di `exercises/29/homework/solutions/`.

## Soal 1 — CMakeLists.txt pertamamu

**Cara memikirkannya.** Salin file dari bab ini. Ada dua hal yang
berubah: namanya, dan daftar source file-nya.

```cmake
cmake_minimum_required(VERSION 3.22)
project(temperature LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(temperature main.cpp temperature.cpp)
target_compile_options(temperature PRIVATE -Wall -Wextra -pedantic)
```

**Kesalahan umum.**

- Lupa mencantumkan `temperature.cpp`. Akibatnya muncul
  `undefined reference` dari Bab 20.
- Mengetik `cmake` tanpa `-B build`. Akibatnya file yang dihasilkan
  tercampur dengan source file-mu.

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
mengurutkan dan tidak menghitung rata-rata. Versi yang sudah diperbaiki:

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

Test yang lolos hanya membuktikan apa yang diperiksanya.

## Soal 3 — Uji fungsimu sendiri

Pemeriksaan yang berguna untuk `is_palindrome`: teks kosong, satu huruf,
panjang genap dan ganjil, dan kata yang hanya berbeda di pasangan
tengahnya. Untuk `trim`: tanpa spasi, hanya spasi, spasi di dalam teks,
dan teks kosong.

## Tantangan — Test lebih dulu

Kasus yang baik adalah 1, 4, 9, 14, 40, 90, 400, 1994 (`MCMXCIV`), dan
2026. Salah satu cara menulis fungsinya: simpan daftar nilai dan simbol
dari besar ke kecil, termasuk 900, 400, 90, 40, 9, dan 4. Selama angkanya
paling tidak sebesar nilai itu, tambahkan simbolnya dan kurangkan
nilainya.

Tidak ada angka Romawi untuk 0. Mengembalikan teks kosong, melempar
`std::invalid_argument`, dan mengembalikan `std::optional` semuanya bisa
dipertanggungjawabkan. Yang penting, ada test yang mencatat keputusanmu.
