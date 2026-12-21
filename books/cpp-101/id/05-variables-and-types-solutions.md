# 05. Variabel dan tipe — Solusi PR

File solusinya ada di `exercises/05/homework/solutions/`.

## Soal 1 — Pilih tipenya

**Cara memikirkannya.** Tanyakan jenis nilainya. Teks adalah
`std::string`. Sesuatu yang dihitung satu per satu adalah `int`. Sesuatu
yang diukur adalah `double`. Pertanyaan ya/tidak adalah `bool`. Satu
karakter tunggal adalah `char`.

Telusuri daftarnya dengan pertanyaan itu:

| Hal | Jenis nilai | Tipe |
|---|---|---|
| nama kota | teks | `std::string` |
| suhu seperti 31.5 | diukur, punya desimal | `double` |
| jumlah siswa | dihitung | `int` |
| apakah sedang hujan | ya atau tidak | `bool` |
| huruf kursi | satu karakter | `char` |

Lalu pilih nama yang menjelaskan arti setiap nilai. `is_raining` terbaca
seperti pertanyaan ya/tidak, dan itu gaya yang umum untuk nama `bool`.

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

`std::boolalpha` dikirim sekali, sebelum baris pertama, jadi `bool`
dicetak sebagai `false`, bukan `0`.

**Kesalahan umum.**

- `char seat = "C";`. Tanda kutip ganda membuat string. `char` butuh tanda
  kutip tunggal. Dari `exercises/05/14-char-quotes-error.cpp`:

      exercises/05/14-char-quotes-error.cpp: In function ‘int main()’:
      exercises/05/14-char-quotes-error.cpp:10:17: error: invalid conversion from ‘const char*’ to ‘char’ [-fpermissive]
         10 |     char seat = "C";
            |                 ^~~
            |                 |
            |                 const char*

  `"C"` adalah teks dalam tanda kutip, yang tipe dasarnya `const char*`,
  seperti di contoh `auto` di bab ini. `char` menyimpan satu kode
  karakter, dan g++ menolak mengubah teks menjadi satu kode.

- Nomor telepon atau kode pos sebagai `int`. Kamu tidak pernah menghitung
  dengannya, dan angka 0 di depan akan hilang. Pakai string.
- Suhu sebagai `int`. `int temperature = 31.5;` bisa di-compile dan
  diam-diam menyimpan 31, seperti yang ditunjukkan di bab ini.

## Soal 2 — Tukar

**Cara memikirkannya.** Begitu kamu menulis `left = right;`, nilai lama
`left` hilang. Simpan dulu.

Bayangkan dua cangkir, satu berisi teh dan satu berisi kopi. Untuk
menukar isinya kamu butuh cangkir ketiga yang kosong. Di sini juga sama:
variabel ketiga menyimpan satu nilai sementara nilai yang lain
dipindahkan.

**Percobaan yang salah.** `exercises/05/15-wrong-swap.cpp` mencobanya
hanya dengan dua variabel:

```cpp
left = right;
right = left;
```

Output:

    left: coffee, right: coffee

Telusuri baris demi baris:

| Baris | `left` | `right` |
|---|---|---|
| awal | tea | coffee |
| `left = right;` | coffee | coffee |
| `right = left;` | coffee | coffee |

Setelah assignment pertama, `tea` tidak ada lagi di mana pun di program.
Baris kedua menyalin `coffee` kembali ke tempat asalnya. Menukar urutan
kedua baris itu tidak membantu: hasilnya keduanya menjadi `tea`.

Perbaikannya menyimpan `left` sebelum ditimpa:

```cpp
std::string saved = left;
left = right;
right = saved;
```

| Baris | `left` | `right` | `saved` |
|---|---|---|---|
| `std::string saved = left;` | tea | coffee | tea |
| `left = right;` | coffee | coffee | tea |
| `right = saved;` | coffee | tea | tea |

**Kesalahan umum.**

- `left = right; right = left;`. Keduanya menjadi `coffee`, seperti yang
  ditunjukkan penelusuran di atas.
- `std::string saved = "tea";`. Ini berhasil untuk kedua nilai ini,
  tetapi soalnya meminta agar teksnya tidak diketik ulang. Penukaran
  harus berhasil untuk apa pun isi variabelnya.

