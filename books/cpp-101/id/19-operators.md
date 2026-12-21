# 19. Operator untuk tipemu sendiri

Kamu bisa menulis `a + b` untuk angka dan string, mencetaknya dengan
`<<`, dan membandingkannya dengan `==`. Tipe buatanmu sendiri juga bisa.

Tanpa operator, sebuah struct tetap bisa melakukan semuanya, lewat
fungsi yang punya nama: `add(a, b)`, `equal(a, b)`, `print(point)`. Itu
berjalan, tetapi kurang enak dibaca, dan library tidak bisa memakai
fungsi-fungsimu. Sebuah `std::set` tidak mengenal fungsi bernama
`less_than`. Ia memakai `<`. Begitu tipemu punya operator, tipe itu bisa
dipakai di mana pun angka atau string bisa dipakai.

## Operator adalah fungsi

`a + b` untuk tipemu sendiri memanggil fungsi bernama `operator+`.
Definisikan fungsi itu dan operatornya bisa dipakai.

Dari `exercises/19/01-point.cpp`:

```cpp
struct Point {
    int x = 0;
    int y = 0;

    bool operator==(const Point&) const = default;
};

Point operator+(const Point& a, const Point& b) {
    return {a.x + b.x, a.y + b.y};
}

std::ostream& operator<<(std::ostream& out, const Point& point) {
    return out << "(" << point.x << ", " << point.y << ")";
}
```

```cpp
Point player{2, 3};
Point step{1, 0};

Point target = player + step;
std::cout << player << " + " << step << " = " << target << "\n";
std::cout << std::boolalpha << (target == Point{3, 3}) << "\n";
```

    (2, 3) + (1, 0) = (3, 3)
    true

`operator+` menerima dua titik dan mengembalikan titik baru. Keduanya
tidak diubah.

Dua fungsi lainnya juga baru. Kamu belum perlu menulisnya sendiri;
masing-masing punya bagiannya sendiri di bawah:

- `bool operator==(const Point&) const = default;` adalah member
  function di dalam struct, seperti di Bab 18, dengan `const` karena
  hanya membaca. `= default` meminta compiler menulis isinya: dua titik
  sama kalau semua member-nya sama. Parameternya tidak bernama, karena
  kamu tidak menulis isi fungsi yang memakainya. Bagian "Membandingkan"
  di bawah menjelaskan lebih lanjut.
- `operator<<` adalah fungsi yang dipanggil oleh `std::cout << player`.
  `std::ostream&` adalah tipe `std::cout`, diterima dan dikembalikan
  sebagai reference. Bagian "Mencetak" di bawah menjelaskannya baris
  demi baris. Sampai saat itu, salin saja sebagai pola.

Saat compiler melihat `player + step` dan keduanya `Point`, ia mencari
fungsi `operator+` yang menerima dua `Point`, lalu memanggilnya. Baris
itu artinya persis sama dengan `operator+(player, step)`. Operator tidak
menambahkan kemampuan baru ke bahasanya. Operator hanyalah cara yang
lebih pendek untuk memanggil fungsi.

Beberapa aturan tetap berlaku, apa pun yang kamu definisikan:

- Kamu tidak bisa membuat operator baru, misalnya `**` atau `<>`.
- Kamu tidak bisa mengubah prioritasnya. `a + b * c` selalu menghitung
  `b * c` lebih dulu, untuk tipemu juga.
- Setidaknya satu sisi harus tipemu sendiri. Kamu tidak bisa
  mendefinisikan ulang `+` untuk dua `int`.

## Compound assignment

`+=` mengubah sisi kiri. Karena ia mengubah object-nya, operator ini
ditulis sebagai member function, di dalam struct. `+` kemudian bisa
dibangun darinya.

Dari `exercises/19/03-plus-equals.cpp`:

```cpp
struct Point {
    int x = 0;
    int y = 0;

    Point& operator+=(const Point& other) {
        x += other.x;
        y += other.y;
        return *this;
    }

    bool operator==(const Point&) const = default;
};
```

```cpp
Point operator+(Point a, const Point& b) {
    a += b;
    return a;
}

Point operator*(const Point& point, int factor) {
    return {point.x * factor, point.y * factor};
}
```

