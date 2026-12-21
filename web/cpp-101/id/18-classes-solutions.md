# 18. Class — Solusi PR

File solusinya ada di `exercises/18/homework/solutions/`.

## Soal 1 — Penghitung

**Cara memikirkannya.** Satu angka private dan tiga fungsi kecil. Hanya
`value` yang tidak mengubah apa pun, jadi hanya `value` yang `const`.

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

**Kesalahan umum.**

- Menambahkan `set_value`. Kalau begitu, class-nya tidak melindungi apa
  pun.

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

Member `static constexpr` adalah konstanta milik class, bukan milik
setiap object.

## Soal 3 — Playlist

**Cara memikirkannya.** Class ini butuh daftar lagu dan posisi lagu yang
sekarang. Aturannya, posisi itu selalu valid. Putar kembali ke awal
dengan `%`. Daftar kosong adalah kasus khusus di kedua fungsi, karena
`% 0` akan membuat program crash.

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

    (empty)
    Intro
    Main theme
    Intro

## Tantangan — Papan tic-tac-toe

**Cara memikirkannya.** Sembilan kotak muat dalam satu string. Baris dan
kolom menjadi posisi dengan `row * 3 + column`. Hanya ada delapan garis
kemenangan, jadi tulis semuanya dan periksa satu per satu.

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

    taken square: false
    X..
    OX.
    O.X
    winner: X

`char& cell` adalah reference ke kotaknya, jadi fungsi ini bisa
mengujinya lalu mengubahnya tanpa mengulang perhitungan.

**Kesalahan umum.**

- Lupa mengecualikan kotak kosong di `winner`. Tiga titik berderet akan
  memenangkan papan yang kosong.
