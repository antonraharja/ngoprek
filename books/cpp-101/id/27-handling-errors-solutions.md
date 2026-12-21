# 27. Menangani error — Solusi PR

File solusinya ada di `exercises/27/homework/solutions/`.

## Soal 1 — Pembagian yang aman

**Cara memikirkannya.** Pembagian dengan 0 tidak punya jawaban, dan itu
hasil yang wajar untuk fungsi yang dipanggil dengan angka yang diketik
seseorang. "Mungkin tidak ada hasil" adalah gunanya `std::optional`.
Hanya tipe kembalian dan satu `if` yang berubah. Pemanggilnya lalu harus
melihat dulu sebelum memakai hasilnya.

```cpp
std::optional<int> divide(int a, int b) {
    if (b == 0) {
        return std::nullopt;
    }
    return a / b;
}

int main() {
    for (int b : {3, 0}) {
        if (auto result = divide(10, b)) {
            std::cout << "10 / " << b << " = " << *result << "\n";
        } else {
            std::cout << "10 / " << b << " is not possible\n";
        }
    }
```

    10 / 3 = 3
    10 / 0 is not possible

`return a / b;` berubah menjadi optional dengan sendirinya.

`if (auto result = divide(10, b))` mendeklarasikan `result` sekaligus
mengujinya dalam satu baris. `result` hanya ada di dalam `if` dan
`else`-nya, yaitu tempat ia dibutuhkan. Di cabang `else`, isinya kosong,
jadi kode di sana tidak memakai `*result`.

Ujiannya menanyakan apakah **ada** nilai, bukan berapa nilainya. Hasil 0
tetaplah sebuah hasil.
`exercises/27/homework/solutions/01-safe-divide-zero.cpp`:

```cpp
int main() {
    if (auto result = divide(0, 5)) {
        std::cout << "0 / 5 has a result: " << *result << "\n";
    }
    if (divide(0, 5) == 0) {
        std::cout << "compared with 0: equal\n";
    }
    if (divide(5, 0) != 0) {
        std::cout << "5 / 0 is not equal to 0\n";
    }
    return 0;
}
```

    0 / 5 has a result: 0
    compared with 0: equal
    5 / 0 is not equal to 0

`0 / 5` adalah 0, dan optional-nya menyimpan 0 itu, jadi `if`-nya
bernilai benar. Optional juga bisa dibandingkan langsung dengan sebuah
nilai: `== 0` bernilai benar hanya kalau ia menyimpan 0, dan optional
yang kosong tidak sama dengan angka apa pun.

**Kesalahan umum.**

- Mengembalikan 0 atau -1 untuk "tidak bisa". `10 / 20` juga 0, jadi
  pemanggil tidak bisa membedakan keduanya, masalah yang sama dengan di
  awal bab.
- `std::cout << *divide(10, 0);`. Ini berhasil di-compile, dan ini
  undefined behaviour: `*` tidak memeriksa. Uji dulu, atau pakai
  `value_or`.

## Soal 2 — Umur

**Cara memikirkannya.** `std::stoi` bisa gagal dengan dua cara, dan
masing-masing punya tipe exception sendiri. Dua blok `catch` setelah satu
`try` memberi dua pesan. Semua yang membutuhkan angkanya masuk ke dalam
`try`, karena angkanya baru ada setelah konversinya berhasil.

```cpp
try {
    int age = std::stoi(text);
    std::cout << "Next year: " << age + 1 << "\n";
} catch (const std::invalid_argument&) {
    std::cout << "That is not a number.\n";
} catch (const std::out_of_range&) {
    std::cout << "That number is too large.\n";
}
```

Tiga kali menjalankan, masing-masing dengan satu baris input:

Input:

```text
16
```

Output:

    Age: 16
    Next year: 17

Input:

```text
sixteen
```

Output:

    Age: sixteen
    That is not a number.

Input:

```text
99999999999
```

Output:

    Age: 99999999999
    That number is too large.

Blok `catch`-nya tidak punya nama setelah tipenya: `catch (const
std::invalid_argument&)`. Pesannya tidak memakai exception itu, jadi
tidak perlu diberi nama. Nama hanya diperlukan untuk memanggil `what()`.

`std::stoi` tidak ketat, seperti yang ditunjukkan di bab ini. Berikut
hasil menjalankannya dengan sebuah kata setelah angka:

Input:

```text
16 years
```

Output:

    Age: 16 years
    Next year: 17

