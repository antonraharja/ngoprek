# 19. Operator untuk tipemu sendiri — Solusi PR

File solusinya ada di `exercises/19/homework/solutions/`.

## Soal 1 — Uang

**Cara memikirkannya.** Hitung dalam sen dan pisahkan hanya saat
mencetak: `/ 100` dan `% 100`, dengan dua angka untuk sennya.

```cpp
Money operator+(Money a, Money b) {
    return {a.cents + b.cents};
}

Money operator*(Money money, int count) {
    return {money.cents * count};
}

std::ostream& operator<<(std::ostream& out, Money money) {
    return out << std::format("{}.{:02}", money.cents / 100, money.cents % 100);
}
```

    12.50
    40.55

Tidak ada operator untuk uang kali uang, karena itu tidak punya arti.
Dengan tidak mendefinisikannya, kesalahan itu menjadi error compile.

**Kesalahan umum.**

- `{}.{}` tanpa `:02`. Akibatnya 305 sen dicetak sebagai `3.5`.

## Soal 2 — Tanggal berurutan

**Cara memikirkannya.** `<=>` default membandingkan member dari atas ke
bawah. Untuk tanggal, urutannya harus tahun, bulan, hari.

```cpp
struct Date {
    int year = 0;
    int month = 1;
    int day = 1;

    auto operator<=>(const Date&) const = default;
};

std::ostream& operator<<(std::ostream& out, const Date& date) {
    return out << std::format("{:04}-{:02}-{:02}", date.year, date.month, date.day);
}
```

    2025-12-31
    2026-03-09
    2026-11-02

**Kesalahan umum.**

- Hari lebih dulu, seperti tanggal biasanya ditulis. Akibatnya 2 November
  akan muncul sebelum 9 Maret.

## Soal 3 — Kotak yang dikunjungi

**Cara memikirkannya.** "Berapa banyak yang berbeda" berarti set. Set
butuh urutan untuk elemennya, dan `<=>` default menyediakannya.

```cpp
Point robot;
std::set<Point> visited = {robot};
for (char move : moves) {
    switch (move) {
    case 'R':
        ++robot.x;
        break;
    case 'L':
        --robot.x;
        break;
    case 'U':
        ++robot.y;
        break;
    case 'D':
        --robot.y;
        break;
    }
    visited.insert(robot);
}
std::cout << visited.size() << " squares\n";
```

Robotnya mengunjungi 6 kotak dalam 7 gerakan.

**Kesalahan umum.**

- Melupakan kotak awal.

## Tantangan — Pecahan

**Cara memikirkannya.** Invariant-nya adalah "paling sederhana, dengan
penyebut positif". Tegakkan di constructor. Setiap hasil dibuat oleh
constructor, jadi setiap pecahan mematuhinya, dan membandingkan menjadi
sederhana: pecahan yang sama punya member yang sama.

```cpp
class Fraction {
public:
    // The bottom must not be 0.
    Fraction(int top, int bottom) {
        int divisor = std::gcd(top, bottom);
        if (bottom < 0) {
            divisor = -divisor;
        }
        top_ = top / divisor;
        bottom_ = bottom / divisor;
    }

    int top() const { return top_; }
    int bottom() const { return bottom_; }

    bool operator==(const Fraction&) const = default;

private:
    int top_ = 0;
    int bottom_ = 1;
};

Fraction operator+(const Fraction& a, const Fraction& b) {
    return {a.top() * b.bottom() + b.top() * a.bottom(), a.bottom() * b.bottom()};
}

Fraction operator*(const Fraction& a, const Fraction& b) {
    return {a.top() * b.top(), a.bottom() * b.bottom()};
}

std::ostream& operator<<(std::ostream& out, const Fraction& value) {
    return out << value.top() << "/" << value.bottom();
}
```

    5/6
    -1/3
    true

**Kesalahan umum.**

- Menyederhanakan di `operator+` dan `operator*`. Itu berhasil sampai ada
  yang menambahkan `operator-` dan lupa menyederhanakan.

`Fraction(1, 0)` bukan pecahan yang valid, dan tidak ada yang mencegahnya.
Bab 27 menunjukkan bagaimana constructor bisa menolak nilai seperti itu.
