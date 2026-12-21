# 11. Pola loop

Sebagian besar loop yang akan kamu tulis adalah salah satu dari beberapa
pola. Belajarlah mengenalinya, dan kamu akan jarang memulai dari nol.

Pola adalah sebuah bentuk yang menyelesaikan satu jenis masalah:
"berapa banyak", "berapa totalnya", "mana yang terbesar", "apakah ada".
Begitu kamu melihat pertanyaan mana yang diajukan sebuah soal, kamu
tahu variabel apa yang harus dibuat sebelum loop, apa yang dikerjakan
di dalamnya, dan apa yang dicetak sesudahnya.

## Menghitung, menjumlah, terbesar, mencari

Dari `exercises/11/01-patterns.cpp`:

```cpp
std::string digits = "4092716";

int count = 0;
int sum = 0;
char largest = digits[0];
bool has_seven = false;

for (char digit : digits) {
    ++count;
    sum += digit - '0';
    if (digit > largest) {
        largest = digit;
    }
    if (digit == '7') {
        has_seven = true;
    }
}
std::cout << count << " digits, sum " << sum << ", largest " << largest << "\n";
std::cout << std::boolalpha << "has a 7: " << has_seven << "\n";
```

    7 digits, sum 29, largest 9
    has a 7: true

| Pola | Sebelum loop | Di dalam loop |
|---|---|---|
| Menghitung | `count = 0` | tambah 1, mungkin setelah sebuah `if` |
| Menjumlah | `sum = 0` | tambahkan nilainya |
| Terbesar | mulai dengan nilai pertama | ganti kalau nilai baru lebih besar |
| Mencari | `found = false` | ubah menjadi `true` saat ada yang cocok |

Bentuknya selalu sama: buat variabel **sebelum** loop, perbarui **di
dalamnya**, pakai **sesudahnya**.

Kenapa sebelum? Variabel yang dibuat di dalam loop dibuat ulang di
setiap putaran, dengan nilai awalnya. Jumlah yang dibuat di dalam loop
akan kembali ke 0 setiap kali dan tidak akan pernah bisa menjumlahkan
apa pun. Lagi pula, variabel yang dibuat di dalam loop sama sekali
tidak bisa dipakai sesudah loop.

`largest` dimulai sebagai `digits[0]`, karakter pertama. Itu hanya
berjalan kalau string-nya tidak kosong: `digits[0]` pada string kosong
membaca karakter yang bukan bagian dari teksnya. Kalau teksnya berasal
dari pengguna, periksa `digits.empty()` dulu.

Pada `digit - '0'`, sebuah karakter menjadi angka. Karakter disimpan
sebagai angka, dan angka untuk `'0'` sampai `'9'` berurutan. Jadi
`'7' - '0'` adalah 7.

Berikut trace putaran-putaran pertama, dengan nilai sesudah setiap
putaran:

| Putaran | `digit` | `count` | `sum` | `largest` | `has_seven` |
|---|---|---|---|---|---|
| sebelum | | 0 | 0 | `'4'` | false |
| 1 | `'4'` | 1 | 4 | `'4'` | false |
| 2 | `'0'` | 2 | 4 | `'4'` | false |
| 3 | `'9'` | 3 | 13 | `'9'` | false |
| 4 | `'2'` | 4 | 15 | `'9'` | false |
| 5 | `'7'` | 5 | 22 | `'9'` | true |

Pencarian bisa berhenti dengan `break` begitu menemukan yang cocok. Di
sini tidak bisa, karena loop yang sama juga menghitung.

### Dari mana nilai terbesar dimulai

Pola terbesar dimulai dengan nilai pertama, bukan dengan 0. Dengan 0,
hasilnya terlihat benar untuk kebanyakan tes, dan salah kalau semua
nilainya negatif. Dari `exercises/11/06-largest-from-zero.cpp`:

```cpp
int largest = 0;
int number = 0;

std::cout << "Numbers, then Ctrl+D:\n";
while (std::cin >> number) {
    if (number > largest) {
        largest = number;
    }
}
std::cout << "Largest: " << largest << "\n";
```

