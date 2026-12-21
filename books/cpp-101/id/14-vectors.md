# 14. Vector

Sepuluh skor dalam sepuluh variabel tidak praktis. Sebuah `std::vector`
menyimpan berapa pun banyaknya nilai dari satu tipe, secara berurutan, di
bawah satu nama.

Dengan variabel terpisah, jumlah nilainya sudah tetap saat kamu menulis
programnya. Dengan vector, jumlah itu ditentukan saat program berjalan:
pengguna bisa mengetik tiga skor atau tiga ratus, dan kode yang sama
menangani keduanya. Setiap pola loop dari Bab 11, menghitung,
menjumlahkan, mencari yang terbesar, bekerja pada vector tanpa
perubahan.

## Dasar-dasarnya

```cpp
std::vector<std::string> team = {"Keiko", "Arif"};
team.push_back("Budi");

std::cout << "size: " << team.size() << "\n";
std::cout << "first: " << team[0] << ", last: " << team.back() << "\n";

team[1] = "Sari";
for (const std::string& name : team) {
    std::cout << name << " ";
}
std::cout << "\n";

team.pop_back();
std::cout << "size: " << team.size() << "\n";
```

    size: 3
    first: Keiko, last: Budi
    Keiko Sari Budi
    size: 2

Tipe elemennya ditulis di antara `<` dan `>`. Selebihnya mirip string:

| Kode | Arti |
|---|---|
| `v.push_back(x)` | menambahkan di akhir |
| `v.pop_back()` | menghapus yang terakhir |
| `v.size()`, `v.empty()` | berapa banyak, apakah kosong |
| `v[i]` | elemen di posisi `i`, mulai dari 0 |
| `v.front()`, `v.back()` | yang pertama, yang terakhir |
| `v.clear()` | menghapus semuanya |

Vector mengurus memorinya sendiri. Ia membesar saat kamu menambahkan
elemen, dan semuanya dilepaskan saat vector itu keluar dari scope.

`std::vector<std::string>` dibaca "vector berisi string". Bagian di
dalam kurung sudut adalah tipe, jadi kamu bisa punya vector berisi
`int`, `double`, `bool`, `std::string`, dan nanti tipe buatanmu
sendiri. Semua elemen dalam satu vector punya tipe yang sama. Sebuah
vector tidak bisa menyimpan `int` dan `std::string` sekaligus.

Posisi dimulai dari 0, seperti pada string. Vector berisi tiga elemen
punya posisi 0, 1, dan 2. `team[0]` adalah yang pertama, dan
`team[team.size() - 1]` adalah yang terakhir, yang dikatakan lebih
jelas oleh `team.back()`. `pop_back()`, `front()`, dan `back()` tidak
boleh dipakai pada vector kosong: tidak ada elemen terakhir untuk
dihapus atau dibaca.

## Membuat vector

Ada beberapa cara untuk memulai sebuah vector, dan salah satunya
adalah jebakan:

```cpp
void print(const std::string& label, const std::vector<int>& numbers) {
    std::cout << label << " (" << numbers.size() << "):";
    for (int number : numbers) {
        std::cout << " " << number;
    }
    std::cout << "\n";
}

int main() {
    std::vector<int> empty;
    std::vector<int> listed = {4, 8, 15};
    std::vector<int> zeros(4);
    std::vector<int> sevens(3, 7);
    std::vector<int> braces{3, 7};

    print("empty", empty);
    print("listed", listed);
    print("zeros", zeros);
    print("sevens", sevens);
    print("braces", braces);
    return 0;
}
```

    empty (0):
    listed (3): 4 8 15
    zeros (4): 0 0 0 0
    sevens (3): 7 7 7
    braces (2): 3 7

| Kode | Hasilnya |
|---|---|
| `std::vector<int> v;` | kosong |
| `std::vector<int> v = {4, 8, 15};` | ketiga nilai itu |
| `std::vector<int> v(4);` | empat elemen, masing-masing 0 |
| `std::vector<int> v(3, 7);` | tiga elemen, masing-masing 7 |
| `std::vector<int> v{3, 7};` | dua elemen, 3 dan 7 |

Kurung biasa memberikan jumlah dan, kalau mau, sebuah nilai: `(3, 7)`
berarti "tiga angka tujuh". Kurung kurawal memberikan daftar elemennya:
`{3, 7}` berarti "sebuah 3 dan sebuah 7". Kedua baris itu terlihat
hampir sama, dan compiler menerima keduanya tanpa warning. Kalau yang
kamu maksud daftar, tulis `= {...}`, yang lebih jelas. Kalau yang kamu
maksud jumlah, pakai kurung biasa.