```cpp
Point player;
Point step{1, 2};
for (int i = 0; i < 3; ++i) {
    player += step;
    std::cout << player << "\n";
}

Point jump = step * 3;
std::cout << "step * 3 = " << jump << "\n";
std::cout << "operator+ by name: " << operator+(step, step) << "\n";
std::cout << std::boolalpha << (player == jump) << "\n";
```

    (1, 2)
    (2, 4)
    (3, 6)
    step * 3 = (3, 6)
    operator+ by name: (2, 4)
    true

- Di dalam member `operator+=`, `x` dan `y` adalah member sisi kiri.
  `other` adalah sisi kanan.
- `return *this;` mengembalikan object itu sendiri, sebagai reference.
  `this` adalah pointer ke object tersebut, dan Bab 21 menjelaskan
  `*`-nya. Mengembalikannya adalah konvensi, karena `int` juga bekerja
  seperti itu: `(a += b) += c` valid.
- `operator+` menerima parameter pertamanya, `a`, sebagai nilai. Salinan
  itu persis titik baru yang harus dikembalikannya, jadi ia menambahkan
  `b` ke salinan itu lalu mengembalikannya. Aturan penjumlahannya
  sekarang ditulis sekali saja, di `+=`.
- `operator*` menerima sebuah titik dan sebuah `int`, jadi `step * 3`
  bisa dipakai. `3 * step` tidak bisa, karena urutan parameternya
  penting. Kalau kamu menginginkannya, dibutuhkan fungsi kedua,
  `operator*(int, const Point&)`.
- Pemanggilan `operator+(step, step)` menunjukkan fungsi di balik `+`.
  Tidak ada yang menulisnya seperti itu, tetapi itu bisa di-compile.

## Membandingkan

`= default` meminta compiler menuliskan perbandingannya: dua titik sama
kalau semua member-nya sama. `!=` kemudian juga bisa dipakai.

Tanpa itu, `==` sama sekali tidak ada. C++ tidak membandingkan struct
dengan sendirinya, karena membandingkan setiap member tidak selalu
benar. Dua rekening bisa dianggap "sama" kalau nomor rekeningnya cocok,
meskipun saldonya berbeda. Dari `exercises/19/04-no-equals.cpp`:

    exercises/19/04-no-equals.cpp: In function ‘int main()’:
    exercises/19/04-no-equals.cpp:15:14: error: no match for ‘operator==’ (operand types are ‘Point’ and ‘Point’)
       15 |     return a == b;
          |            ~ ^~ ~
          |            |    |
          |            |    Point
          |            Point

"No match for `operator==`" adalah pesan yang sama seperti untuk
`Day + 1` di Bab 17. Setiap kali kamu melihat "no match for operator",
compiler sudah mencari fungsi dengan nama itu dan tipe parameter itu,
dan tidak menemukannya.

Untuk urutan, ada `operator<=>`, yang dijuluki **spaceship operator**.
Dengan `= default`, satu baris memberimu keenam perbandingan sekaligus:
`<`, `<=`, `>`, dan `>=`, juga `==` dan `!=`.

Dari `exercises/19/02-version.cpp`:

```cpp
struct Version {
    int major_number = 0;
    int minor_number = 0;
    int patch = 0;

    auto operator<=>(const Version&) const = default;
};
```

```cpp
std::vector<Version> versions = {{1, 10, 0}, {1, 2, 5}, {1, 2, 0}};
std::ranges::sort(versions);
for (const auto& [a, b, c] : versions) {
    std::cout << a << "." << b << "." << c << "\n";
}
std::cout << std::boolalpha << (versions[0] < versions[1]) << "\n";
```

    1.2.0
    1.2.5
    1.10.0
    true

Operator ini membandingkan member **sesuai urutan penulisannya**.
Perbedaan pertama yang menentukan. Jadi taruh member yang paling penting
di urutan pertama. Operator ini baru ada di C++20 dan membutuhkan
`#include <compare>`.

Tipe kembaliannya ditulis `auto`: compiler yang menentukannya, sama
seperti untuk variabel yang dideklarasikan dengan `auto`. Tipenya
adalah hasil perbandingan, yang ditunjukkan oleh "`a <=> b` sendiri" di
bawah.

