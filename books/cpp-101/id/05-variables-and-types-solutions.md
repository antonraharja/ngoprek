# 05. Variabel dan tipe — Solusi PR

File solusinya ada di `exercises/05/homework/solutions/`.

## Soal 1 — Pilih tipenya

**Cara memikirkannya.** Tanyakan jenis nilainya. Teks adalah
`std::string`. Sesuatu yang dihitung satu per satu adalah `int`. Sesuatu
yang diukur adalah `double`. Pertanyaan ya/tidak adalah `bool`. Satu
karakter tunggal adalah `char`.

```cpp
std::string city = "Bandung";
double temperature = 31.5;
int student_count = 32;
bool is_raining = false;
char seat = 'C';

std::cout << std::boolalpha;
std::cout << "City: " << city << "\n";
std::cout << "Temperature: " << temperature << "\n";
std::cout << "Students: " << student_count << "\n";
std::cout << "Raining: " << is_raining << "\n";
std::cout << "Seat: " << seat << "\n";
```

**Kesalahan umum.**

- `char seat = "C";`. Tanda kutip ganda membuat string. `char` butuh tanda
  kutip tunggal.
- Nomor telepon atau kode pos sebagai `int`. Kamu tidak pernah menghitung
  dengannya, dan angka 0 di depan akan hilang. Pakai string.

## Soal 2 — Tukar

**Cara memikirkannya.** Begitu kamu menulis `left = right;`, nilai lama
`left` hilang. Simpan dulu.

```cpp
std::string saved = left;
left = right;
right = saved;
```

**Kesalahan umum.**

- `left = right; right = left;`. Keduanya menjadi `coffee`. Telusuri dan
  kamu akan melihat sebabnya.

Standard library bisa melakukan ini untukmu: `std::swap(left, right);`,
dari `<utility>`.

## Soal 3 — Beri nama

**Cara memikirkannya.** Tiga nilai tidak pernah berubah: harga, jumlah
tiket, dan diskon. Totalnya berubah, jadi tidak bisa `const`.

```cpp
constexpr int price_per_ticket = 25;
constexpr int ticket_count = 4;
constexpr int discount = 10;

int total = price_per_ticket * ticket_count;
std::cout << total << "\n";
total = total - discount;
```

Angka `10` yang tadinya polos sekarang juga punya nama. Angka tanpa
penjelasan di tengah kode disebut **magic number**. Memberinya nama adalah
salah satu cara termurah untuk membuat kode mudah dibaca.

## Tantangan — Keadaan game

**Cara memikirkannya.** Daftar apa saja yang bisa berubah: emas, ramuan,
dan pintu. Setiap kejadian kemudian menjadi beberapa assignment. Nama dan
harganya tetap sama.

```cpp
constexpr int potion_price = 30;
const std::string hero = "Arif";
int gold = 50;
int potions = 0;
bool door_open = false;

std::cout << std::boolalpha;
std::cout << hero << ": gold " << gold << ", potions " << potions
          << ", door open " << door_open << "\n";

gold = gold - potion_price;
potions = potions + 1;
std::cout << hero << ": gold " << gold << ", potions " << potions
          << ", door open " << door_open << "\n";

gold = gold * 2;
```

File lengkapnya mencetak keadaan tiga kali dengan pernyataan panjang yang
sama. Bab 12 menunjukkan cara sebuah fungsi menghilangkan pengulangan itu.

**Kesalahan umum.**

- Mengetik `20` dan `40` ke dalam program alih-alih menghitungnya. Kalau
  emas awalnya berubah, angka-angka itu salah.
