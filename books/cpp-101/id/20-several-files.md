# 20. Beberapa file

Program terus bertambah besar. Dalam satu file berisi 2000 baris, tidak
ada yang bisa ditemukan, dan setiap perubahan kecil meng-compile semuanya
lagi. Bab ini memecah sebuah program.

Memecah program membantu dalam tiga hal:

- **Menemukan sesuatu.** File `inventory.cpp` berisi kode inventaris.
  Kamu tidak perlu menggulir melewati menu untuk menemukannya.
- **Meng-compile lebih sedikit.** Setiap source file di-compile
  sendiri-sendiri. Setelah ada perubahan di satu file, hanya file itu
  yang perlu di-compile lagi. Di proyek besar, bedanya adalah antara
  hitungan detik dan menit.
- **Memakai kode lagi.** Sepasang file berisi beberapa fungsi yang
  berguna bisa disalin ke program berikutnya, dan header-nya memberi
  tahu pembaca berikutnya apa saja yang ditawarkan.

Bab ini punya tiga gagasan yang kamu perlukan untuk sisa buku:

1. Deklarasi masuk ke header, definisi ke source file.
2. Setiap source file di-compile sendiri-sendiri, lalu file-file itu
   di-link. Karena itu, definisi yang hilang atau ganda menjadi error
   dari linker.
3. Header mengikuti beberapa aturan, dimulai dengan `#pragma once`.

Satu bagian hanya menambah detail: bagian
"Melihat teks yang disalin". Bagian itu diberi tanda; lewati saja pada
bacaan pertama kalau bab ini terasa berat. PR-nya tidak memerlukannya.

## Header dan source file

- Sebuah **header**, `.h`, berisi **deklarasi**: apa yang ada dan
  bagaimana memanggilnya.
- Sebuah **source file**, `.cpp`, berisi **definisi**: apa yang
  dilakukannya.

**Deklarasi** adalah baris pertama sebuah fungsi, diakhiri titik koma:
namanya, parameternya, dan tipe kembaliannya. Hanya itu yang dibutuhkan
compiler untuk memeriksa sebuah pemanggilan. **Definisi** menambahkan
badan fungsinya. Kamu sudah menemui bedanya di Bab 12, saat sebuah
fungsi dideklarasikan sebelum `main` dan didefinisikan setelahnya.

Contohnya ada di `exercises/20/temperature/`. Pertama header-nya,
`temperature.h`:

```cpp
// Declarations: what the functions are called and what they need.
#pragma once

namespace temperature {

double to_fahrenheit(double celsius);
double to_celsius(double fahrenheit);

}  // namespace temperature
```

`#pragma once` mencegah header disalin dua kali ke file yang sama;
"Mengapa #pragma once" di bawah menunjukkan apa yang salah tanpanya.
`namespace temperature { ... }` menaruh kedua fungsi di bawah nama
`temperature`, jadi pemanggilannya ditulis `temperature::to_fahrenheit`,
seperti fungsi library yang ditulis `std::...`. Bagian "Namespace" di
bawah menjelaskannya.

Lalu `temperature.cpp`:

```cpp
// Definitions: what the functions do.
#include "temperature.h"

namespace temperature {

double to_fahrenheit(double celsius) {
    return celsius * 9 / 5 + 32;
}

double to_celsius(double fahrenheit) {
    return (fahrenheit - 32) * 5 / 9;
}

}  // namespace temperature
```

Dan `main.cpp`, yang memakainya:

```cpp
#include "temperature.h"

#include <iostream>

int main() {
    std::cout << temperature::to_fahrenheit(100) << "\n";
    std::cout << temperature::to_celsius(50) << "\n";
    return 0;
}
```

`#include "temperature.h"` dengan tanda kutip mencari file buatanmu
sendiri, di sebelah file yang menyertakannya. `<iostream>` dengan kurung
sudut adalah untuk library.

