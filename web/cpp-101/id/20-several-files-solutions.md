# 20. Beberapa file — Solusi PR

Folder solusinya ada di `exercises/20/homework/solutions/`.

## Soal 1 — Pecah programnya

**Cara memikirkannya.** Baris pertama setiap fungsi, diakhiri titik koma,
adalah deklarasinya. Itu masuk ke header. Fungsi lengkapnya pindah ke
source file.

Kerjakan dalam langkah-langkah kecil, dan compile setelah setiap
langkah:

1. Buat `text.h` dengan `#pragma once`, `#include <string>`, dan kedua
   deklarasinya.
2. Buat `text.cpp`. File ini menyertakan `"text.h"`, dan kedua fungsinya
   pindah ke sana tanpa diubah.
3. Di `main.cpp`, hapus kedua fungsi itu dan sertakan `"text.h"`.
4. Compile dengan kedua source file di baris perintah.

```cpp
#pragma once

#include <string>

std::string repeat(const std::string& text, int times);
std::string framed(const std::string& text);
```

```cpp
#include "text.h"

std::string repeat(const std::string& text, int times) {
    std::string result;
    for (int i = 0; i < times; ++i) {
        result += text;
    }
    return result;
}

std::string framed(const std::string& text) {
    std::string line = "+" + repeat("-", static_cast<int>(text.size()) + 2) + "+\n";
    return line + "| " + text + " |\n" + line;
}
```

`framed` memanggil `repeat`. Keduanya ada di `text.cpp`, tetapi
pemanggilan itu tetap berjalan seandainya `repeat` ada di file ketiga,
karena `text.h` mendeklarasikannya.

`main.cpp` sekarang menyertakan `text.h` dan tidak lagi membutuhkan
`<string>` sendiri. Compile kedua source file-nya:

```bash
cd exercises/20/homework/solutions/01-split
g++ -std=c++20 -Wall -Wextra -pedantic -o split main.cpp text.cpp
./split
```

Output:

    +----------+
    | Split me |
    +----------+

Header-nya menyertakan `<string>` karena deklarasinya memakai
`std::string`. Sebuah header harus bisa di-compile sendiri, apa pun yang
di-include sebelumnya. Kalau `text.h` bergantung pada `main.cpp` yang
menyertakan `<string>` lebih dulu, header itu akan rusak begitu ada yang
menyertakannya dengan urutan lain.

**Kesalahan umum.**

- Lupa menulis `#include "text.h"` di `text.cpp`. File itu
  mendapat `<string>` dari sana, dan dengan include itu compiler
  menangkap sebagian ketidakcocokan antara deklarasi dan definisi,
  misalnya tipe kembalian yang berbeda. Soal 2 menunjukkan
  ketidakcocokan yang tidak tertangkap.
- Menuliskan `text.h` di baris perintah. g++ 15 menerimanya tanpa pesan,
  tetapi itu tidak perlu: header-nya sudah menjadi bagian dari setiap
  file `.cpp` yang menyertakannya. Sebutkan file `.cpp` saja.
- Lupa menuliskan `text.cpp` di baris perintah. Setiap file berhasil
  di-compile, dan linker melaporkan `undefined reference` untuk
  `framed`.
- Membiarkan fungsi-fungsi lama tetap di `main.cpp`. Akibatnya
  `main.cpp` dan `text.cpp` sama-sama mendefinisikannya, dan linker
  melaporkan `multiple definition`.

## Soal 2 — Error linker

**Cara memikirkannya.** Error linker tidak punya nomor baris, jadi
cari tahu dulu apa yang dicari linker, lalu cari sendiri.

Ini yang dicetak oleh build-nya:

```bash
cd ../../02-linker-error
g++ -std=c++20 -Wall -Wextra -pedantic -o linker main.cpp area.cpp
```

Output:

    /usr/bin/x86_64-linux-gnu-ld.bfd: /tmp/cccN6WB7.o: in function `main':
    main.cpp:(.text+0x15): undefined reference to `circle_area(double)'
    collect2: error: ld returned 1 exit status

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

Mengapa `area.cpp` bisa di-compile tanpa keluhan? File itu menyertakan
`area.h`, jadi compiler melihat kedua baris itu. Tetapi dua fungsi
dengan nama sama dan parameter berbeda itu diperbolehkan: keduanya
overload, seperti di Bab 12. Compiler tidak punya alasan untuk mengira
bahwa yang satu dimaksudkan sebagai yang lain. Hanya linker, yang
melihat semua file, yang menyadari bahwa salah satunya hilang.

**Kesalahan umum.**

- Mengubah header menjadi `int radius` alih-alih memperbaiki source
  file-nya. Programnya bisa di-link, tetapi `circle_area(2.5)` lalu
  menghitung dengan 2.
- Hanya membaca nama fungsi di pesannya, lalu mencari file yang hilang.
  File-nya ada. Tipe parameternya itulah petunjuknya.

### Melihat isi object file

*Detail; bagian ini boleh kamu lewati pada bacaan pertama.*

Kamu bisa menanyakan kepada setiap object file apa yang dimilikinya dan
apa yang dibutuhkannya. Jalankan perintah ini sebelum kamu memperbaiki
`area.cpp`. `nm` mendaftar nama-nama di dalam object file,
dan `-C` menampilkannya sebagai nama C++:

