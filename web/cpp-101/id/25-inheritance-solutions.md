# 25. Pewarisan — Solusi PR

File solusinya ada di `exercises/25/homework/solutions/`.

## Soal 1 — Hewan

**Cara memikirkannya.** Mulailah dari apa yang bisa dilakukan setiap
hewan, dan tidak lebih: mengeluarkan suara. Fungsi itu masuk ke base
class sebagai pure virtual, karena tidak ada suara yang dikeluarkan oleh
hewan yang tidak jelas jenisnya. Setiap hewan lalu menulis versinya
sendiri dengan `override`. Vector-nya menyimpan
`std::unique_ptr<Animal>`, supaya kucing dan sapi muat di daftar yang
sama.

```cpp
class Animal {
public:
    virtual ~Animal() = default;
    virtual std::string sound() const = 0;
};

class Cat : public Animal {
public:
    std::string sound() const override { return "meow"; }
};

class Cow : public Animal {
public:
    std::string sound() const override { return "moo"; }
};
```

    meow
    moo

Loop di `main` tidak pernah menyebut `Cat` atau `Cow`. Hanya dua baris
yang membuat hewannya yang menyebutnya. Hewan ketiga memerlukan satu
class baru dan satu `push_back` baru.

**Kesalahan umum.**

- Lupa menulis `public` di `class Cat : public Animal`. Untuk `class`,
  pewarisan bersifat private kecuali kamu menyatakan lain. Akibatnya,
  tidak ada kode di luar `Cat` yang boleh tahu bahwa kucing adalah
  hewan, sehingga pointer ke `Cat` tidak bisa menjadi pointer ke
  `Animal`, dan `push_back` tidak bisa di-compile.
- Memberi `Animal` sebuah `sound()` yang mengembalikan `""`. Ini
  berhasil di-compile, tetapi hewan baru yang lupa menulis `sound`
  miliknya tetap diam dan tidak ada yang sadar. Dengan `= 0`, compiler
  yang menyadarinya.

`exercises/25/homework/solutions/01-animals-wrong.cpp` membuat kesalahan
pertama, `class Cat : Animal`. Baris-baris pertama pesannya
(dipersingkat):

    exercises/25/homework/solutions/01-animals-wrong.cpp: In function ‘int main()’:
    exercises/25/homework/solutions/01-animals-wrong.cpp:25:19: error: no matching function for call to ‘std::vector<std::unique_ptr<Animal> >::push_back(std::__detail::__unique_ptr_t<Cat>)’
       25 |     farm.push_back(std::make_unique<Cat>());
          |     ~~~~~~~~~~~~~~^~~~~~~~~~~~~~~~~~~~~~~~~

Pesannya sama sekali tidak menyebut `public`. Pesan itu mengatakan bahwa
compiler tidak menemukan `push_back` yang menerima pointer ke `Cat`.
Kalau konversi dari derived class ke base class-nya gagal, periksa baris
yang berisi titik dua. Nama tipe persisnya di pesan itu berbeda-beda
antarversi g++.

## Soal 2 — Fungsi yang salah

Compiler mengatakan:

    exercises/25/homework/02-missing-override.cpp:12:20: warning: ‘virtual double Discount::apply(double) const’ was hidden [-Woverloaded-virtual=]
       12 |     virtual double apply(double price) const { return price; }
          |                    ^~~~~
    exercises/25/homework/02-missing-override.cpp:17:12: note:   by ‘double HalfPrice::apply(double)’
       17 |     double apply(double price) { return price / 2; }
          |            ^~~~~

**Cara memikirkannya.** Base class punya `apply(double) const`. Class
turunannya punya `apply(double)` tanpa `const`. Bagi C++, keduanya
adalah dua fungsi yang berbeda, jadi tidak ada yang diganti. `show`
memanggil fungsi yang dikenalnya, yang mengembalikan harga penuh.

Baca warning-nya kata demi kata. "Was hidden" berarti: `HalfPrice` punya
fungsi dengan nama yang sama, tetapi signature-nya tidak sama. Catatan
`by ...` menyebutkan fungsi itu, di baris 17. `const`
setelah daftar parameter adalah bagian dari signature, sama seperti
tipe parameternya. Warning `-Woverloaded-virtual` termasuk dalam `-Wall`
sejak g++ 13. Tanpa `-Wall`, tidak ada pesan sama sekali, dan programnya
mencetak 100.

