# 17. Struct dan enum — Solusi PR

File solusinya ada di `exercises/17/homework/solutions/`.

## Soal 1 — Persegi panjang

**Cara memikirkannya.** Datanya masuk ke struct. Fungsinya menerima satu
persegi panjang, bukan dua angka lepas, jadi lebar dan tinggi tidak bisa
tertukar saat pemanggilan.

```cpp
struct Rectangle {
    int width = 0;
    int height = 0;
};

int area(const Rectangle& shape) {
    return shape.width * shape.height;
}

bool is_square(const Rectangle& shape) {
    return shape.width == shape.height;
}
```

## Soal 2 — Hari

**Cara memikirkannya.** `is_weekend` adalah sebuah perbandingan.
`next_day` bisa berupa `switch` dengan tujuh case. Dengan angka lebih
pendek: di dalam enum, nilai-nilainya dinomori dari 0. Konversi ke `int`,
tambahkan 1, putar kembali ke awal dengan `%`, lalu konversi balik.

```cpp
enum class Day { monday, tuesday, wednesday, thursday, friday, saturday, sunday };

bool is_weekend(Day day) {
    return day == Day::saturday || day == Day::sunday;
}

Day next_day(Day day) {
    constexpr int days_per_week = 7;
    return static_cast<Day>((static_cast<int>(day) + 1) % days_per_week);
}
```

**Kesalahan umum.**

- `day + 1` tanpa konversi. `enum class` tidak berubah menjadi angka
  dengan sendirinya, dan itu mencegah kesalahan seperti menjumlahkan dua
  hari.

## Soal 3 — Kontak

**Cara memikirkannya.** Bagian pertama adalah loop dengan `if`. Untuk
bagian kedua, `std::ranges::max` dengan projection membandingkan
berdasarkan umur dan mengembalikan seluruh kontaknya.

```cpp
for (const Contact& contact : contacts) {
    if (contact.city == "Bandung") {
        std::cout << contact.name << "\n";
    }
}

const Contact& oldest = std::ranges::max(contacts, {}, &Contact::age);
std::cout << "oldest: " << oldest.name << "\n";
```

## Tantangan — Setumpuk kartu

**Cara memikirkannya.** Susun dari bawah ke atas: jenis kartunya,
kartunya, teks untuk masing-masing, lalu tumpukannya dari dua nested
loop, 4 kali 13.

```cpp
std::vector<Card> make_deck() {
    std::vector<Card> deck;
    for (Suit suit : {Suit::clubs, Suit::diamonds, Suit::hearts, Suit::spades}) {
        for (int rank = 1; rank <= 13; ++rank) {
            deck.push_back({suit, rank});
        }
    }
    return deck;
}
```

```cpp
std::vector<Card> deck = make_deck();
std::random_device seed;
std::mt19937 generator(seed());
std::ranges::shuffle(deck, generator);

for (const Card& card : deck | std::views::take(5)) {
    std::cout << to_string(card) << "\n";
}
```

Salah satu kemungkinan hasilnya:

    6 of diamonds
    king of diamonds
    10 of diamonds
    jack of diamonds
    jack of clubs

File ini punya dua fungsi bernama `to_string`, satu untuk jenis kartu dan
satu untuk kartu. Keduanya adalah overload, jadi compiler memilih yang
tepat.

**Kesalahan umum.**

- Mengambil lima kartu random alih-alih mengocok. Akibatnya kartu yang
  sama bisa muncul dua kali.
