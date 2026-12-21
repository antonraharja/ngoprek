# 26. Template — Solusi PR

File solusinya ada di `exercises/26/homework/solutions/`.

## Soal 1 — Terbesar

**Cara memikirkannya.** Ganti `int` dengan `T` di tempat yang berarti
elemen. Elemennya sekarang bisa berukuran besar, jadi loop-nya memakai
reference.

Telusuri kode aslinya baris demi baris, dan untuk setiap `int`,
tanyakan: apakah ini tipe sebuah elemen? Di `largest`, ketiganya adalah
tipe elemen: hasilnya, tipe di dalam vector, dan `best`. Variabel loop-nya
juga, dan ia menjadi `const T&`, karena menyalin setiap string dari
vector yang panjang hanya untuk membandingkannya adalah kerja yang
sia-sia. Untuk `int`, reference tidak menambah biaya, jadi satu versi
cocok untuk keduanya.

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

Untuk string, `>` membandingkan huruf demi huruf, seperti kamus untuk
kata-kata berhuruf kecil. `"plum"` berada setelah `"pear"`, karena huruf
keduanya berbeda dan `l` berada setelah `e`. Template-nya tidak tahu
apa-apa tentang string. Ia hanya memakai `>`, dan setiap tipe membawa
arti `>` miliknya sendiri.

Template-nya masih punya aturan dari kode aslinya: vector-nya tidak boleh
kosong. `values.at(0)` pada vector kosong menghentikan program dengan
error, bukan membaca memory yang tidak ada.

**Kesalahan umum.**

- `largest({4, 9, 2})`. Dengan template, compiler tidak bisa menebak tipe
  dari kurung kurawal saja. Tulis `std::vector<int>{4, 9, 2}`.
- Lupa mengubah tipe hasilnya. `int largest(const
  std::vector<T>&)` berhasil di-compile untuk `int` dan `double`, tetapi
  untuk `double` hasilnya dipotong menjadi bilangan bulat, dan untuk
  string kode itu sama sekali tidak bisa di-compile.

