# 20. Beberapa file

Program terus bertambah besar. Dalam satu file berisi 2000 baris, tidak
ada yang bisa ditemukan, dan setiap perubahan kecil meng-compile semuanya
lagi. Bab ini memecah sebuah program.

## Header dan source file

- Sebuah **header**, `.h`, berisi **deklarasi**: apa yang ada dan
  bagaimana memanggilnya.
- Sebuah **source file**, `.cpp`, berisi **definisi**: apa yang
  dilakukannya.

Contohnya ada di `exercises/20/temperature/`. Pertama header-nya,
`temperature.h`:

```cpp
namespace temperature {

double to_fahrenheit(double celsius);
double to_celsius(double fahrenheit);

}  // namespace temperature
```

Lalu `temperature.cpp`:

```cpp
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

Sebutkan semua file `.cpp` saat kamu meng-compile, dan jangan pernah
header-nya:

    $ cd exercises/20/temperature
    $ g++ -std=c++20 -Wall -Wextra -pedantic -o temperature main.cpp temperature.cpp
    $ ./temperature
    212
    10

## Yang terjadi saat kamu meng-compile

Sebuah `#include` menyalin teks header ke dalam file. Setelah itu g++
mengerjakan dua tugas terpisah:

1. **Compile.** Setiap file `.cpp` diterjemahkan sendiri-sendiri. Saat
   menerjemahkan `main.cpp`, compiler hanya tahu deklarasinya, dan itu
   cukup untuk memeriksa pemanggilannya.
2. **Link.** Potongan-potongannya digabung menjadi satu program. Sekarang
   setiap fungsi yang dipanggil harus benar-benar ada, satu kali.

Kalau ada definisi yang hilang, langkah compile berhasil dan **linker**
yang mengeluh. Di sini `temperature.cpp` tidak disertakan:

    $ g++ -std=c++20 -Wall -Wextra -pedantic -o temperature main.cpp
    ...
    main.cpp:(.text+0x15): undefined reference to `temperature::to_fahrenheit(double)'
    ...

Output aslinya lebih panjang. Cari `undefined reference`. Artinya,
sesuatu sudah dideklarasikan dan dipakai, tetapi definisinya tidak
ditemukan. Penyebab yang biasa adalah file `.cpp` yang terlupa, atau
definisi yang parameternya berbeda dari deklarasinya.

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

## Namespace

`namespace temperature { ... }` memasukkan nama-nama di dalamnya ke dalam
satu kelompok. Dari luar kamu menulis `temperature::to_celsius`, sama
seperti `std::sort`. Dengan begitu dua library bisa sama-sama punya
fungsi `to_celsius` tanpa bentrok. Program kecil tidak membutuhkannya.

## Memecah sebuah class

Class-nya masuk ke header, dan isi fungsi yang lebih panjang masuk ke
source file. Dari `exercises/20/counter/`:

```cpp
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

Pembaca yang ingin memakai class ini hanya butuh header-nya. Anggap saja
header itu lembar petunjuk pemakaiannya.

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
