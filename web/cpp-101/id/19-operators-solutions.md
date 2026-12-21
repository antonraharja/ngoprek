# 19. Operator untuk tipemu sendiri — Solusi PR

File solusinya ada di `exercises/19/homework/solutions/`.

## Soal 1 — Uang

**Cara memikirkannya.** Hitung dalam sen dan pisahkan hanya saat
mencetak: `/ 100` dan `% 100`, dengan dua angka untuk sennya.

Mengapa sen, dan bukan `double` berisi 12.5? `double` menyimpan
kebanyakan pecahan desimal hanya secara mendekati, seperti yang
ditunjukkan Bab 6, dan untuk uang, kesalahan-kesalahan kecil itu
menumpuk dan terlihat di angka terakhir. Sen dalam bilangan bulat itu
tepat. Struct ini menjadikan satuannya bagian dari tipe: sebuah `Money`
selalu dalam sen, jadi tidak ada yang perlu mengingatnya.

Lalu putuskan operator mana yang masuk akal untuk uang:

| Ekspresi | Arti | Didefinisikan |
|---|---|---|
| `price + delivery` | dua jumlah digabung | ya |
| `price * 3` | tiga kali jumlah yang sama | ya |
| `price * delivery` | uang dikali uang | tidak, tidak ada artinya |
| `std::cout << price` | dicetak sebagai 12.50 | ya |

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

```cpp
Money price{1250};
Money delivery{305};
std::cout << price << "\n";
std::cout << price * 3 + delivery << "\n";
```

    12.50
    40.55

Tidak ada operator untuk uang kali uang, karena itu tidak punya arti.
Dengan tidak mendefinisikannya, kesalahan itu menjadi error compile.

Parameternya `Money` sebagai nilai, bukan `const Money&`. Sebuah `Money`
adalah satu `long long`, 8 byte, sama besarnya dengan `double`, jadi
menyalinnya tidak memakan biaya. Kedua bentuk itu benar.

`price * 3 + delivery` memakai prioritas biasa: pertama `price * 3`,
yaitu 3750 sen, lalu `+ delivery`, yang menghasilkan 4055, dicetak
sebagai 40.55.

**Kesalahan umum.**

- `{}.{}` tanpa `:02`. Akibatnya 305 sen dicetak sebagai `3.5`. Contoh
  setelah daftar ini menunjukkannya.
- Menyimpan jumlahnya sebagai `double`. Kelihatannya lebih sederhana,
  tetapi 0.1 + 0.2 tidak tepat sama dengan 0.3 di `double`.
- Jumlah negatif. Dengan −305 sen, `/ 100` menghasilkan −3 dan `% 100`
  menghasilkan −5, dan format-nya mencetak `-3.-5`. PR ini tidak
  membutuhkannya, tetapi program sungguhan akan mencetak tandanya sekali
  lalu angka-angka dari jumlah positifnya.

`exercises/19/09-cents-format.cpp` mencetak tiga jumlah dengan kedua
cara:

     1250 cents: 12.50  or  12.50
      305 cents: 3.5  or  3.05
        7 cents: 0.7  or  0.07

`305 % 100` adalah angka 5. Format `{}` mencetaknya sebagai `5`, dan
`{:02}` melengkapinya menjadi dua digit dengan nol di depan. Kesalahan
ini hanya terlihat pada jumlah yang sennya di bawah 10, jadi uji dengan
jumlah seperti itu.

## Soal 2 — Tanggal berurutan

**Cara memikirkannya.** `<=>` default membandingkan member dari atas ke
bawah. Untuk tanggal, urutannya harus tahun, bulan, hari.

Pikirkan cara kamu membandingkan dua tanggal secara manual. Kamu melihat
tahunnya lebih dulu. Hanya kalau tahunnya sama, bulannya menjadi
penting, dan harinya hanya kalau bulannya juga sama. Itulah persis yang
dilakukan `<=>` default, kalau member-nya ditulis dengan urutan itu.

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

```cpp
std::vector<Date> dates = {{2026, 11, 2}, {2025, 12, 31}, {2026, 3, 9}};
std::ranges::sort(dates);
for (const Date& date : dates) {
    std::cout << date << "\n";
}
```

    2025-12-31
    2026-03-09
    2026-11-02

`{:04}-{:02}-{:02}` mencetak tahun dengan empat digit serta bulan dan
hari dengan dua digit, jadi Maret menjadi `03`. Bentuk ini, dengan tahun
di depan, punya sifat yang berguna: mengurutkan teksnya menghasilkan
urutan yang sama dengan mengurutkan tanggalnya.

**Kesalahan umum.**

- Hari lebih dulu, seperti tanggal biasanya ditulis. Akibatnya 2 November
  akan muncul sebelum 9 Maret. Dari
  `exercises/19/10-date-day-first.cpp`, dengan tiga tanggal yang sama:

  ```cpp
  struct Date {
      int day = 1;  // wrong: the day decides first
      int month = 1;
      int year = 0;

      auto operator<=>(const Date&) const = default;
  };
  ```

      2026-11-02
      2026-03-09
      2025-12-31

  Tanggal 2 terurut sebelum tanggal 9, dan tanggal 9 sebelum tanggal 31,
  apa pun bulan dan tahunnya. Kodenya bisa di-compile dan terlihat
  masuk akal, dan itulah yang membuat kesalahan ini berbahaya. Uji
  dengan tanggal yang berbeda di lebih dari satu member.
