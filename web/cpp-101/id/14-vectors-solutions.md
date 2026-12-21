# 14. Vector — Solusi PR

File solusinya ada di `exercises/14/homework/solutions/`.

## Soal 1 — Tertinggi dan terendah

**Cara memikirkannya.** Pola "terbesar" dari Bab 11, dua kali dalam satu
loop. Keduanya dimulai dari elemen pertama.

```cpp
int highest = scores[0];
int lowest = scores[0];
for (int score : scores) {
    if (score > highest) {
        highest = score;
    }
    if (score < lowest) {
        lowest = score;
    }
}
std::cout << "highest " << highest << ", lowest " << lowest << "\n";
```

**Kesalahan umum.**

- `else if` untuk pengujian kedua. Di sini itu berhasil, karena nilai
  tertinggi yang baru tidak mungkin sekaligus menjadi nilai terendah yang
  baru kalau dimulai dari elemen pertama. Dengan nilai awal lain, itu
  tidak berlaku.

## Soal 2 — Kata dalam urutan terbalik

**Cara memikirkannya.** Kamu hanya bisa mencetak kata terakhir lebih dulu
kalau kamu mengingat semuanya. Simpan, lalu jalankan loop mundur.

```cpp
std::vector<std::string> words;
std::string word;
while (std::cin >> word) {
    words.push_back(word);
}

for (std::size_t i = words.size(); i > 0; --i) {
    std::cout << words[i - 1] << " ";
}
```

    one two three
    three two one

**Kesalahan umum.**

- `for (std::size_t i = words.size() - 1; i >= 0; --i)`. Angka unsigned
  selalu paling kecil 0, jadi loop ini tidak pernah berakhir dengan
  benar. g++ memberi warning tentang ini dengan `-Wextra`. Hitung dari
  `size()` sampai 1 dan gunakan `i - 1`.

## Soal 3 — Tanpa duplikat

**Cara memikirkannya.** Susun vector kedua. Tambahkan sebuah angka hanya
kalau angka itu belum ada di dalamnya. "Apakah sudah ada di dalamnya"
adalah pola pencarian, yang cocok dijadikan fungsi.

```cpp
bool contains(const std::vector<int>& numbers, int wanted) {
    for (int number : numbers) {
        if (number == wanted) {
            return true;
        }
    }
    return false;
}

std::vector<int> without_duplicates(const std::vector<int>& numbers) {
    std::vector<int> result;
    for (int number : numbers) {
        if (!contains(result, number)) {
            result.push_back(number);
        }
    }
    return result;
}
```

**Kesalahan umum.**

- Menghapus elemen dari vector selagi range-based `for` menelusurinya.
  Itu undefined behaviour. Buat vector baru.

Bab 15 menunjukkan `std::set`, yang memang dibuat untuk ini.

## Tantangan — Tetangga

**Cara memikirkannya.** Untuk satu kotak, lihat baris `row - 1` sampai
`row + 1`, dan begitu juga untuk kolom. Kotak di tepi punya tetangga di
luar lapangan, jadi periksa bahwa setiap posisi ada di dalam sebelum
membacanya.

```cpp
int count_mines(const std::vector<std::string>& field, int row, int column) {
    int rows = static_cast<int>(field.size());
    int columns = static_cast<int>(field[0].size());
    int count = 0;
    for (int r = row - 1; r <= row + 1; ++r) {
        for (int c = column - 1; c <= column + 1; ++c) {
            bool inside = r >= 0 && r < rows && c >= 0 && c < columns;
            if (inside && field[r][c] == '*') {
                ++count;
            }
        }
    }
    return count;
}
```

Loop ini juga melihat kotak itu sendiri. Itu tidak masalah, karena
fungsinya hanya dipanggil untuk kotak tanpa ranjau.

**Kesalahan umum.**

- Memakai `std::size_t` untuk `row` dan `column`. Untuk baris pertama,
  `row - 1` menjadi angka yang sangat besar. Solusi ini mengonversi
  ukurannya ke `int` dan menghitung dengan itu.
- Membaca `field[r][c]` sebelum menguji `inside`. Pada `&&`, urutannya
  penting.