Telusuri panggilannya:

| Langkah | Apa yang terjadi |
|---|---|
| `show(HalfPrice{})` | `discount` merujuk ke sebuah `HalfPrice`, dengan static type `const Discount&` |
| `discount.apply(100)` | object-nya `const`, jadi hanya fungsi `const` yang bisa dipanggil |
| cari `apply` di tabel `HalfPrice` | tidak ada pengganti untuk `apply(double) const`, jadi isinya masih milik `Discount` |
| hasil | 100 |

Perbaikannya adalah menambahkan `const`, sekaligus `override`:

```cpp
class HalfPrice : public Discount {
public:
    double apply(double price) const override { return price / 2; }
};
```

    half price: 50

Dengan `override` di kode aslinya, ini akan menjadi error, bukan sekadar
warning. Itulah gunanya `override`.

**Kesalahan umum.**

- Menghapus `const` dari base class, bukan menambahkannya ke class
  turunan. Warning-nya memang hilang, tetapi sekarang `show` dengan
  `const Discount&`-nya sama sekali tidak bisa memanggil `apply`.

## Soal 3 — Segitiga

**Cara memikirkannya.** Tiru bentuk `Square`: sebuah constructor yang
menyimpan ukurannya, `area`, dan `name`. Signature-nya harus persis sama
dengan yang ada di `Shape`, termasuk `const`. Tulis `override` di
keduanya, maka compiler yang memeriksanya untukmu.

```cpp
class Triangle : public Shape {
public:
    Triangle(double base, double height) : base_(base), height_(height) {}
    double area() const override { return base_ * height_ / 2; }
    std::string name() const override { return "triangle"; }

private:
    double base_;
    double height_;
};
```

Totalnya memakai pola jumlah: sebuah variabel sebelum loop dan
`total += shape->area();` di dalamnya.

```cpp
double total = 0;
for (const auto& shape : shapes) {
    std::cout << std::format("{}: {:.2f}\n", shape->name(), shape->area());
    total += shape->area();
}
std::cout << std::format("total: {:.2f}\n", total);
```

    square: 9.00
    triangle: 12.00
    total: 21.00

`total` bertipe `double`, sama seperti luasnya. Dengan `int total`,
setiap `+=` akan membuang pecahannya, dan segitiga dengan luas 7.5 akan
dihitung sebagai 7.

**Kesalahan umum.**

- Lupa menulis `const` di `area`, dan juga `override`. Akibatnya class
  itu tidak menggantikan `area() const`, dan tetap abstract.
- `int total = 0;`, yang membuang pecahan setiap luas.

`exercises/25/homework/solutions/03-add-triangle-wrong.cpp` membuat
kesalahan pertama. Hanya baris output compiler yang penting yang
ditampilkan:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o add-triangle-wrong exercises/25/homework/solutions/03-add-triangle-wrong.cpp
```

Output:

    exercises/25/homework/solutions/03-add-triangle-wrong.cpp:16:20: warning: ‘virtual double Shape::area() const’ was hidden [-Woverloaded-virtual=]
       16 |     virtual double area() const = 0;
    /usr/include/c++/15/bits/unique_ptr.h:1084:30: error: invalid new-expression of abstract class type ‘Triangle’
    exercises/25/homework/solutions/03-add-triangle-wrong.cpp:20:7: note:   because the following virtual functions are pure within ‘Triangle’:
    exercises/25/homework/solutions/03-add-triangle-wrong.cpp:16:20: note:     ‘virtual double Shape::area() const’
       16 |     virtual double area() const = 0;

Warning-nya adalah penyebabnya: fungsi tanpa `const` menyembunyikan
fungsi yang ada di `Shape`. Error-nya adalah akibatnya: `area() const`
masih pure di `Triangle`, jadi `Triangle` abstract dan `make_unique`
tidak bisa membuatnya. Kalau muncul dua pesan, pesan pertama sering
menjadi alasan pesan kedua.

## Tantangan — Strategi

**Cara memikirkannya.** Permainan ini hanya perlu satu hal dari seorang
pemain: sebuah langkah. Bagaimana pemain itu memutuskan adalah urusannya
sendiri. Solusinya menambahkan fungsi kedua, `see`, yang memberi tahu
pemain apa yang tadi dilakukan lawannya. Pemain yang tidak peduli
mewarisi versi kosongnya.

```cpp
class Player {
public:
    virtual ~Player() = default;
    virtual Move choose() = 0;
    virtual void see(Move) {}  // called with the opponent's move
};

