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

Ketiga baris `set` itu satu kesatuan. `CMAKE_CXX_STANDARD 20` meminta
C++20. `CMAKE_CXX_STANDARD_REQUIRED ON` membuat CMake berhenti dengan
error kalau compiler-nya tidak mendukung C++20, alih-alih diam-diam
memakai standar yang lebih lama. `CMAKE_CXX_EXTENSIONS OFF` meminta C++
standar tanpa tambahan khusus g++, jadi CMake memberikan `-std=c++20`
dan bukan `-std=gnu++20`.

`target_compile_options(hello PRIVATE ...)` memberikan opsinya ke target
`hello`. **Target** adalah sesuatu yang di-build oleh CMake: sebuah
program, atau, nanti di bab ini, sebuah library. `PRIVATE` berarti:
hanya untuk mem-build target ini.

`VERSION 3.22` adalah batas minimum, bukan versi yang harus kamu miliki.
Ubuntu 24.04 memasang CMake 3.28, dan versi yang lebih baru juga bisa
dipakai. Jalankan `cmake --version` untuk melihat versimu.

Setelah itu ada dua perintah:

```bash
cd exercises/29/hello-cmake
cmake -S . -B build
```

Output:

    -- The CXX compiler identification is GNU 15.2.0
    -- Detecting CXX compiler ABI info
    -- Detecting CXX compiler ABI info - done
    -- Check for working CXX compiler: /usr/bin/c++ - skipped
    -- Detecting CXX compile features
    -- Detecting CXX compile features - done
    -- Configuring done (0.1s)
    -- Generating done (0.0s)
    -- Build files have been written to: /home/budi/Workspace/cpp/exercises/29/hello-cmake/build

```bash
cmake --build build
```

Output:

    [ 33%] Building CXX object CMakeFiles/hello.dir/main.cpp.o
    [ 66%] Building CXX object CMakeFiles/hello.dir/greeting.cpp.o
    [100%] Linking CXX executable hello
    [100%] Built target hello

```bash
./build/hello
```

Output:

    Hello, CMake

1. `cmake -S . -B build` membaca penjelasan di folder ini (`.`) dan
   menyiapkan folder `build`. Kamu hanya perlu menjalankannya sekali, dan
   CMake mengulanginya sendiri kalau file itu berubah.
2. `cmake --build build` meng-compile apa yang berubah, lalu me-link.

Semua file yang dihasilkan masuk ke `build/`. Kamu boleh menghapus folder
itu kapan saja. Kalau kamu memakai Git, jangan masukkan folder itu.

Perintah pertama adalah yang lambat. CMake mencari compiler C++, menguji
apa saja yang bisa dilakukannya, dan menulis instruksi build ke dalam
`build/`. Baris-baris yang diawali `--` melaporkan langkah-langkah itu.
Isi persisnya bergantung pada versi CMake dan versi compiler-nya.

### Hanya yang berubah

Bab 20 menunjukkan dua langkah di balik setiap build: setiap file `.cpp`
di-compile menjadi object file, dan linker menggabungkan object file itu
menjadi program. CMake menyimpan object file di `build/`, jadi ia bisa
melewati file yang tidak berubah. `touch` menandai sebuah file sebagai
berubah tanpa mengubah isinya:

```bash
touch greeting.cpp
cmake --build build
```

Output:

    [ 33%] Building CXX object CMakeFiles/hello.dir/greeting.cpp.o
    [ 66%] Linking CXX executable hello
    [100%] Built target hello

```bash
cmake --build build
```

Output:

    [100%] Built target hello

```bash
touch greeting.h
cmake --build build
```

Output:

    [ 33%] Building CXX object CMakeFiles/hello.dir/greeting.cpp.o
    [ 66%] Building CXX object CMakeFiles/hello.dir/main.cpp.o
    [100%] Linking CXX executable hello
    [100%] Built target hello

