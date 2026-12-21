# 28. File dan argumen — Solusi PR

File solusinya ada di `exercises/28/homework/solutions/`.

## Soal 1 — Beri nomor baris

**Cara memikirkannya.** Program ini punya tiga bagian, dengan urutan yang
sama seperti `count` di bab ini: periksa argumen, buka file, lalu
pekerjaan sebenarnya. Pekerjaan sebenarnya adalah loop per baris dengan
penghitung yang bertambah satu untuk setiap baris.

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

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o number-lines exercises/28/homework/solutions/01-number-lines.cpp
./number-lines exercises/28/homework/sales.csv
```

Output:

       1  product,quantity,price
       2  noodles,3,12000
       3  tea,10,5000
       4  noodles,1,12000
       5  rice,two,14000
       6  tea,4,5500

```bash
./number-lines nothing.csv
```

Output:

    ./number-lines: cannot open nothing.csv

```bash
./number-lines
```

Output:

    usage: ./number-lines FILE

Loop `for` boleh memakai operasi baca sebagai kondisinya. Loop berhenti
saat tidak ada baris lagi.

Baca `for`-nya sebagai tiga bagian, seperti di Bab 10: `int number = 1`
dijalankan sekali di awal, `std::getline(file, line)` adalah kondisi yang
diperiksa sebelum setiap putaran, dan `++number` dijalankan setelah
setiap putaran. Penghitung dan loop-nya saling terkait, jadi `for`
menyatukannya di satu baris.

`{:>4}` mencetak angkanya rata kanan dalam 4 karakter. Dengan begitu
angkanya tetap berada di satu kolom sampai baris 9999, seperti cara
editor menampilkan nomor baris.

`std::ifstream file(argv[1]);` langsung memakai teks gaya C itu. Program
ini memakai setiap argumen hanya sekali, jadi vector berisi string dari
bab ini tidak diperlukan di sini.

**Kesalahan umum.**

- `int number = 0` dengan `++number` sebelum mencetak di satu tempat dan
  sesudahnya di tempat lain. Putuskan sekali saja: di sini baris
  pertama adalah 1, seperti cara compiler menghitung.
- Mencetak pesan usage dengan `std::cout`. Akibatnya script yang
  menjalankan `./number-lines > out.txt` tanpa nama file mendapat file
  berisi teks usage, dan tidak melihat apa pun di layar.

## Soal 2 — Cari

**Cara memikirkannya.** Loop yang sama dengan sebuah `if`. Sebuah `bool`
mengingat apakah ada yang ditemukan, untuk exit status.

Ada tiga kemungkinan hasil, dan masing-masing mendapat angkanya sendiri:
ditemukan (0), tidak ditemukan (1), dan sama sekali tidak bisa mencari
(2). Tidak menemukan apa-apa bukanlah error. Pencariannya berhasil,
jawabannya "tidak". Karena itulah hal ini tidak dilaporkan seperti file
yang tidak ada.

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

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o search exercises/28/homework/solutions/02-search.cpp
./search tea exercises/28/homework/sales.csv; echo $?
```

Output:

    3: tea,10,5000
    6: tea,4,5500
    0

```bash
./search coffee exercises/28/homework/sales.csv; echo $?
```

Output:

    1

```bash
./search tea nothing.csv; echo $?
```

Output:

    ./search: cannot open nothing.csv
    2

Kamu baru saja menulis `grep` kecil, salah satu tool Linux yang paling
sering dipakai. Exit status yang dipakainya sama. Dengan `-n`, `grep`
juga mencetak nomor baris:

```bash
grep -n tea exercises/28/homework/sales.csv; echo $?
```

Output:

    3:tea,10,5000
    6:tea,4,5500
    0

```bash
grep -n coffee exercises/28/homework/sales.csv; echo $?
```

Output:

    1

`return found ? 0 : 1;` mengubah `bool` menjadi exit status. `found`
tidak boleh di-reset di dalam loop, dan loop-nya tidak boleh berhenti di
kecocokan pertama, karena setiap baris yang cocok harus dicetak.

`line.find(wanted)` mencari teks itu di mana pun di dalam baris.
Pencariannya membedakan huruf besar dan kecil: `Tea` tidak akan cocok
dengan `tea`. `std::string::npos` adalah nilai khusus yang dikembalikan
`find` kalau tidak ada yang cocok, seperti di Bab 7.

**Kesalahan umum.**

- Mengembalikan 1 untuk "tidak bisa membuka". Akibatnya script tidak bisa
  membedakan "file-nya tidak memuat teks itu" dari "file-nya tidak ada".
- `if (line.find(wanted))`. `find` mengembalikan posisi, dan posisi 0,
  yaitu kecocokan di awal baris, akan dianggap salah. Bandingkan dengan
  `std::string::npos`.

## Soal 3 — Catatan

**Cara memikirkannya.** Jumlah argumen menentukan apa yang harus
dilakukan. Menambahkan catatan membutuhkan `std::ios::app`, karena tanpa
itu setiap catatan baru akan menghapus yang lain.

| `argc` | Artinya | Yang dilakukan program |
|---|---|---|
| 1 | hanya nama program | mencetak semua catatan |
| 2 | satu catatan | menambahkannya ke file |
| lebih | beberapa kata tanpa tanda kutip | menolak, dengan pesan usage |

```cpp
std::ofstream file(path, std::ios::app);
file << argv[1] << "\n";
file.close();
if (!file) {
    std::cerr << argv[0] << ": cannot write " << path << "\n";
    return 1;
}
```

