# 26. Template — Solusi PR

File solusinya ada di `exercises/26/homework/solutions/`.

## Soal 1 — Terbesar

**Cara memikirkannya.** Ganti `int` dengan `T` di tempat yang berarti
elemen. Elemennya sekarang bisa berukuran besar, jadi loop-nya memakai
reference.

```cpp
template <typename T>
T largest(const std::vector<T>& values) {
    T best = values.at(0);
    for (const T& value : values) {
        if (value > best) {
            best = value;
        }
    }
    return best;
}
```

    9
    1.5
    plum

**Kesalahan umum.**

- `largest({4, 9, 2})`. Dengan template, compiler tidak bisa menebak tipe
  dari kurung kurawal saja. Tulis `std::vector<int>{4, 9, 2}`.

## Soal 2 — Cetak semua

**Cara memikirkannya.** Koma berada di antara dua elemen, jadi sebelum
setiap elemen kecuali yang pertama.

```cpp
void print_all(const std::ranges::range auto& values) {
    std::cout << "[";
    bool first = true;
    for (const auto& value : values) {
        if (!first) {
            std::cout << ", ";
        }
        std::cout << value;
        first = false;
    }
    std::cout << "]\n";
}
```

    [1, 2, 3]
    [apple, pear]
    [a, b, c]

String adalah range berisi karakter, jadi string juga bisa dipakai.

## Soal 3 — Antrean

```cpp
template <typename T>
class Queue {
public:
    void push(T value) { values_.push_back(std::move(value)); }

    // The queue must not be empty.
    T pop() {
        T front = std::move(values_.front());
        values_.pop_front();
        return front;
    }

    std::size_t size() const { return values_.size(); }
    bool empty() const { return values_.empty(); }

private:
    std::deque<T> values_;
};
```

Bedanya dengan stack hanya satu kata: `front` menggantikan `back`.
Menghapus elemen pertama sebuah vector akan memindahkan semua elemen
lainnya. `std::deque` tidak punya masalah itu.

Standard library punya `std::queue` dan `std::stack`.

## Tantangan — Grid

**Cara memikirkannya.** Posisi di dalam vector adalah
`row * columns + column`, seperti pada papan tic-tac-toe. Taruh rumus itu
di satu fungsi private. `at` ada dua: versi `const` dipakai untuk grid
yang hanya boleh dibaca, dan versi itulah yang dibutuhkan `operator<<`.

```cpp
class Grid {
public:
    Grid(int rows, int columns, const T& start)
        : rows_(rows), columns_(columns), cells_(rows * columns, start) {}

    T& at(int row, int column) { return cells_.at(index(row, column)); }
    const T& at(int row, int column) const { return cells_.at(index(row, column)); }

    int rows() const { return rows_; }
    int columns() const { return columns_; }

private:
    std::size_t index(int row, int column) const {
        if (column < 0 || column >= columns_) {
            return cells_.size();  // outside, so at() stops the program
        }
        return row * columns_ + column;
    }

    int rows_;
    int columns_;
    std::vector<T> cells_;
};
```

    . . . .
    . . # .
    0 5
    0 0

**Kesalahan umum.**

- Mengandalkan `cells_.at` saja. Pada grid dengan 4 kolom, kolom 5 di
  baris 0 akan diam-diam menjadi kolom 1 di baris 1.