| Yang berubah | Di-compile ulang | Di-link ulang |
|---|---|---|
| `greeting.cpp` | `greeting.cpp` | ya |
| tidak ada | tidak ada | tidak |
| `greeting.h` | `main.cpp` dan `greeting.cpp`, yang sama-sama meng-include-nya | ya |

CMake mengingat header mana saja yang di-include oleh setiap file `.cpp`.
Perubahan di sebuah header membuat setiap file yang meng-include-nya
di-compile ulang, dan itu satu alasan lagi untuk menjaga header tetap
kecil. Makin banyak source file sebuah program, makin banyak waktu yang
dihemat: perubahan di satu file `.cpp` selalu hanya memakan satu compile
dan satu link, seberapa pun besar programnya.

### Apa yang dijalankan CMake

`cmake --build build` tidak meng-compile apa pun sendiri. Ia menjalankan
`make`, yang menjalankan compiler. `--verbose` menampilkan
perintah-perintahnya. Kalau tidak ada yang berubah, tidak ada yang
dijalankan, jadi `touch` menandai `greeting.cpp` sebagai berubah lebih
dulu. Di sini hanya dua baris dengan compiler yang ditampilkan:

```bash
touch greeting.cpp
cmake --build build --verbose
```

Output:

    /usr/bin/c++   -std=c++20 -Wall -Wextra -pedantic -MD -MT CMakeFiles/hello.dir/greeting.cpp.o -MF CMakeFiles/hello.dir/greeting.cpp.o.d -o CMakeFiles/hello.dir/greeting.cpp.o -c /home/budi/Workspace/cpp/exercises/29/hello-cmake/greeting.cpp
    /usr/bin/c++ -Wl,--dependency-file=CMakeFiles/hello.dir/link.d CMakeFiles/hello.dir/main.cpp.o CMakeFiles/hello.dir/greeting.cpp.o -o hello

```bash
ls build
```

Output:

    CMakeCache.txt
    CMakeFiles
    Makefile
    cmake_install.cmake
    hello

```bash
cd ../../..
```

Baris pertama meng-compile `greeting.cpp` menjadi `greeting.cpp.o`,
dengan `-std=c++20` dan warning dari `CMakeLists.txt`. `-c` berarti
"hanya compile, jangan link", seperti di Bab 20. Baris kedua me-link
kedua object file menjadi `hello`. `/usr/bin/c++` adalah nama lain untuk
`g++` di Ubuntu. Ini perintah-perintah yang dulu kamu ketik sendiri.

Di dalam `build/`, `Makefile` adalah file yang ditulis CMake untuk
`make`, dan `CMakeCache.txt` menyimpan jawaban dari langkah pertama.
Program `hello` juga ada di sana, karena itulah ia dijalankan sebagai
`./build/hello`.

::: note
CMake juga bisa mem-build versi yang dioptimalkan. `cmake -S . -B release
-DCMAKE_BUILD_TYPE=Release` menyiapkan folder kedua, `release`, yang
build-nya menambahkan `-O3 -DNDEBUG`: kode yang lebih cepat, dan
`assert` dari Bab 24 dimatikan. Folder `build` tetap memakai
pengaturannya sendiri, jadi keduanya bisa ada berdampingan.
:::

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
membandingkan hasilnya dengan jawaban yang kamu hitung sendiri:

```cpp
#include "check.h"
#include "text.h"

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

Setiap baris `check` punya bentuk yang sama: panggil fungsinya dengan
input yang kamu pilih, lalu bandingkan dengan `==` terhadap hasil yang
kamu tahu benar. `Parts{"a", "b", "c"}` membuat vector yang diharapkan
di tempat itu juga. Dua vector sama kalau panjangnya sama dan elemennya
sama dengan urutan yang sama.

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
seperti yang dijelaskan Bab 20.

Bagaimana `check` tahu baris pemanggilannya, dan bukan barisnya sendiri?
Triknya ada di argumen default. Argumen default diisi di tempat
panggilan, jadi `std::source_location::current()` dievaluasi di
`text_test.cpp`, di baris setiap `check`. Di dalam `check`,
`where.line()` lalu memberikan baris itu. Karena itulah kegagalan
menunjuk ke pemeriksaan yang gagal, yaitu baris yang ingin kamu lihat.

`failures` adalah variabel global, juga `inline`, supaya ia hanya ada
sekali meskipun beberapa file test meng-include `check.h`. Ia menghitung,
dan tidak berhenti di kegagalan pertama. Dengan begitu satu kali jalan
mendaftar semua yang rusak.

Exit status program test memberi tahu apakah semuanya berjalan baik.
CMake membawa tool bernama **CTest** yang memeriksanya:

```cmake
add_library(text text.cpp)