Untuk program ini, itu tidak masalah. Kalau harus ketat, pakai
`parse_int` dari bab ini sebagai pengganti `std::stoi`, dan optional
sebagai pengganti exception.

**Kesalahan umum.**

- Mengonversi di tengah-tengah output, seperti pada program aslinya.
  Akibatnya `Next year: ` sudah tercetak saat exception dilempar.
- Memakai `age` setelah blok `try`. Variabel itu hanya ada di dalam blok.
  Semua yang membutuhkan hasilnya juga harus berada di dalam `try`.
- Hanya menangkap `std::invalid_argument`. Akibatnya angka yang terlalu
  besar mengakhiri program dengan `terminate called`.

`exercises/27/homework/solutions/02-age-wrong.cpp` menaruh `try` di
sekitar baris aslinya:

```cpp
try {
    std::cout << "Next year: " << std::stoi(text) + 1 << "\n";
} catch (const std::invalid_argument&) {
    std::cout << "That is not a number.\n";
}
```

Input:

```text
sixteen
```

Output:

    Age: sixteen
    Next year: That is not a number.

`<<` berjalan dari kiri ke kanan. `"Next year: "` dikirim ke output lebih
dulu. Lalu `std::stoi` dipanggil dan melempar exception, dan sisa baris
itu tidak pernah terjadi. Setengah baris tertinggal di layar. Mengonversi
lebih dulu, di pernyataannya sendiri, mencegah hal itu.

## Soal 3 — Hanya tanggal yang valid

**Cara memikirkannya.** Periksa bulannya dulu. Kalau tidak,
`days_in_month` akan ditanyai tentang bulan 13. Jumlah hari bergantung
pada bulan, dan untuk Februari juga pada tahun.

Class yang constructor-nya memeriksa argumennya, dan member private yang
tidak bisa diubah oleh siapa pun, bersama-sama menjamin bahwa setiap
object valid. Struct dengan member public tidak bisa menjanjikan hal itu:
siapa pun bisa menulis `date.day = 31` sesudahnya.

Aturan tahun kabisat punya tiga bagian: setiap tahun keempat, kecuali
setiap tahun keseratus, kecuali setiap tahun keempat ratus. `is_leap`
menaruh pengecualiannya lebih dulu:

```cpp
bool is_leap(int year) {
    return year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
}
```

| Tahun | `% 400 == 0` | `% 4 == 0` | `% 100 != 0` | Tahun kabisat |
|---|---|---|---|---|
| 2026 | tidak | tidak | ya | tidak |
| 2028 | tidak | ya | ya | ya |
| 2100 | tidak | ya | tidak | tidak |
| 2000 | ya | ya | tidak | ya |

Versi yang hanya memakai `year % 4 == 0` benar untuk setiap tahun yang
kemungkinan besar kamu pakai untuk menguji, tetapi salah untuk 2100.
Masukkan 2100 dan 2000 ke dalam test-nya.

```cpp
int days_in_month(int year, int month) {
    constexpr std::array<int, 12> days = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && is_leap(year)) {
        return 29;
    }
    return days.at(month - 1);
}

class Date {
public:
    Date(int year, int month, int day) : year_(year), month_(month), day_(day) {
        if (month < 1 || month > 12) {
            throw std::invalid_argument(std::format("there is no month {}", month));
        }
        if (day < 1 || day > days_in_month(year, month)) {
            throw std::invalid_argument(std::format("month {} has no day {}", month, day));
        }
    }

    void print() const { std::cout << std::format("{:04}-{:02}-{:02}\n", year_, month_, day_); }

private:
    int year_;
    int month_;
    int day_;
};
```

    2028-02-29
    error: month 2 has no day 31

Setelah ini, setiap `Date` di dalam program pasti valid. Tidak ada fungsi
lain yang perlu memeriksanya lagi.

`days.at(month - 1)` dengan sendirinya akan melempar `std::out_of_range`
untuk bulan 13. Constructor-nya tetap memeriksa bulan lebih dulu, karena
pesan "there is no month 13" lebih berguna daripada teks umum dari `at`.
`at`-nya tetap dipakai sebagai jaring pengaman.

Perhatikan bahwa `main` mencetak tanggal pertama, lalu error-nya.
`Date` kedua tidak pernah dibuat. `print()` setelah constructor-nya tidak
pernah dijalankan.

**Kesalahan umum.**

- `days_in_month` dengan 12 `if`. Array-nya lebih pendek dan lebih mudah
  dicocokkan dengan kalender.
