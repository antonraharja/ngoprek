# 17. Struct dan enum — Solusi PR

File solusinya ada di `exercises/17/homework/solutions/`.

## Soal 1 — Persegi panjang

**Cara memikirkannya.** Datanya masuk ke struct. Fungsinya menerima satu
persegi panjang, bukan dua angka lepas, jadi lebar dan tinggi tidak bisa
tertukar saat pemanggilan.

Mulai dengan pertanyaan "persegi panjang terdiri dari apa?" Dua bilangan
bulat, lebar dan tinggi. Itulah struct-nya. Lalu tanyakan "apa yang
ingin aku ketahui tentang sebuah persegi panjang?" Luasnya dan apakah ia
persegi. Itulah fungsi-fungsinya. Keduanya hanya membaca persegi
panjangnya, jadi keduanya menerima `const Rectangle&`.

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

```cpp
Rectangle screen{1920, 1080};
Rectangle tile{.width = 32, .height = 32};

std::cout << std::boolalpha;
std::cout << area(screen) << " " << is_square(screen) << "\n";
std::cout << area(tile) << " " << is_square(tile) << "\n";
```

    2073600 false
    1024 true

Kedua persegi panjang itu dibuat dengan dua cara dari bab ini: secara
berurutan untuk layar, dan dengan menyebut nama untuk ubin.
`std::boolalpha` mencetak `true` dan `false` sebagai ganti 1 dan 0.

Bandingkan dengan versi tanpa struct:

```cpp
int area(int width, int height);
bool is_square(int width, int height);
```

Versi ini berjalan, tetapi setiap pemanggilan berisi dua angka dengan
tipe yang sama, dan tidak ada yang mencegah `area(height, width)` atau
`area(width, width)`. Untuk luas, urutannya kebetulan tidak penting.
Untuk fungsi `aspect_ratio(width, height)` urutan itu penting, dan
kesalahannya bisa di-compile tanpa sepatah kata pun. Dengan
`Rectangle`, lebar dan tinggi selalu berpindah bersama, dan urutannya
ditentukan sekali saja, di tempat persegi panjang itu dibuat.

**Kesalahan umum.**

- `Rectangle screen{1080, 1920};`. Itu layar tegak (portrait). Pakai
  bentuk designated, `{.width = 1920, .height = 1080}`, kalau tidak
  jelas angka mana yang lebih dulu.
- Menerima `Rectangle shape` sebagai nilai. Itu berjalan, dan untuk dua
  `int` biaya copy-nya hampir nol, tetapi `const Rectangle&` adalah
  kebiasaan yang perlu dibangun untuk struct, karena kebanyakan struct
  lebih besar.
- Lupa titik koma setelah struct. Error-nya menunjuk baris `}`, tepat
  setelah kurung kurawalnya, tempat `;` seharusnya berada.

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

```cpp
std::cout << std::boolalpha;
std::cout << "friday: " << is_weekend(Day::friday) << "\n";
std::cout << "after friday: " << is_weekend(next_day(Day::friday)) << "\n";
std::cout << "sunday, then monday: " << (next_day(Day::sunday) == Day::monday) << "\n";
```

    friday: false
    after friday: true
    sunday, then monday: true

Perhitungan di `next_day` untuk dua hari:

| `day` | `static_cast<int>(day)` | `+ 1` | `% 7` | hasil |
|---|---|---|---|---|
| `friday` | 4 | 5 | 5 | `saturday` |
| `sunday` | 6 | 7 | 0 | `monday` |

`% 7` itulah yang mengubah 7 kembali menjadi 0. Tanpanya, Minggu akan
menjadi `static_cast<Day>(7)`, yang bisa di-compile tetapi bukan salah
satu dari tujuh hari.