Input:

```text
-5 -2 -9
```

Output:

    Numbers, then Ctrl+D:
    -5 -2 -9
    Largest: 0

0 tidak pernah diketik, tetapi justru itu jawabannya. Tidak ada angka
yang lebih besar dari nilai awalnya, jadi nilai itu tidak pernah
diganti. Memulai dengan nilai pertama menghindari hal itu, karena nilai
pertama selalu merupakan kandidat yang sungguhan.

Kalau nilainya dibaca satu per satu, tidak ada nilai pertama sebelum
loop. Kalau begitu, pakai penghitungnya: angka pertama yang dibaca
selalu diambil. Dari `exercises/11/05-min-max.cpp`:

```cpp
int count = 0;
int sum = 0;
int smallest = 0;
int largest = 0;
int number = 0;

std::cout << "Numbers, then Ctrl+D:\n";
while (std::cin >> number) {
    if (count == 0 || number < smallest) {
        smallest = number;
    }
    if (count == 0 || number > largest) {
        largest = number;
    }
    sum += number;
    ++count;
}

if (count == 0) {
    std::cout << "No numbers.\n";
    return 0;
}
double average = static_cast<double>(sum) / count;
std::cout << std::format("{} numbers, sum {}, smallest {}, largest {}, average {:.2f}\n",
                         count, sum, smallest, largest, average);
```

Input:

```text
-5 -2 -9
```

Output:

    Numbers, then Ctrl+D:
    -5 -2 -9
    3 numbers, sum -16, smallest -9, largest -2, average -5.33

Dengan Ctrl + D langsung ditekan, sebelum angka apa pun:

Output:

    Numbers, then Ctrl+D:
    No numbers.

`count == 0 || number < smallest` benar untuk angka pertama, karena
`count` masih 0, dan sesudahnya hanya untuk angka yang lebih kecil.
Karena short-circuit evaluation, `smallest` bahkan tidak dilihat untuk
angka pertama. Program ini juga menangani input kosong: tanpa angka,
tidak ada nilai terkecil dan tidak ada rata-rata, dan pembagian dengan
count 0 tidak boleh terjadi.

Rata-ratanya memakai `static_cast<double>` dari Bab 6. Tanpa itu,
`sum / count` adalah pembagian bilangan bulat, dan -16 / 3 akan
menghasilkan -5.

### Menghentikan pencarian lebih awal

Kalau sebuah loop tidak melakukan apa pun selain mencari, loop itu bisa
berhenti di kecocokan pertama. Untuk memakai posisinya sesudah itu,
simpan posisinya di variabel yang dibuat sebelum loop. Dari
`exercises/11/07-first-space.cpp`:

```cpp
std::string text;
std::cout << "Text: ";
std::getline(std::cin, text);

bool found = false;
std::size_t position = 0;
for (std::size_t i = 0; i < text.size(); ++i) {
    if (text[i] == ' ') {
        found = true;
        position = i;
        break;
    }
}

if (found) {
    std::cout << "first word: " << text.substr(0, position) << "\n";
} else {
    std::cout << "only one word\n";
}
```

Input:

```text
hello world again
```

Output:

    Text: hello world again
    first word: hello

Input:

```text
hello
```

Output:

    Text: hello
    only one word

`break` menghemat putaran-putaran sesudah kecocokan, dan juga menjaga
`position` tetap di spasi *pertama*. Tanpa `break`, loop-nya akan terus
berjalan dan menimpa `position` dengan setiap spasi berikutnya, jadi
yang kamu temukan adalah spasi terakhir. Mana yang benar tergantung
pertanyaannya.

`text.find(' ')` dari Bab 7 melakukan hal yang sama dalam satu baris.
Loop ini menunjukkan apa yang dikerjakan `find` di dalamnya, dan loop
bisa dipakai untuk kondisi yang tidak bisa dinyatakan dengan `find`,
seperti "digit pertama" atau "huruf pertama sesudah spasi".