`temperature.cpp` juga menyertakan header-nya sendiri. Dengan begitu
compiler melihat setiap deklarasi sebelum definisinya, dan sebagian
ketidakcocokan langsung ketahuan di file ini. Definisi dengan parameter
yang sama tetapi tipe kembalian berbeda, misalnya `int
to_fahrenheit(double celsius)`, menjadi error di sini: `ambiguating new
declaration`. Definisi dengan tipe parameter berbeda tidak: compiler
menganggapnya sebagai overload (Bab 12), dan baru linker yang menyadari
bahwa fungsi yang dideklarasikan tidak pernah didefinisikan. Soal 2 di PR
menunjukkan kasus itu.

Sebutkan semua file `.cpp` saat kamu meng-compile, dan jangan pernah
header-nya:

```bash
cd exercises/20/temperature
g++ -std=c++20 -Wall -Wextra -pedantic -o temperature main.cpp temperature.cpp
./temperature
```

Output:

    212
    10

Header tidak di-compile sendiri. Header hanya pernah dibaca sebagai
bagian dari file `.cpp` yang menyertakannya.

::: warn
Tombol play dari extension VS Code (Bab 2) hanya meng-compile file yang
sedang terbuka. Untuk program yang terdiri dari beberapa file, hasilnya
`undefined reference`: `main.cpp` di-compile, `temperature.cpp` tidak.
Compile di terminal, dan sebutkan setiap file `.cpp`.

Jangan mengakalinya dengan `#include "temperature.cpp"` di `main.cpp`.
Cara itu bisa di-build selama tidak ada file lain yang meng-include
`temperature.cpp` dan file itu tidak pernah di-compile sendiri. Begitu
itu terjadi, fungsi-fungsinya ada dua kali, dan linker melaporkan
`multiple definition`, seperti yang ditunjukkan di "Mengapa tidak ada
badan fungsi di header" di bawah. Include header, jangan pernah file
`.cpp`.
:::

## Yang terjadi saat kamu meng-compile

Sebuah `#include` menyalin teks header ke dalam file. Setelah itu g++
mengerjakan dua tugas terpisah:

1. **Compile.** Setiap file `.cpp` diterjemahkan sendiri-sendiri. Saat
   menerjemahkan `main.cpp`, compiler hanya tahu deklarasinya, dan itu
   cukup untuk memeriksa pemanggilannya.
2. **Link.** Potongan-potongannya digabung menjadi satu program. Sekarang
   setiap fungsi yang dipanggil harus benar-benar ada, satu kali.

### Melihat teks yang disalin

*Detail; bagian ini boleh kamu lewati pada bacaan pertama.*

Kamu bisa melihat proses penyalinan itu. `g++ -E` berhenti setelah
mengolah baris-baris `#` dan mencetak apa yang akan dibaca oleh compiler
yang sebenarnya. Untuk `temperature.cpp`, dengan baris yang diawali `#`
disaring keluar oleh `grep -v '^#'` (g++ menambahkan baris seperti itu
untuk mencatat asal setiap bagian), dan setiap deretan baris kosong
diringkas menjadi satu oleh `cat -s`:

```bash
g++ -std=c++20 -E temperature.cpp | grep -v '^#' | cat -s
```

Output:

    namespace temperature {

    double to_fahrenheit(double celsius);
    double to_celsius(double fahrenheit);

    }

    namespace temperature {

    double to_fahrenheit(double celsius) {
        return celsius * 9 / 5 + 32;
    }

    double to_celsius(double fahrenheit) {
        return (fahrenheit - 32) * 5 / 9;
    }

    }

Blok pertama adalah teks dari `temperature.h`, yang ditempelkan di
tempat baris `#include`. Komentarnya hilang, begitu juga
`#pragma once`, yang merupakan instruksi untuk langkah ini. Output-nya
diawali tiga baris kosong, yang tidak ditampilkan di atas. Untuk file
yang menyertakan `<iostream>`, perintah yang sama mencetak puluhan ribu
baris, dan itulah sebabnya meng-compile program kecil pun butuh sedikit
waktu.