`next_day` ini bergantung pada cara nilai-nilainya diberi nomor: tujuh
nilai, 0 sampai 6, sesuai urutan minggu. Menulis daftarnya mulai dari
Minggu tetap aman, karena setiap hari masih diikuti hari berikutnya.
Memberi nomor sendiri pada nilainya merusaknya tanpa warning. Dengan
`monday = 1`, Sabtu bernilai 6, dan `(6 + 1) % 7` adalah 0, yang bukan
hari mana pun. `is_weekend` menyebut kedua harinya, jadi nomornya tidak
berpengaruh baginya. Komentar di atas enum, atau `next_day` yang ditulis
sebagai `switch`, melindungi dari hal itu. `switch` memang lebih
panjang, tetapi tidak bergantung pada nomornya, dan compiler memberi
warning kalau ada hari yang terlewat.

**Kesalahan umum.**

- `day + 1` tanpa konversi. `enum class` tidak berubah menjadi angka
  dengan sendirinya, dan itu mencegah kesalahan seperti menjumlahkan dua
  hari. Ini error-nya, dari `exercises/17/14-enum-arithmetic.cpp`:

      exercises/17/14-enum-arithmetic.cpp: In function ‘Day next_day(Day)’:
      exercises/17/14-enum-arithmetic.cpp:10:16: error: no match for ‘operator+’ (operand types are ‘Day’ and ‘int’)
         10 |     return day + 1;
            |            ~~~ ^ ~
            |            |     |
            |            Day   int

- Mengonversi ke `int` tetapi lupa mengonversi balik. `int` juga tidak
  berubah menjadi `Day` dengan sendirinya, jadi
  `return static_cast<int>(day) + 1;` di dalam fungsi yang mengembalikan
  `Day` tidak bisa di-compile.
- Menulis `is_weekend` sebagai `day >= Day::saturday`. Ini berjalan
  dengan urutan nilai yang sekarang, tetapi diam-diam rusak kalau
  urutannya berubah. Sebutkan hari yang kamu maksud.

## Soal 3 — Kontak

**Cara memikirkannya.** Bagian pertama adalah loop dengan `if`. Untuk
bagian kedua, `std::ranges::max` dengan projection membandingkan
berdasarkan umur dan mengembalikan seluruh kontaknya.

```cpp
std::vector<Contact> contacts = {
    {"Keiko", "Bandung", 16}, {"Arif", "Medan", 19}, {"Sari", "Bandung", 18}};

for (const Contact& contact : contacts) {
    if (contact.city == "Bandung") {
        std::cout << contact.name << "\n";
    }
}

Contact oldest = std::ranges::max(contacts, {}, &Contact::age);
std::cout << "oldest: " << oldest.name << "\n";
```

    Keiko
    Sari
    oldest: Arif

`oldest` adalah sebuah `Contact`, bukan reference: `std::ranges::max`
pada sebuah range mengembalikan copy dari elemen terbesar. Untuk
mendapatkan elemen di dalam vector itu sendiri, pakai
`std::ranges::max_element`, yang menerima argumen yang sama dan
mengembalikan iterator ke elemen itu.

Tanpa projection, kamu menulis pencariannya sendiri: mulai dari
`contacts[0]`, lalu ganti setiap kali ada kontak yang lebih tua. Loop
itu latihan yang bagus untuk ditulis sekali. Algoritmanya menyatakan hal
yang sama dalam satu baris, dan nama `max` memberi tahu pembaca apa yang
dilakukannya.

**Kesalahan umum.**

- `std::ranges::max(contacts)` tanpa projection. Compiler tidak tahu
  cara membandingkan dua kontak, dan pesannya sekitar 40 baris. Baris
  `error:`-nya berbunyi
  `no match for call to ‘(const std::ranges::__max_fn) (std::vector<Contact>&)’`:
  tidak ada versi `max` yang menerima vector ini apa adanya. Lebih ke
  bawah, sebuah `note:` menyebut `std::ranges::less` dan
  `{Contact&, Contact&}`: `max` mencoba membandingkan dua kontak dengan
  `<`, dan tidak ada `<` untuk keduanya.
- `std::ranges::max(contacts, {}, &Contact::age)` pada vector kosong.
  Saat itu tidak ada kontak yang tertua, dan hasilnya adalah undefined
  behaviour. Di program sungguhan, periksa `contacts.empty()` lebih
  dulu.
- Kalau dua kontak sama-sama punya umur tertinggi, `max` mengembalikan
  yang pertama. Kalau urutan vector memengaruhi jawabannya, tuliskan
  hal itu di komentar.