Standard library bisa melakukan ini untukmu: `std::swap(left, right);`,
dari `<utility>`. Tetap ada gunanya memahami cara kerjanya, karena ide
"simpan dulu" yang sama muncul lagi setiap kali satu langkah akan
menghancurkan nilai yang dibutuhkan langkah berikutnya.

## Soal 3 — Beri nama

**Cara memikirkannya.** Tiga nilai tidak pernah berubah: harga, jumlah
tiket, dan diskon. Totalnya berubah, jadi tidak bisa `const`.

Mulailah dengan mencari tahu arti setiap nilai. `a * b` dicetak sebagai
harga tiket, jadi salah satunya adalah harga dan yang lain jumlah. Mana
yang mana tidak tertulis di mana pun. Itulah masalah nama seperti `a`
dan `b`: pembaca harus menebak. Di sini 25 adalah harga dan 4 adalah
jumlahnya, karena soalnya menyebut "tiket".

| Lama | Baru | Berubah? |
|---|---|---|
| `a` | `price_per_ticket` | tidak, `constexpr` |
| `b` | `ticket_count` | tidak, `constexpr` |
| `10` | `discount` | tidak, `constexpr` |
| `c` | `total` | ya, dikurangi diskon |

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
salah satu cara termurah untuk membuat kode mudah dibaca. Nama juga
membuat perubahan lebih aman. Kalau diskonnya berubah menjadi 15, kamu
cukup mengubah satu baris di atas, alih-alih mencari setiap `10` di
program dan memutuskan mana yang berarti diskon.

Output-nya sama seperti sebelumnya, 100 lalu 90. Itulah tujuan
perubahan seperti ini: programnya melakukan hal yang sama, tetapi lebih
mudah dibaca.

**Kesalahan umum.**

- Menjadikan `total` juga `const`. Baris `total = total - discount;`
  kemudian gagal dengan error "read-only variable" yang sama seperti di
  bab ini.
- Nama yang menjelaskan tipe, bukan artinya, seperti `number1`. Pembaca
  sudah tahu itu angka.

## Tantangan — Keadaan game

**Cara memikirkannya.** Daftar apa saja yang bisa berubah: emas, ramuan,
dan pintu. Setiap kejadian kemudian menjadi beberapa assignment. Nama dan
harganya tetap sama.

| Nilai | Tipe | Berubah? |
|---|---|---|
| nama pahlawan | `std::string` | tidak, `const` |
| harga ramuan | `int` | tidak, `constexpr` |
| emas | `int` | ya |
| ramuan | `int` | ya |
| pintu terbuka | `bool` | ya |

Lalu ikuti kejadiannya secara berurutan dan catat apa yang diubah oleh
setiap kejadian:

| Kejadian | `gold` | `potions` | `door_open` |
|---|---|---|---|
| awal | 50 | 0 | false |
| membeli ramuan | 50 - 30 = 20 | 1 | false |
| membuka peti | 20 * 2 = 40 | 1 | true |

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

Urutan kejadian itu penting. Kalau emasnya digandakan dulu dan ramuannya
dibeli sesudahnya, Arif akan punya 50 * 2 - 30 = 70 emas, bukan 40.
Program menjalankan assignment sesuai urutan penulisannya, jadi kodenya
harus mengikuti ceritanya.

File lengkapnya mencetak keadaan tiga kali dengan pernyataan panjang yang
sama. Bab 12 menunjukkan cara sebuah fungsi menghilangkan pengulangan itu.

**Kesalahan umum.**

- Mengetik `20` dan `40` ke dalam program alih-alih menghitungnya. Kalau
  emas awalnya berubah, angka-angka itu salah.
- `int potions = 0;` lalu `potions = 1;` saat membeli. Output-nya benar
  di sini, tetapi ramuan kedua juga akan membuatnya menjadi 1.
  `potions = potions + 1;` menggambarkan kejadiannya: satu ramuan lagi.
- Lupa `std::boolalpha`, sehingga pintunya dicetak sebagai `0` dan `1`.
  Itu tidak salah, tetapi `false` dan `true` sesuai dengan output yang
  diharapkan.
