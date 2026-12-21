# 14. Vector

Sepuluh skor dalam sepuluh variabel tidak praktis. Sebuah `std::vector`
menyimpan berapa pun banyaknya nilai dari satu tipe, secara berurutan, di
bawah satu nama.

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

## Loop pada vector

Gunakan range-based `for`, dan pilih antara salinan dan reference seperti
pada parameter:

```cpp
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

Kalau kamu butuh posisinya, hitunglah:

```cpp
for (std::size_t i = 0; i < names.size(); ++i) {
    std::cout << i + 1 << ". " << names[i] << "\n";
}
```

`std::size_t` adalah tipe **unsigned**, jadi nilainya tidak pernah
negatif. Kalau turun melewati 0, nilainya berputar menjadi angka yang
sangat besar. Hati-hati dengan loop yang menghitung mundur.

## Vector dan fungsi

Kirim vector sebagai `const std::vector<T>&` untuk dibaca. Mengembalikan
vector sebagai nilai itu boleh dan cepat.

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
```

    30.5 32 29
    3 values, average 30.5

Selalu pikirkan vector kosong. Di sini, vector kosong akan menyebabkan
pembagian dengan nol.

## Di luar jangkauan

`exercises/14/05-out-of-range.cpp` membaca posisi 3 dari vector berisi
tiga elemen. Posisi terakhirnya adalah 2.

    terminate called after throwing an instance of 'std::out_of_range'
      what():  vector::_M_range_check: __n (which is 3) >= this->size() (which is 3)

`at` selalu memeriksa posisinya. `scores[3]` adalah undefined behaviour.
Hasilnya bisa berupa angka sembarang, atau program berhenti dengan pesan
`Assertion ... failed`, seperti yang dilakukan g++ 15 dan yang lebih baru
dalam beberapa kasus. Gunakan `[]` di loop yang tidak mungkin salah, dan
`at` saat posisinya datang dari luar, misalnya dari pengguna.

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

`std::array<T, N>` dari `<array>` punya ukuran tetap yang menjadi bagian
dari tipenya. Gunakan kalau jumlahnya tidak pernah berubah: tiga medali,
delapan kolom, dua belas bulan. Selain itu, gunakan vector.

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
