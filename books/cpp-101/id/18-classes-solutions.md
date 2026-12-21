# 18. Class — Solusi PR

File solusinya ada di `exercises/18/homework/solutions/`.

## Soal 1 — Penghitung

**Cara memikirkannya.** Satu angka private dan tiga fungsi kecil. Hanya
`value` yang tidak mengubah apa pun, jadi hanya `value` yang `const`.

Tulis bagian public lebih dulu, sebagai daftar hal yang boleh dilakukan
pemakainya: menghitung satu lagi, mulai lagi dari 0, dan melihat
angkanya. Lalu tanyakan apa yang harus diingat class itu untuk
melakukannya. Satu `int` sudah cukup. Ia private, jadi ketiga fungsi
itulah satu-satunya jalan masuk.

```cpp
class Counter {
public:
    void increment() { ++value_; }
    void reset() { value_ = 0; }
    int value() const { return value_; }

private:
    int value_ = 0;
};
```

```cpp
Counter visitors;
visitors.increment();
visitors.increment();
std::cout << visitors.value() << "\n";
visitors.reset();
std::cout << visitors.value() << "\n";
```

    2
    0

Tidak ada constructor. `value_` punya nilai default 0, dan compiler
menuliskan constructor tanpa argumen, jadi `Counter visitors;` berjalan.

Invariant-nya di sini adalah "nilainya hanya naik satu, atau kembali ke
0". Nilainya tidak bisa negatif dan tidak bisa melompat. Kode yang
memakai `Counter` bisa mengandalkan hal itu tanpa membaca class-nya.

**Kesalahan umum.**

- Menambahkan `set_value`. Kalau begitu, class-nya tidak melindungi apa
  pun.
- Lupa memberi `const` pada `value`. Semuanya tetap berjalan di file
  ini, tetapi fungsi yang menerima `const Counter&` tidak bisa membaca
  nilainya. Bab ini menunjukkan error-nya, dari
  `exercises/18/05-const-error.cpp`.
- Mengembalikan `int&` dari `value`. Reference ke member private
  membuat pemanggil bisa menulis `visitors.value() = 1000;`, dan
  member-nya tidak lagi terlindungi. Kembalikan salinan angkanya.

## Soal 2 — Termostat

**Cara memikirkannya.** Invariant-nya adalah "antara 10 dan 30". Nilai
default 20 memenuhinya, jadi satu-satunya fungsi yang mengubah nilainya
juga harus memenuhinya. `std::clamp(x, low, high)` dari `<algorithm>`
melakukan persis hal ini.

```cpp
class Thermostat {
public:
    void set(double temperature) {
        temperature_ = std::clamp(temperature, lowest, highest);
    }
    double temperature() const { return temperature_; }

private:
    static constexpr double lowest = 10;
    static constexpr double highest = 30;
    double temperature_ = 20;
};
```

```cpp
Thermostat room;
room.set(24.5);
std::cout << room.temperature() << "\n";
room.set(500);
std::cout << room.temperature() << "\n";
```

    24.5
    30

`std::clamp` mengembalikan nilai itu sendiri kalau ada di dalam rentang,
dan batas terdekat kalau tidak:

| `temperature` | `std::clamp(temperature, lowest, highest)` |
|---|---|
| 24.5 | 24.5 |
| 500 | 30 |
| −3 | 10 |
| 10 | 10 |

Member `static constexpr` adalah konstanta milik class, bukan milik
setiap object. Konstanta ini private, karena batas-batasnya adalah
detail termostat ini. Kode di luar hanya butuh `set` dan `temperature`.

Batasnya bertipe `double`, sama seperti suhunya, dan itu penting.
`std::clamp` meminta ketiga argumennya bertipe sama. Kalau angkanya
ditulis langsung, pemanggilannya tidak bisa di-compile. Dari
`exercises/18/10-clamp-types.cpp`:

```cpp
double temperature = 500;
std::cout << std::clamp(temperature, 10, 30) << "\n";
```

    exercises/18/10-clamp-types.cpp: In function ‘int main()’:
    exercises/18/10-clamp-types.cpp:12:28: error: no matching function for call to ‘clamp(double&, int, int)’
       12 |     std::cout << std::clamp(temperature, 10, 30) << "\n";
          |                  ~~~~~~~~~~^~~~~~~~~~~~~~~~~~~~~
    exercises/18/10-clamp-types.cpp:12:28: note: there are 2 candidates
    In file included from /usr/include/c++/15/algorithm:63,
                     from exercises/18/10-clamp-types.cpp:7:
    /usr/include/c++/15/bits/stl_algo.h:3636:5: note: candidate 1: ‘template<class _Tp> constexpr const _Tp& std::clamp(const _Tp&, const _Tp&, const _Tp&)’
     3636 |     clamp(const _Tp& __val, const _Tp& __lo, const _Tp& __hi)
          |     ^~~~~
    /usr/include/c++/15/bits/stl_algo.h:3636:5: note: template argument deduction/substitution failed:
    exercises/18/10-clamp-types.cpp:12:28: note:   deduced conflicting types for parameter ‘const _Tp’ (‘double’ and ‘int’)
       12 |     std::cout << std::clamp(temperature, 10, 30) << "\n";
          |                  ~~~~~~~~~~^~~~~~~~~~~~~~~~~~~~~
    /usr/include/c++/15/bits/stl_algo.h:3656:5: note: candidate 2: ‘template<class _Tp, class _Compare> constexpr const _Tp& std::clamp(const _Tp&, const _Tp&, const _Tp&, _Compare)’
     3656 |     clamp(const _Tp& __val, const _Tp& __lo, const _Tp& __hi, _Compare __comp)
          |     ^~~~~
    /usr/include/c++/15/bits/stl_algo.h:3656:5: note: candidate expects 4 arguments, 3 provided