Vector berisi `std::string` yang dibuat dengan jumlah, `std::vector<std::string>
names(3);`, menyimpan tiga string kosong. Setiap tipe punya nilai
awalnya sendiri: 0 untuk angka, `false` untuk `bool`, kosong untuk
string.

## Bagaimana vector membesar

Elemen-elemen sebuah vector terletak bersebelahan di memori, dalam satu
blok. Itulah yang membuat `v[i]` cepat: komputer menghitung di mana
elemen `i` berada, tanpa mencari. Tetapi sebuah blok tidak bisa begitu
saja menjadi lebih panjang, karena memori sesudahnya mungkin sudah
dipakai.

Jadi vector memesan ruang lebih banyak dari yang dibutuhkannya.
`size()` adalah jumlah elemen. `capacity()` adalah jumlah elemen yang
muat di blok yang dimilikinya sekarang. Ketika `push_back` mendapati
bloknya penuh, vector meminta blok baru yang lebih besar, menyalin
semua elemen ke sana, dan mengembalikan blok lamanya:

```cpp
std::vector<int> numbers;
std::size_t last_capacity = numbers.capacity();
std::cout << "size 0, capacity " << last_capacity << "\n";
for (int i = 1; i <= 20; ++i) {
    numbers.push_back(i);
    if (numbers.capacity() != last_capacity) {
        last_capacity = numbers.capacity();
        std::cout << "size " << numbers.size() << ", capacity " << last_capacity << "\n";
    }
}
```

    size 0, capacity 0
    size 1, capacity 1
    size 2, capacity 2
    size 3, capacity 4
    size 5, capacity 8
    size 9, capacity 16
    size 17, capacity 32

Angka-angka ini berasal dari library yang menyertai g++. Library itu
menggandakan kapasitasnya setiap kali. Library lain membesar dengan
faktor lain, tetapi idenya sama. Untuk 20 elemen, kapasitasnya berubah
enam kali, dan perubahan pertama, dari 0 ke 1, tidak memindahkan apa
pun: total hanya lima kali pindah. Sebagian besar panggilan `push_back` menemukan ruang dan hanya
menulis satu nilai.

Kamu tidak perlu mengatur ini. Tetapi ini menjelaskan dua hal. Pertama,
`push_back` rata-rata cepat walaupun kadang menyalin semuanya. Kedua,
setelah vector pindah, apa pun yang menunjuk ke blok lama menunjuk ke
memori yang sudah dikembalikan. Bab 21 menjelaskan reference mana yang
terkena, dan Bab 24 menunjukkan apa yang terjadi kalau salah satunya
dipakai. Untuk sekarang: jangan menambahkan elemen ke vector selagi
sebuah loop sedang berjalan di atasnya.

## Menambah dan menghapus di tengah

`push_back` dan `pop_back` bekerja di akhir. `insert` dan `erase`
bekerja di posisi mana pun, yang kamu berikan sebagai `v.begin()`
ditambah sebuah angka:

```cpp
std::vector<std::string> queue = {"Keiko", "Arif", "Budi"};
queue.insert(queue.begin(), "Sari");
print(queue);
queue.insert(queue.begin() + 2, "Dewi");
print(queue);
queue.erase(queue.begin() + 1);
print(queue);
std::erase(queue, "Budi");
print(queue);
```

    Sari Keiko Arif Budi
    Sari Keiko Dewi Arif Budi
    Sari Dewi Arif Budi
    Sari Dewi Arif

`queue.begin()` adalah posisi elemen pertama, dan `queue.begin() + 2`
adalah posisi dua langkah sesudahnya. Bab 16 menjelaskan apa sebenarnya
`begin()` itu. `std::erase(queue, "Budi")` menghapus setiap elemen yang
sama dengan `"Budi"`, di mana pun letaknya. Fungsi ini baru ada di
C++20.

Karena elemen-elemennya bersebelahan, menyisipkan di depan berarti
menggeser setiap elemen lain satu tempat ke kanan. Untuk beberapa ratus
elemen, kamu tidak akan merasakannya. Untuk jutaan, itu lambat. Kalau
programmu sebagian besar menambah di akhir dan membaca menurut posisi,
vector adalah container yang tepat. Kalau sebagian besar menambah dan
menghapus di depan, standard library punya container lain untuk itu,
misalnya `std::deque`, yang tidak dibahas di buku ini.

## Loop pada vector