enable_testing()
add_executable(text_test text_test.cpp)
target_link_libraries(text_test PRIVATE text)
add_test(NAME text COMMAND text_test)
```

`add_library` mengumpulkan kode yang dipakai bersama oleh program dan
test. `target_link_libraries` menambahkannya ke test.

| Perintah | Arti |
|---|---|
| `add_library(text text.cpp)` | compile `text.cpp` sekali, menjadi library bernama `text` |
| `enable_testing()` | proyek ini punya test |
| `add_executable(text_test text_test.cpp)` | test-nya adalah program tersendiri, dengan `main`-nya sendiri |
| `target_link_libraries(text_test PRIVATE text)` | link library itu ke test |
| `add_test(NAME text COMMAND text_test)` | CTest menjalankan `text_test` dan menamai test-nya `text` |

Di atas baris-baris ini, `CMakeLists.txt` di `exercises/29/tested/`
punya baris-baris awal yang sama dengan file untuk `hello`, dengan satu
perubahan untuk warning: `add_compile_options(-Wall -Wextra -pedantic)`,
sebagai ganti `target_compile_options`. Perintah ini memberikan opsinya
ke setiap target yang menyusul di file itu, di sini library dan
test-nya, jadi masing-masing tidak perlu baris sendiri. Setiap
`CMakeLists.txt` yang punya test, di bab ini dan di proyek akhir,
melakukan hal yang sama.

Program dan test-nya sama-sama membutuhkan `split`, tetapi masing-masing
butuh `main`-nya sendiri. Library-nya menyimpan semuanya kecuali `main`,
dan hanya di-compile sekali. Program sungguhan akan mendapat
`add_executable` kedua dengan `main.cpp`-nya sendiri, yang di-link ke
library yang sama. Proyek akhir di-build persis seperti itu.

Contohnya ada di folder sendiri, jadi pindah ke sana dulu:

```bash
cd exercises/29/tested
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Output kedua perintah `cmake` tidak ditampilkan di sini; ini yang
dicetak `ctest`.

Output:

    Test project /home/budi/Workspace/cpp/exercises/29/tested/build
        Start 1: text
    1/1 Test #1: text .............................   Passed    0.00 sec

    100% tests passed, 0 tests failed out of 1

    Total Test time (real) =   0.00 sec

Setelah itu kembali ke `~/Workspace/cpp`:

```bash
cd ../../..
```

`--test-dir build` memberi tahu CTest di mana build-nya.
`--output-on-failure` menampilkan apa yang dicetak test yang gagal, dan
di situlah pesan dari `check` muncul. Test yang lulus tidak mencetak
apa-apa, dan CTest hanya melaporkan `Passed`.

## Apa yang diuji

- Kasus **normal**.
- **Batas-batasnya**: kosong, satu elemen, yang pertama, yang terakhir,
  nol.
- Input yang **salah**, kalau fungsinya harus menanganinya.
- Setiap **bug yang kamu perbaiki**. Tulis dulu test yang gagal, baru
  perbaiki kodenya. Bug itu tidak bisa kembali tanpa ketahuan.

Lihat test untuk `split`. Empat dari lima test-nya menguji batas.