- Memeriksa di fungsi terpisah `is_valid` yang harus diingat untuk
  dipanggil oleh pemanggil. Constructor adalah satu-satunya tempat yang
  dilewati setiap `Date`.

## Tantangan — Kalkulator satu baris penuh

**Cara memikirkannya.** Satu baris terdiri atas sebuah angka, diikuti
pasangan operasi dan angka sebanyak apa pun. Setiap kesalahan melempar
exception, di mana pun ditemukannya. Satu `catch` di dalam loop mengubah
semuanya menjadi pesan.

```cpp
double read_number(std::istream& in) {
    double number = 0;
    if (!(in >> number)) {
        throw std::runtime_error("a number is missing");
    }
    return number;
}

double calculate(const std::string& line) {
    std::istringstream in(line);
    double result = read_number(in);
    char operation = ' ';
    while (in >> operation) {
        double number = read_number(in);
        switch (operation) {
        case '+':
            result += number;
            break;
        case '-':
            result -= number;
            break;
        case '*':
            result *= number;
            break;
        case '/':
            if (number == 0) {
                throw std::runtime_error("division by zero");
            }
            result /= number;
            break;
        default:
            throw std::runtime_error(std::string("unknown operation ") + operation);
        }
    }
    return result;
}
```

```cpp
while (std::cout << "> " && std::getline(std::cin, line)) {
    try {
        std::cout << calculate(line) << "\n";
    } catch (const std::runtime_error& error) {
        std::cout << "error: " << error.what() << "\n";
    }
}
```

Telusuri `3 + 4 * 2`:

| Langkah | Dibaca | `result` |
|---|---|---|
| `read_number` | 3 | 3 |
| loop | `+`, 4 | 7 |
| loop | `*`, 2 | 14 |
| `in >> operation` gagal | tidak ada yang tersisa | 14 dikembalikan |

Baris-baris lain dari contoh di bab ini:

- `8 / 0`: `case '/'` melempar `division by zero`.
- `5 +`: loop-nya membaca `+`, lalu `read_number` tidak menemukan apa-apa
  dan melempar `a number is missing`.
- `2 ? 3`: `?` dibaca sebagai operasi, 3 sebagai angkanya, lalu
  `default` dari `switch` melempar exception.

`read_number` menerima `std::istream&`, yaitu tipe umum di balik
`std::cin`, `std::istringstream`, dan file di bab berikutnya. Fungsi ini
bisa dipakai untuk semuanya.

Kenapa memeriksa 0 sendiri? Membagi `double` dengan 0 tidak melempar
exception. Hasilnya sebuah nilai khusus, seperti yang ditunjukkan
`exercises/27/homework/solutions/04-divide-doubles.cpp`:

    inf
    -inf

`inf` berarti "tak hingga". Tanpa pemeriksaan itu, kalkulatornya akan
mencetak `inf`, dan setiap langkah berikutnya akan dilanjutkan dengan
nilai itu. Untuk bilangan bulat, pembagian dengan 0 adalah undefined
behaviour. Dalam kedua kasus C++ tidak melempar apa pun, jadi program
yang ingin memberi pesan harus memeriksanya sendiri.

Pengurainya punya batas. `>>` ke dalam `double` berhenti di karakter
pertama yang tidak mungkin menjadi bagian dari angka, jadi spasi boleh
tidak ada, dan baris kosong tidak punya angka:

Input:

```text
3+4*2

1 2
```

Output:

    > 3+4*2
    14
    >
    error: a number is missing
    > 1 2
    error: a number is missing
    >

`1 2` memberi pesan yang membingungkan: `2` dibaca sebagai operasi
bertipe `char`, lalu angka sesudahnya tidak ada. Pesan yang lebih baik
memerlukan pemeriksaan bahwa operasinya salah satu dari `+ - * /`
sebelum membaca angkanya. Itu perbaikan yang bagus untuk dicoba.

**Kesalahan umum.**

- Menaruh `try` di luar seluruh loop. Akibatnya kesalahan pertama
  mengakhiri program, meskipun dengan sopan.
- Membaca operasinya ke dalam `std::string` dengan `>>`. Akibatnya
  `3 + 4` berhasil, tetapi `3 +4` dan `3+4` tidak: `>>` ke dalam string
  membaca sampai spasi berikutnya, jadi operasinya menjadi `+4`.
- Menangkap `std::exception` di `calculate` lalu mengembalikan 0.
  Akibatnya pemanggil mencetak 0 untuk setiap kesalahan, dan pengguna
  tidak bisa membedakan error dari hasil.