```bash
g++ -std=c++20 -c area.cpp main.cpp
nm -C area.o
```

Output:

    0000000000000000 T circle_area(int)

```bash
nm -C main.o | grep circle
```

Output:

                     U circle_area(double)

`T` berarti "didefinisikan di sini": `area.o` punya `circle_area(int)`.
`U` berarti "dibutuhkan, tetapi tidak ada di sini": `main.o` butuh
`circle_area(double)`. Kedua nama itu tidak cocok, jadi linker tidak
bisa menghubungkannya. Angka di depan `T` adalah posisi di dalam object
file; di sini tidak penting.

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

Header-nya tetap menyertakan `<string>` dan `<vector>`, karena member
private memakainya, meskipun badan fungsinya sudah dipindahkan.
`playlist.cpp` tidak butuh apa pun yang baru: ia mendapat keduanya
lewat `playlist.h`.

`main.cpp` sama sekali tidak berubah, kecuali `#include`-nya. Itulah
gunanya header: kode yang memakai class hanya bergantung pada apa yang
dideklarasikan di sana.

**Kesalahan umum.**

- `void add(...)` di source file tanpa `Playlist::`. Itu fungsi baru yang
  tidak ada hubungannya dengan class, dan fungsi itu tidak mengenal
  `songs_`.
- Lupa `const` setelah `current()` di salah satu dari kedua tempat.

Kedua kesalahan itu menghasilkan error yang layak dibaca sekali. Berikut
yang pertama, dengan `current` ditulis tanpa `Playlist::`:

```cpp
std::string current() const {
    return songs_.empty() ? "(empty)" : songs_[position_];
}
```

```bash
cd ../solutions/03-playlist
g++ -std=c++20 -Wall -Wextra -pedantic -c playlist.cpp
```

Output:

    playlist.cpp:13:23: error: non-member function ‘std::string current()’ cannot have cv-qualifier
       13 | std::string current() const {
          |                       ^~~~~
    playlist.cpp: In function ‘std::string current()’:
    playlist.cpp:14:12: error: ‘songs_’ was not declared in this scope
       14 |     return songs_.empty() ? "(empty)" : songs_[position_];
          |            ^~~~~~
    playlist.cpp:14:48: error: ‘position_’ was not declared in this scope
       14 |     return songs_.empty() ? "(empty)" : songs_[position_];
          |                                                ^~~~~~~~~

Compiler melihat fungsi biasa bernama `current`. Fungsi biasa tidak bisa
`const`, karena tidak ada object yang harus dijaga agar tidak berubah,
jadi error pertama adalah tentang `const` itu ("cv-qualifier" adalah
istilah compiler untuk `const`). Lalu compiler tidak mengenal `songs_`
dan `position_`, karena di luar class nama-nama itu tidak ada.

Dan yang kedua, dengan `Playlist::` tetapi tanpa `const`:

```cpp
std::string Playlist::current() {
```

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -c playlist.cpp
```

Output:

    playlist.cpp:13:13: error: no declaration matches ‘std::string Playlist::current()’
       13 | std::string Playlist::current() {
          |             ^~~~~~~~
    In file included from playlist.cpp:1:
    playlist.h:10:17: note: candidate is: ‘std::string Playlist::current() const’
       10 |     std::string current() const;
          |                 ^~~~~~~
    playlist.h:6:7: note: ‘class Playlist’ defined here
        6 | class Playlist {
          |       ^~~~~~~~

"No declaration matches" artinya class itu tidak punya fungsi dengan
bentuk persis seperti ini. `note:` menunjukkan fungsi yang memang
dimilikinya, dengan `const`. Bagi compiler, `current()` dan
`current() const` adalah dua fungsi yang berbeda, jadi `const`-nya harus
sama di kedua file.

Kedua error itu berasal dari mengubah file solusi `playlist.cpp`.
Kembalikan perubahannya setelah itu, supaya solusinya bisa di-compile
lagi.

## Tantangan — Library milikmu sendiri

Periksa hasilmu dengan pertanyaan-pertanyaan ini:

- Apakah header-nya diawali `#pragma once` dan menyertakan semua yang
  dipakainya?
- Bisakah seseorang memakai fungsinya setelah hanya membaca header-nya?
- Adakah sesuatu di header yang hanya dibutuhkan `input.cpp`? Pindahkan.

Beberapa pemeriksaan lagi yang menangkap masalah umum:

- Sertakan `input.h` sebagai `#include` pertama di `input.cpp`. Kalau
  header-nya lupa menyertakan sesuatu yang dibutuhkannya, di sinilah ia
  gagal, selagi kamu masih ingat apa yang dibutuhkan header itu.
- Tulis komentar pendek di atas setiap deklarasi: apa yang dilakukan
  fungsinya, dan apa yang dikembalikannya kalau input-nya tidak valid.
  Header adalah satu-satunya bagian yang dibaca kebanyakan pemakai.
- Compile program kedua yang kecil, yang hanya memakai satu fungsi dari
  library itu. Kalau program itu butuh sesuatu selain `input.h` dan
  `input.cpp`, library-nya belum lengkap dengan sendirinya.