Begini cara ia memutuskan antara 1.2.5 dan 1.10.0:

| Member | Kiri | Kanan | Hasil |
|---|---|---|---|
| `major_number` | 1 | 1 | sama, lanjut |
| `minor_number` | 2 | 10 | lebih kecil: berhenti di sini |
| `patch` | 5 | 0 | tidak dilihat |

Itulah urutan angka, dan itulah yang dibutuhkan versi. Teks diurutkan
dengan cara lain, satu karakter demi satu karakter.

Dari `exercises/19/05-version-strings.cpp`:

```cpp
std::vector<std::string> texts = {"1.10.0", "1.2.5", "1.9.0"};
std::ranges::sort(texts);
for (const std::string& text : texts) {
    std::cout << text << "  ";
}
std::cout << "(as text)\n";

std::vector<Version> versions = {{1, 10, 0}, {1, 2, 5}, {1, 9, 0}};
std::ranges::sort(versions);
for (const auto& [a, b, c] : versions) {
    std::cout << a << "." << b << "." << c << "  ";
}
std::cout << "(as Version)\n";
```

    1.10.0  1.2.5  1.9.0  (as text)
    1.2.5  1.9.0  1.10.0  (as Version)

Sebagai teks, "1.10.0" muncul paling awal, karena pada karakter ketiga
`'1'` lebih kecil daripada `'2'` dan `'9'`. Sisa teksnya tidak dilihat.
Sebagai `Version`, 10 dibandingkan dengan 2 dan 9 sebagai angka. Ini bug
yang umum di program yang menyimpan versi atau tanggal sebagai teks.

`a <=> b` sendiri menghasilkan nilai yang menyatakan "lebih kecil",
"sama", atau "lebih besar". Kamu bisa membandingkannya dengan 0:

```cpp
Version old_one{1, 2, 5};
Version new_one{1, 10, 0};
auto result = old_one <=> new_one;
std::cout << std::boolalpha;
std::cout << "less: " << (result < 0) << ", equal: " << (result == 0)
          << ", greater: " << (result > 0) << "\n";
```

    less: true, equal: false, greater: false

Kamu jarang menulis
`<=>` sendiri. Compiler memakainya untuk menjawab `a < b`, `a >= b`, dan
yang lainnya. Kamu mendefinisikannya sekali dan mendapat `<`, `<=`,
`>`, dan `>=` darinya. `<=>` yang di-default juga memberi `==` dan `!=`,
jadi `Version` tidak butuh `operator==` sendiri.

## Set dan map dari tipemu sendiri

Dengan adanya urutan, tipemu bisa diurutkan, dan bisa menjadi key sebuah
`std::map` atau elemen sebuah `std::set`. Map menjaga key-nya tetap
terurut, jadi ia harus bisa membandingkan dua key.

Dari `exercises/19/06-map-key.cpp`:

```cpp
struct Point {
    int x = 0;
    int y = 0;

    auto operator<=>(const Point&) const = default;
};

int main() {
    std::map<Point, std::string> pieces;
    pieces[{4, 0}] = "king";
    pieces[{0, 0}] = "rook";
    pieces[{3, 0}] = "queen";
    pieces[{0, 1}] = "pawn";

    for (const auto& [square, piece] : pieces) {
        std::cout << "(" << square.x << ", " << square.y << ") " << piece << "\n";
    }
    std::cout << std::boolalpha << pieces.contains({3, 0}) << "\n";
```

    (0, 0) rook
    (0, 1) pawn
    (3, 0) queen
    (4, 0) king
    true

Kotak-kotaknya keluar terurut berdasarkan `x` lebih dulu, lalu `y`,
karena itulah urutan member-nya. `pieces[{4, 0}]` membuat `Point` dari
kurung kurawal itu, sama seperti `{"Emma", 474}` membuat sebuah `Book`.