Note di bawah candidate 1 memberi alasannya: "deduced
conflicting types ... (`double` and `int`)". Candidate 2 gagal hanya
karena ia menerima empat argumen. `std::clamp` adalah sebuah template, fungsi yang
ditulis sekali untuk tipe apa pun, seperti yang ditunjukkan Bab 26.
Compiler menyimpulkan tipenya dari argumen, dan di sini ia menemukan dua
tipe yang berbeda. Tulis `10.0` dan `30.0`, atau pakai konstanta dengan
tipe yang tepat, seperti di solusi ini.

**Kesalahan umum.**

- Membiarkan `temperature` public lalu menambahkan `set`. Kalau begitu
  `set` hanyalah saran, seperti struct di awal bab.
- Memeriksa dengan `if` lalu tidak melakukan apa-apa kalau nilainya di
  luar rentang. Soalnya mengatakan bahwa nilai di luar rentang menjadi
  batas terdekat, jadi 500 harus menghasilkan 30, bukan membiarkan nilai
  lama.
- Menulis pemeriksaannya dua kali, di constructor dan di `set`. Kalau
  kamu menambahkan constructor, biarkan ia memanggil `set`, supaya
  aturannya hanya ada di satu tempat.

## Soal 3 — Playlist

**Cara memikirkannya.** Class ini butuh daftar lagu dan posisi lagu yang
sekarang. Aturannya, posisi itu selalu valid. Putar kembali ke awal
dengan `%`. Daftar kosong adalah kasus khusus di kedua fungsi. Di
`next`, `% 0` akan membuat program crash. Di `current`, `songs_[0]`
akan membaca elemen yang tidak ada, jadi fungsi itu mengembalikan
`(empty)`, sesuai permintaan soal.

```cpp
class Playlist {
public:
    void add(const std::string& song) { songs_.push_back(song); }

    void next() {
        if (!songs_.empty()) {
            position_ = (position_ + 1) % songs_.size();
        }
    }

    std::string current() const {
        return songs_.empty() ? "(empty)" : songs_[position_];
    }

private:
    std::vector<std::string> songs_;
    std::size_t position_ = 0;
};
```

```cpp
Playlist list;
std::cout << list.current() << "\n";
list.add("Intro");
list.add("Main theme");
for (int i = 0; i < 3; ++i) {
    std::cout << list.current() << "\n";
    list.next();
}
```

    (empty)
    Intro
    Main theme
    Intro

Posisinya selama loop, dengan dua lagu:

| Langkah | `position_` sebelum | `current()` | `position_` setelah `next()` |
|---|---|---|---|
| 1 | 0 | Intro | (0 + 1) % 2 = 1 |
| 2 | 1 | Main theme | (1 + 1) % 2 = 0 |
| 3 | 0 | Intro | 1 |

`current()` pada playlist kosong mengembalikan teks `(empty)` alih-alih
membaca `songs_[0]`, yang tidak ada. Mengakses indeks pada vector kosong
adalah undefined behaviour: program bisa crash, atau mengembalikan
sampah. Mengembalikan teks tetap adalah salah satu cara menjaga class
tetap aman. Bab 27 menunjukkan bagaimana fungsi bisa melaporkan error
sebagai gantinya.

`position_` bertipe `std::size_t`, tipe dari `songs_.size()`. Memakai
`int` berarti mencampur tipe signed dan unsigned. Di sini itu berjalan,
tetapi g++ memberi warning begitu dua nilai seperti itu dibandingkan,
misalnya `position_ < songs_.size()`.

**Kesalahan umum.**

- `position_ = position_ + 1;` tanpa diputar kembali. Setelah lagu
  terakhir, `current()` membaca melewati ujung vector.
- Memutar kembali di `current()` alih-alih di `next()`. Akibatnya
  `position_` terus membesar, dan invariant "posisinya selalu valid"
  hanya berlaku sesekali.
- Lupa kasus kosong di `next()`. `% 0` adalah pembagian dengan nol, yang
  merupakan undefined behaviour. Di Linux, program biasanya berhenti
  dengan `Floating point exception`.

## Tantangan — Papan tic-tac-toe