## Membangun string

Sebuah string bisa tumbuh di dalam loop, satu karakter demi satu
karakter. Ini adalah pola menjumlah untuk teks: mulai dengan string
kosong, tambahkan dengan `+=`. Dari
`exercises/11/08-build-string.cpp`:

```cpp
std::string text = "Hello, World 2024";
std::string digits;
std::string shout;
for (char letter : text) {
    if (letter >= '0' && letter <= '9') {
        digits += letter;
    }
    if (letter >= 'a' && letter <= 'z') {
        shout += static_cast<char>(letter - 'a' + 'A');
    } else {
        shout += letter;
    }
}
std::cout << "digits: " << digits << "\n";
std::cout << "shout:  " << shout << "\n";
```

    digits: 2024
    shout:  HELLO, WORLD 2024

`letter >= 'a' && letter <= 'z'` adalah pemeriksaan rentang pada
karakter. Ini bekerja karena kode untuk `'a'` sampai `'z'` berurutan,
seperti digit. `letter - 'a'` adalah posisi di alfabet, 0 untuk `a`,
dan menambahkan `'A'` memberi huruf besar di posisi itu. Hasil
penjumlahannya bertipe `int`, jadi `static_cast<char>` mengubahnya
kembali menjadi karakter.

## Pemisah

Mencetak daftar dengan koma di antara nilai-nilainya kelihatannya
mudah, tetapi loop yang paling jelas meninggalkan koma sesudah nilai
terakhir. Dari `exercises/11/09-separators.cpp`:

```cpp
for (int i = 1; i <= 5; ++i) {
    std::cout << i << ", ";
}
std::cout << "\n";

for (int i = 1; i <= 5; ++i) {
    if (i > 1) {
        std::cout << ", ";
    }
    std::cout << i;
}
std::cout << "\n";
```

    1, 2, 3, 4, 5,
    1, 2, 3, 4, 5

Loop kedua mencetak pemisahnya *sebelum* setiap nilai kecuali yang
pertama. Jumlah pemisah selalu satu lebih sedikit daripada jumlah
nilai, dan putaran pertama adalah putaran yang paling mudah dikenali.
Cara yang sama bekerja untuk pemisah apa pun: spasi, ` | `, atau baris
baru.

## Loop di dalam loop

Tabel punya baris dan kolom. Satu loop menangani barisnya, dan di
dalamnya loop lain menangani kolomnya. Dari `exercises/11/02-grid.cpp`:

```cpp
for (int row = 1; row <= 4; ++row) {
    for (int column = 1; column <= 5; ++column) {
        std::cout << std::format("{:>4}", row * column);
    }
    std::cout << "\n";
}
```

       1   2   3   4   5
       2   4   6   8  10
       3   6   9  12  15
       4   8  12  16  20

Untuk **setiap** putaran loop luar, loop dalam berjalan sampai selesai.
Berarti 4 kali 5, atau 20 kali mencetak. Baris barunya milik loop luar,
karena dibutuhkan sekali per baris.

Urutan perubahan variabelnya:

| `row` | `column` berjalan melalui | Yang dicetak |
|---|---|---|
| 1 | 1 2 3 4 5 | 1 2 3 4 5, baris baru |
| 2 | 1 2 3 4 5 | 2 4 6 8 10, baris baru |
| 3 | 1 2 3 4 5 | 3 6 9 12 15, baris baru |
| 4 | 1 2 3 4 5 | 4 8 12 16 20, baris baru |

Variabel loop dalam berubah paling cepat, seperti digit terakhir sebuah
penghitung. `{:>4}` dari Bab 8 membuat setiap angka selebar empat
karakter, jadi kolom-kolomnya rata.

Loop dalam boleh memakai variabel loop luar di kondisinya. Dari
`exercises/11/03-triangle.cpp`:

```cpp
for (int row = 1; row <= 4; ++row) {
    for (int star = 0; star < row; ++star) {
        std::cout << "*";
    }
    std::cout << "\n";
}
```

    *
    **
    ***
    ****