Tanpa `<=>`, map tidak bisa bekerja, dan error-nya panjang. Dari
`exercises/19/07-no-order.cpp` (dipersingkat: baris yang berakhir
dengan `...` dipotong, dan note setelah error-nya dihilangkan):

    In file included from /usr/include/c++/15/bits/stl_tree.h:67,
                     from /usr/include/c++/15/map:64,
                     from exercises/19/07-no-order.cpp:7:
    /usr/include/c++/15/bits/stl_function.h: In instantiation of ‘constexpr bool std::less<_Tp>::operator()(const _Tp&, const _Tp&) co...
    /usr/include/c++/15/bits/stl_map.h:554:32:   required from ‘std::map<_Key, _Tp, _Compare, _Alloc>::mapped_type& std::map<_Key, _Tp...
      554 |         if (__i == end() || key_comp()(__k, (*__i).first))
          |                             ~~~~~~~~~~^~~~~~~~~~~~~~~~~~~
    exercises/19/07-no-order.cpp:17:18:   required from here
       17 |     pieces[{4, 0}] = "king";
          |                  ^
    /usr/include/c++/15/bits/stl_function.h:408:20: error: no match for ‘operator<’ (operand types are ‘const Point’ and ‘const Point’...
      408 |       { return __x < __y; }
          |                ~~~~^~~~~

Sebagian besar isinya ada di dalam library. Dua baris yang penting:

- `required from here` menunjuk ke barismu, `pieces[{4, 0}] = "king";`.
  Dari situlah masalahnya dimulai.
- `error: no match for 'operator<'` menyatakan apa yang kurang. Map
  membandingkan key dengan `<`, dan `Point` tidak punya.

Begitulah cara membaca pesan panjang apa pun tentang kode library: cari
baris `error:` untuk alasannya, dan baris di file-mu sendiri untuk
tempatnya. Nama file di bawah `/usr/include` milik library.
Kesalahannya hampir tidak pernah ada di sana.

## Mencetak

`std::cout << point` memanggil `operator<<` dengan dua argumen: output
dan titiknya.

```cpp
std::ostream& operator<<(std::ostream& out, const Point& point) {
    return out << "(" << point.x << ", " << point.y << ")";
}
```

`std::ostream` adalah tipe dari `std::cout`. Parameternya berupa
reference, karena output tidak bisa disalin. Fungsinya mengembalikan
output yang sama, dan itulah yang membuat `std::cout << a << b` bisa
ditulis. Bentuk fungsi ini selalu sama, jadi gunakan sebagai pola.

`std::cout << player << " + " << step` dibaca dari kiri ke kanan, satu
`<<` setiap kali:

1. `std::cout << player` memanggil fungsimu, yang mengembalikan
   `std::cout`.
2. Hasil itu `<< " + "` mencetak teksnya dan mengembalikan `std::cout`
   lagi.
3. Hasil itu `<< step` memanggil fungsimu sekali lagi.

Setiap langkah butuh output dari langkah sebelumnya, itulah sebabnya
fungsi itu harus mengembalikannya.

`operator<<` tidak bisa menjadi member function dari `Point`. Operator
member selalu punya tipemu di sisi kiri, dan di sini sisi kirinya adalah
output. Jadi operator ini ditulis di luar struct, dengan output di urutan
pertama.

Berikut yang terjadi tanpa kedua `&` itu. Dari
`exercises/19/08-ostream-copy.cpp`:

```cpp
std::ostream operator<<(std::ostream out, const Point& point) {
    return out << "(" << point.x << ", " << point.y << ")";
}
```

Baris-baris pertama pesannya (dipersingkat: baris yang berakhir dengan
`...` dipotong, dan note setelahnya dihilangkan):

    exercises/19/08-ostream-copy.cpp: In function ‘std::ostream operator<<(std::ostream, const Point&)’:
    exercises/19/08-ostream-copy.cpp:15:53: error: use of deleted function ‘std::basic_ostream<_CharT, _Traits>::b...

"Deleted function" adalah fungsi yang dilarang oleh tipenya.
`std::ostream` melarang copy, karena salinan dari output terminal tidak
masuk akal. Dua salinan yang menulis ke layar yang sama, masing-masing
dengan pengaturannya sendiri, akan saling mengganggu. Menerima `out`
sebagai nilai, atau mengembalikannya sebagai nilai, berarti membuat
copy, jadi compiler menolak.

Karena file juga merupakan output, fungsi yang sama juga bekerja dengan
file stream di Bab 28: `file << point` menulis sebuah titik ke file.

::: note
`std::format("{}", point)` tidak memakai `operator<<`. Library harus
diberi tahu secara terpisah cara memformat tipemu, dan tanpa itu
pemanggilannya tidak bisa di-compile ("std::formatter must be
specialized"). Sampai saat itu, cetak tipemu dengan `<<`, atau tulis
fungsi `to_string` yang mengembalikan teksnya.
:::

## Kapan mendefinisikan operator

Hanya kalau semua orang akan menebak dengan benar apa yang dilakukannya.
Menjumlahkan dua jumlah uang itu jelas. Menjumlahkan dua pemain tidak.
Dalam kasus itu, fungsi yang punya nama lebih baik.

| Tipe | Operator | Ide yang baik? |
|---|---|---|
| `Point` | `a + b`, `a == b` | ya, seperti di matematika |
| `Money` | `a + b`, `a * 3` | ya; `a * b` tidak, uang dikali uang tidak ada artinya |
| `Date` | `a < b` | ya, lebih awal atau lebih akhir |
| `Player` | `a + b` | tidak; tulis `merge_teams(a, b)` atau yang serupa |
| `Playlist` | `list + "song"` | tidak; `list.add("song")` lebih jelas |

Kalau kamu mendefinisikan satu operator dari sebuah keluarga,
definisikan juga yang lain yang sekeluarga dengannya. Tipe dengan `+`
sebaiknya punya `+=`. Tipe dengan `==` mendapat `!=` secara gratis. Tipe
dengan `<=>` mendapat keempat operator `<`, `<=`, `>`, `>=`, dan `<=>`
yang di-default juga memberi `==` dan `!=`.

Operator juga sebaiknya berperilaku seperti operator bawaan. `+` tidak
boleh mengubah argumennya, dan `==` harus memberi jawaban yang sama
kalau kedua sisinya ditukar. Pembaca mengandalkan hal itu tanpa
memeriksanya.

::: try-this
Di `exercises/19/01-point.cpp`, tambahkan `operator-` untuk `Point`, dan
cetak jarak dalam x dan y antara `target` dan `player`.
:::

::: try-this
Di `exercises/19/06-map-key.cpp`, tukar urutan `x` dan `y` di dalam
struct. Hati-hati: kurung kurawal mengisi member sesuai urutannya, jadi
setelah ditukar, `{4, 0}` mengisi `y` dengan 4 dan `x` dengan 0, dan
setiap bidak pindah ke kotak lain. Supaya kotaknya tetap, tulis juga
setiap key dengan nama, dalam urutan member yang baru:
`pieces[{.y = 0, .x = 4}]`, begitu juga di pemanggilan `contains`.
Jalankan lagi dan lihat urutan bidak-bidaknya. Lalu pikirkan urutan
mana yang diinginkan program catur.
:::

## PR

::: homework
### Soal 1 — Uang

Buka `exercises/19/homework/01-money.cpp`. Jumlah uang disimpan dalam
sen. Definisikan `+`, `*` dengan bilangan bulat, dan `<<`, sehingga 1250
dicetak sebagai `12.50` dan 305 sebagai `3.05`.

### Soal 2 — Tanggal berurutan

Buka `exercises/19/homework/02-date.cpp`. Definisikan struct `Date` yang
bisa diurutkan, dan cetak tiga tanggal secara berurutan, dalam bentuk
`2026-03-09`.

### Soal 3 — Kotak yang dikunjungi

Buka `exercises/19/homework/03-set-of-points.cpp`. Sebuah robot mulai di
(0, 0) dan mengikuti gerakan: `R`, `L`, `U`, `D`. Berapa banyak kotak
berbeda yang dikunjunginya, termasuk yang pertama?

### Tantangan — Pecahan

Buka `exercises/19/homework/04-fraction.cpp`. Tulis class `Fraction` yang
selalu dalam bentuk paling sederhana: `Fraction(2, 4)` sama dengan
`Fraction(1, 2)`. Simpan tanda negatifnya di angka atas, supaya angka
bawahnya selalu positif: `Fraction(1, -2)` disimpan sebagai −1/2 dan
sama dengan `Fraction(-1, 2)`. Definisikan `+`, `*`, `==`, dan `<<`.
`std::gcd(a, b)` dari `<numeric>` memberikan faktor persekutuan terbesar.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](19-operators-solutions.html).
