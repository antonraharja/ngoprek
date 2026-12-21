# 28. File dan argumen

Semua yang diingat sebuah program hilang saat program itu berakhir,
kecuali kalau ditulis ke file. Selain itu, tool sungguhan tidak mengajukan
pertanyaan. Tool menerima instruksinya dari command line.

Keduanya bermuara pada teks. File adalah deretan karakter di disk, dan
argumen sebuah program adalah beberapa kata teks yang diserahkan shell
saat menjalankan program itu. Bab ini menunjukkan cara menulis dan
membaca file, cara mengambil argumen, dan kebiasaan yang membuat program
kecil berperilaku seperti tool yang layak.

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

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o write exercises/28/01-write.cpp
./write
```

Output:

    saved

```bash
cat scores.txt
```

Output:

    Keiko 88
    Arif 79

`cat` mencetak isi file di terminal. File itu berisi persis apa yang
dikirim program dengan `<<`, termasuk `\n` di akhir setiap baris. Isinya
teks biasa, jadi kamu juga bisa membukanya di VS Code.

- Membuka file yang sudah ada dengan cara ini **mengosongkannya**. Untuk
  menambahkan di akhir, buka dengan
  `std::ofstream file("scores.txt", std::ios::app);`.
- Periksa file-nya setelah dibuka. Mungkin saja program tidak bisa
  menulis di sana.
- File ditutup dengan sendirinya saat `file` keluar dari scope. Itulah
  RAII.

File-nya muncul di folder tempat kamu menjalankan program.

### Menambahkan ke file

`std::ios::app` adalah singkatan dari "append" (menambahkan).
`exercises/28/05-append.cpp` menambahkan satu baris setiap kali
dijalankan:

```cpp
std::ofstream file("log.txt", std::ios::app);
if (!file) {
    std::cerr << "cannot write log.txt\n";
    return 1;
}
file << "the program ran\n";
std::cout << "added a line to log.txt\n";
```

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o append exercises/28/05-append.cpp
./append
```

Output:

    added a line to log.txt

```bash
./append
```

Output:

    added a line to log.txt

```bash
cat log.txt
```

Output:

    the program ran
    the program ran

Tanpa `std::ios::app`, `log.txt` hanya akan berisi satu baris, berapa
kali pun program dijalankan, karena setiap kali jalan program itu lebih
dulu mengosongkannya.

### Kalau membuka file gagal

File tidak bisa dibuat di folder yang tidak ada, di folder yang tidak
boleh kamu tulisi, atau di disk yang penuh.
`exercises/28/06-open-fail.cpp` mencoba yang pertama:

```cpp
std::ofstream file("no-such-folder/scores.txt");
if (!file) {
    std::cerr << "cannot write no-such-folder/scores.txt\n";
    return 1;
}
```

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o open-fail exercises/28/06-open-fail.cpp
./open-fail
```

Output:

    cannot write no-such-folder/scores.txt

Tanpa pemeriksaan itu, program akan terus berjalan, setiap `<<` tidak
melakukan apa-apa, dan program berakhir seolah-olah semuanya lancar.
Stream yang sudah gagal akan tetap gagal dan mengabaikan semua yang
datang sesudahnya. `if (!file)` menanyakan kepada stream apakah ia masih
dalam keadaan baik.

### Kapan datanya sampai ke disk

`<<` tidak menulis setiap karakter ke disk saat itu juga. Itu akan
lambat. Stream mengumpulkan teks di sebuah **buffer**, yaitu sepotong
memory, lalu menuliskannya dalam blok besar: saat buffer penuh, saat
file ditutup, dan pada beberapa saat lainnya. Inilah sebabnya file
menutup dirinya sendiri di akhir scope: menutup file berarti menulis apa
yang masih ada di buffer.

Kamu tidak perlu melakukan apa pun terhadap hal ini, dengan satu
pengecualian. Masalah seperti disk penuh baru muncul saat buffer
benar-benar ditulis. Program yang harus tahu apakah semuanya sudah
tersimpan memanggil `file.close()` lalu memeriksa `file` sesudahnya. PR
Catatan dan proyek akhir melakukannya.

## Membaca file

```cpp
std::ifstream file("scores.txt");
if (!file) {
    std::cerr << "cannot open scores.txt\n";
    return 1;
}