### Satu langkah demi satu langkah

Kedua tugas itu juga bisa dijalankan satu per satu. `-c` berarti "hanya
compile, jangan link". Opsi ini menulis sebuah **object file**, `.o`,
berisi kode mesin dari satu source file:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -c main.cpp
g++ -std=c++20 -Wall -Wextra -pedantic -c temperature.cpp
ls
```

Output:

    main.cpp
    main.o
    temperature
    temperature.cpp
    temperature.h
    temperature.o

```bash
g++ -o temperature main.o temperature.o
./temperature
```

Output:

    212
    10

`main.o` berisi kode `main` dan sebuah catatan yang berbunyi "aku butuh
`temperature::to_fahrenheit(double)` dan `temperature::to_celsius(double)`
dari suatu tempat". `temperature.o` berisi kedua fungsi itu. Baris `g++`
terakhir adalah link: ia menggabungkan kedua object file dan
menghubungkan setiap pemanggilan dengan fungsinya.

Kalau kamu meng-compile semua file dalam satu perintah, g++ mengerjakan
langkah yang sama, dengan object file sementara yang dihapus setelahnya.
Alat build, seperti CMake di Bab 29, menyimpan object file-nya. Kalau
kamu hanya mengubah `main.cpp`, alat itu hanya meng-compile ulang
`main.cpp` lalu me-link `main.o` yang baru dengan `temperature.o` yang
lama.

Kalau ada definisi yang hilang, langkah compile berhasil dan **linker**
yang mengeluh. Di sini `temperature.o` tidak diikutkan saat link:

```bash
g++ -o temperature main.o
```

Output:

    /usr/bin/x86_64-linux-gnu-ld.bfd: main.o: in function `main':
    main.cpp:(.text+0x15): undefined reference to `temperature::to_fahrenheit(double)'
    /usr/bin/x86_64-linux-gnu-ld.bfd: main.cpp:(.text+0x54): undefined reference to `temperature::to_celsius(double)'
    collect2: error: ld returned 1 exit status

Baca baris demi baris:

- Kata pertama adalah linker, program yang mengerjakan langkah link.
  Namanya bergantung pada sistem; di komputermu mungkin `/usr/bin/ld`.
- `main.o: in function 'main'` menyatakan di mana fungsi yang hilang
  itu dibutuhkan: di `main`, di object file dari `main.cpp`.
- `undefined reference to 'temperature::to_fahrenheit(double)'`
  menyebutkan apa yang hilang, lengkap dengan namespace dan tipe
  parameternya.
- `main.cpp:(.text+0x15)` adalah posisi di dalam kode mesin `main.cpp`,
  bukan nomor baris. Linker bekerja dengan object file dan tidak lagi
  tahu baris-baris source-nya.
- `collect2: error: ld returned 1 exit status` hanya menyatakan bahwa
  link-nya gagal. Alasannya ada di baris-baris di atasnya.

`undefined reference` artinya sesuatu sudah dideklarasikan dan dipakai,
tetapi definisinya tidak ditemukan. Penyebab yang biasa adalah file
`.cpp` yang terlupa, atau definisi yang parameternya berbeda dari
deklarasinya.

Kedua jenis error itu mudah dibedakan:

| Error dari | Bentuknya | Artinya |
|---|---|---|
| compiler | `main.cpp:7:5: error: ...` | ada yang salah di satu file; ada nomor barisnya |
| linker | `undefined reference`, `multiple definition` | file-file itu tidak cocok satu sama lain; tidak ada nomor baris |

## Aturan untuk header

- Awali setiap header dengan `#pragma once`. Ini mencegah header yang
  sama disalin dua kali ke dalam satu file.
- Sertakan apa yang dibutuhkan header itu sendiri. Kalau header memakai
  `std::string`, header itu menyertakan `<string>`.