**Cara memikirkannya.** Sembilan kotak muat dalam satu string. Baris dan
kolom menjadi posisi dengan `row * 3 + column`. Hanya ada delapan garis
kemenangan, jadi tulis semuanya dan periksa satu per satu.

Posisi di dalam string, disusun seperti papannya:

| | kolom 0 | kolom 1 | kolom 2 |
|---|---|---|---|
| baris 0 | 0 | 1 | 2 |
| baris 1 | 3 | 4 | 5 |
| baris 2 | 6 | 7 | 8 |

Setiap baris dimulai 3 lebih jauh dari baris di atasnya, jadi baris 1,
kolom 2 adalah 1 × 3 + 2 = 5. Garis kemenangannya adalah tiga baris
(0 1 2, 3 4 5, 6 7 8), tiga kolom (0 3 6, 1 4 7, 2 5 8), dan dua
diagonal (0 4 8, 2 4 6).

```cpp
class Board {
public:
    bool place(int row, int column, char mark) {
        if (row < 0 || row > 2 || column < 0 || column > 2) {
            return false;
        }
        char& cell = cells_[row * 3 + column];
        if (cell != empty) {
            return false;
        }
        cell = mark;
        return true;
    }

    // 'X' or 'O', or '.' when nobody has won.
    char winner() const {
        constexpr std::array<std::array<int, 3>, 8> lines = {{
            {0, 1, 2}, {3, 4, 5}, {6, 7, 8},  // rows
            {0, 3, 6}, {1, 4, 7}, {2, 5, 8},  // columns
            {0, 4, 8}, {2, 4, 6},             // diagonals
        }};
        for (const auto& [a, b, c] : lines) {
            if (cells_[a] != empty && cells_[a] == cells_[b] && cells_[b] == cells_[c]) {
                return cells_[a];
            }
        }
        return empty;
    }

    void print() const {
        for (int row = 0; row < 3; ++row) {
            std::cout << cells_.substr(row * 3, 3) << "\n";
        }
    }

private:
    static constexpr char empty = '.';
    std::string cells_ = std::string(9, empty);
};
```

```cpp
Board board;
board.place(0, 0, 'X');
board.place(1, 0, 'O');
board.place(1, 1, 'X');
std::cout << std::boolalpha << "taken square: " << board.place(1, 1, 'O') << "\n";
board.place(2, 0, 'O');
board.place(2, 2, 'X');
board.print();
std::cout << "winner: " << board.winner() << "\n";
```

    taken square: false
    X..
    OX.
    O.X
    winner: X

`char& cell` adalah reference ke kotaknya, jadi fungsi ini bisa
mengujinya lalu mengubahnya tanpa mengulang perhitungan.

`place` memeriksa rentang sebelum menghitung posisinya. Dengan
`row = 5`, posisinya akan menjadi 15, melewati ujung string. Urutan
kedua pemeriksaan itulah yang menjaga `cells_[...]` tetap aman.

Di `winner`, `const auto& [a, b, c]` membongkar setiap garis menjadi
tiga posisinya. Untuk papan di atas, garis `{0, 4, 8}` berisi `X`, `X`,
dan `X`, jadi `winner` mengembalikan `'X'`.

`lines` adalah `std::array` berisi delapan `std::array<int, 3>`, dan
diawali dua kurung kurawal. `std::array` adalah struct dengan array
biasa di dalamnya, jadi pasangan kurung kurawal terluar untuk
`std::array`-nya dan pasangan kedua untuk array di dalamnya. Setiap
`{0, 1, 2}` lalu menjadi satu garis. Dengan satu pasangan saja,
compiler menganggap `{0, 1, 2}` sebagai seluruh array di dalamnya, dan
garis berikutnya tidak muat. Ini error-nya dengan satu pasangan di
`exercises/18/homework/solutions/04-tic-tac-toe.cpp`:

    exercises/18/homework/solutions/04-tic-tac-toe.cpp: In member function ‘char Board::winner() const’:
    exercises/18/homework/solutions/04-tic-tac-toe.cpp:30:9: error: too many initializers for ‘const std::array<std::array<int, 3>, 8>’
       30 |         };
          |         ^

Class ini menjaga dua aturan: papannya selalu punya sembilan kotak, dan
kotak yang sudah terisi tetap terisi. `place` adalah satu-satunya fungsi
yang mengubah `cells_`, dan ia menolak kedua jenis langkah yang salah.

**Kesalahan umum.**

- Lupa mengecualikan kotak kosong di `winner`. Tiga titik berderet akan
  memenangkan papan yang kosong.
- `char cell = cells_[...]` tanpa `&`. Kalau begitu `cell` adalah
  salinan, tandanya masuk ke salinan itu, dan papannya tetap kosong.
  `place` tetap mengembalikan `true`, jadi tidak ada yang menunjuk ke
  bug-nya kecuali papan yang dicetak.
- `column * 3 + row`. Pemenangnya tetap ditemukan, karena daftar garis
  terlihat sama kalau baris dan kolom ditukar, tetapi `print`
  menampilkan papan yang dicerminkan terhadap diagonalnya.