Baris 1 punya 1 bintang, baris 2 punya 2, dan seterusnya: 1 + 2 + 3 +
4 adalah 10 bintang untuk 4 baris. Untuk 100 baris jumlahnya 5050
bintang, kira-kira setengah dari tabel penuh 100 kali 100 yang berisi
10000. Setengah pun masih banyak: kalau barisnya dua kali lipat,
bintangnya menjadi kira-kira empat kali lipat, sama seperti tabel
persegi. Nested loop mengalikan pekerjaan, dan itu perlu diingat kalau
angkanya besar.

### Keluar dari kedua loop

`break` di dalam nested loop hanya keluar dari loop yang paling dalam.
Loop luarnya lalu begitu saja lanjut ke putaran berikutnya. Untuk
menghentikan keduanya, biarkan kondisi loop luar memeriksa sebuah
penanda (flag). Dari `exercises/11/10-leave-both.cpp`:

```cpp
bool found = false;
for (int row = 1; row <= 9 && !found; ++row) {
    for (int column = 1; column <= 9; ++column) {
        if (row * column == 24) {
            std::cout << row << " x " << column << " = 24\n";
            found = true;
            break;
        }
    }
}
```

    3 x 8 = 24

`break` mengakhiri loop dalam. Lalu loop luar menjalankan `++row` dan
memeriksa kondisinya, `!found` bernilai salah, dan loop itu juga
berhenti. Tanpa `&& !found`, program juga akan mencetak `4 x 6`,
`6 x 4`, dan `8 x 3`. Di Bab 12 kamu akan melihat
bahwa `return` langsung keluar dari fungsi, sedalam apa pun loop-nya.
Kalau loop-nya ada di dalam fungsi, itu cara kedua untuk menghentikan
keduanya.

## Angka acak

Game butuh angka yang tidak bisa ditebak siapa pun. Header `<random>`
membagi pekerjaannya menjadi tiga bagian. Anggap tiga baris pertama di
bawah ini sebagai resep: salin apa adanya, dan ubah hanya nama `die`
dan rentangnya. Ini adalah `exercises/11/04-dice.cpp`:

```cpp
std::random_device device;
std::mt19937 generator(device());
std::uniform_int_distribution<int> die(1, 6);

for (int i = 0; i < 5; ++i) {
    std::cout << die(generator) << " ";
}
```

Salah satu kemungkinan output:

    1 2 2 4 2

- `std::random_device device;` membuat variabel `device` yang bisa
  meminta nilai awal, yaitu **seed**, dari sistem operasi. `device()`,
  dengan tanda kurung kosong, meminta satu nilai.
- `std::mt19937 generator(device());` membuat generatornya. Nilai di
  dalam tanda kurung sesudah namanya adalah titik awalnya, di sini seed
  dari `device()`. Ia mengubah seed menjadi deretan angka yang panjang.
  Buat **sekali saja**, jangan di dalam loop.
- `std::uniform_int_distribution<int> die(1, 6);` membuat `die`, yang
  mengubah angka-angka itu menjadi nilai dari 1 sampai 6 dengan peluang
  yang sama. Kedua ujungnya termasuk. `<int>` menyatakan tipe angka
  yang diberikannya, dengan kurung sudut yang sama seperti
  `static_cast<double>` di Bab 6.

`die(generator)` memberikan satu lemparan. `device`, `die`, dan
`generator` adalah variabel, tetapi `device()` dan `die(generator)`
ditulis seperti pemanggilan fungsi. Tipe-tipe ini memang dibuat untuk
dipakai seperti itu: setiap pemanggilan memberikan nilai berikutnya.
Membuat variabel dengan nilai di dalam tanda kurung sesudah namanya
dijelaskan bersama constructor di Bab 18, dan kurung sudutnya bersama
template di Bab 26. Sampai saat itu, resep ini sudah cukup.

