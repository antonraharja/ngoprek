# 29. CMake dan testing

Ada dua kebiasaan yang membedakan program sekali tulis dari program yang
bisa terus kamu kembangkan: mem-build-nya dengan satu perintah, dan
memeriksa secara otomatis bahwa program itu masih bekerja.

## Mengapa perlu build tool

Mengetik semua source file dan opsi itu melelahkan, dan meng-compile
ulang semuanya setelah setiap perubahan kecil makin lama seiring program
membesar. **CMake** adalah build tool yang paling banyak dipakai untuk
C++. Kamu menjelaskan programnya di file bernama `CMakeLists.txt`:

```cmake
cmake_minimum_required(VERSION 3.22)
project(hello_cmake LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(hello main.cpp greeting.cpp)
target_compile_options(hello PRIVATE -Wall -Wextra -pedantic)
```

| Baris | Arti |
|---|---|
| `cmake_minimum_required` | versi CMake tertua yang bisa dipakai |
| `project` | nama, dan bahasanya: `CXX` adalah C++ |
| `set(CMAKE_CXX_STANDARD 20)` dan dua baris berikutnya | `-std=c++20` |
| `add_executable` | program `hello`, dan source file-nya |
| `target_compile_options` | warning-nya |

Setelah itu ada dua perintah:

    $ cd exercises/29/hello-cmake
    $ cmake -S . -B build
    $ cmake --build build
    $ ./build/hello
    Hello, CMake

1. `cmake -S . -B build` membaca penjelasan di folder ini (`.`) dan
   menyiapkan folder `build`. Kamu hanya perlu menjalankannya sekali, dan
   CMake mengulanginya sendiri kalau file itu berubah.
2. `cmake --build build` meng-compile apa yang berubah, lalu me-link.

Semua file yang dihasilkan masuk ke `build/`. Kamu boleh menghapus folder
itu kapan saja. Kalau kamu memakai Git, jangan masukkan folder itu.

## Testing

Kamu menguji program dengan menjalankannya dan melihat output-nya. Setiap
kali ada perubahan, semuanya harus diuji lagi. Tidak ada yang
melakukannya. **Test** adalah program yang melihatnya untukmu.

Contoh di `exercises/29/tested/` punya fungsi `split`:

```cpp
#pragma once

#include <string>
#include <string_view>
#include <vector>

// Splits a text at each separator. "a,,b" has an empty part.
std::vector<std::string> split(std::string_view text, char separator);
```

Test-nya memanggil fungsi itu dengan input yang sudah diketahui dan
membandingkan hasilnya dengan jawaban yang kamu cari sendiri:

```cpp
#include <string>
#include <vector>

using Parts = std::vector<std::string>;

int main() {
    check(split("a,b,c", ',') == Parts{"a", "b", "c"});
    check(split("one", ',') == Parts{"one"});
    check(split("a,,b", ',') == Parts{"a", "", "b"});
    check(split("", ',') == Parts{""});
    check(split("a,", ',') == Parts{"a", ""});
    return failures == 0 ? 0 : 1;
}
```

`check` berasal dari header kecil:

```cpp
#include <iostream>
#include <source_location>

inline int failures = 0;

inline void check(bool condition,
                  std::source_location where = std::source_location::current()) {
    if (!condition) {
        ++failures;
        std::cerr << where.file_name() << ":" << where.line() << ": check failed\n";
    }
}
```

Kalau kondisinya salah, `check` menghitung satu kegagalan dan mencetak
lokasinya. `std::source_location` dari C++20 memberikan file dan baris
tempat pemanggilan. `inline` membuat kode ini boleh berada di header,
meskipun ada aturan di Bab 20.

Exit status program test memberi tahu apakah semuanya berjalan baik.
CMake membawa tool bernama **CTest** yang memeriksanya:

```cpp
add_library(text text.cpp)

enable_testing()
add_executable(text_test text_test.cpp)
target_link_libraries(text_test PRIVATE text)
add_test(NAME text COMMAND text_test)
```

`add_library` mengumpulkan kode yang dipakai bersama oleh program dan
test. `target_link_libraries` menambahkannya ke test.

    $ cmake -S . -B build
    $ cmake --build build
    $ ctest --test-dir build --output-on-failure
    Test project /home/budi/cpp-work/exercises/29/tested/build
        Start 1: text
    1/1 Test #1: text .............................   Passed    0.00 sec

    100% tests passed, 0 tests failed out of 1

    Total Test time (real) =   0.00 sec

(Output kedua perintah `cmake` tidak ditampilkan di sini.)

## Apa yang diuji

- Kasus **normal**.
- **Batas-batasnya**: kosong, satu elemen, yang pertama, yang terakhir,
  nol.
- Input yang **salah**, kalau fungsinya harus menanganinya.
- Setiap **bug yang kamu perbaiki**. Tulis dulu test yang gagal, baru
  perbaiki kodenya. Bug itu tidak bisa kembali tanpa ketahuan.

Lihat test untuk `split`. Empat dari lima test-nya menguji batas.

Fungsi yang mengembalikan hasil mudah diuji. Fungsi yang membaca dan
mencetak tidak. Itulah alasan praktis untuk memisahkan keduanya, seperti
yang kamu lakukan sejak Bab 12.

::: note
Proyek yang lebih besar memakai library testing seperti GoogleTest atau
Catch2. Fiturnya lebih banyak, tetapi idenya sama dengan yang ditunjukkan
di sini.
:::

## Menulis test lebih dulu

Coba sekali: tulis pemeriksaannya sebelum fungsinya. Kamu harus
memutuskan apa yang harus dilakukan fungsi itu, misalnya untuk teks
kosong, sebelum memikirkan caranya. Setelah itu, compiler dan test
memberi tahu kapan kamu selesai.

::: try-this
Rusak `split` dengan sengaja: ubah `end - start` menjadi `end`. Build dan
jalankan test-nya, lalu lihat pemeriksaan mana yang menemukannya. Setelah
itu kembalikan seperti semula.
:::

## PR

::: homework
### Soal 1 — CMakeLists.txt pertamamu

`exercises/29/homework/01-cmake/` berisi program dalam dua source file
tanpa `CMakeLists.txt`. Tulis file itu dan build programnya.

### Soal 2 — Temukan bug-nya

`exercises/29/homework/02-find-the-bug/` berisi fungsi `median` dan test
yang lolos. Meskipun begitu, fungsinya salah. Baca komentar di
`median.h`, tambahkan pemeriksaan sampai ada yang gagal, lalu perbaiki
`median.cpp`.

### Soal 3 — Uji fungsimu sendiri

Ambil `is_palindrome` dari Bab 12 atau `trim` dari Bab 13. Buat folder
berisi header, source file, test, dan `CMakeLists.txt`.

### Tantangan — Test lebih dulu

Tulis test untuk fungsi `std::string to_roman(int number)`, yang mengubah
4 menjadi `IV` dan 2026 menjadi `MMXXVI`. Putuskan apa yang harus terjadi
untuk 0. Baru setelah itu tulis fungsinya. Tidak ada kode solusi untuk
soal 3 dan 4: test buatanmu yang menjadi jurinya.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](29-cmake-and-testing-solutions.html).