| Pemeriksaan | Jenis | Apa yang bisa salah |
|---|---|---|
| `"a,b,c"` | normal | loop dasarnya |
| `"one"` | batas: tanpa pemisah | loop-nya tetap harus mengembalikan satu bagian |
| `"a,,b"` | batas: dua pemisah berturut-turut | bagian kosong di tengah bisa hilang |
| `""` | batas: teks kosong | hasilnya harus satu bagian kosong, bukan tidak ada |
| `"a,"` | batas: pemisah di akhir | bagian terakhir yang kosong bisa hilang |

Header-nya menjanjikan bahwa `"a,,b"` punya bagian kosong. Test-nya
mengubah janji itu menjadi sesuatu yang diperiksa komputer. Bug tinggal
di batas-batas, karena kasus normal adalah yang kamu pikirkan saat
menulis kodenya.

Fungsi yang mengembalikan hasil mudah diuji. Fungsi yang membaca dan
mencetak tidak. Itulah alasan praktis untuk memisahkan keduanya, seperti
yang kamu lakukan sejak Bab 12.

### Membandingkan double

`==` tidak masalah untuk bilangan bulat dan string. Untuk `double`, itu
jebakan, karena kebanyakan pecahan desimal tidak bisa disimpan dengan
tepat. `exercises/29/01-float-compare.cpp`:

```cpp
bool close_to(double a, double b) {
    return std::abs(a - b) < 1e-9;
}

int main() {
    double sum = 0.1 + 0.2;
    std::cout << std::boolalpha;
    std::cout << "0.1 + 0.2 == 0.3:         " << (sum == 0.3) << "\n";
    std::cout << "close_to(0.1 + 0.2, 0.3): " << close_to(sum, 0.3) << "\n";
    std::cout.precision(17);
    std::cout << "0.1 + 0.2 is " << sum << "\n";
```

    0.1 + 0.2 == 0.3:         false
    close_to(0.1 + 0.2, 0.3): true
    0.1 + 0.2 is 0.30000000000000004

`double` menyimpan angka dalam basis 2, dan 0.1 dalam basis 2 punya digit
yang tidak ada habisnya, seperti 1/3 dalam basis 10. Jumlahnya meleset
sedikit sekali. Uji hasil perhitungan dengan toleransi, seperti yang
dilakukan `close_to`. Nilai seperti 2.5, yang tepat dalam basis 2, boleh
dibandingkan dengan `==`, seperti yang dilakukan di PR.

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

`exercises/29/test-first/` melakukan ini untuk fungsi yang membaca nilai
dari 0 sampai 100. Header-nya ditulis lebih dulu. Header itulah keputusan
tentang apa yang dilakukan fungsinya:

```cpp
#pragma once

#include <string_view>

// Reads a score from 0 to 100. Throws std::invalid_argument for anything
// else: no number, more than a number, or a number outside 0 to 100.
int parse_score(std::string_view text);
```

Lalu test-nya, satu atau lebih untuk setiap janji di header:

```cpp
bool refuses(std::string_view text) {
    try {
        parse_score(text);
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}
```

`refuses` adalah pola untuk menguji exception: panggil fungsinya di dalam
`try`, kembalikan `true` dari `catch`, dan `false` kalau tidak ada
exception yang datang. Hasil `parse_score` sengaja dibuang: yang penting
hanya apakah ia melempar exception.

Versi pertama fungsinya cukup bisa di-compile, supaya test-nya bisa
dijalankan:

```cpp
int parse_score(std::string_view) {
    return 0;
}
```

Stub ini adalah `score-stub.cpp`. `CMakeLists.txt` di folder itu
mem-build `score.cpp`, jadi simpan salinan `score.cpp` yang sudah jadi
dengan nama lain, salin stub-nya menimpa `score.cpp`, lalu build dan
jalankan test-nya:

```bash
cd exercises/29/test-first
cp score.cpp score-done.cpp
cp score-stub.cpp score.cpp
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Test-nya berjalan dan gagal (output kedua perintah `cmake` tidak
ditampilkan):

Output:

    Test project /home/budi/Workspace/cpp/exercises/29/test-first/build
        Start 1: score
    1/1 Test #1: score ............................***Failed    0.00 sec
    /home/budi/Workspace/cpp/exercises/29/test-first/score_test.cpp:19: check failed
    /home/budi/Workspace/cpp/exercises/29/test-first/score_test.cpp:21: check failed
    /home/budi/Workspace/cpp/exercises/29/test-first/score_test.cpp:22: check failed
    /home/budi/Workspace/cpp/exercises/29/test-first/score_test.cpp:23: check failed
    /home/budi/Workspace/cpp/exercises/29/test-first/score_test.cpp:24: check failed
    /home/budi/Workspace/cpp/exercises/29/test-first/score_test.cpp:25: check failed


    0% tests passed, 1 tests failed out of 1

    Total Test time (real) =   0.00 sec

    The following tests FAILED:
    	  1 - score (Failed)
    Errors while running CTest

Enam dari tujuh pemeriksaan gagal. Baris 19 adalah pemeriksaan pertama di
`main`, yang untuk `"88"`. Baris 20 tidak ada: pemeriksaan untuk `"0"`
lulus secara kebetulan, karena stub-nya mengembalikan 0 untuk semua
input. Itu wajar: test hanya bisa membuktikan bahwa ada yang salah,
tidak pernah membuktikan bahwa semuanya benar. Nomor-nomor baris itu
mengarah ke pemeriksaannya, dan masing-masing mengatakan apa yang masih
harus ditulis. Versi yang sebenarnya:

```cpp
#include "score.h"

#include <charconv>
#include <stdexcept>
#include <string>

int parse_score(std::string_view text) {
    int value = 0;
    const char* end = text.data() + text.size();
    auto [stopped, error] = std::from_chars(text.data(), end, value);
    if (error != std::errc{} || stopped != end || value < 0 || value > 100) {
        throw std::invalid_argument("not a score: " + std::string(text));
    }
    return value;
}
```

Itulah versi yang ada di `score-done.cpp`. Kembalikan versi itu, build
lagi, dan jalankan test-nya (output build-nya tidak ditampilkan):

```bash
cp score-done.cpp score.cpp
cmake --build build
ctest --test-dir build --output-on-failure
```

Output:

    Test project /home/budi/Workspace/cpp/exercises/29/test-first/build
        Start 1: score
    1/1 Test #1: score ............................   Passed    0.00 sec

    100% tests passed, 0 tests failed out of 1

    Total Test time (real) =   0.00 sec

```bash
cd ../../..
```

Urutan kerjanya: putuskan, uji, tulis, sampai semua pemeriksaan lulus.
Kalau nanti kamu mengubah `parse_score`, misalnya supaya menerima spasi di
akhir, pemeriksaan yang lama menjaga semua yang sudah berfungsi.

::: try-this
Rusak `split` dengan sengaja: ubah `end - start` menjadi `end`. Build dan
jalankan test-nya, lalu lihat pemeriksaan mana yang menemukannya. Setelah
itu kembalikan seperti semula.
:::

::: try-this
Salin lagi `score-stub.cpp` menimpa `score.cpp` di
`exercises/29/test-first/`; `score-done.cpp` menyimpan versi yang sudah
jadi. Lalu buat pemeriksaannya lulus satu per satu: pertama `"88"`, lalu
batas-batasnya, lalu yang harus ditolak. Build dan jalankan `ctest`
setelah setiap langkah.
:::

::: try-this
Di `exercises/29/hello-cmake/`, tambahkan baris yang salah ke
`greeting.cpp`, misalnya `;` yang hilang, lalu jalankan
`cmake --build build`. Pesan compiler-nya sama seperti tanpa CMake.
Setelah itu perbaiki.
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
Soal 3: test buatanmu yang menjadi jurinya. Untuk Tantangan, halaman
solusi menunjukkan salah satu jawaban yang mungkin.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](29-cmake-and-testing-solutions.html).