std::string line;
int line_number = 0;
while (std::getline(file, line)) {
    ++line_number;
    std::istringstream fields(line);
    std::string name;
    int score = 0;
    if (fields >> name >> score) {
        std::cout << name << " has " << score << "\n";
    } else {
        std::cerr << "scores.txt:" << line_number << ": expected NAME SCORE\n";
    }
}
```

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o read exercises/28/02-read.cpp
echo "Sari eighty" >> scores.txt
echo "Budi 91" >> scores.txt
./read
```

Output:

    Keiko has 88
    Arif has 79
    scores.txt:3: expected NAME SCORE
    Budi has 91

(`echo ... >> scores.txt` menambahkan satu baris dari terminal.)

Polanya terdiri atas dua langkah. `std::getline` membaca satu baris, lalu
`std::istringstream` mengurai baris itu. Kalau ada satu baris yang rusak,
hanya baris itu yang hilang. Kalau seluruh file dibaca dengan
`file >> name >> score`, semua yang ada setelah kesalahan pertama akan
hilang.

`std::istringstream`, dari header `<sstream>`, adalah input stream yang
membaca dari sebuah string, bukan dari keyboard atau file.
`std::istringstream fields(line);` membuat stream yang menyimpan salinan
`line`. Setelah itu, `fields >> name >> score` bekerja persis seperti
`std::cin >> name >> score`, dan gagal dengan cara yang sama kalau
teksnya tidak cocok. Program memerlukan `#include <sstream>` untuknya.

`while (std::getline(file, line))` bekerja karena `std::getline`
mengembalikan stream-nya, dan stream di dalam kondisi bernilai benar
selama ia dalam keadaan baik. Di akhir file, pembacaannya gagal, stream
tidak lagi dalam keadaan baik, dan loop-nya berhenti. Ikuti untuk file
di atas:

| Ronde | `line` | `fields >> name >> score` | Dicetak |
|---|---|---|---|
| 1 | `Keiko 88` | berhasil | `Keiko has 88` |
| 2 | `Arif 79` | berhasil | `Arif has 79` |
| 3 | `Sari eighty` | gagal di `eighty` | pesannya, ke `std::cerr` |
| 4 | `Budi 91` | berhasil | `Budi has 91` |
| 5 | tidak ada yang tersisa: `getline` gagal | | loop berakhir |

Kegagalan di ronde 3 terjadi di `fields`, stream yang dibuat dari satu
baris itu. `file` sendiri masih baik-baik saja, jadi ronde berikutnya
membaca baris berikutnya. Setiap baris mendapat `fields` baru, jadi
kegagalannya tidak terbawa.

Pesan seperti `scores.txt:3:` menyebutkan file dan barisnya, persis
seperti yang dilakukan compiler.

::: warn
File yang ditulis oleh editor di Windows bisa mengakhiri setiap baris
dengan dua karakter, `\r\n`, bukan `\n`. `std::getline` hanya membuang
`\n`, jadi setiap `line` berakhir dengan `\r` yang tidak terlihat. `>>`
memperlakukannya seperti spasi, jadi `02-read.cpp` tetap bekerja, tetapi
`parse_int("12000\r")` dari Bab 27 tidak mengembalikan apa-apa, dan
membandingkan `line` dengan `"Keiko 88"` memberi `false`. Laporan CSV di
PR kemudian melewati setiap baris file seperti itu sebagai baris rusak.
`cat -A scores.txt` menampilkan `\r` sebagai `^M` sebelum `$` yang
menandai akhir setiap baris. Di VS Code, status bar menampilkan `CRLF`
atau `LF` untuk file yang sedang dibuka; klik, pilih `LF`, lalu simpan.
File yang kamu buat di terminal WSL atau di VS Code yang terhubung ke
WSL sudah memakai `LF`.
:::

### Cara lain, dan kenapa tidak

