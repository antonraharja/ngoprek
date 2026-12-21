# 20. Beberapa file — Solusi PR

Folder solusinya ada di `exercises/20/homework/solutions/`.

## Soal 1 — Pecah programnya

**Cara memikirkannya.** Baris pertama setiap fungsi, diakhiri titik koma,
adalah deklarasinya. Itu masuk ke header. Fungsi lengkapnya pindah ke
source file.

```cpp
#pragma once

#include <string>

std::string repeat(const std::string& text, int times);
std::string framed(const std::string& text);
```

`main.cpp` sekarang menyertakan `text.h` dan tidak lagi membutuhkan
`<string>` sendiri. Compile kedua source file-nya:

    $ cd exercises/20/homework/solutions/01-split
    $ g++ -std=c++20 -Wall -Wextra -pedantic -o split main.cpp text.cpp
    $ ./split
    +----------+
    | Split me |
    +----------+

**Kesalahan umum.**

- Lupa menulis `#include "text.h"` di `text.cpp`. File itu
  mendapat `<string>` dari sana, dan dengan include itu compiler juga bisa
  membandingkan deklarasi dengan definisinya.
- Menuliskan `text.h` di baris perintah.

## Soal 2 — Error linker

Pesannya mengatakan `undefined reference to 'circle_area(double)'`,
padahal ada `circle_area` di `area.cpp`. Bandingkan kedua baris ini
dengan teliti:

```cpp
double circle_area(double radius);   // area.h
double circle_area(int radius) {     // area.cpp
```

Tipe parameternya berbeda. Bagi C++ ini adalah dua overload yang berbeda.
Yang ada di header tidak punya definisi. Ubah parameter di `area.cpp`
menjadi `double`.

Justru karena alasan inilah pesannya menampilkan tipe parameter. Baca
juga tipenya, bukan hanya namanya.

## Soal 3 — Class dalam dua file

**Cara memikirkannya.** Di header, ganti setiap isi fungsi dengan titik
koma. Di source file, tulis setiap fungsi dengan `Playlist::` di
depannya.

```cpp
#pragma once

#include <string>
#include <vector>

class Playlist {
public:
    void add(const std::string& song);
    void next();
    std::string current() const;

private:
    std::vector<std::string> songs_;
    std::size_t position_ = 0;
};
```

```cpp
#include "playlist.h"

void Playlist::add(const std::string& song) {
    songs_.push_back(song);
}

void Playlist::next() {
    if (!songs_.empty()) {
        position_ = (position_ + 1) % songs_.size();
    }
}

std::string Playlist::current() const {
    return songs_.empty() ? "(empty)" : songs_[position_];
}
```

**Kesalahan umum.**

- `void add(...)` di source file tanpa `Playlist::`. Itu fungsi baru yang
  tidak ada hubungannya dengan class, dan fungsi itu tidak mengenal
  `songs_`.
- Lupa `const` setelah `current()` di salah satu dari kedua tempat.

## Tantangan — Library milikmu sendiri

Periksa hasilmu dengan pertanyaan-pertanyaan ini:

- Apakah header-nya diawali `#pragma once` dan menyertakan semua yang
  dipakainya?
- Bisakah seseorang memakai fungsinya setelah hanya membaca header-nya?
- Adakah sesuatu di header yang hanya dibutuhkan `input.cpp`? Pindahkan.