Gunakan range-based `for`, dan pilih antara salinan dan reference seperti
pada parameter:

```cpp
std::vector<int> prices = {100, 250, 80};

for (int price : prices) {
    price *= 2;
}
print(prices);

for (int& price : prices) {
    price *= 2;
}
print(prices);
```

    100 250 80
    200 500 160

Loop pertama menggandakan salinannya, jadi tidak ada yang berubah. Loop
kedua memakai `&` dan mengubah elemennya.

- `for (int n : numbers)` untuk membaca nilai kecil
- `for (const std::string& s : names)` untuk membaca nilai yang lebih
  besar
- `for (int& n : numbers)` untuk mengubahnya

Variabel loop bekerja persis seperti parameter di Bab 13. Di loop
pertama, `price` adalah `int` baru di setiap putaran, berisi salinan
elemennya. Di loop kedua, `price` adalah nama lain untuk elemen itu
sendiri. Untuk vector berisi string, `for (std::string s : names)` akan
menyalin setiap string, pemborosan yang sama seperti parameter string
tanpa `&`.

Kalau kamu butuh posisinya, hitunglah:

```cpp
for (std::size_t i = 0; i < names.size(); ++i) {
    std::cout << i + 1 << ". " << names[i] << "\n";
}
```

`std::size_t` adalah tipe **unsigned**, jadi nilainya tidak pernah
negatif. Kalau turun melewati 0, nilainya berputar menjadi angka yang
sangat besar. Hati-hati dengan loop yang menghitung mundur.

Loop ini mencoba mencetak angka-angkanya dari belakang:

