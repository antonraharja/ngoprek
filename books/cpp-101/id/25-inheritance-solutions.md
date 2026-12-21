# 25. Pewarisan — Solusi PR

File solusinya ada di `exercises/25/homework/solutions/`.

## Soal 1 — Hewan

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

**Kesalahan umum.**

- Lupa menulis `public` di `class Cat : public Animal`. Akibatnya, kode
  di luar class tidak boleh tahu bahwa kucing adalah hewan, dan
  `push_back` tidak bisa di-compile.

## Soal 2 — Fungsi yang salah

Compiler mengatakan:

    exercises/25/homework/02-missing-override.cpp:12:20: warning: ‘virtual double Discount::apply(double) const’ was hidden [-Woverloaded-virtual=]
       12 |     virtual double apply(double price) const { return price; }
          |                    ^~~~~

**Cara memikirkannya.** Base class punya `apply(double) const`. Class
turunannya punya `apply(double)` tanpa `const`. Bagi C++, keduanya
adalah dua fungsi yang berbeda, jadi tidak ada yang diganti. `show`
memanggil fungsi yang dikenalnya, yang mengembalikan harga penuh.

```cpp
class HalfPrice : public Discount {
public:
    double apply(double price) const override { return price / 2; }
};
```

Dengan `override` di kode aslinya, ini akan menjadi error, bukan sekadar
warning. Itulah gunanya `override`.

## Soal 3 — Segitiga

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

    square: 9.00
    triangle: 12.00
    total: 21.00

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
class Copycat : public Player {
public:
    Move choose() override { return next_; }
    void see(Move move) override { next_ = winner_against(move); }

private:
    Move next_ = Move::paper;
};
```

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
    333 : 315

Setelah ronde pertama, `Copycat` selalu menang melawan pemain yang tidak
pernah berganti langkah. Melawan langkah acak, tidak ada strategi yang lebih
unggul.

`play` menerima `Player&`, jadi di sini `unique_ptr` tidak diperlukan.
Para pemainnya adalah variabel biasa.