`exercises/28/07-read-words.cpp` membaca file yang sama tanpa memakai
baris:

```cpp
std::string name;
int score = 0;
while (file >> name >> score) {
    std::cout << name << " has " << score << "\n";
}
std::cout << "stopped\n";
```

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o read-words exercises/28/07-read-words.cpp
./read-words
```

Output:

    Keiko has 88
    Arif has 79
    stopped

`>>` tidak peduli dengan baris. Ia membaca `Sari`, lalu mencoba membaca
`eighty` ke dalam `int`, dan gagal. Sekarang stream untuk seluruh file
berada dalam keadaan gagal, dan setiap pembacaan sesudahnya juga gagal.
`Budi` tidak pernah tercapai, dan tidak ada pesan apa pun. Untuk file
yang disunting orang dengan tangan, bacalah per baris.

### Di mana program mencari

`"scores.txt"` adalah **relative path** (path relatif). Path itu dicari
di folder aktif terminal, bukan di folder tempat file programnya berada.
Jalankan program yang sama dari folder lain:

```bash
cd exercises
../read
```

Output:

    cannot open scores.txt

```bash
cd ..
```

`../read` menjalankan program dari folder di atasnya, sementara folder
aktifnya adalah `exercises`. Tidak ada `scores.txt` di `exercises`, jadi
program melaporkannya. Path yang diawali `/`, seperti
`/home/budi/Workspace/cpp/scores.txt`, adalah **absolute path** (path
absolut) dan bisa dipakai dari folder mana pun. Menuliskannya langsung
di dalam program adalah ide yang buruk, karena program itu lalu hanya
bisa berjalan di satu komputer. Terima path-nya sebagai argumen, seperti
yang ditunjukkan bagian-bagian berikutnya.

## std::cerr dan exit status

Program punya dua output. `std::cout` untuk hasil dan `std::cerr` untuk
pesan. Di terminal keduanya tampak sama, tetapi shell bisa
memisahkannya: `./read > out.txt` menulis hasilnya ke file, dan pesannya
tetap muncul di layar.

```bash
./read > out.txt
```

Output:

    scores.txt:3: expected NAME SCORE

```bash
cat out.txt
```

Output:

    Keiko has 88
    Arif has 79
    Budi has 91

```bash
./read 2> errors.txt
```

Output:

    Keiko has 88
    Arif has 79
    Budi has 91

```bash
cat errors.txt
```

Output:

    scores.txt:3: expected NAME SCORE

`>` mengirim `std::cout` ke file, dan `2>` mengirim `std::cerr`.
Angka-angka itu adalah cara sistem menyebut keduanya: 1 untuk output
normal, 2 untuk error. Inilah sebabnya error tempatnya di `std::cerr`.
Pengguna yang menyimpan hasil program di file tetap melihat pesannya,
dan file berisi hasil tidak tercampur pesan error.

`return 0;` di `main` berarti berhasil. Angka lain berarti gagal. Program
dan script lain melihat angka itu. Di terminal, `echo $?` menampilkan
angka dari program yang terakhir dijalankan.

```bash
./open-fail; echo $?
```

Output:

    cannot write no-such-folder/scores.txt
    1

```bash
./append; echo $?
```

Output:

    added a line to log.txt
    0

```bash
./open-fail && echo "this only runs after a success"
```

Output:

    cannot write no-such-folder/scores.txt

```bash
./append && echo "this only runs after a success"
```

Output:

    added a line to log.txt
    this only runs after a success

`;` menjalankan dua perintah berurutan. `&&` hanya menjalankan perintah
kedua kalau yang pertama berhasil, artinya: mengembalikan 0. Script dan
tool build dibangun di atas hal ini. Di bab berikutnya, `ctest`
memutuskan apakah sebuah test lulus hanya dengan melihat angka ini.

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

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o arguments exercises/28/03-arguments.cpp
./arguments one "two words" 3
```

Output:

    program: ./arguments
    argument: one
    argument: two words
    argument: 3

