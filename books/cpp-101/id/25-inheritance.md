# 25. Pewarisan

Sebuah program gambar punya lingkaran, persegi panjang, dan bentuk lain
yang akan menyusul. Cara menghitung luasnya berbeda-beda, tetapi program
ingin memperlakukan semuanya dengan cara yang sama. **Pewarisan**
(inheritance) memungkinkan hal itu.

## Sebuah interface

**Base class** (class dasar) menyatakan apa yang bisa dilakukan semua
bentuk:

```cpp
class Shape {
public:
    virtual ~Shape() = default;
    virtual double area() const = 0;
    virtual std::string name() const = 0;
};
```

- `virtual` berarti: class yang dibangun di atas class ini boleh punya
  versinya sendiri.
- `= 0` berarti: di sini tidak ada versinya, jadi class turunannya
  **harus** punya. Fungsi seperti itu disebut **pure virtual**, dan class
  yang memilikinya disebut **abstract**. Kamu tidak bisa membuat `Shape`
  begitu saja, dan itu masuk akal, karena bentuk yang tidak jelas
  jenisnya tidak punya luas.
- Destructor virtual diperlukan saat object dihancurkan lewat pointer ke
  base class. Beri setiap base class satu destructor virtual.

**Derived class** (class turunan) mengisi sisanya:

```cpp
class Circle : public Shape {
public:
    explicit Circle(double radius) : radius_(radius) {}
    double area() const override { return std::numbers::pi * radius_ * radius_; }
    std::string name() const override { return "circle"; }

private:
    double radius_;
};
```

Baca `: public Shape` sebagai "adalah sebuah bentuk". `override`
memberi tahu compiler bahwa kamu bermaksud mengganti sebuah fungsi
virtual. Kalau nama atau tipenya tidak cocok, kamu mendapat error.
Selalu tulis `override`.

## Satu panggilan, banyak perilaku

```cpp
void print(const Shape& shape) {
    std::cout << std::format("{}: {:.2f}\n", shape.name(), shape.area());
}
```

```cpp
std::vector<std::unique_ptr<Shape>> shapes;
shapes.push_back(std::make_unique<Circle>(1.5));
shapes.push_back(std::make_unique<Rectangle>(4, 2.5));

for (const auto& shape : shapes) {
    print(*shape);
}
```

    circle: 7.07
    rectangle: 10.00

`print` hanya mengenal `Shape`. `area` mana yang dijalankan baru
ditentukan saat program berjalan, menurut tipe object yang sebenarnya.
Ini disebut **polymorphism**. Bentuk baru tidak memerlukan perubahan di
`print` atau di loop-nya.

Ini hanya bekerja lewat reference atau pointer. Sebuah
`std::vector<Shape>` harus menyimpan `Shape` biasa, dan itu tidak bisa
dibuat. Karena itulah vector-nya menyimpan `unique_ptr`.

## Base class dengan data

Base class juga boleh punya data dan fungsi biasa, yang otomatis dimiliki
oleh class turunannya:

```cpp
class Monster {
public:
    Monster(std::string name, int health) : name_(std::move(name)), health_(health) {}
    virtual ~Monster() = default;

    virtual int attack() const { return 5; }

    void hurt(int damage) { health_ -= damage; }
    bool alive() const { return health_ > 0; }
    const std::string& name() const { return name_; }

private:
    std::string name_;
    int health_;
};

class Slime : public Monster {
public:
    Slime() : Monster("Slime", 20) {}
};

class Dragon : public Monster {
public:
    Dragon() : Monster("Dragon", 120) {}
    int attack() const override { return 4 * Monster::attack(); }
};
```

    Slime attacks with 5, but it is defeated
    Dragon attacks with 20

- Constructor `Slime` memanggil constructor `Monster` di initialiser
  list-nya.
- `attack` adalah fungsi virtual yang punya versi default. `Slime`
  memakainya apa adanya, `Dragon` menggantinya dan memanggil versi
  aslinya dengan `Monster::attack()`.
- `hurt` tidak virtual. Cara kerjanya sama untuk semua monster.

## Pewarisan atau member?

Pakai pewarisan untuk "adalah": lingkaran *adalah* sebuah bentuk. Pakai
member untuk "punya": mobil *punya* mesin, jadi `Car` mendapat member
bertipe `Engine`. Kalau ragu, pakai member. Pohon keluarga class yang
dalam sulit diubah.

Kalau semua tipenya sudah diketahui sebelumnya, ada cara lain.
`std::variant<Circle, Rectangle>` menyimpan tepat satu dari tipe-tipe
yang disebutkan, tanpa base class dan tanpa pointer. Lihat
`exercises/25/03-variant.cpp` untuk program yang sama dengan gaya itu.

::: try-this
Tambahkan class `Ghost` ke `exercises/25/02-base-data.cpp` yang
menyerang dengan 15. Bagian program mana saja yang tidak perlu kamu
sentuh?
:::

## PR

::: homework
### Soal 1 — Hewan

Buka `exercises/25/homework/01-animals.cpp`. Tulis class abstract
`Animal` dengan `sound()`, dan dua hewan. Masukkan keduanya ke satu
vector dan buat masing-masing mengeluarkan suaranya.

### Soal 2 — Fungsi yang salah

`exercises/25/homework/02-missing-override.cpp` seharusnya mencetak
`half price: 50`, tetapi yang dicetak 100. Baca warning dari compiler,
jelaskan apa yang terjadi, dan perbaiki.

### Soal 3 — Segitiga

Buka `exercises/25/homework/03-add-triangle.cpp`. Tambahkan `Triangle`.
Luasnya adalah alas kali tinggi dibagi 2. Lalu cetak luas total semua
bentuk.

### Tantangan — Strategi

Buka `exercises/25/homework/04-game-of-strategies.cpp`. Buat para pemain
komputer bermain batu, kertas, gunting melawan satu sama lain. Tulis
class abstract `Player` dengan `choose()`, dan paling sedikit dua
strategi, misalnya "selalu batu" dan "acak". Mainkan 1000 ronde dan
cetak skornya.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](25-inheritance-solutions.html).