```cpp
std::vector<int> numbers = {1, 2, 3};
for (std::size_t i = numbers.size() - 1; i >= 0; --i) {
    std::cout << numbers[i] << " ";
}
```

    exercises/14/09-count-down.cpp: In function ‘int main()’:
    exercises/14/09-count-down.cpp:12:48: warning: comparison of unsigned expression in ‘>= 0’ is always true [-Wtype-limits]
       12 |     for (std::size_t i = numbers.size() - 1; i >= 0; --i) {
          |                                              ~~^~~~

`i >= 0` selalu benar untuk bilangan unsigned. Setelah `i` = 0, `--i`
tidak menghasilkan -1. Hasilnya nilai terbesar yang bisa disimpan
`std::size_t`, sekitar 18 miliar miliar, dan `numbers[i]` membaca di
luar vector. Apa yang terjadi sesudahnya bergantung pada compiler-nya.
g++ 15 memeriksa `[]` pada build tanpa optimisasi, seperti dijelaskan di
Bab 24, dan langsung menghentikan programnya:

```bash
./count-down
```

Output:

    /usr/include/c++/15/bits/stl_vector.h:1263: ... Assertion '__n < this->size()' failed.
    Aborted (core dumped)

Bahkan `3 2 1` tidak muncul: seperti di Bab 12, output-nya masih
menunggu di buffer ketika programnya berhenti. g++ 13 tidak memeriksa.
Di Ubuntu 24.04 dengan g++ 13, program yang sama mencetak `3 2 1`, lalu
`0 33 0 0 0` dan deretan panjang nilai lain dari memori di sebelah
vector, lalu berhenti dengan `Segmentation fault (core dumped)`.
Warning-nya menangkap kesalahan ini sebelum salah satunya terjadi. Salah
satu cara yang benar adalah menghitung dari `size()` turun sampai 1 dan
memakai `i - 1` sebagai posisi:

```cpp
for (std::size_t i = numbers.size(); i > 0; --i) {
    std::cout << numbers[i - 1] << " ";
}
```

Bab 16 menunjukkan cara yang lebih pendek, `std::views::reverse`.

## Vector dan fungsi

Kirim vector sebagai `const std::vector<T>&` untuk dibaca, dengan `T`
sebagai tipe elemennya: `const std::vector<int>&` untuk vector berisi
`int`, `const std::vector<std::string>&` untuk vector berisi string.
Mengembalikan vector sebagai nilai itu boleh dan cepat.

```cpp
double average(const std::vector<double>& values) {
    if (values.empty()) {
        return 0;
    }
    double sum = 0;
    for (double value : values) {
        sum += value;
    }
    return sum / static_cast<double>(values.size());
}

int main() {
    std::vector<double> temperatures;
    double value = 0;
    while (std::cin >> value) {
        temperatures.push_back(value);
    }
    std::cout << std::format("{} values, average {:.1f}\n",
                             temperatures.size(), average(temperatures));
    return 0;
}
```

Ketik nilai-nilainya, lalu tekan Ctrl + D di baris kosong untuk
mengakhiri input, seperti di Bab 10.

Input:

```text
30.5 32 29
```

Output:

    30.5 32 29
    3 values, average 30.5

Selalu pikirkan vector kosong. Di sini, vector kosong akan menyebabkan
pembagian dengan nol.

Loop di `main` membaca sampai `std::cin >> value` gagal. Itu terjadi di
akhir input, tetapi juga pada hal pertama yang bukan angka. Keduanya
menghentikan loop, dan nilai-nilai yang sudah terbaca tetap disimpan.

Input:

```text
30 31 x
```

Output:

    30 31 x
    2 values, average 30.5

Tanpa nilai sama sekali, `average` mengembalikan 0 alih-alih membagi
dengan nol. Tekan Ctrl + D langsung, tanpa mengetik nilai apa pun.

Output:

    0 values, average 0.0

`static_cast<double>(values.size())` mengubah jumlahnya menjadi
`double` sebelum membagi. `size()` mengembalikan `std::size_t`, dan
mencampurnya dengan `double` memberi warning dengan `-Wconversion`.

Ketiga cara memberikan vector berperilaku seperti ketiga cara
memberikan string:

```cpp
void add_copy(std::vector<int> numbers) {
    numbers.push_back(99);
    std::cout << "inside add_copy: " << numbers.size() << " elements\n";
}

void add(std::vector<int>& numbers) {
    numbers.push_back(99);
}

int total(const std::vector<int>& numbers) {
    int sum = 0;
    for (int number : numbers) {
        sum += number;
    }
    return sum;
}

std::vector<int> squares(int count) {
    std::vector<int> result;
    for (int i = 1; i <= count; ++i) {
        result.push_back(i * i);
    }
    return result;
}

int main() {
    std::vector<int> numbers = {1, 2, 3};
    add_copy(numbers);
    std::cout << "after add_copy: " << numbers.size() << " elements\n";
    add(numbers);
    std::cout << "after add: " << numbers.size() << " elements, total " << total(numbers) << "\n";

    for (int square : squares(5)) {
        std::cout << square << " ";
    }
    std::cout << "\n";
    return 0;
}
```

    inside add_copy: 4 elements
    after add_copy: 3 elements
    after add: 4 elements, total 105
    1 4 9 16 25

`add_copy` mendapat salinan lengkap semua elemen. Fungsi itu
menambahkan 99 ke salinannya, yang berisi empat elemen selama fungsinya
berjalan, lalu dihancurkan di akhir. `add` mendapat reference dan
mengubah vector milik `main`. `total` hanya membaca, jadi menerima
reference `const`.

`squares` membangun vector baru dan mengembalikannya. Kelihatannya
mahal, tetapi tidak. Vector itu tidak menyalin elemennya saat keluar.
Ia menyerahkan blok memorinya kepada pemanggil. Bab 23 menjelaskan
caranya. Mengembalikan vector adalah cara yang normal bagi sebuah
fungsi untuk menghasilkan banyak nilai.

## Di luar jangkauan

`exercises/14/05-out-of-range.cpp` membaca posisi 3 dari vector berisi
tiga elemen. Posisi terakhirnya adalah 2.

    terminate called after throwing an instance of 'std::out_of_range'
      what():  vector::_M_range_check: __n (which is 3) >= this->size() (which is 3)
    Aborted (core dumped)

`at` selalu memeriksa posisinya. `scores[3]` adalah undefined behaviour.
Hasilnya bisa berupa angka sembarang, atau program berhenti dengan pesan
`Assertion ... failed`, seperti yang dilakukan g++ 15 dan yang lebih baru
dalam beberapa kasus. Gunakan `[]` di loop yang tidak mungkin salah, dan
`at` saat posisinya datang dari luar, misalnya dari pengguna.

Pesan dari `at` menyebut masalahnya: `__n`, posisi yang kamu minta,
adalah 3, dan itu tidak lebih kecil dari `this->size()`, yaitu 3. Kata
`terminate` berarti programnya dihentikan. Bab 27 menunjukkan cara
menangkap error seperti itu dan membiarkan programnya tetap berjalan.

Mengapa `[]` tidak selalu memeriksa? Pemeriksaan butuh satu
perbandingan untuk setiap akses. Di loop dari 0 sampai `size()`,
posisinya pasti benar karena cara loop itu dibuat, dan pemeriksaannya
akan sia-sia. C++ membiarkanmu memilih: `[]` kalau kamu tahu, `at`
kalau tidak.

## Vector berisi vector, dan array

```cpp
std::vector<std::vector<char>> board(3, std::vector<char>(3, '.'));
board[0][2] = 'X';
board[1][1] = 'O';
for (const auto& row : board) {
    for (char cell : row) {
        std::cout << cell << " ";
    }
    std::cout << "\n";
}

const std::array<std::string, 3> medals = {"gold", "silver", "bronze"};
for (std::size_t i = 0; i < medals.size(); ++i) {
    std::cout << i + 1 << ". " << medals[i] << "\n";
}
```

    . . X
    . O .
    . . .
    1. gold
    2. silver
    3. bronze

`std::vector<char>(3, '.')` membuat tiga titik. Vector luarnya menyimpan
tiga baris seperti itu. `board[row][column]` mengakses satu sel.

Baca `board[1][2]` dari kiri ke kanan: `board[1]` adalah baris kedua,
sebuah `std::vector<char>`, dan `[2]` mengambil elemen ketiganya. Loop
luar di contoh ini berjalan di atas baris-baris, dan `const auto& row`
menghindari penyalinan setiap baris. Loop dalam berjalan di atas sel-sel
satu baris.

`std::array<T, N>` dari `<array>` punya ukuran tetap yang menjadi bagian
dari tipenya. Gunakan kalau jumlahnya tidak pernah berubah: tiga medali,
delapan kolom, dua belas bulan. Selain itu, gunakan vector.

```cpp
std::array<int, 12> days = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
int total = 0;
for (int count : days) {
    total += count;
}
std::cout << days.size() << " months, " << total << " days\n";

std::array<int, 5> scores{};
scores[0] = 70;
for (int score : scores) {
    std::cout << score << " ";
}
std::cout << "\n";
```

    12 months, 365 days
    70 0 0 0 0

`12` di `std::array<int, 12>` adalah bagian dari tipenya. Array berisi
12 `int` dan array berisi 13 `int` adalah tipe yang berbeda. Array
tidak punya `push_back`, karena ukurannya tidak bisa berubah.
`std::array<int, 5> scores{};` dengan kurung kurawal kosong mengisi
kelimanya dengan 0. Tanpa kurung kurawal itu, elemen array berisi `int`
tidak punya nilai awal yang pasti, sama seperti variabel `int` tanpa
nilai awal.

| | `std::vector` | `std::array` |
|---|---|---|
| Ukuran | berubah saat berjalan | tetap saat di-compile |
| Menambah dan menghapus | `push_back`, `insert`, `erase` | tidak bisa |
| Nilai awal | selalu diisi | diisi dengan `{}` |
| Dipakai untuk | sebagian besar daftar | jumlah benda yang tetap |

::: note
Kode lama memakai array C seperti `int scores[10];`. Array C tidak tahu
ukurannya sendiri, tidak bisa membesar, dan tidak bisa dikembalikan dari
fungsi. `std::array` dan `std::vector` mengerjakan hal yang sama tanpa
masalah-masalah itu.
:::

::: try-this
Di `exercises/14/04-grid.cpp`, ubah papannya menjadi 4 baris dengan 6
kolom dan taruh sebuah `X` di sudut terakhir.
:::

::: try-this
Di `exercises/14/07-capacity.cpp`, tambahkan `numbers.reserve(20);`
tepat setelah vector-nya dibuat. `reserve` meminta ruang di muka.
Berapa kali kapasitasnya berubah sekarang?
:::

## PR

::: homework
### Soal 1 — Tertinggi dan terendah

Buka `exercises/14/homework/01-highest.cpp`. Cetak skor tertinggi dan
terendah, dengan satu loop.

### Soal 2 — Kata dalam urutan terbalik

Buka `exercises/14/homework/02-reverse-words.cpp`. Baca kata sampai input
habis, lalu cetak dalam urutan terbalik.

### Soal 3 — Tanpa duplikat

Buka `exercises/14/homework/03-no-duplicates.cpp`. Tulis
`without_duplicates`, yang mengembalikan vector baru berisi setiap nilai
satu kali, sesuai urutan kemunculan pertamanya. Fungsi pembantu
`contains` akan memudahkannya.

### Tantangan — Tetangga

Buka `exercises/14/homework/04-life.cpp`. Di lapangan itu ada ranjau,
ditandai dengan `*`. Ganti setiap titik dengan jumlah ranjau di delapan
kotak di sekelilingnya, seperti di Minesweeper:

    *11*
    2221
    1*10
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](14-vectors-solutions.html).
