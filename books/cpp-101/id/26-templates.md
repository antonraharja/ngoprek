# 26. Template

`std::vector<int>` dan `std::vector<std::string>` adalah dua tipe yang
berbeda, tetapi dibuat dari satu kode yang sama. Kode itu disebut
**template**. Kamu bisa menulis template sendiri.

## Template fungsi

```cpp
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o template exercises/26/01-template.cpp
// Run:     ./template

#include <iostream>
#include <string>
#include <vector>

template <typename T>
bool contains(const std::vector<T>& values, const T& wanted) {
    for (const T& value : values) {
        if (value == wanted) {
            return true;
        }
    }
    return false;
}
```

```cpp
std::vector<int> numbers = {3, 1, 4};
std::vector<std::string> names = {"Keiko", "Arif"};

std::cout << std::boolalpha;
std::cout << contains(numbers, 4) << "\n";
std::cout << contains(names, std::string("Budi")) << "\n";
```

    true
    false

`template <typename T>` artinya: `T` mewakili suatu tipe. Saat kamu
memanggil `contains(numbers, 4)`, compiler melihat bahwa `T` pasti `int`
dan menuliskan versi itu untukmu. Untuk string, compiler menulis versi
lain.

Kamu jarang perlu menyebutkan tipenya. Kalau mau, tulis tipenya di dalam
kurung sudut: `contains<int>(numbers, 4)`.

Template diolah saat program di-compile. Tidak ada biaya tambahan saat
program berjalan.

## Concept

Sebuah template bisa dipakai untuk setiap tipe yang mendukung isi
template itu. `contains` membutuhkan `==`. Bagaimana kalau tipenya tidak
cocok? Sebelum C++20, pesan error-nya muncul dari bagian dalam template
dan sulit dibaca.

**Concept** menyatakan apa yang harus bisa dilakukan sebuah tipe:

```cpp
template <typename T>
concept Number = std::integral<T> || std::floating_point<T>;

template <Number T>
T sum(const std::vector<T>& values) {
    T total = 0;
    for (T value : values) {
        total += value;
    }
    return total;
}
```

    6
    3.75

`Number` bernilai benar untuk semua tipe bilangan bulat dan desimal.
`template <Number T>` hanya menerima tipe-tipe itu. Memanggil `sum` dengan
string menghasilkan:

    exercises/26/03-concept-error.cpp: In function ‘int main()’:
    exercises/26/03-concept-error.cpp:25:8: error: no matching function for call to ‘sum(std::vector<std::__cxx11::basic_string<char> >&)’
       25 |     sum(names);
          |     ~~~^~~~~~~

Masih ada baris-baris lain setelahnya, dan salah satunya menyebutkan bahwa
syarat `Number` tidak terpenuhi.

Banyak concept sudah tersedia: `std::integral` dan `std::floating_point`
dari `<concepts>`, serta `std::ranges::range` untuk apa pun yang bisa
kamu telusuri dengan loop.

Ada bentuk singkat dengan `auto`:

```cpp
void print_all(const std::ranges::range auto& values);
```

Ini juga template. Lambda dengan parameter `auto` yang kamu tulis di Bab
16 bekerja dengan cara yang sama.

## Template class

```cpp
// Chapter 26 example: a class template.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o stack exercises/26/04-stack.cpp
// Run:     ./stack

#include <iostream>
#include <string>
#include <utility>
#include <vector>

template <typename T>
class Stack {
public:
    void push(T value) { values_.push_back(std::move(value)); }

    // The stack must not be empty.
    T pop() {
        T top = std::move(values_.back());
        values_.pop_back();
        return top;
    }

    bool empty() const { return values_.empty(); }

private:
    std::vector<T> values_;
};
```

```cpp
Stack<std::string> plates;
plates.push("red");
plates.push("blue");
while (!plates.empty()) {
    std::cout << plates.pop() << "\n";
}

Stack<int> numbers;
numbers.push(5);
std::cout << numbers.pop() + 1 << "\n";
```

    blue
    red
    6

Untuk class, tipenya biasanya kamu tulis: `Stack<int>`.

## Dua hal yang perlu diketahui

- **Template ditaruh di header.** Compiler membutuhkan seluruh isinya
  untuk menulis versi bagi tipe baru. Template di dalam file `.cpp` hanya
  bisa dipakai di file itu.
- **Mulailah tanpa template.** Tulis fungsinya untuk tipe yang kamu
  butuhkan. Ubah menjadi template saat ada tipe kedua.

::: try-this
Panggil `contains(names, "Budi")`, tanpa `std::string`, di
`exercises/26/01-template.cpp`. Baca pesannya: compiler menemukan dua
jawaban yang berbeda untuk `T`.
:::

## PR

::: homework
### Soal 1 — Terbesar

Buka `exercises/26/homework/01-largest.cpp`. Ubah `largest` menjadi
template, lalu coba dengan `int`, `double`, dan `std::string`.

### Soal 2 — Cetak semua

Buka `exercises/26/homework/02-print-all.cpp`. Tulis `print_all`, yang
mencetak range apa pun dalam bentuk `[1, 2, 3]`. Pakai bentuk singkat
dengan `std::ranges::range auto`.

### Soal 3 — Antrean

Buka `exercises/26/homework/03-queue.cpp`. Tulis template class `Queue`
dengan `push`, `pop`, `size`, dan `empty`. Yang pertama masuk adalah yang
pertama keluar. `std::deque` dari `<deque>` mirip vector, tetapi bisa
juga menghapus dari depan, dengan `front()` dan `pop_front()`.

### Tantangan — Grid

Buka `exercises/26/homework/04-grid.cpp`. Tulis template class `Grid<T>`
yang punya jumlah baris dan kolom serta `at(row, column)`, untuk membaca
dan untuk mengubah. Simpan sel-selnya dalam satu vector. Definisikan juga
`<<`.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](26-templates-solutions.html).
