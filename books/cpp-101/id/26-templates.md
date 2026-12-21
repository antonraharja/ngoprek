# 26. Template

`std::vector<int>` dan `std::vector<std::string>` adalah dua tipe yang
berbeda, tetapi dibuat dari satu kode yang sama. Kode itu disebut
**template**. Kamu bisa menulis template sendiri.

Masalah yang diselesaikan template: kamu menulis fungsi yang mencari di
vector berisi `int`, lalu minggu depannya kamu butuh fungsi yang sama
untuk vector berisi string. Menyalinnya lalu mengganti `int` dengan
`std::string` memang berhasil, tetapi bug yang diperbaiki di satu salinan
tetap ada di salinan lainnya. Template adalah fungsi yang ditulis sekali,
dengan tipenya dibiarkan terbuka.

Bab ini punya empat gagasan yang kamu perlukan untuk sisa buku: template
fungsi dengan `template <typename T>`, concept yang menyatakan tipe mana
yang diterima sebuah template, bentuk singkat dengan `auto` di daftar
parameter, dan template class seperti `Stack<T>`. Dua bagian hanya
menambah detail: bagian "Concept buatan sendiri" dan bagian "Membiarkan
compiler menemukan T untuk class". Keduanya diberi tanda; lewati saja
pada bacaan pertama kalau bab ini terasa berat. PR-nya tidak memerlukan
keduanya.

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

Kamu bisa membayangkannya seperti ini. Template adalah formulir dengan
satu bagian kosong. Untuk setiap tipe yang muncul di sebuah panggilan,
compiler mengisi bagian kosong itu dan meng-compile hasilnya seolah-olah
kamu sendiri yang mengetiknya:

| Panggilan | `T` | Fungsi yang ditulis compiler |
|---|---|---|
| `contains(numbers, 4)` | `int` | `bool contains(const std::vector<int>&, const int&)` |
| `contains(names, std::string("Budi"))` | `std::string` | `bool contains(const std::vector<std::string>&, const std::string&)` |

Menulis versi untuk sebuah tipe disebut **instantiation** (instansiasi)
template. Template yang tidak pernah dipanggil tidak pernah diinstansiasi,
dan compiler hanya memeriksa bentuk umumnya.

### Bagaimana compiler menemukan T

Compiler melihat argumen-argumennya lalu bertanya: `T` yang mana yang
membuat tipe parameternya cocok? Ini disebut **deduction** (deduksi).
`exercises/26/05-deduction.cpp` memakai template dengan dua parameter
bertipe sama:

```cpp
#include <iostream>
#include <string>

template <typename T>
T larger(const T& a, const T& b) {
    return a > b ? a : b;
}

int main() {
    std::cout << larger(3, 8) << "\n";                  // T is int
    std::cout << larger(2.5, 1.5) << "\n";              // T is double
    std::cout << larger(std::string("pear"), std::string("apple")) << "\n";
    std::cout << larger<double>(3, 2.5) << "\n";        // T named: double
    return 0;
}
```

    8
    2.5
    pear
    3

Kamu jarang perlu menyebutkan tipenya. Kalau mau, tulis tipenya di dalam
kurung sudut: `contains<int>(numbers, 4)`. Baris terakhir `main`
melakukannya. Dengan `larger<double>`, `T` sudah ditetapkan sebelum
argumennya dilihat, dan `int` 3 diubah menjadi `double` seperti di
panggilan biasa.

