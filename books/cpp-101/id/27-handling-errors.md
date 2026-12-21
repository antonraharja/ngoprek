# 27. Menangani error

File tidak ditemukan, orang mengetik sembarangan, dan angka terlalu
besar. Fungsi yang tidak bisa melakukan tugasnya butuh cara untuk
memberitahukannya. C++ punya beberapa cara.

## Tidak ada hasil: std::optional

Kalau "tidak ada jawaban" adalah hasil yang wajar, kembalikan
`std::optional<T>`. Isinya sebuah nilai atau tidak ada apa-apa:

```cpp
std::optional<int> parse_int(std::string_view text) {
    int value = 0;
    const char* end = text.data() + text.size();
    auto [stopped, error] = std::from_chars(text.data(), end, value);
    if (error != std::errc{} || stopped != end) {
        return std::nullopt;
    }
    return value;
}
```

```cpp
    if (std::optional<int> number = parse_int(text)) {
        std::cout << "[" << text << "] is " << *number << "\n";
    } else {
        std::cout << "[" << text << "] is not an int\n";
    }
}
std::cout << parse_int("oops").value_or(0) << "\n";
```

    [42] is 42
    [-7] is -7
    [12abc] is not an int
    [] is not an int
    [99999999999] is not an int
    0

- `std::nullopt` berarti kosong.
- Optional di dalam kondisi bernilai benar kalau ada isinya.
- `*number` adalah nilainya. Memakainya pada optional yang kosong adalah
  undefined behaviour, jadi periksa dulu.
- `value_or(0)` memberikan nilainya, atau 0 kalau kosong.

Tipe kembaliannya sendiri sudah memperingatkan pemanggil. `int` yang
kadang-kadang bernilai -1 tidak begitu.

`parse_int` layak disimpan. `std::from_chars` dari `<charconv>` membaca
angka dan melaporkan di mana ia berhenti. Kalau itu bukan akhir teks,
berarti ada hal lain di dalamnya. Sebaliknya, `std::stoi("12abc")`
mengembalikan 12 tanpa protes.

## Tidak bisa lanjut: exception

Kadang sebuah fungsi tidak punya cara yang masuk akal untuk melanjutkan.
Constructor, misalnya, tidak bisa mengembalikan apa pun. Dalam keadaan
itu, fungsi bisa **melempar** (throw) sebuah exception:

```cpp
class Fraction {
public:
    Fraction(int top, int bottom) : top_(top), bottom_(bottom) {
        if (bottom == 0) {
            throw std::invalid_argument("the bottom of a fraction cannot be 0");
        }
    }
    double value() const { return static_cast<double>(top_) / bottom_; }

private:
    int top_;
    int bottom_;
};
```

Kode lain di tingkat pemanggil **menangkapnya** (catch):

```cpp
double half_of(int top, int bottom) {
    Fraction fraction(top, bottom);
    std::cout << "(created)\n";
    return fraction.value() / 2;
}

int main() {
    try {
        std::cout << half_of(3, 4) << "\n";
        std::cout << half_of(1, 0) << "\n";
        std::cout << "never printed\n";
    } catch (const std::invalid_argument& error) {
        std::cout << "error: " << error.what() << "\n";
    }
    std::cout << "the program goes on\n";
```

    (created)
    0.375
    error: the bottom of a fraction cannot be 0
    the program goes on

`throw` langsung keluar dari fungsi, lalu dari fungsi yang memanggilnya,
dan seterusnya, sampai menemukan `catch` yang cocok. Semua object yang
dilewati dihancurkan dengan benar, jadi RAII tetap membereskan semuanya.
Itulah sebabnya `(created)` hanya muncul sekali.

Tanpa `catch` sama sekali, program berakhir. Kamu sudah melihatnya di Bab
14, dengan `at`.

- Tipe yang umum ada di `<stdexcept>`: `std::invalid_argument`,
  `std::out_of_range`, dan `std::runtime_error`.
- Tangkap dengan reference `const`.
- Semuanya adalah `std::exception`.
  `catch (const std::exception& error)` menangkap semua jenis, dan
  tempatnya di tingkat paling atas, di `main`.

## Pilih yang mana?

| Situasi | Pakai |
|---|---|
| wajar kalau tidak ada hasil: pencarian, mengurai input | `std::optional` |
| cukup ya atau tidak | `bool` |
| tidak bisa melakukan tugasnya: file tidak ada, nilai yang mustahil | exception |
| kesalahan di programmu sendiri | `assert` |

Jangan pakai exception untuk hal yang terjadi terus-menerus. Dan jangan
pernah menulis `catch` yang tidak melakukan apa-apa. Itu menyembunyikan
masalah dan membuatnya lebih sulit ditemukan.

::: note
C++23 menambahkan `std::expected`, yaitu optional yang juga bisa
menyebutkan *mengapa* nilainya tidak ada.
:::

## Pesan yang membantu

Pesan error yang baik menyebutkan apa yang gagal, pada apa, dan kalau
bisa apa yang harus dilakukan: `cannot open scores.txt` lebih baik
daripada `error 3`. Tulis error ke `std::cerr`, bukan ke `std::cout`. Bab
28 menunjukkan alasannya.

::: try-this
Ganti `const std::invalid_argument&` dengan `const std::out_of_range&`
di `exercises/27/02-exceptions.cpp`. Apa yang terjadi sekarang, dan
mengapa?
:::

## PR

::: homework
### Soal 1 — Pembagian yang aman

Buka `exercises/27/homework/01-safe-divide.cpp`. Buat `divide`
mengembalikan optional yang kosong kalau pembaginya 0.

### Soal 2 — Umur

Buka `exercises/27/homework/02-age.cpp`. `std::stoi` melempar
`std::invalid_argument` untuk teks yang bukan angka dan
`std::out_of_range` untuk angka yang terlalu besar. Tangkap keduanya,
dengan pesan masing-masing.

### Soal 3 — Hanya tanggal yang valid

Buka `exercises/27/homework/03-date.cpp`. Ubah struct-nya menjadi class
dengan constructor yang menolak tanggal yang tidak ada, misalnya 31
Februari. Jangan lupa tahun kabisat.

### Tantangan — Kalkulator satu baris penuh

Buka `exercises/27/homework/04-calculator.cpp`. Hitung baris seperti
`3 + 4 * 2` dari kiri ke kanan, jadi tanpa mendahulukan `*`.
`std::istringstream` dari `<sstream>` memungkinkan kamu membaca dari
string dengan `>>`, seolah-olah string itu `std::cin`. Kesalahan
menghasilkan pesan, dan programnya tetap berjalan:

    > 3 + 4 * 2
    14
    > 8 / 0
    error: division by zero
    > 5 +
    error: a number is missing
    > 2 ? 3
    error: unknown operation ?
    >
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](27-handling-errors-solutions.html).
