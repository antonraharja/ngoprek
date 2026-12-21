# 28. File dan argumen — Solusi PR

File solusinya ada di `exercises/28/homework/solutions/`.

## Soal 1 — Beri nomor baris

```cpp
int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "usage: " << argv[0] << " FILE\n";
        return 1;
    }
    std::ifstream file(argv[1]);
    if (!file) {
        std::cerr << argv[0] << ": cannot open " << argv[1] << "\n";
        return 1;
    }
    std::string line;
    for (int number = 1; std::getline(file, line); ++number) {
        std::cout << std::format("{:>4}  {}\n", number, line);
    }
    return 0;
}
```

    $ g++ -std=c++20 -Wall -Wextra -pedantic -o number-lines exercises/28/homework/solutions/01-number-lines.cpp
    $ ./number-lines exercises/28/homework/sales.csv
       1  product,quantity,price
       2  noodles,3,12000
       3  tea,10,5000
       4  noodles,1,12000
       5  rice,two,14000
       6  tea,4,5500

Loop `for` boleh memakai operasi baca sebagai kondisinya. Loop berhenti
saat tidak ada baris lagi.

## Soal 2 — Cari

**Cara memikirkannya.** Loop yang sama dengan sebuah `if`. Sebuah `bool`
mengingat apakah ada yang ditemukan, untuk exit status.

```cpp
bool found = false;
std::string line;
for (int number = 1; std::getline(file, line); ++number) {
    if (line.find(wanted) != std::string::npos) {
        std::cout << number << ": " << line << "\n";
        found = true;
    }
}
return found ? 0 : 1;
```

    $ g++ -std=c++20 -Wall -Wextra -pedantic -o search exercises/28/homework/solutions/02-search.cpp
    $ ./search tea exercises/28/homework/sales.csv
    3: tea,10,5000
    6: tea,4,5500

Kamu baru saja menulis `grep` kecil, salah satu tool Linux yang paling
sering dipakai. Exit status yang dipakainya sama.

## Soal 3 — Catatan

**Cara memikirkannya.** Jumlah argumen menentukan apa yang harus
dilakukan. Menambahkan catatan membutuhkan `std::ios::app`, karena tanpa
itu setiap catatan baru akan menghapus yang lain.

```cpp
std::ofstream file(path, std::ios::app);
file << argv[1] << "\n";
file.close();
if (!file) {
    std::cerr << argv[0] << ": cannot write " << path << "\n";
    return 1;
}
```

    $ g++ -std=c++20 -Wall -Wextra -pedantic -o notes exercises/28/homework/solutions/03-notes.cpp
    $ ./notes "buy milk"
    $ ./notes "call Arif"
    $ ./notes
    - buy milk
    - call Arif
    $ ./notes buy milk
    usage: ./notes ["TEXT"]

Tanpa tanda kutip, shell mengirimkan dua argumen. Program menolaknya
daripada menebak.

`file.close()` memastikan semuanya sudah tertulis, dan baru setelah itu
file-nya diperiksa. Dengan begitu, kegagalan membuka dan
kegagalan menulis sama-sama ketahuan.

## Tantangan — Laporan CSV

**Cara memikirkannya.** Untuk setiap baris: pisahkan, periksa, tambahkan
ke map. Baca ketiga bagiannya sebagai teks dan konversikan dengan
`parse_int`. Dengan begitu, angka yang rusak tidak bisa mengganggu yang
lain.

```cpp
std::map<std::string, long long> totals;
std::string line;
std::getline(file, line);  // skip the header
for (int number = 2; std::getline(file, line); ++number) {
    std::istringstream in(line);
    std::string product;
    std::string quantity_text;
    std::string price_text;
    std::getline(in, product, ',');
    std::getline(in, quantity_text, ',');
    std::getline(in, price_text);

    auto quantity = parse_int(quantity_text);
    auto price = parse_int(price_text);
    if (product.empty() || !quantity || !price) {
        std::cerr << path << ":" << number << ": skipped: " << line << "\n";
        continue;
    }
    totals[product] += static_cast<long long>(*quantity) * *price;
}
```

    exercises/28/homework/sales.csv:5: skipped: rice,two,14000
    noodles        48000
    tea            72000

**Kesalahan umum.**

- Memakai `int` untuk totalnya. Harga dalam rupiah mencapai 2 miliar
  lebih cepat daripada yang kamu kira.
- Membaca bagian terakhir dengan `','` juga. Di sini hasilnya benar,
  tetapi bagian terakhir seharusnya dibaca sampai akhir baris.