`argc` adalah jumlah kata, termasuk nama programnya. `argv` menyimpan
kata-kata itu, dalam bentuk lama dari C. Baris pertama program menaruh
semuanya kecuali nama program ke dalam vector berisi string, dan sejak
itu program bekerja dengan vector tersebut. `argv[0]` tetap berguna
untuk pesan, seperti yang ditunjukkan tool lengkap di bawah.

Untuk `./arguments one "two words" 3`, program menerima:

| | `argv[0]` | `argv[1]` | `argv[2]` | `argv[3]` |
|---|---|---|---|---|
| teks | `./arguments` | `one` | `two words` | `3` |

`argc` bernilai 4. `argv + 1` menunjuk ke `argv[1]` dan `argv + argc`
tepat setelah yang terakhir, jadi vector-nya mendapat tiga argumen yang
sebenarnya. `argv[0]` adalah program seperti yang diketik, dan itu
berguna di pesan seperti `usage: ./count FILE`.

Shell menyiapkan kata-katanya sebelum program dimulai. Tanda kutip di
shell membuat beberapa kata tetap menjadi satu, dan tanda kutip itu
sudah hilang saat program melihat teksnya. `*` diganti dengan nama-nama
file yang cocok:

```bash
./arguments exercises/28/homework/*.cpp
```

Output:

    program: ./arguments
    argument: exercises/28/homework/01-number-lines.cpp
    argument: exercises/28/homework/02-search.cpp
    argument: exercises/28/homework/03-notes.cpp
    argument: exercises/28/homework/04-csv.cpp

Program itu tidak pernah melihat `*`. Ia menerima empat nama file.
Begitulah `g++ *.cpp` meng-compile setiap source file di sebuah folder:
`g++` mendapat daftar nama.

### Argumen yang berupa angka

Argumen selalu berupa teks. `"3"` adalah string, jadi pakai `parse_int`
dari Bab 27 kalau kamu membutuhkan angkanya.
`exercises/28/08-repeat.cpp` mencetak sebuah teks beberapa kali:

```cpp
int main(int argc, char* argv[]) {
    const std::vector<std::string> arguments(argv + 1, argv + argc);
    if (arguments.size() != 2) {
        std::cerr << "usage: " << argv[0] << " COUNT TEXT\n";
        return 1;
    }
    std::optional<int> count = parse_int(arguments[0]);
    if (!count || *count < 1) {
        std::cerr << argv[0] << ": COUNT must be a whole number above 0, not " << arguments[0] << "\n";
        return 1;
    }
    for (int i = 0; i < *count; ++i) {
        std::cout << arguments[1] << "\n";
    }
    return 0;
}
```

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o repeat exercises/28/08-repeat.cpp
./repeat 3 hello
```

Output:

    hello
    hello
    hello

```bash
./repeat three hello
```

Output:

    ./repeat: COUNT must be a whole number above 0, not three

```bash
./repeat 0 hello
```

Output:

    ./repeat: COUNT must be a whole number above 0, not 0

```bash
./repeat
```

Output:

    usage: ./repeat COUNT TEXT

Setiap kemungkinan argumen yang salah punya pemeriksaannya sendiri, dan
setiap pesan menyebutkan apa yang diharapkan. `*count < 1` menolak 0 dan
bilangan negatif, yang diterima oleh `parse_int`, karena keduanya tidak
masuk akal sebagai jumlah.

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

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o count exercises/28/04-count.cpp
./count scores.txt
```

Output:

    4 lines, 8 words

```bash
./count nothing.txt; echo $?
```

Output:

    ./count: cannot open nothing.txt
    1

```bash
./count
```

Output:

    usage: ./count FILE

Ini kebiasaan baik untuk sebuah tool command line:

- Pemakaian yang salah mencetak baris yang diawali `usage:`.
- Error ditulis ke `std::cerr` dan menyebutkan nama file-nya.
- Exit status memberi tahu apakah program berhasil.

