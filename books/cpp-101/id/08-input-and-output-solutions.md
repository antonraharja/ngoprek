# 08. Input dan output terformat — Solusi PR

File solusinya ada di `exercises/08/homework/solutions/`.

## Soal 1 — Persegi panjang

**Cara memikirkannya.** Input, olah, output. Ukurannya bisa punya
desimal, jadi keduanya `double`.

```cpp
double width = 0;
double height = 0;

std::cout << "Width: ";
std::cin >> width;
std::cout << "Height: ";
std::cin >> height;

std::cout << "Area: " << width * height << "\n";
std::cout << "Perimeter: " << 2 * (width + height) << "\n";
```

**Kesalahan umum.**

- Memakai `int`. Mengetik `4.5` akan menyimpan 4 dan menyisakan `.5`,
  yang merusak pembacaan berikutnya.
- `2 * width + height` tanpa tanda kurung.

## Soal 2 — Pertanyaan yang terlewat

**Cara memikirkannya.** Baris baru setelah umur masih menunggu, dan
`getline` menganggapnya sebagai baris kosong. Lewati dengan `std::ws`:

```cpp
std::getline(std::cin >> std::ws, city);
```

    Age: 16
    City: Banda Aceh
    16, from Banda Aceh

**Kesalahan umum.**

- Mengganti `getline` dengan `std::cin >> city`. Program memang
  menunggu, tetapi hanya membaca `Banda`.

## Soal 3 — Struk

**Cara memikirkannya.** Dua kolom: lebar 12 rata kiri, dan lebar 10 rata
kanan dengan dua desimal. Garis putus-putusnya adalah string kosong yang
diisi `-` sampai 22, yaitu lebar totalnya.

```cpp
double noodles = 2 * 12.5;
double tea = 8.5;

std::cout << std::format("{:<12}{:>10.2f}\n", "Noodles x2", noodles);
std::cout << std::format("{:<12}{:>10.2f}\n", "Iced tea x1", tea);
std::cout << std::format("{:-<22}\n", "");
std::cout << std::format("{:<12}{:>10.2f}\n", "Total", noodles + tea);
```

**Kesalahan umum.**

- `{:10.2}` tanpa `f`. Artinya dua digit *penting* (significant digits),
  jadi 25 tampil benar tetapi 33.5 menjadi 34.

## Tantangan — Suhu

**Cara memikirkannya.** Hitung dulu kedua hasilnya, lalu cetak tiga
baris dengan pola yang sama.

```cpp
double celsius = 0;
std::cout << "Celsius: ";
std::cin >> celsius;

double fahrenheit = celsius * 9 / 5 + 32;
double kelvin = celsius + 273.15;

std::cout << std::format("{:<12}{:>8.1f}\n", "Celsius", celsius);
std::cout << std::format("{:<12}{:>8.1f}\n", "Fahrenheit", fahrenheit);
std::cout << std::format("{:<12}{:>8.1f}\n", "Kelvin", kelvin);
```

**Kesalahan umum.**

- `celsius * (9 / 5) + 32`. Bagian di dalam tanda kurung adalah
  pembagian bilangan bulat dan hasilnya 1. `celsius * 9 / 5` aman,
  karena `celsius * 9` sudah berupa `double`.
