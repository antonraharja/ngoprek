# 24. Menemukan bug — Solusi PR

File solusinya ada di `exercises/24/homework/solutions/`.

## Soal 1 — Grid

Dengan g++ 13 dan 14, AddressSanitizer menyebut baris yang berisi
`widths[i]`. Dengan g++ 15 dan yang lebih baru, library-nya menghentikan
program lebih dulu. Dalam kasus itu, `bt` di gdb menampilkan daftar
fungsi yang sedang berjalan, dan baris untuk `main` adalah baris yang
berisi `widths[i]`.

Loop-nya berjalan dari 1 sampai 3, padahal posisinya 0 sampai 2. Loop itu
melewatkan baris pertama dan membaca baris yang tidak ada.

Mulai dari 0 dengan `<` adalah perbaikan yang benar. Lebih baik lagi,
loop yang tidak memakai posisi sama sekali:

```cpp
std::vector<int> widths = {4, 4, 4};
for (int width : widths) {
    std::cout << std::string(width, '.') << "\n";
}
```

## Soal 2 — Buang bilangan genap

Program itu mencetak:

    1 3 4 5

**Cara memikirkannya.** Telusuri di kedua angka 4. Saat `i` bernilai 2,
isi vector-nya 1 3 4 4 5. Angka 4 yang pertama dihapus, semua yang ada
setelahnya maju satu tempat, dan angka 4 yang kedua sekarang ada di
posisi 2. Lalu `i` menjadi 3 dan melewatinya.

Kamu bisa menaikkan `i` hanya kalau tidak ada yang dihapus. Library
sudah bisa melakukannya untukmu:

```cpp
std::erase_if(numbers, [](int number) { return number % 2 == 0; });
```

## Soal 3 — Leak

Akhir laporannya menyebutkan berapa banyak yang hilang:

    $ g++ -std=c++20 -g -fsanitize=address,undefined -o leak exercises/24/homework/03-leak.cpp
    $ ./leak 2>&1 | tail -1
    SUMMARY: AddressSanitizer: 189 byte(s) leaked in 6 allocation(s).

**Cara memikirkannya.** `make_name` membuat sebuah string dengan `new`
dan tidak ada yang pernah menghapusnya. Siapa yang seharusnya
memilikinya? Jawaban paling sederhana adalah pemanggilnya, sebagai nilai
biasa:

```cpp
std::string make_name(int number) {
    return "a fairly long name, number " + std::to_string(number);
}
```

**Kesalahan umum.**

- Mengembalikan `std::unique_ptr<std::string>`. Itu benar, tetapi string
  sudah mengelola memorinya sendiri.

## Tantangan — Binary search

**Cara memikirkannya.** Lihat rentangnya di gdb, atau cetak `low` dan
`high` di setiap putaran. Saat mencari 4, rentangnya menjadi `low` = 0,
`high` = 2, lalu `low` = 1, `high` = 2. Tengahnya adalah 1, `sorted[1]`
bernilai 3, terlalu kecil, jadi `low = middle`, yaitu 1 lagi. Tidak ada
lagi yang berubah.

- **Kemajuan.** Posisi tengah sudah diperiksa, jadi jangan ikutkan lagi:
  `low = middle + 1` dan `high = middle - 1`.
- **Elemen terakhir.** Dengan `low < high`, rentang yang isinya satu
  elemen tidak pernah diperiksa. Pakai `low <= high`.

```cpp
int position_of(const std::vector<int>& sorted, int wanted) {
    int low = 0;
    int high = static_cast<int>(sorted.size()) - 1;
    while (low <= high) {
        int middle = low + (high - low) / 2;
        if (sorted[middle] == wanted) {
            return middle;
        }
        if (sorted[middle] < wanted) {
            low = middle + 1;
        } else {
            high = middle - 1;
        }
    }
    return -1;
}
```

    5: 2
    1: 0
    4: -1
    9: 4

`low + (high - low) / 2` menghasilkan posisi tengah yang sama, tetapi
tidak bisa overflow untuk posisi yang sangat besar.

Library punya `std::ranges::binary_search` dan
`std::ranges::lower_bound`.