- Lupa `#include <compare>`. Dengan g++ 15 file ini tetap bisa
  di-compile, karena kebetulan header lain meng-include-nya, tetapi
  compiler atau versi lain bisa menolaknya. Include apa yang kamu pakai.

## Soal 3 — Kotak yang dikunjungi

**Cara memikirkannya.** "Berapa banyak yang berbeda" berarti set. Set
butuh urutan untuk elemennya, dan `<=>` default menyediakannya.

Posisi robot adalah dua angka yang saling terkait, jadi ia sebuah
`Point`. Set menyimpan setiap nilai sekali saja: memasukkan kotak yang
sudah ada tidak mengubah apa pun. Jadi masukkan setiap kotak tempat
robot berdiri, dan ukuran set-nya adalah jawabannya.

```cpp
std::string moves = "RRULLDR";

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

    6 squares

Jalur robot untuk `RRULLDR`:

| Gerakan | Posisi | Kotak baru? | Ukuran set |
|---|---|---|---|
| awal | (0, 0) | ya | 1 |
| R | (1, 0) | ya | 2 |
| R | (2, 0) | ya | 3 |
| U | (2, 1) | ya | 4 |
| L | (1, 1) | ya | 5 |
| L | (0, 1) | ya | 6 |
| D | (0, 0) | tidak | 6 |
| R | (1, 0) | tidak | 6 |

Robotnya mengunjungi 6 kotak dalam 7 gerakan.

`switch`-nya tidak punya `default`. Karakter lain diabaikan: robotnya
tetap di tempat, dan memasukkan kotaknya lagi tidak mengubah apa pun.

**Kesalahan umum.**

- Melupakan kotak awal. Set-nya lalu mulai kosong, dan jawabannya
  menjadi 5.
- Memakai `std::vector<Point>` dan menghitung ukurannya. Vector
  menyimpan duplikat, jadi jawabannya 8, satu untuk setiap posisi di
  tabel.
- Menulis `operator<` sendiri dengan `x` saja. Akibatnya (2, 0) dan
  (2, 1) dianggap kotak yang sama, karena tidak ada yang lebih kecil
  dari yang lain. `<=>` default membandingkan semua member, dan itulah
  yang kamu inginkan.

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

```cpp
Fraction half(1, 2);
Fraction third(1, 3);
std::cout << half + third << "\n";
std::cout << half * Fraction(2, -3) << "\n";
std::cout << std::boolalpha << (Fraction(2, 4) == half) << "\n";
```

    5/6
    -1/3
    true

Constructor untuk baris kedua, `half * Fraction(2, -3)`, berjalan dua
kali:

| Pemanggilan | `std::gcd` | `bottom < 0`? | `divisor` | Hasil |
|---|---|---|---|---|
| `Fraction(2, -3)` | 1 | ya | −1 | −2/3 |
| `Fraction(1 * -2, 2 * 3)` | 2 | tidak | 2 | −1/3 |

`std::gcd` tidak pernah menghasilkan angka negatif, bahkan untuk
argumen negatif. Membuat pembaginya negatif kalau penyebutnya negatif akan
memindahkan tandanya ke pembilang. Jadi −1/3 dan 1/−3 sama-sama menjadi
−1/3, dan `==` menganggap keduanya sama.

`operator+` memakai aturan dari sekolah: a/b + c/d = (ad + cb) / bd.
Operator ini tidak menyederhanakan. Ia mengirim angka yang belum
disederhanakan ke constructor, dan constructor-lah yang
menyederhanakannya. Untuk 1/2 + 1/3, hasilnya (3 + 2) / 6 = 5/6, yang
sudah paling sederhana.

`==` default hanya berjalan karena invariant itu. Tanpa penyederhanaan,
2/4 dan 1/2 akan punya member yang berbeda, dan `==` default akan
mengatakan keduanya berbeda.

**Kesalahan umum.**

- Menyederhanakan di `operator+` dan `operator*`. Itu berhasil sampai ada
  yang menambahkan `operator-` dan lupa menyederhanakan.
- Lupa aturan tanda. Akibatnya `Fraction(1, -2)` dan `Fraction(-1, 2)`
  punya member yang berbeda dan tidak dianggap sama, padahal keduanya
  angka yang sama.
- Membuat `top_` dan `bottom_` public. Kalau begitu siapa pun bisa
  menulis `half.bottom_ = 4;`, dan pecahannya tidak lagi dalam bentuk
  paling sederhana. Invariant itu butuh class.

`Fraction(1, 0)` bukan pecahan yang valid, dan tidak ada yang mencegahnya.
Bab 27 menunjukkan bagaimana constructor bisa menolak nilai seperti itu.