Generator itu tidak menghasilkan angka acak dalam arti yang
sebenarnya. Ia menghitungnya, dan seed yang sama selalu memberi deretan
yang sama. Angkanya hanya terlihat acak, karena itu disebut
**pseudo-random**. Seed dari `std::random_device`-lah yang membuat
setiap kali program dijalankan hasilnya berbeda. Nama `mt19937` berasal
dari metodenya, Mersenne Twister, dan deretannya baru berulang sesudah
2 pangkat 19937, dikurangi 1, angka.

### Seed yang tetap

Dengan seed yang tetap, misalnya `std::mt19937 generator(42);`, kamu
mendapat angka yang sama setiap kali program dijalankan. Itu berguna
saat mencari bug:

```cpp
std::mt19937 generator(42);
std::uniform_int_distribution<int> die(1, 6);

for (int i = 0; i < 10; ++i) {
    std::cout << die(generator) << " ";
}
```

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o fixed-seed exercises/11/11-fixed-seed.cpp
./fixed-seed
```

Output:

    3 5 6 2 5 5 4 4 1 3

```bash
./fixed-seed
```

Output:

    3 5 6 2 5 5 4 4 1 3

Deretan dari `mt19937` sama di mana-mana. Cara
`uniform_int_distribution` mengubahnya menjadi 1 sampai 6 diserahkan
pada standard library, jadi compiler lain bisa mencetak angka yang
berbeda untuk seed yang sama, tetapi tetap sama setiap kali dijalankan.

### Membuat generator di dalam loop

Di sini generatornya dibuat di dalam loop, dengan seed yang tetap. Dari
`exercises/11/12-generator-in-loop.cpp`:

```cpp
for (int i = 0; i < 10; ++i) {
    std::mt19937 generator(42);
    std::uniform_int_distribution<int> die(1, 6);
    std::cout << die(generator) << " ";
}
```

    3 3 3 3 3 3 3 3 3 3

Setiap putaran memulai generator baru di awal deretan yang sama, lalu
mengambil angka pertamanya. Dengan `std::random_device` sebagai seed,
angkanya akan berbeda, tetapi meminta seed ke sistem operasi di setiap
putaran itu lambat, dan generator memang dirancang untuk dibuat sekali
lalu dipakai berkali-kali.

::: note
Kode lama memakai `rand() % 6 + 1`. Cara itu bekerja, tetapi kualitas
angkanya lebih rendah, dan seed-nya mudah terlupa.
:::

::: try-this
Buat `exercises/11/03-triangle.cpp` mencetak segitiganya terbalik: 4
bintang dulu, lalu 3, 2, 1. Ubah satu baris `for` saja.
:::

::: try-this
Ubah `exercises/11/02-grid.cpp` supaya mencetak tabel lengkap dari
1 x 1 sampai 10 x 10. Apakah `{:>4}` masih cukup lebar untuk nilai
terbesarnya, 100? Kenapa?
:::

## PR

::: homework
### Soal 1 — Menghitung huruf vokal

Buka `exercises/11/homework/01-count-vowels.cpp`. Baca satu baris dan
hitung huruf vokal `a e i o u`, baik huruf besar maupun huruf kecil.

### Soal 2 — Papan catur

Buka `exercises/11/homework/02-chessboard.cpp`. Cetak papan 8 kali 8:

    #.#.#.#.
    .#.#.#.#
    #.#.#.#.
    .#.#.#.#
    #.#.#.#.
    .#.#.#.#
    #.#.#.#.
    .#.#.#.#

### Soal 3 — Bilangan prima

Buka `exercises/11/homework/03-primes.cpp`. Cetak semua bilangan prima
sampai 50. Bilangan prima adalah bilangan mulai dari 2 yang hanya bisa
dibagi habis, tanpa sisa, oleh 1 dan dirinya sendiri.

### Tantangan — Statistik dadu

Buka `exercises/11/homework/04-dice-statistics.cpp`. Lempar dua dadu
100000 kali. Cetak seberapa sering jumlahnya 7, sebagai persentase
dengan satu desimal. Hitung jawaban pastinya di kertas dan bandingkan.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](11-loop-patterns-solutions.html).