## Tantangan — Setumpuk kartu

**Cara memikirkannya.** Susun dari bawah ke atas: jenis kartunya,
kartunya, teks untuk masing-masing, lalu tumpukannya dari dua nested
loop, 4 kali 13.

Rencanakan tipenya lebih dulu. Jenis kartu adalah salah satu dari empat
nilai yang tetap, jadi ia sebuah `enum class`. Kartu adalah jenis dan
nilai kartu sekaligus, jadi ia sebuah struct. Nilai kartu (rank) tetap
berupa `int` dari 1 sampai 13, karena kamu menghitung dengannya dan
nilainya punya urutan alami. Hanya nama untuk 1, 11, 12, dan 13 yang
butuh teks khusus.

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
std::random_device device;
std::mt19937 generator(device());
std::ranges::shuffle(deck, generator);

for (const Card& card : deck | std::views::take(5)) {
    std::cout << to_string(card) << "\n";
}
```

Salah satu kemungkinan hasilnya:

    4 of spades
    5 of spades
    2 of diamonds
    7 of clubs
    7 of hearts

Loop luar berjalan atas daftar empat jenis kartu yang ditulis di dalam
kurung kurawal. Untuk setiap jenis, loop dalam berjalan 13 kali, jadi
tumpukannya berisi 4 × 13 = 52 kartu. Sebelum dikocok, tumpukan dimulai
dengan ace of clubs, 2 of clubs, dan seterusnya, lalu berakhir dengan
king of spades.

`std::views::take(5)` dari Bab 16 melihat lima kartu pertama setelah
dikocok tanpa menyalinnya. Karena tumpukannya tidak berisi kartu ganda,
kelima kartu itu selalu berbeda.

File ini punya dua fungsi bernama `to_string`, satu untuk jenis kartu dan
satu untuk kartu. Keduanya adalah overload, jadi compiler memilih yang
tepat. Di dalam versi untuk kartu, `std::to_string(card.rank)` adalah
fungsi dari library untuk angka. `std::` memastikan compiler mencarinya
di sana, bukan di dua overload milikmu.

`switch` untuk nilai kartu butuh `break` setelah setiap case. Tanpanya,
program terus jatuh ke case berikutnya (fall through). Dari
`exercises/17/15-fallthrough.cpp`, yang `case 1`-nya tidak punya
`break`:

```cpp
switch (rank) {
case 1:
    name = "ace";
case 11:
    name = "jack";
    break;
default:
    name = std::to_string(rank);
    break;
}
```

```cpp
std::cout << rank_name(1) << " " << rank_name(11) << " " << rank_name(7) << "\n";
```

    exercises/17/15-fallthrough.cpp: In function ‘std::string rank_name(int)’:
    exercises/17/15-fallthrough.cpp:14:16: warning: this statement may fall through [-Wimplicit-fallthrough=]
       14 |         name = "ace";
          |                ^~~~~
    exercises/17/15-fallthrough.cpp:15:5: note: here
       15 |     case 11:
          |     ^~~~

    jack jack 7

Ace berubah menjadi jack: program mengisi `"ace"`, jatuh ke `case 11`,
lalu mengisi `"jack"`. `-Wextra` menyalakan warning untuk fall through
ini, dan itu salah satu alasan untuk selalu meng-compile dengannya.
`switch` untuk jenis kartu tidak butuh `break`, karena setiap case
berakhir dengan `return`.

**Kesalahan umum.**

- Mengambil lima kartu acak alih-alih mengocok. Akibatnya kartu yang
  sama bisa muncul dua kali.
- Loop nilai kartu dari 0 sampai 12, atau dari 1 selama `rank < 13`.
  Yang kedua menghasilkan 48 kartu, dan `deck.size()` menunjukkannya.
  Yang pertama tetap menghasilkan 52, dengan `0 of clubs` dan tanpa
  king, jadi hitungannya tidak bisa menangkapnya. Sebelum mengocok,
  cetak kartu pertama dan terakhir sekali: hasilnya harus
  `ace of clubs` dan `king of spades`.