- Jangan pernah menulis `using namespace std;` di header. Itu akan
  memengaruhi setiap file yang menyertakannya.
- Jangan mendefinisikan fungsi biasa di header. Dua source file akan
  sama-sama berisi fungsi itu, dan linker melaporkan
  `multiple definition`.

Setiap aturan berasal dari masalah nyata. Dua bagian berikut
menunjukkan aturan pertama dan terakhir.

### Mengapa #pragma once

Sebuah header sering ter-include dua kali tanpa disengaja. Di
`exercises/20/no-guard/`, `line.h` menyertakan `point.h`, karena garis
terdiri dari titik. `main.cpp` memakai keduanya, jadi ia menyertakan
keduanya:

```cpp
#include "point.h"

struct Line {
    Point start;
    Point end;
};
```

```cpp
#include "line.h"
#include "point.h"
```

`point.h` tidak punya `#pragma once`. Setelah penyalinan, `main.cpp`
berisi `struct Point` dua kali:

```bash
cd ../no-guard
g++ -std=c++20 -Wall -Wextra -pedantic -o no-guard main.cpp
```

Output:

    In file included from main.cpp:8:
    point.h:4:8: error: redefinition of ‘struct Point’
        4 | struct Point {
          |        ^~~~~
    In file included from line.h:1,
                     from main.cpp:7:
    point.h:4:8: note: previous definition of ‘struct Point’
        4 | struct Point {
          |        ^~~~~

Note-nya menunjukkan jalur salinan pertama: dari `point.h`, yang
di-include oleh `line.h`, yang di-include oleh `main.cpp` di baris 7.
Sebuah tipe hanya boleh didefinisikan sekali di setiap source file.
Tambahkan `#pragma once` sebagai baris pertama `point.h`, dan `#include`
yang kedua akan dilewati.

Kode lama, dan kode yang harus berjalan dengan semua compiler, memakai
**include guard** sebagai ganti `#pragma once`:

```cpp
#ifndef POINT_H
#define POINT_H

struct Point {
    int x = 0;
    int y = 0;
};

#endif
```

Pertama kali, `POINT_H` belum didefinisikan, jadi teksnya dipakai dan
`POINT_H` didefinisikan. Kedua kalinya, semua yang ada di antara
`#ifndef` dan `#endif` dilewati. Hasilnya sama. Kamu akan melihat kedua
bentuk itu; buku ini memakai `#pragma once`, yang didukung semua
compiler yang umum.

### Mengapa tidak ada badan fungsi di header

Di `exercises/20/multiple-definition/`, fungsi `twice` didefinisikan di
sebuah header, dan dua source file menyertakannya:

```cpp
#pragma once

int twice(int x) {
    return 2 * x;
}
```

```bash
cd ../multiple-definition
g++ -std=c++20 -Wall -Wextra -pedantic -o multiple main.cpp report.cpp
```

Output:

    /usr/bin/x86_64-linux-gnu-ld.bfd: /tmp/ccpI0CB7.o: in function `twice(int)':
    report.cpp:(.text+0x0): multiple definition of `twice(int)'; /tmp/cciZ4WMj.o:main.cpp:(.text+0x0): first defined here
    collect2: error: ld returned 1 exit status

Setiap source file berhasil di-compile. `#pragma once` tidak membantu di
sini, karena ia bekerja di dalam satu source file, sedangkan ini dua.
Jadi object file dari `main.cpp` berisi `twice`, dan object file dari
`report.cpp` juga. Linker menemukan dua fungsi dengan nama yang sama dan
tidak tahu mana yang harus dipakai. Nama-nama seperti `/tmp/cc...o`
adalah object file sementara dari build satu perintah tadi.

Ada dua cara memperbaikinya:

- Pindahkan badan fungsinya ke source file, `helpers.cpp`, dan simpan
  hanya deklarasinya di header. Ini cara yang biasa.
- Tandai fungsinya `inline`: `inline int twice(int x) { ... }`. Itu
  memberi tahu linker bahwa salinan yang identik diperbolehkan dan ia
  boleh menyimpan satu saja. Pakai untuk fungsi yang sangat pendek.

Member function yang ditulis di dalam badan class otomatis `inline`.
Itulah sebabnya class di header boleh berisi badan fungsi yang pendek,
seperti di bagian berikutnya.

Apa yang boleh masuk ke header, dan apa yang tidak:

| Di header | Boleh |
|---|---|
| deklarasi fungsi | ya |
| definisi `struct` dan `class` | ya, dengan `#pragma once` |
| member function pendek di dalam class | ya, karena `inline` |
| konstanta `constexpr` | ya |
| `#include` untuk apa yang dipakai header itu | ya |
| badan fungsi biasa | tidak, kecuali ditandai `inline` |
| `using namespace ...;` | tidak |

## Namespace

`namespace temperature { ... }` memasukkan nama-nama di dalamnya ke dalam
satu kelompok. Dari luar kamu menulis `temperature::to_celsius`, sama
seperti `std::sort`. Dengan begitu dua library bisa sama-sama punya
fungsi `to_celsius` tanpa bentrok. Program kecil tidak membutuhkannya.

Dari `exercises/20/01-namespaces.cpp`:

```cpp
namespace metric {

double speed_limit() {
    return 100;  // km/h
}

}  // namespace metric

namespace imperial {

double speed_limit() {
    return 62;  // mph
}

}  // namespace imperial

namespace game::physics {

double gravity() {
    return 9.81;
}

}  // namespace game::physics

int main() {
    std::cout << metric::speed_limit() << " km/h\n";
    std::cout << imperial::speed_limit() << " mph\n";

    using game::physics::gravity;
    std::cout << gravity() << " m/s2\n";
```

    100 km/h
    62 mph
    9.81 m/s2

- `metric::speed_limit` dan `imperial::speed_limit` punya nama yang sama
  tetapi berada di namespace yang berbeda, jadi tidak bentrok.
- `game::physics` adalah namespace di dalam namespace. Menulisnya
  sebagai `namespace game::physics { ... }` adalah bentuk pendeknya.
- `using game::physics::gravity;` membawa satu nama ke scope saat ini,
  jadi kodenya bisa menulis `gravity()`. Di dalam fungsi atau file
  `.cpp`, itu tidak masalah. Ia terbatas pada satu nama, dan kamu bisa
  melihat dari mana nama itu berasal.

Komentar setelah kurung kurawal penutup, `// namespace metric`, hanya
untuk pembaca. Sebuah namespace bisa sepanjang ratusan baris, dan kurung
kurawalnya sendiri tidak menyatakan apa yang ditutupnya.

Namespace juga bagian dari nama lengkap sebuah fungsi. Itulah sebabnya
pesan linker di atas menyebut `temperature::to_fahrenheit(double)`.
Kalau header menaruh fungsi di dalam namespace dan source file-nya lupa
namespace itu, keduanya mendeklarasikan dua fungsi yang berbeda, dan
linker melaporkan `undefined reference`.

## Memecah sebuah class

Class-nya masuk ke header, dan isi fungsi yang lebih panjang masuk ke
source file. Dari `exercises/20/counter/`:

```cpp
#pragma once

#include <map>
#include <string>

class WordCounter {
public:
    void add(const std::string& word);
    int count(const std::string& word) const;
    bool empty() const { return counts_.empty(); }

private:
    std::map<std::string, int> counts_;
};
```

```cpp
#include "counter.h"

void WordCounter::add(const std::string& word) {
    ++counts_[word];
}

int WordCounter::count(const std::string& word) const {
    return counts_.contains(word) ? counts_.at(word) : 0;
}
```

`WordCounter::add` berarti "fungsi `add` milik `WordCounter`". `const`
harus ditulis ulang. Fungsi pendek, seperti `empty`, boleh tetap di dalam
class.

Tanpa `WordCounter::` di depannya, `count` di `counter.cpp` akan menjadi
fungsi baru yang terpisah, di luar class. Compiler melaporkan dua error.
Yang pertama tentang `const` setelah parameternya, yang hanya boleh
dimiliki member function ("cv-qualifier" adalah sebutan compiler untuk
`const`). Yang kedua mengatakan bahwa fungsi itu tidak mengenal
`counts_`:

    counter.cpp:7:36: error: non-member function ‘int count(const std::string&)’ cannot have cv-qualifier
        7 | int count(const std::string& word) const {
          |                                    ^~~~~
    counter.cpp: In function ‘int count(const std::string&)’:
    counter.cpp:8:12: error: ‘counts_’ was not declared in this scope; did you mean ‘count’?
        8 |     return counts_.contains(word) ? counts_.at(word) : 0;
          |            ^~~~~~~
          |            count

Halaman solusi bab ini menjelaskan dua error yang sama untuk PR.

Member private tetap di header. Itu mungkin terlihat aneh, karena
pemakai class toh tidak bisa menyentuhnya. Alasannya, compiler harus
tahu ukuran sebuah `WordCounter` di mana pun object itu dibuat, dan
ukurannya bergantung pada member-nya.

Pembaca yang ingin memakai class ini hanya butuh header-nya. Anggap saja
header itu lembar petunjuk pemakaiannya. `main.cpp` menyertakannya dan
memakai class itu seperti class lainnya:

```cpp
#include "counter.h"

#include <iostream>

int main() {
    WordCounter counter;
    counter.add("cat");
    counter.add("dog");
    counter.add("cat");
    std::cout << counter.count("cat") << " " << counter.count("bird") << "\n";
    return 0;
}
```

```bash
cd ../counter
g++ -std=c++20 -Wall -Wextra -pedantic -o counter main.cpp counter.cpp
./counter
```

Output:

    2 0

::: note
C++20 juga punya **modules**, yang dimaksudkan untuk menggantikan header
seiring waktu. Dukungannya di compiler dan alat build masih belum merata,
dan hampir semua kode yang ada memakai header, jadi buku ini juga
begitu.
:::

::: try-this
Di `exercises/20/temperature/`, tambahkan fungsi `to_kelvin(celsius)`.
Pertama, tambahkan hanya deklarasi dan sebuah pemanggilan, lalu lihat
error-nya. Setelah itu tambahkan definisinya.
:::

::: try-this
Di `exercises/20/no-guard/`, tambahkan `#pragma once` ke `point.h` lalu
compile lagi. Kemudian, di `exercises/20/multiple-definition/`, perbaiki
build-nya dengan dua cara: sekali dengan `inline`, sekali dengan
`helpers.cpp` yang baru. Jangan lupa menambahkan `helpers.cpp` ke
perintah compile.
:::

## PR

Setiap soal punya folder sendiri. Masuk ke folder itu sebelum kamu
meng-compile.

::: homework
### Soal 1 — Pecah programnya

Di `exercises/20/homework/01-split/`, semuanya ada di `main.cpp`.
Pindahkan kedua fungsinya ke `text.cpp`, dengan deklarasinya di `text.h`.

### Soal 2 — Error linker

Program di `exercises/20/homework/02-linker-error/` bisa di-compile
tetapi tidak bisa di-link. Baca pesannya, temukan penyebabnya, dan
perbaiki.

### Soal 3 — Class dalam dua file

Pecah class `Playlist` di `exercises/20/homework/03-playlist/` menjadi
`playlist.h` dan `playlist.cpp`.

### Tantangan — Library milikmu sendiri

Pilih fungsi yang pernah kamu tulis di bab-bab sebelumnya dan kamu pakai
lagi, seperti `read_number` dari Bab 12. Taruh di `input.h` dan
`input.cpp`, lalu gunakan di program baru. Tidak ada file solusi untuk
yang satu ini.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](20-several-files-solutions.html).
