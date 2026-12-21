# 28. File dan argumen

Semua yang diingat sebuah program hilang saat program itu berakhir,
kecuali kalau ditulis ke file. Selain itu, tool sungguhan tidak mengajukan
pertanyaan. Tool menerima instruksinya dari command line.

## Menulis file

```cpp
std::ofstream file("scores.txt");
if (!file) {
    std::cerr << "cannot write scores.txt\n";
    return 1;
}
file << "Keiko 88\n";
file << "Arif 79\n";
std::cout << "saved\n";
```

`std::ofstream` dari `<fstream>` adalah output seperti `std::cout`, jadi
`<<` bisa dipakai, termasuk yang kamu tulis untuk tipemu sendiri.

- Membuka file yang sudah ada dengan cara ini **mengosongkannya**. Untuk
  menambahkan di akhir, buka dengan
  `std::ofstream file("scores.txt", std::ios::app);`.
- Periksa file-nya setelah dibuka. Mungkin saja program tidak bisa
  menulis di sana.
- File ditutup dengan sendirinya saat `file` keluar dari scope. Itulah
  RAII.

File-nya muncul di folder tempat kamu menjalankan program.

## Membaca file

```cpp
std::ifstream file("scores.txt");
if (!file) {
    std::cerr << "cannot open scores.txt\n";
    return 1;
}
```

    $ g++ -std=c++20 -Wall -Wextra -pedantic -o write exercises/28/01-write.cpp
    $ g++ -std=c++20 -Wall -Wextra -pedantic -o read exercises/28/02-read.cpp
    $ ./write
    saved
    $ echo "Sari eighty" >> scores.txt
    $ ./read
    Keiko has 88
    Arif has 79
    scores.txt:3: expected NAME SCORE

(`echo ... >> scores.txt` menambahkan satu baris dari terminal.)

Polanya terdiri atas dua langkah. `std::getline` membaca satu baris, lalu
`std::istringstream` mengurai baris itu. Kalau ada satu baris yang rusak,
hanya baris itu yang hilang. Kalau seluruh file dibaca dengan
`file >> name >> score`, semua yang ada setelah kesalahan pertama akan
hilang.

Pesan seperti `scores.txt:3:` menyebutkan file dan barisnya, persis
seperti yang dilakukan compiler.

## std::cerr dan exit status

Program punya dua output. `std::cout` untuk hasil dan `std::cerr` untuk
pesan. Di terminal keduanya tampak sama, tetapi shell bisa
memisahkannya: `./read > out.txt` menulis hasilnya ke file, dan pesannya
tetap muncul di layar.

`return 0;` di `main` berarti berhasil. Angka lain berarti gagal. Program
dan script lain melihat angka itu. Di terminal, `echo $?` menampilkan
angka dari program yang terakhir dijalankan.

## Argumen

Saat kamu mengetik `g++ -o hello hello.cpp`, kata-kata setelah `g++`
adalah **argumennya**. Programmu juga mendapatkannya:

```cpp
int main(int argc, char* argv[]) {
    const std::vector<std::string> arguments(argv + 1, argv + argc);

    std::cout << "program: " << argv[0] << "\n";
    for (const std::string& argument : arguments) {
        std::cout << "argument: " << argument << "\n";
    }
    return 0;
}
```

    $ g++ -std=c++20 -Wall -Wextra -pedantic -o arguments exercises/28/03-arguments.cpp
    $ ./arguments one "two words" 3
    program: ./arguments
    argument: one
    argument: two words
    argument: 3

`argc` adalah jumlah kata, termasuk nama programnya. `argv` menyimpan
kata-kata itu, dalam bentuk lama dari C. Baris pertama program menaruh
semuanya kecuali nama program ke dalam vector berisi string, dan sejak
itu kamu bisa melupakan `argc` dan `argv`.

Argumen selalu berupa teks. `"3"` adalah string, jadi pakai `parse_int`
dari Bab 27 kalau kamu membutuhkan angkanya. Tanda kutip di shell membuat
beberapa kata tetap menjadi satu.

## Tool yang lengkap

```cpp
int main(int argc, char* argv[]) {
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

    int lines = 0;
    int words = 0;
    std::string line;
    while (std::getline(file, line)) {
        ++lines;
        std::istringstream in(line);
        std::string word;
        while (in >> word) {
            ++words;
        }
    }
    std::cout << lines << " lines, " << words << " words\n";
    return 0;
}
```

    $ g++ -std=c++20 -Wall -Wextra -pedantic -o count exercises/28/04-count.cpp
    $ ./count scores.txt
    3 lines, 6 words
    $ ./count nothing.txt
    ./count: cannot open nothing.txt
    $ echo $?
    1
    $ ./count
    usage: ./count FILE

Ini kebiasaan baik untuk sebuah tool command line:

- Pemakaian yang salah mencetak baris yang diawali `usage:`.
- Error ditulis ke `std::cerr` dan menyebutkan nama file-nya.
- Exit status memberi tahu apakah program berhasil.

Header `<filesystem>` punya fungsi-fungsi untuk file dan folder, seperti
`std::filesystem::exists(path)`, `remove`, dan `create_directory`.

::: try-this
Hapus `scores.txt` dengan `rm scores.txt` lalu jalankan `./read`. Setelah
itu jalankan `./read; echo $?`.
:::

## PR

Compile dari folder `cpp-work` dan jalankan programnya dengan argumen.

::: homework
### Soal 1 — Beri nomor baris

Buka `exercises/28/homework/01-number-lines.cpp`. Program ini menerima
nama file dan mencetak setiap baris dengan nomornya di depan.

### Soal 2 — Cari

Buka `exercises/28/homework/02-search.cpp`. `./search TEXT FILE` mencetak
semua baris yang memuat teks itu, beserta nomornya. Exit status-nya 0
kalau ada yang ditemukan, 1 kalau tidak, dan 2 kalau terjadi error.

### Soal 3 — Catatan

Buka `exercises/28/homework/03-notes.cpp`. `./notes "buy milk"`
menambahkan satu baris ke `notes.txt`. `./notes` tanpa argumen mencetak
semua catatan.

### Tantangan — Laporan CSV

Buka `exercises/28/homework/04-csv.cpp`. File
`exercises/28/homework/sales.csv` berisi produk, jumlah, dan harga di
setiap barisnya, setelah baris pertama yang berisi nama kolom. Cetak total untuk setiap produk. Laporkan baris yang
rusak beserta nomornya, lalu lanjutkan. `std::getline(in, text, ',')`
membaca sampai koma berikutnya.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](28-files-and-arguments-solutions.html).