Tanpa `<double>`, panggilan `larger(3, 2.5)` tidak punya jawaban.
Argumen pertama mengatakan `T` adalah `int`, argumen kedua mengatakan
`double`, dan compiler tidak memilihkan salah satunya untukmu.
`exercises/26/06-deduction-error.cpp`:

    exercises/26/06-deduction-error.cpp: In function ‘int main()’:
    exercises/26/06-deduction-error.cpp:15:24: error: no matching function for call to ‘larger(int, double)’
       15 |     std::cout << larger(3, 2.5) << "\n";
          |                  ~~~~~~^~~~~~~~
    exercises/26/06-deduction-error.cpp:15:24: note: there is 1 candidate
    exercises/26/06-deduction-error.cpp:10:3: note: candidate 1: ‘template<class T> T larger(const T&, const T&)’
       10 | T larger(const T& a, const T& b) {
          |   ^~~~~~
    exercises/26/06-deduction-error.cpp:10:3: note: template argument deduction/substitution failed:
    exercises/26/06-deduction-error.cpp:15:24: note:   deduced conflicting types for parameter ‘const T’ (‘int’ and ‘double’)
       15 |     std::cout << larger(3, 2.5) << "\n";
          |                  ~~~~~~^~~~~~~~

Baca dari atas. "No matching function" menyebutkan panggilannya.
Kandidatnya adalah template-mu. Catatan terakhir memberi alasannya: tipe
yang bertentangan, `int` dan `double`. Perbaikannya adalah membuat
argumennya sepakat, `larger(3.0, 2.5)`, atau menyebutkan `T`. Versi g++
yang lebih lama, misalnya 13, menyusun catatannya sedikit berbeda, tetapi
alasan di catatan terakhir tetap sama.

Template diolah saat program di-compile. Tidak ada biaya tambahan saat
program berjalan: versi untuk `int` sama cepatnya dengan fungsi yang kamu
tulis sendiri untuk `int`. Harganya dibayar saat meng-compile. Setiap
tipe berarti satu fungsi lagi yang harus di-compile, dan file programnya
sedikit membesar.

## Concept

Sebuah template bisa dipakai untuk setiap tipe yang mendukung isi
template itu. `contains` membutuhkan `==`. Bagaimana kalau tipenya tidak
cocok? Sebelum C++20, pesan error-nya muncul dari bagian dalam template
dan sulit dibaca.

`exercises/26/07-no-equals-error.cpp` memanggil `contains` dengan struct
`Point`, yang tidak punya `==`:

    exercises/26/07-no-equals-error.cpp: In instantiation of ‘bool contains(const std::vector<T>&, const T&) [with T = Point]’:
    exercises/26/07-no-equals-error.cpp:26:20:   required from here
       26 |     return contains(points, Point{3, 4}) ? 0 : 1;
          |            ~~~~~~~~^~~~~~~~~~~~~~~~~~~~~
    exercises/26/07-no-equals-error.cpp:17:19: error: no match for ‘operator==’ (operand types are ‘const Point’ and ‘const Point’)
       17 |         if (value == wanted) {
          |             ~~~~~~^~~~~~~~~

Pesannya diawali "In instantiation of": compiler sedang mengisi
`T = Point`. "Required from here" adalah baris di `main` yang menjadi
penyebabnya. Baru setelah itu muncul error-nya sendiri, di dalam
template, di `==`. Di sini pesannya masih bisa dibaca karena template-nya
pendek. Di dalam template library yang besar, baris error-nya bisa
berjarak ratusan baris dari kodemu sendiri, dan pesannya bisa sepanjang
satu layar.

Lebih buruk lagi adalah tipe yang kebetulan cocok.
`exercises/26/11-no-concept.cpp` memanggil `sum` dengan string, tanpa
pemeriksaan apa pun terhadap `T`:

```cpp
template <typename T>
T sum(const std::vector<T>& values) {
    T total = 0;
    for (const T& value : values) {
        total += value;
    }
    return total;
}

int main() {
    std::vector<std::string> names = {"Keiko", "Arif"};
    std::cout << sum(names) << "\n";
```

    terminate called after throwing an instance of 'std::logic_error'
      what():  basic_string: construction from null is not valid
    Aborted (core dumped)

Kode ini berhasil di-compile tanpa warning. `T total = 0;` menjadi
`std::string total = 0;`, dan C++20 mengizinkan baris itu, karena `0`
juga bisa berarti "pointer yang tidak menunjuk ke apa pun", dan string
bisa dibuat dari pointer ke karakter. Saat berjalan, string itu
menyadari bahwa tidak ada karakter sama sekali dan menghentikan program.
Bab 27 menjelaskan pesannya.

**Concept** menyatakan apa yang harus bisa dilakukan sebuah tipe:

```cpp
template <typename T>
concept Number = std::integral<T> || std::floating_point<T>;

template <Number T>
T sum(const std::vector<T>& values) {
    T total = 0;
    for (const T& value : values) {
        total += value;
    }
    return total;
}

int main() {
    std::cout << sum(std::vector<int>{1, 2, 3}) << "\n";
    std::cout << sum(std::vector<double>{1.5, 2.25}) << "\n";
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

Masih ada baris-baris lain setelahnya, dan salah satunya menyebutkan
bahwa syarat `Number` tidak terpenuhi. Error-nya sekarang ada di
panggilan di `main`, tempat kesalahan itu berada, dan bukan di suatu
tempat di dalam `sum`. Selain itu, string tidak lagi bisa lolos secara
kebetulan.

Concept adalah sebuah uji terhadap tipe, yang dijawab saat meng-compile.
Kamu bisa membaca
`concept Number = std::integral<T> || std::floating_point<T>;` sebagai:
"sebuah tipe adalah `Number` kalau ia tipe bilangan bulat atau tipe
desimal". `||` dan `&&` menggabungkan concept seperti kondisi.

### Concept siap pakai

Banyak concept yang siap dipakai:

| Concept | Header | Bernilai benar untuk tipe yang |
|---|---|---|
| `std::integral` | `<concepts>` | bilangan bulat: `int`, `long long`, `char`, `bool` |
| `std::floating_point` | `<concepts>` | `float`, `double`, atau `long double` |
| `std::equality_comparable` | `<concepts>` | bisa dibandingkan dengan `==` dan `!=` |
| `std::totally_ordered` | `<concepts>` | juga bisa dibandingkan dengan `<`, `>`, `<=`, dan `>=` |
| `std::ranges::range` | `<ranges>` | bisa kamu telusuri dengan loop: vector, string, set, map |

`contains` membutuhkan persis apa yang dijelaskan
`std::equality_comparable`. `exercises/26/08-standard-concepts.cpp`
memakainya, dan memberi `Point` sebuah `==`:

```cpp
struct Point {
    int x = 0;
    int y = 0;
    bool operator==(const Point&) const = default;
};

template <std::equality_comparable T>
bool contains(const std::vector<T>& values, const T& wanted) {
    for (const T& value : values) {
        if (value == wanted) {
            return true;
        }
    }
    return false;
}

int main() {
    std::vector<Point> points = {{1, 2}, {3, 4}};
    std::cout << std::boolalpha;
    std::cout << contains(points, Point{3, 4}) << "\n";
    std::cout << contains(points, Point{4, 3}) << "\n";
```

    true
    false

`bool operator==(const Point&) const = default;` meminta compiler
menuliskan `==` untukmu, yang membandingkan member satu per satu,
seperti di Bab 19. Hapus baris itu, dan error-nya kembali berada di
panggilan, dengan catatan bahwa `Point` tidak memenuhi
`equality_comparable`.

### Bentuk singkat dengan auto

Concept bisa ditaruh di depan `auto` di daftar parameter:

```cpp
void print_all(const std::ranges::range auto& values);
```

Ini juga template, tanpa baris `template`. Setiap `auto` di daftar
parameter adalah parameter tipe baru, dan concept di depannya adalah
syaratnya: `print_all` menerima apa pun yang bisa di-loop. Tanpa
concept, `const auto&` menerima tipe apa saja. Lambda juga bisa punya
parameter `auto` dengan cara yang sama, seperti `[](const auto& a, const
auto& b)` di solusi Bab 16: lambda seperti itu adalah template, dan
compiler menulis satu versi untuk setiap tipe yang dipakai saat
memanggilnya.

### Concept buatan sendiri

*Detail; bagian ini boleh kamu lewati pada bacaan pertama.*

Concept juga bisa mendaftar apa saja yang ingin kamu tulis dengan sebuah
tipe. Itu disebut **requires expression**.
`exercises/26/09-requires.cpp` menerima apa pun yang punya `area()` yang
menghasilkan angka. `print_area` memakai bentuk singkat dari bagian
sebelumnya, dengan `HasArea` di depan `auto`:

```cpp
template <typename T>
concept HasArea = requires(const T& shape) {
    { shape.area() } -> std::convertible_to<double>;
};

struct Circle {
    double radius = 0;
    double area() const { return std::numbers::pi * radius * radius; }
};

struct Square {
    double side = 0;
    double area() const { return side * side; }
};

void print_area(const HasArea auto& shape) {
    std::cout << "area: " << shape.area() << "\n";
}

int main() {
    print_area(Circle{1});
    print_area(Square{3});
```

    area: 3.14159
    area: 9

Baca concept-nya sebagai: "ambil sebuah `const T` bernama `shape`. Harus
mungkin untuk menulis `shape.area()`, dan hasilnya harus bisa diubah
menjadi `double`." Isi requires expression tidak pernah dijalankan.
Compiler hanya memeriksa apakah isinya akan berhasil di-compile.

Baris `{ shape.area() } -> std::convertible_to<double>;` punya dua
bagian. Kurung kurawal berisi ekspresi yang harus bisa di-compile.
Setelah `->` ada concept yang harus dipenuhi oleh tipe hasilnya.
`std::convertible_to<double>`, dari `<concepts>`, bernilai benar untuk
setiap tipe yang bisa diubah menjadi `double`: `double` sendiri, `int`,
`float`. Baris yang hanya berisi `shape.area();` tanpa kurung kurawal
akan memeriksa bahwa panggilannya bisa di-compile, apa pun hasilnya.

### Template atau fungsi virtual?

Template seperti `sum` atau `print_all` mirip dengan `print` di Bab 25:
satu fungsi untuk banyak tipe. Tipe-tipenya tidak memerlukan base class
bersama. Kedua alat itu memberi "satu kode, banyak tipe", tetapi keduanya memutuskan pada
waktu yang berbeda:

| | Template dengan concept | Fungsi virtual |
|---|---|---|
| Versi yang dijalankan diputuskan | saat meng-compile | saat program berjalan |
| Tipe-tipenya butuh | fungsi yang tepat, tanpa base class bersama | base class bersama |
| Tipe campuran dalam satu vector | tidak: vector menyimpan satu tipe | ya, lewat `unique_ptr<Base>` |
| Biaya | tidak ada saat berjalan, lebih banyak yang di-compile | pointer tersembunyi dan satu pencarian per panggilan |
| Error | saat compile, di panggilan | saat compile, di class |

Pakai template kalau tipenya sudah diketahui di tempat kamu memanggil
fungsinya, seperti pada `contains` atau `sum`. Pakai fungsi virtual kalau
satu daftar harus menyimpan tipe yang berbeda-beda sekaligus, seperti
bentuk-bentuk di Bab 25.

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

Untuk class, tipenya biasanya kamu tulis: `Stack<int>`. `Stack` saja
bukan tipe, hanya nama template-nya. `Stack<int>` dan
`Stack<std::string>` adalah dua class yang tidak berhubungan. Kamu tidak
bisa meng-assign yang satu ke yang lain, dan fungsi yang menerima
`Stack<int>&` tidak menerima `Stack<std::string>`.

Di dalam class, `T` dipakai seperti tipe lainnya: untuk vector-nya,
untuk parameter `push`, untuk hasil `pop`. Beberapa detail:

- `push` menerima `T value` sebagai nilai dan memindahkannya (move) ke
  dalam vector. Untuk variabel string, itu berarti satu copy saat
  panggilan lalu satu move yang murah, pola yang dipakai Bab 23 untuk
  constructor.
- `pop` mengeluarkan elemen terakhir dengan `std::move` sebelum
  menghapusnya. Pada stack yang kosong, `values_.back()` adalah
  undefined behaviour. Komentar di atas `pop` menjadikan hal itu
  tanggung jawab pemanggil. Bab 27 menunjukkan cara-cara bagi sebuah
  fungsi untuk menolak pekerjaan yang tidak bisa ia lakukan.
- Member function-nya ditulis di dalam class. Dengan begitu template-nya
  tetap di satu tempat, dan itu penting, seperti yang ditunjukkan bagian
  berikutnya.

### Membiarkan compiler menemukan T untuk class

*Detail; bagian ini boleh kamu lewati pada bacaan pertama.*

Kalau constructor punya argumen bertipe `T`, compiler bisa menemukan `T`
sendiri, sama seperti untuk fungsi. Ini disebut **class template
argument deduction**. `exercises/26/10-class-deduction.cpp` punya
sebuah `Box` kecil:

```cpp
int main() {
    std::vector numbers{3, 1, 4};        // std::vector<int>
    Box number(42);                      // Box<int>
    Box name(std::string("Keiko"));      // Box<std::string>
    Box text("Arif");                    // Box<const char*>, not a string

    std::cout << numbers.size() << " " << number.get() << " " << name.get().size() << "\n";
    std::cout << text.get() << "\n";
```

    3 42 5
    Arif

`Box` terakhir adalah jebakannya. `"Arif"` bukan `std::string`,
melainkan array karakter, yang berubah menjadi `const char*`. `Box` itu
berisi sebuah pointer, tanpa `size()` dan tanpa fungsi string lainnya.
Mencetaknya tetap berhasil, karena `<<` tahu cara mencetak
`const char*`, jadi kesalahannya bisa tetap tersembunyi untuk sementara.
`Stack` tidak punya constructor yang menerima nilai, jadi tidak ada yang
bisa dijadikan dasar deduksi, dan kamu harus menulis
`Stack<std::string>`.

::: note
Parameter template juga bisa berupa angka. `std::array<int, 3>` dari
Bab 14 adalah template class dengan sebuah tipe dan sebuah ukuran.
Ukurannya adalah bagian dari tipe: `std::array<int, 3>` dan
`std::array<int, 4>` adalah tipe yang berbeda, dan ukurannya harus sudah
diketahui saat meng-compile.
:::

## Dua hal yang perlu diketahui

- **Template ditaruh di header.** Compiler membutuhkan seluruh isinya
  untuk menulis versi bagi tipe baru. Template di dalam file `.cpp` hanya
  bisa dipakai di file itu.
- **Mulailah tanpa template.** Tulis fungsinya untuk tipe yang kamu
  butuhkan. Ubah menjadi template saat ada tipe kedua.

Aturan pertama itu pasti pernah mengejutkan semua orang.
`exercises/26/template-in-cpp/` memecah sebuah template dengan cara Bab
20 memecah fungsi biasa: deklarasinya di `largest.h`, isinya di
`largest.cpp`.

```bash
cd exercises/26/template-in-cpp
g++ -std=c++20 -Wall -Wextra -pedantic -o largest main.cpp largest.cpp
```

Output:

    /usr/bin/x86_64-linux-gnu-ld.bfd: /tmp/ccXXXXXX.o: in function `main':
    main.cpp:(.text+0x4d): undefined reference to `int largest<int>(std::vector<int, std::allocator<int> > const&)'
    collect2: error: ld returned 1 exit status

```bash
cd ../../..
```

Kedua file berhasil di-compile. Linker-nya yang gagal. Ikuti apa yang
terjadi:

1. `main.cpp` hanya melihat deklarasinya. Ia membutuhkan `largest<int>`,
   jadi ia meninggalkan catatan untuk linker: "seseorang harus
   menyediakan `largest<int>`".
2. `largest.cpp` punya isinya, tetapi tidak ada yang memanggil `largest`
   dengan tipe apa pun di file itu. Template yang tidak diinstansiasi
   tidak menghasilkan kode, jadi `largest.cpp` tidak menyediakan apa-apa.
3. Linker menemukan catatan itu tetapi tidak menemukan fungsinya, lalu
   melaporkan `undefined reference`.

Perbaikannya adalah memindahkan isinya ke `largest.h` dan menghapus
`largest.cpp`. Karena itulah solusi bab ini, juga template class di
standard library, seluruhnya ada di header.

::: try-this
Panggil `contains(names, "Budi")`, tanpa `std::string`, di
`exercises/26/01-template.cpp`. Baca pesannya: compiler menemukan dua
jawaban yang berbeda untuk `T`.
:::

::: try-this
Di `exercises/26/08-standard-concepts.cpp`, ganti
`std::equality_comparable` dengan `std::totally_ordered`. `Point` punya
`==` tetapi tidak punya `<`. Baca pesannya dan temukan baris yang
menyebutkan concept-nya.
:::

::: try-this
Perbaiki `exercises/26/template-in-cpp/` dengan memindahkan isi
`largest` ke header. Lalu compile `main.cpp` saja.
:::

## PR

::: homework
### Soal 1 — Terbesar

Buka `exercises/26/homework/01-largest.cpp`. Ubah `largest` menjadi
template, lalu coba dengan `int`, `double`, dan `std::string`. Begitu
`largest` menjadi template, panggilan `largest({4, 9, 2})` di `main`
tidak bisa di-compile lagi: compiler tidak bisa menemukan `T` dari
kurung kurawal saja. Tulis `largest(std::vector<int>{4, 9, 2})`.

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