`count` memeriksa input-nya sesuai urutan hal-hal yang bisa salah: lebih
dulu jumlah argumennya, lalu apakah file-nya bisa dibuka, dan baru
setelah itu ia memulai pekerjaan sebenarnya. Setiap pemeriksaan yang
gagal mengakhiri `main` dengan `return 1`, jadi pekerjaan sebenarnya di
bagian bawah tidak pernah perlu bertanya apakah file-nya terbuka. Bentuk
ini, pemeriksaan dulu dan pekerjaan sesudahnya, muncul di kebanyakan
tool command line.

`count` memakai pola dua langkah lagi, dengan loop dalam yang berbeda:
`while (in >> word)` membaca kata-kata dari satu baris sampai baris itu
habis. Untuk satu baris, `>>` yang kehabisan isi adalah akhir yang
normal, bukan kesalahan.

### File dan folder

Header `<filesystem>` punya fungsi-fungsi untuk file dan folder, seperti
`std::filesystem::exists(path)`, `remove`, dan `create_directory`.
`exercises/28/09-filesystem.cpp` menanyakan setiap argumennya:

```cpp
for (const std::string& argument : arguments) {
    const std::filesystem::path path = argument;
    if (!std::filesystem::exists(path)) {
        std::cout << argument << ": does not exist\n";
    } else if (std::filesystem::is_directory(path)) {
        std::cout << argument << ": a folder\n";
    } else {
        std::cout << argument << ": a file of " << std::filesystem::file_size(path)
                  << " bytes\n";
    }
}
```

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o filesystem exercises/28/09-filesystem.cpp
./filesystem scores.txt exercises nothing.txt
```

Output:

    scores.txt: a file of 37 bytes
    exercises: a folder
    nothing.txt: does not exist

`std::filesystem::path` menyimpan sebuah path dan memahami `/` di antara
folder. `file_size` memberikan ukurannya dalam byte. `scores.txt` punya
4 baris dengan 37 karakter, termasuk karakter baris baru.

::: warn
`std::filesystem::remove` menghapus file untuk selamanya. Tidak ada
tempat sampah. Uji program seperti itu pada salinan datamu, atau di
folder yang dibuat khusus untuk pengujian.
:::

## Kesalahan umum

| Kesalahan | Yang kamu lihat | Perbaikan |
|---|---|---|
| membuka untuk menulis tanpa `std::ios::app` | isi sebelumnya hilang | buka dengan `std::ios::app` |
| tidak ada pemeriksaan setelah membuka | tidak terjadi apa-apa, tanpa pesan | `if (!file)` dengan pesan ke `std::cerr` |
| menjalankan dari folder lain | `cannot open scores.txt` | jalankan dari folder tempat file itu berada, atau terima path-nya sebagai argumen |
| `file >> a >> b` untuk seluruh file | semua setelah baris rusak pertama hilang | baca per baris dengan `std::getline`, lalu pecah |
| error di `std::cout` | pesan masuk ke file hasil | tulis ke `std::cerr` |
| `return 0` setelah error | script mengira program berhasil | kembalikan 1 |
| `argv[1]` tanpa memeriksa `argc` | undefined behaviour kalau argumennya tidak ada | periksa jumlah argumen lebih dulu |

::: try-this
Hapus `scores.txt` dengan `rm scores.txt` lalu jalankan `./read`. Setelah
itu jalankan `./read; echo $?`.
:::

::: try-this
Jalankan `./count exercises/28/02-read.cpp`, lalu
`wc -l -w exercises/28/02-read.cpp`. `wc` adalah tool yang ditiru
`count`. Apakah angkanya sama?
:::

::: try-this
Jalankan `./arguments "*"` dan `./arguments *`. Jelaskan bedanya.
:::

## PR

Compile dari folder `~/Workspace/cpp` dan jalankan programnya dengan argumen.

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

Buka `exercises/28/homework/04-csv.cpp`. `./csv FILE` membaca file
seperti `exercises/28/homework/sales.csv`, yang berisi produk, jumlah,
dan harga di setiap barisnya, setelah baris pertama yang berisi nama
kolom. Cetak
total untuk setiap produk. Laporkan baris yang rusak beserta nomornya,
lalu lanjutkan. `std::getline(in, text, ',')` membaca sampai koma
berikutnya.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](28-files-and-arguments-solutions.html).
