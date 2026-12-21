# 27. Menangani error — Solusi PR

File solusinya ada di `exercises/27/homework/solutions/`.

## Soal 1 — Pembagian yang aman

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

`return a / b;` berubah menjadi optional dengan sendirinya.

## Soal 2 — Umur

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

Output untuk tiga kali menjalankan:

    Age: 16
    Next year: 17

    Age: sixteen
    That is not a number.

    Age: 99999999999
    That number is too large.

**Kesalahan umum.**

- Mengonversi di tengah-tengah output, seperti pada program aslinya.
  Akibatnya `Next year: ` sudah tercetak saat exception dilempar.
- Memakai `age` setelah blok `try`. Variabel itu hanya ada di dalam blok.
  Semua yang membutuhkan hasilnya juga harus berada di dalam `try`.

## Soal 3 — Hanya tanggal yang valid

**Cara memikirkannya.** Periksa bulannya dulu. Kalau tidak,
`days_in_month` akan ditanyai tentang bulan 13. Jumlah hari bergantung
pada bulan, dan untuk Februari juga pada tahun.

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

`read_number` menerima `std::istream&`, yaitu tipe umum di balik
`std::cin`, `std::istringstream`, dan file di bab berikutnya. Fungsi ini
bisa dipakai untuk semuanya.

**Kesalahan umum.**

- Menaruh `try` di luar seluruh loop. Akibatnya kesalahan pertama
  mengakhiri program, meskipun dengan sopan.
