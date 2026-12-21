# 08. Input dan output terformat

Sejauh ini nilai-nilainya diketik langsung di dalam kode. Bab ini
membacanya dari keyboard, lalu mencetak hasilnya dalam kolom yang rapi.

## Membaca dengan std::cin

```cpp
#include <iostream>
#include <string>

int main() {
    std::string name;
    int age = 0;

    std::cout << "Name: ";
    std::cin >> name;
    std::cout << "Age: ";
    std::cin >> age;

    std::cout << name << " will be " << age + 1 << " next year.\n";
    return 0;
}
```

Contoh saat dijalankan, dengan `Keiko` dan `16` yang diketik:

    Name: Keiko
    Age: 16
    Keiko will be 17 next year.

`std::cin` adalah input standar, biasanya keyboard. `>>` membaca sebuah
nilai dan menyimpannya di variabel. Tipe variabelnya menentukan cara
teks itu dibaca: untuk `int`, yang diharapkan adalah digit.

`>>` melewati spasi dan baris baru, lalu membaca sampai spasi
berikutnya. Jadi ia membaca satu **kata**. Kalau kamu mengetik
`Keiko Tanaka` sebagai nama, `Keiko` masuk ke `name` dan `Tanaka`
tertinggal untuk pertanyaan berikutnya.

## Membaca satu baris penuh

`std::getline(std::cin, text)` membaca semuanya sampai **Enter**,
termasuk spasi.

Ada satu jebakan saat kamu mencampurnya dengan `>>`. Setelah
`std::cin >> year`, baris baru dari tombol Enter masih menunggu. Sebuah
`getline` tepat sesudahnya langsung menemukan baris baru itu dan
mengembalikan string kosong. `std::ws` melewati spasi dan baris baru
yang masih menunggu:

```cpp
int year = 0;
std::string title;

std::cout << "Year: ";
std::cin >> year;
std::cout << "Title: ";
std::getline(std::cin >> std::ws, title);

std::cout << title << " (" << year << ")\n";
```

    Year: 1999
    Title: The Iron Giant
    The Iron Giant (1999)

Aturan sederhananya: setelah `>>`, tulis
`std::getline(std::cin >> std::ws, text)`.

## Memformat dengan std::format

Menggabung banyak potongan dengan `<<` jadi sulit dibaca. `std::format`
membuat string dari sebuah pola. Setiap `{}` diisi dengan nilai
berikutnya:

```cpp
std::string item = "Noodles";
int count = 3;
double price = 12.5;

std::cout << std::format("{} x {} = {}\n", count, item, count * price);
std::cout << std::format("{:.2f}\n", count * price);
std::cout << std::format("[{:>10}]\n", item);
std::cout << std::format("[{:<10}]\n", item);
std::cout << std::format("[{:^10}]\n", item);
std::cout << std::format("[{:05}]\n", count);
```

    3 x Noodles = 37.5
    37.50
    [   Noodles]
    [Noodles   ]
    [ Noodles  ]
    [00003]

Di dalam kurung kurawal, setelah titik dua, kamu bisa menentukan cara
nilainya ditampilkan:

| Pola | Arti |
|---|---|
| `{:.2f}` | dua digit di belakang tanda desimal |
| `{:>10}` | lebar 10, rata kanan |
| `{:<10}` | lebar 10, rata kiri |
| `{:^10}` | lebar 10, rata tengah |
| `{:05}` | lebar 5, diisi dengan nol |
| `{:->10}` | lebar 10, diisi dengan `-` |
| `{:>10.2f}` | lebar dan desimal sekaligus |

`std::format` membutuhkan `#include <format>`. Compiler mencocokkan
polanya dengan nilai-nilainya. Pola yang salah menjadi error saat
compile, walaupun pesannya panjang dan membingungkan. Kalau kamu
mendapat error berhalaman-halaman yang menyebut `format`, periksa dulu
kurung kurawalmu.

::: note
C++23 menambahkan `std::println("{}", x)`, yang memformat dan mencetak
dalam satu langkah. Di C++20 kamu menulis
`std::cout << std::format(...)`.
:::

## Tabel

Pakai lebar yang sama di setiap baris, dan kolomnya akan sejajar:

```cpp
std::cout << std::format("{:<10}{:>5}{:>10}\n", "Item", "Qty", "Price");
std::cout << std::format("{:<10}{:>5}{:>10.2f}\n", "Noodles", 3, 12.5);
std::cout << std::format("{:<10}{:>5}{:>10.2f}\n", "Iced tea", 10, 8.0);
```

    Item        Qty     Price
    Noodles       3     12.50
    Iced tea     10      8.00

Teks biasanya rata kiri dan angka rata kanan.

## Bagaimana kalau input-nya salah?

Kalau kamu mengetik `abc` padahal yang diharapkan `int`, pembacaannya
gagal. Variabelnya menjadi 0, dan setiap `>>` sesudahnya ikut gagal
tanpa menunggu. Program tampak melaju begitu saja melewati sisa
pertanyaannya. Bab 10 menunjukkan cara mendeteksi hal ini dan bertanya
lagi. Sampai saat itu, ketiklah apa yang diharapkan program.

::: try-this
Jalankan `exercises/08/01-cin.cpp` dan ketik `sixteen` sebagai umurnya.
Lalu jalankan lagi dan ketik `Keiko 16` sebagai namanya. Jelaskan kedua
hasilnya.
:::

## PR

::: homework
### Soal 1 — Persegi panjang

Buka `exercises/08/homework/01-rectangle.cpp`. Tanyakan lebar dan
tinggi, lalu cetak luas dan kelilingnya:

    Width: 4.5
    Height: 2
    Area: 9
    Perimeter: 13

### Soal 2 — Pertanyaan yang terlewat

Buka `exercises/08/homework/02-skipped-question.cpp`. Program ini
menanyakan kota tetapi tidak menunggu jawabannya. Perbaiki, sehingga
kota yang namanya mengandung spasi juga bisa dibaca.

### Soal 3 — Struk

Buka `exercises/08/homework/03-receipt.cpp`. Cetak struk ini. Biarkan
program yang menghitung jumlahnya:

    Noodles x2       25.00
    Iced tea x1       8.50
    ----------------------
    Total            33.50

### Tantangan — Suhu

Buka `exercises/08/homework/04-temperature.cpp`. Baca suhu dalam Celsius
dan cetak dalam tiga skala, dengan satu desimal. Fahrenheit adalah
Celsius kali 9/5 ditambah 32. Kelvin adalah Celsius ditambah 273.15.

    Celsius: 31.5
    Celsius         31.5
    Fahrenheit      88.7
    Kelvin         304.6
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](08-input-and-output-solutions.html).