`rm -f notes.txt` menghapus catatan dari percobaan sebelumnya, jadi
daftarnya mulai kosong:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o notes exercises/28/homework/solutions/03-notes.cpp
rm -f notes.txt
./notes "buy milk"
./notes "call Arif"
./notes
```

Output:

    - buy milk
    - call Arif

```bash
./notes buy milk
```

Output:

    usage: ./notes ["TEXT"]

Tanpa tanda kutip, shell mengirimkan dua argumen. Program menolaknya
daripada menebak.

`file.close()` memastikan semuanya sudah tertulis, dan baru setelah itu
file-nya diperiksa. Dengan begitu, kegagalan membuka dan kegagalan
menulis sama-sama ketahuan.

Membaca catatan sebelum ada catatan sama sekali bukanlah error di sini.
`std::ifstream` gagal membuka `notes.txt`, loop-nya tidak membaca
apa-apa, dan program tidak mencetak apa-apa. Untuk program catatan,
"belum ada catatan" adalah keadaan yang normal. Program yang mengharuskan
file-nya ada, seperti `count`, sebaiknya melaporkannya.

`exercises/28/homework/solutions/03-notes-wrong.cpp` membuka file tanpa
`std::ios::app`. Di sini program itu dijalankan di folder terpisah,
supaya tidak menyentuh catatan di atas:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o notes-wrong exercises/28/homework/solutions/03-notes-wrong.cpp
mkdir -p wrong-notes
cd wrong-notes
../notes-wrong "buy milk"
../notes-wrong "call Arif"
../notes-wrong
```

Output:

    - call Arif

```bash
cd ..
```

Setiap kali dijalankan, program mengosongkan file sebelum menulis, jadi
hanya catatan terakhir yang tersisa. Program tidak melaporkan error,
karena tidak ada yang gagal: ia melakukan persis apa yang diperintahkan.

**Kesalahan umum.**

- Memeriksa `file` tepat setelah dibuka dan tidak pernah setelah
  menulis. Disk yang penuh akan luput dari perhatian.
- Menggabungkan semua argumen menjadi satu catatan. Kelihatannya ramah,
  tetapi dengan dua spasi di antara `buy` dan `milk`, catatannya akan
  disimpan dengan satu spasi, dan `*`
  akan diganti dengan nama-nama file sebelum program melihatnya. Tanda
  kutip adalah cara yang jujur.

## Tantangan — Laporan CSV

**Cara memikirkannya.** Untuk setiap baris: pisahkan, periksa, tambahkan
ke map. Baca ketiga bagiannya sebagai teks dan konversikan dengan
`parse_int`. Dengan begitu, angka yang rusak tidak bisa mengganggu yang
lain. Path-nya datang dari command line, dengan pemeriksaan yang sama
seperti `count` di bab ini.

```cpp
if (argc != 2) {
    std::cerr << "usage: " << argv[0] << " FILE\n";
    return 1;
}
const std::string path = argv[1];
std::ifstream file(path);
if (!file) {
    std::cerr << argv[0] << ": cannot open " << path << "\n";
    return 1;
}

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

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o csv exercises/28/homework/solutions/04-csv.cpp
./csv exercises/28/homework/sales.csv
```

Output:

    exercises/28/homework/sales.csv:5: skipped: rice,two,14000
    noodles        48000
    tea            72000

Ikuti file-nya baris demi baris:

| Baris | Teks | `quantity` | `price` | Apa yang terjadi |
|---|---|---|---|---|
| 1 | `product,quantity,price` | | | dilewati sebelum loop |
| 2 | `noodles,3,12000` | 3 | 12000 | noodles: 36000 |
| 3 | `tea,10,5000` | 10 | 5000 | tea: 50000 |
| 4 | `noodles,1,12000` | 1 | 12000 | noodles: 48000 |
| 5 | `rice,two,14000` | kosong | 14000 | dilaporkan, dilewati |
| 6 | `tea,4,5500` | 4 | 5500 | tea: 72000 |

Penghitung loop-nya dimulai dari 2, karena baris pertama sudah dibaca
sebelum loop. Dengan begitu pesan untuk baris yang rusak menyebut baris
5, sama seperti yang ditampilkan editor. Pesannya diawali path seperti
yang diketik, sama seperti pesan compiler. Rice sama sekali tidak muncul
di total: satu-satunya barisnya rusak.

`totals[product] += ...` bekerja untuk produk yang belum ada di map,
karena `[]` pada `std::map` membuat entri dengan nilai 0, seperti di Bab
15. Map-nya terurut berdasarkan key, jadi produk-produknya keluar dalam
urutan abjad.

`static_cast<long long>(*quantity) * *price` mengonversi sebelum
mengalikan. Dua `int` yang dikalikan menghasilkan `int`, dan kalau hasil
kalinya terlalu besar untuk `int`, overflow-nya terjadi sebelum hasilnya
disimpan di `long long`.

**Kesalahan umum.**

- Memakai `int` untuk totalnya. Harga dalam rupiah mencapai 2 miliar
  lebih cepat daripada yang kamu kira.
- Membaca bagian terakhir dengan `','` juga. Di sini hasilnya benar,
  tetapi bagian terakhir seharusnya dibaca sampai akhir baris.
- Tidak melewati baris pertama. Baris itu dilaporkan rusak, karena
  `quantity` bukan angka, dan itu tanda bahwa baris judul kolomnya
  diperlakukan sebagai data.
- `std::stoi` sebagai pengganti `parse_int`. `std::stoi("2x")`
  menghasilkan 2, jadi salah ketik di file akan dihitung, bukan
  dilaporkan.