class AlwaysRock : public Player {
public:
    Move choose() override { return Move::rock; }
};

class Random : public Player {
public:
    Move choose() override { return static_cast<Move>(pick_(generator_)); }

private:
    std::mt19937 generator_{std::random_device{}()};
    std::uniform_int_distribution<int> pick_{0, 2};
};

// Plays what would have won the round before.
class BeatLast : public Player {
public:
    Move choose() override { return next_; }
    void see(Move move) override { next_ = winner_against(move); }

private:
    Move next_ = Move::paper;
};
```

Beberapa pilihan dalam desain ini:

- `choose` adalah pure virtual: setiap pemain harus memutuskan dengan
  suatu cara. `see` punya badan fungsi kosong: kebanyakan pemain boleh
  mengabaikannya. Sebuah base class boleh mencampur kedua jenis itu.
- `choose` tidak `const`. `Random` mengubah generator-nya di setiap
  panggilan, dan `BeatLast` bisa saja menyimpan riwayat. Fungsi `const`
  akan melarang hal itu.
- Generator-nya adalah member `Random`, dibuat sekali saja.
  `std::mt19937` baru di setiap panggilan `choose` akan lebih mahal dan
  tidak memberi keuntungan apa pun.

Fungsi yang menjalankan permainan hanya memakai `Player&`:

```cpp
void play(Player& a, Player& b, int rounds) {
    int wins_a = 0;
    int wins_b = 0;
    for (int i = 0; i < rounds; ++i) {
        Move move_a = a.choose();
        Move move_b = b.choose();
        if (move_a == winner_against(move_b)) {
            ++wins_a;
        } else if (move_b == winner_against(move_a)) {
            ++wins_b;
        }
        a.see(move_b);
        b.see(move_a);
    }
    std::cout << wins_a << " : " << wins_b << "\n";
}
```

Salah satu hasil jalannya:

    0 : 1000
    337 : 356

Baris pertama adalah `AlwaysRock` melawan `BeatLast`. Telusuri beberapa
ronde pertama:

| Ronde | `AlwaysRock` | `BeatLast` (`next_`) | Pemenang | `BeatLast` melihat | `next_` baru |
|---|---|---|---|---|---|
| 1 | batu | kertas | BeatLast | batu | kertas |
| 2 | batu | kertas | BeatLast | batu | kertas |
| 3 | batu | kertas | BeatLast | batu | kertas |

`BeatLast` mulai dengan kertas, yang kebetulan mengalahkan batu, dan sejak
itu ia selalu memainkan langkah yang mengalahkan langkah terakhir
lawannya. Melawan pemain yang tidak pernah berganti langkah, cara itu
memenangkan setiap ronde. Kalau ia mulai dengan gunting, ia akan kalah
di ronde pertama dan menang di semua ronde lainnya. Melawan langkah
acak, tidak ada strategi yang lebih unggul: baris kedua berbeda dari
satu jalan ke jalan berikutnya, dan kedua angkanya tetap sekitar
sepertiga dari 1000.

`play` menerima `Player&`, jadi di sini `unique_ptr` tidak diperlukan.
Para pemainnya adalah variabel biasa di `main`, dan mereka hidup sampai
`main` selesai. `unique_ptr` baru diperlukan kalau program membuat
pemain yang tipenya baru diketahui saat berjalan, misalnya dari command
line.

**Kesalahan umum.**

- Memanggil `see` sebelum kedua pemain memilih. Akibatnya `b` akan
  melihat langkah `a` sebelum memilih, dan `BeatLast` bisa curang. Loop-nya
  lebih dulu mengambil kedua langkah, baru kemudian memberi tahu
  masing-masing pemain langkah lawannya.
- Menulis `play(Player a, Player b, ...)`. `Player` abstract, jadi ini
  tidak bisa di-compile. Kalau tidak abstract, para pemainnya akan
  terkena slicing dan bermain dengan versi base class.
