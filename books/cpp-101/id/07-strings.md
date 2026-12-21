# 07. String

`std::string` menyimpan teks dengan panjang berapa pun. Ukurannya
bertambah dan menyusut sesuai kebutuhan, dan ia punya fungsi untuk
mencari dan memotong teks.

## Menggabung, mengukur, mengindeks

```cpp
std::string first = "Keiko";
std::string last = "Tanaka";

std::string full = first + " " + last;
full += "!";

std::cout << full << "\n";
std::cout << "length: " << full.size() << "\n";
std::cout << "first character: " << full[0] << "\n";
std::cout << "last character: " << full.back() << "\n";

full[0] = 'R';
```

Program lengkapnya mencetak:

    Keiko Tanaka!
    length: 13
    first character: K
    last character: !
    Reiko Tanaka!

- `+` menggabung string, dan `+=` menambahkan ke ujungnya.
- `full.size()` adalah jumlah karakternya. Tanda titik berarti "panggil
  fungsi ini pada string ini". Fungsi seperti itu disebut **member
  function**.
- `full[0]` adalah karakter pertama. **Hitungan dimulai dari 0**, jadi
  karakter terakhir ada di posisi `full.size() - 1`. `full.back()` lebih
  pendek.
- `full[0] = 'R';` mengganti satu karakter. Satu karakter bertipe
  `char`, jadi ditulis dengan tanda kutip tunggal.

::: warn
`full[100]` pada string yang pendek adalah undefined behaviour. Program
bisa mencetak sampah, crash, atau tampak berjalan normal.
`full.at(100)` memeriksa posisinya dan menghentikan program dengan pesan
error.
:::

`+` membutuhkan setidaknya satu `std::string`. `"Level " + 5` bisa
di-compile tetapi melakukan hal yang sama sekali berbeda, karena teks
dalam tanda kutip saja bukan `std::string`. Ubah dulu angkanya menjadi
teks, seperti ditunjukkan di bawah.

## Mencari dan memotong

```cpp
std::string email = "budi@example.com";

auto at = email.find('@');
std::string user = email.substr(0, at);
std::string host = email.substr(at + 1);
std::cout << "user: " << user << "\n";
std::cout << "host: " << host << "\n";

std::cout << std::boolalpha;
std::cout << "ends with .com: " << email.ends_with(".com") << "\n";
std::cout << "has a space: " << (email.find(' ') != std::string::npos) << "\n";

email.replace(0, at, "arif");
std::cout << email << "\n";
```

    user: budi
    host: example.com
    ends with .com: true
    has a space: false
    arif@example.com

- `find` mengembalikan posisi kecocokan pertama. `rfind` mengembalikan
  posisi yang terakhir.
- `substr(start, count)` menyalin satu bagian. Tanpa `count`, bagian itu
  berlanjut sampai akhir string.
- `replace(start, count, text)` mengubah string itu sendiri.
- `starts_with` dan `ends_with` memberikan `bool`. Keduanya baru ada
  sejak C++20.

Kalau `find` tidak menemukan apa-apa, ia mengembalikan nilai khusus
`std::string::npos`. `!=` berarti "tidak sama dengan", jadi
`email.find(' ') != std::string::npos` bernilai benar kalau ada spasi.
Periksa `npos` sebelum kamu memakai sebuah posisi. Bab 9 menunjukkan
caranya.

## Teks dan angka

Teks `"42"` dan angka `42` adalah dua hal yang berbeda:

```cpp
std::string typed = "42";
std::cout << typed + typed << "\n";

int number = std::stoi(typed);
std::cout << number + number << "\n";

double price = std::stod("12.75");
std::cout << price * 2 << "\n";

std::string label = "Level " + std::to_string(number);
std::cout << label << "\n";
```

    4242
    84
    25.5
    Level 42

| Dari | Ke | Gunakan |
|---|---|---|
| string | `int` | `std::stoi(text)` |
| string | `double` | `std::stod(text)` |
| angka | string | `std::to_string(number)` |

`std::stoi("hello")` menghentikan program dengan error. Bab 27 membahas
cara menanganinya.

## Catatan tentang karakter

`size()` sebenarnya menghitung **byte**. Huruf Latin dasar (a sampai z),
angka, dan tanda baca umum masing-masing memakan satu byte. Huruf
seperti `é` dan aksara seperti Jepang memakan dua byte atau lebih per
huruf dalam UTF-8, encoding yang dipakai Linux. Mencetaknya tidak ada
masalah, tetapi `size()` lebih besar dari perkiraanmu dan `[]` bisa
mengembalikan potongan sebuah karakter. Contoh di buku ini memakai huruf
Latin dasar di tempat yang terpengaruh oleh hal itu.

::: try-this
Di `exercises/07/02-search-and-cut.cpp`, ganti email-nya dengan yang
nama penggunanya lebih panjang. Apakah sisanya tetap bekerja? Lalu hapus
`@`-nya dan lihat apa yang dicetak.
:::

## PR

::: homework
### Soal 1 — Nama pengguna

Buka `exercises/07/homework/01-username.cpp`. Susun nama pengguna dari
huruf pertama nama depan, nama belakang, dan dua digit terakhir
tahunnya: `bsantoso09`.

### Soal 2 — Nama file

Buka `exercises/07/homework/02-file-name.cpp`. Pecah
`holiday.photo.jpg` menjadi nama `holiday.photo` dan ekstensi `jpg`.

### Soal 3 — Sensor

Buka `exercises/07/homework/03-censor.cpp`. Ganti kata rahasia di dalam
teks dengan bintang sebanyak jumlah karakternya.

### Tantangan — Menukar nama

Buka `exercises/07/homework/04-swap-names.cpp`. Ubah `Tanaka, Keiko`
menjadi `Keiko Tanaka`. Programnya harus bekerja untuk nama apa pun yang
ditulis sebagai `Last, First` (nama belakang, koma, nama depan).
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](07-strings-solutions.html).