`exercises/26/homework/solutions/01-largest-wrong.cpp` mempertahankan
kurung kurawal dari `main` aslinya:

    exercises/26/homework/solutions/01-largest-wrong.cpp: In function ‘int main()’:
    exercises/26/homework/solutions/01-largest-wrong.cpp:22:25: error: no matching function for call to ‘largest(<brace-enclosed initializer list>)’
       22 |     std::cout << largest({4, 9, 2}) << "\n";
          |                  ~~~~~~~^~~~~~~~~~~
    exercises/26/homework/solutions/01-largest-wrong.cpp:22:25: note: there is 1 candidate
    exercises/26/homework/solutions/01-largest-wrong.cpp:11:3: note: candidate 1: ‘template<class T> T largest(const std::vector<T>&)’
       11 | T largest(const std::vector<T>& values) {
          |   ^~~~~~~
    exercises/26/homework/solutions/01-largest-wrong.cpp:11:3: note: template argument deduction/substitution failed:
    exercises/26/homework/solutions/01-largest-wrong.cpp:22:25: note:   couldn’t deduce template parameter ‘T’
       22 |     std::cout << largest({4, 9, 2}) << "\n";
          |                  ~~~~~~~^~~~~~~~~~~

"Couldn't deduce template parameter `T`": kurung kurawal itu belum
menjadi vector. Ia bisa menjadi vector, tetapi hanya setelah `T`
diketahui, dan `T` justru yang sedang dicari compiler. Dengan fungsi
biasa yang menerima `std::vector<int>`, tidak ada yang perlu dicari,
karena itulah kode aslinya berhasil di-compile.

## Soal 2 — Cetak semua

**Cara memikirkannya.** Koma berada di antara dua elemen, jadi sebelum
setiap elemen kecuali yang pertama.

Ada dua cara untuk menyatakan "di antara". Cetak koma setelah setiap
elemen kecuali yang terakhir, atau sebelum setiap elemen kecuali yang
pertama. Pada range jenis apa pun, kamu tidak mudah mengetahui apakah
sebuah elemen adalah yang terakhir, tetapi kamu selalu bisa mengingat
apakah kamu sudah pernah mencetak satu elemen. Jadi sebuah `bool`
bernama `first` dimulai dengan `true` dan menjadi `false` setelah elemen
pertama.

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
`std::set` menyimpan elemennya dalam keadaan terurut, karena itulah
`apple` dicetak sebelum `pear`, walaupun kodenya menuliskannya dengan
urutan sebaliknya.

Telusuri `print_all` untuk `{1, 2, 3}`:

| Elemen | `first` sebelum | Dicetak | `first` sesudah |
|---|---|---|---|
| | | `[` | `true` |
| 1 | `true` | `1` | `false` |
| 2 | `false` | `, 2` | `false` |
| 3 | `false` | `, 3` | `false` |
| | | `]` | |

**Kesalahan umum.**

- Koma setelah setiap elemen. Itu ide pertama yang ditulis kebanyakan
  orang, di `exercises/26/homework/solutions/02-print-all-wrong.cpp`:

  ```cpp
  for (const auto& value : values) {
      std::cout << value << ", ";
  }
  ```

      [1, 2, 3, ]
      []

  Vector kosongnya benar karena kebetulan. Yang satunya lagi kelebihan
  satu koma.

- Memanggilnya dengan `std::map`. Map adalah range, jadi concept-nya
  meloloskannya, tetapi elemennya adalah pasangan key dan value, dan
  `<<` tidak bisa mencetak pasangan.
  `exercises/26/homework/solutions/02-print-all-map-wrong.cpp`
  menunjukkan betapa panjangnya pesan seperti itu. Di sini pesannya
  dihitung, tidak dicetak. Jumlahnya bergantung pada versi g++:

  ```bash
  g++ -std=c++20 -Wall -Wextra -pedantic -o print-all-map-wrong exercises/26/homework/solutions/02-print-all-map-wrong.cpp 2>&1 | wc -l
  ```

  Output:

  ```text
  352
  ```

  Beberapa baris pertama sudah cukup:

      exercises/26/homework/solutions/02-print-all-map-wrong.cpp: In instantiation of ‘void print_all(const auto:10&) [with auto:10 = std::map<std::__cxx11::basic_string<char>, int>]’:
      exercises/26/homework/solutions/02-print-all-map-wrong.cpp:28:14:   required from here
         28 |     print_all(ages);
            |     ~~~~~~~~~^~~~~~
      exercises/26/homework/solutions/02-print-all-map-wrong.cpp:20:19: error: no match for ‘operator<<’ (operand types are ‘std::ostream’ {aka ‘std::basic_ostream<char>’} and ‘const std::pair<const std::__cxx11::basic_string<char>, int>’)
         20 |         std::cout << value;

  "In instantiation of" dengan `auto:10 = std::map<...>` mengatakan tipe
  mana yang diisikan. "Required from here" adalah panggilanmu. Error-nya
  adalah "no match for `operator<<`" dengan sebuah `std::pair` di sebelah
  kanan. Baris-baris sisanya mendaftar setiap `<<` yang dicoba compiler,
  dan tidak ada yang berguna. Untuk mencetak map, telusuri dengan
  `const auto& [key, value]` seperti di Bab 15, atau tulis `print_all`
  terpisah untuk map.

## Soal 3 — Antrean

**Cara memikirkannya.** Mulailah dari `Stack` dan tanyakan apa yang
berubah. Stack mengambil dari ujung tempat ia menaruh. Antrean menaruh
di belakang dan mengambil dari depan. Jadi `push` tetap sama, dan `pop`
harus melihat ke depan.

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

    2 waiting
    Keiko
    Arif

Dibandingkan dengan stack, `pop` memakai `front` dan `pop_front` sebagai
ganti `back` dan `pop_back`, elemennya disimpan di `std::deque` sebagai
ganti vector, dan `size` itu baru. Menghapus elemen pertama sebuah
vector akan memindahkan semua elemen lainnya. `std::deque` tidak punya
masalah itu.

Seberapa besar bedanya? Vector menyimpan elemennya berdampingan, mulai
dari tempat pertama. `values_.erase(values_.begin())` harus memindahkan
setiap elemen yang tersisa satu tempat ke depan. Untuk antrean berisi
10.000 orang, setiap `pop` memindahkan 9.999 string. `std::deque`
menyimpan elemennya dalam blok-blok dan mengingat di mana elemen
pertamanya, jadi `pop_front` hanya memindahkan tanda itu.

| | `std::vector` | `std::deque` |
|---|---|---|
| menambah atau menghapus di belakang | cepat | cepat |
| menambah atau menghapus di depan | lambat: memindahkan semua elemen | cepat |
| elemen berdampingan di memory | ya | dalam blok |
| dipakai untuk | hampir semua hal | antrean, dan daftar yang tumbuh di kedua ujung |

`size` mengembalikan `std::size_t`, tipe yang dikembalikan `size()` dari
setiap container standar. Mengembalikan `int` juga berhasil di-compile,
dengan konversi yang tidak disebutkan `-Wall`, tetapi tidak cocok dengan
bagian library lainnya.

Standard library punya `std::queue` dan `std::stack`, di `<queue>` dan
`<stack>`. Keduanya template class yang dibangun dengan cara yang sama:
sebuah class kecil yang membungkus `std::deque`.

**Kesalahan umum.**

- Memanggil `pop` pada antrean kosong. `front()` dari deque kosong adalah
  undefined behaviour, sama seperti `back()` untuk stack. Loop di `main`
  menanyakan `empty()` sebelum setiap `pop`.
- `T front = values_.front();` tanpa `std::move`. Ini berhasil, tetapi
  menyalin string yang langsung dihapus sesudahnya.

## Tantangan — Grid

**Cara memikirkannya.** Posisi di dalam vector adalah
`row * columns + column`, seperti `row * 3 + column` pada papan
tic-tac-toe di solusi Bab 18. Taruh rumus itu di satu fungsi private. `at` ada
dua: versi `const` dipakai untuk grid yang hanya boleh dibaca, dan
versi itulah yang dibutuhkan `operator<<`.

Bayangkan grid dengan 2 baris dan 4 kolom, yang disimpan baris demi baris
dalam satu vector berisi 8 sel:

| | kolom 0 | kolom 1 | kolom 2 | kolom 3 |
|---|---|---|---|---|
| baris 0 | 0 | 1 | 2 | 3 |
| baris 1 | 4 | 5 | 6 | 7 |

Setiap angka adalah posisi di dalam vector. Satu baris panjangnya
`columns` sel, jadi baris 1 dimulai di posisi 4, dan `map.at(1, 2)`
adalah posisi `1 * 4 + 2 = 6`.

```cpp
template <typename T>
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

template <typename T>
std::ostream& operator<<(std::ostream& out, const Grid<T>& grid) {
    for (int row = 0; row < grid.rows(); ++row) {
        for (int column = 0; column < grid.columns(); ++column) {
            out << grid.at(row, column) << " ";
        }
        out << "\n";
    }
    return out;
}

int main() {
    Grid<char> map(2, 4, '.');
    map.at(1, 2) = '#';
    std::cout << map;

    Grid<int> counts(2, 2, 0);
    counts.at(0, 1) += 5;
    std::cout << counts;
    return 0;
}
```

    . . . .
    . . # .
    0 5
    0 0

Kenapa ada dua versi `at`? `operator<<` menerima `const Grid<T>&`, dan
pada object `const` hanya fungsi `const` yang boleh dipanggil. Versi itu
mengembalikan `const T&`, jadi tidak ada yang bisa mengubah sel
melaluinya. Versi lainnya, untuk grid yang boleh diubah, mengembalikan
`T&`, sehingga `map.at(1, 2) = '#'` dan `counts.at(0, 1) += 5` bisa
dipakai. Compiler memilih versinya dengan melihat apakah grid-nya
`const`.

`operator<<` juga sebuah template, yang ditulis di luar class. Ia bekerja
untuk setiap `Grid<T>` yang `T`-nya bisa dicetak dengan `<<`.
`Grid<char>` dan `Grid<int>` memakainya dengan cara yang sama.

**Kesalahan umum.**

- Mengandalkan `cells_.at` saja. Pada grid dengan 4 kolom, kolom 5 di
  baris 0 akan diam-diam menjadi kolom 1 di baris 1.
- `row * rows_ + column`. Pada grid persegi, ini benar karena kebetulan,
  jadi uji dengan grid yang tidak persegi, misalnya 2 kali 4.
- Hanya satu `at`, tanpa `const`. Akibatnya `operator<<` dengan
  `const Grid<T>&`-nya tidak bisa di-compile, karena ia tidak boleh
  memanggil fungsi yang mungkin mengubah grid.
