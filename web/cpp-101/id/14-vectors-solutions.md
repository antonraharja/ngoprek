# 14. Vector — Solusi PR

File solusinya ada di `exercises/14/homework/solutions/`. File yang
namanya mengandung `zero`, `neighbour`, atau `no-check` adalah
kesalahan-kesalahan yang dibahas di halaman ini.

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

    highest 95, lowest 58

Mengapa elemen pertama? Nilai awalnya harus salah satu dari skor-skor
itu. Dengan begitu nilai awal itu sudah jawaban yang benar untuk vector
berisi satu elemen, dan setiap perbandingan sesudahnya hanya bisa
memperbaikinya. Loop-nya membandingkan elemen pertama dengan dirinya
sendiri satu kali, yang tidak mengubah apa-apa dan lebih sederhana
daripada memulai loop di posisi 1.

Jejaknya menunjukkan kedua variabel di akhir setiap putaran:

| `score` | `highest` | `lowest` |
|---|---|---|
| 72 | 72 | 72 |
| 95 | 95 | 72 |
| 58 | 95 | 58 |
| 88 | 95 | 58 |
| 61 | 95 | 58 |

`scores[0]` membutuhkan paling sedikit satu elemen. Untuk vector kosong
tidak ada skor tertinggi, dan programnya akan membaca di luar vector.
Program yang lengkap memeriksa `scores.empty()` lebih dulu dan mencetak
sebuah pesan.

**Kesalahan umum.**

- Memulai keduanya dari 0:

  ```cpp
  int highest = 0;
  int lowest = 0;
  for (int score : scores) {
      if (score > highest) {
          highest = score;
      }
      if (score < lowest) {
          lowest = score;
      }
  }
  ```

      highest 95, lowest 0

  Nilai tertingginya benar karena kebetulan, karena semua skor di atas 0.
  Tidak ada skor di bawah 0, jadi `lowest` tidak pernah berubah, dan 0
  dicetak padahal tidak ada yang mendapat skor 0. Dengan nilai negatif,
  misalnya suhu di musim dingin, nilai tertingginya pun akan salah. Nilai
  awal yang tidak ada di data bisa berakhir di jawabannya.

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
std::cout << "\n";
```

Ketik kata-katanya, lalu tekan Ctrl + D di baris kosong.

Input:

```text
one two three
```

Output:

    one two three
    three two one

Programnya punya dua tahap. Tahap pertama membaca dan menyimpan, dan
belum bisa mencetak apa-apa, karena kata terakhir belum datang. Tahap
kedua berjalan di atas kata-kata yang tersimpan. Banyak program punya
bentuk seperti ini: kumpulkan dulu, baru kerjakan.

Untuk tiga kata, loop kedua berjalan seperti ini:

| `i` | `i > 0` | Mencetak `words[i - 1]` |
|---|---|---|
| 3 | ya | `three` |
| 2 | ya | `two` |
| 1 | ya | `one` |
| 0 | tidak | loop selesai |

`i` tidak pernah turun di bawah 0. Loop-nya berhenti selagi `i` masih
bilangan unsigned yang sah. Untuk input kosong, `i` mulai dari 0,
tesnya langsung gagal, dan programnya mencetak baris kosong.

**Kesalahan umum.**

- `for (std::size_t i = words.size() - 1; i >= 0; --i)`. Angka unsigned
  selalu paling kecil 0, jadi loop ini tidak pernah berakhir dengan
  benar. g++ memberi warning tentang ini dengan `-Wextra`, seperti yang
  ditunjukkan `exercises/14/09-count-down.cpp` di bab ini. Hitung dari
  `size()` sampai 1 dan gunakan `i - 1`.
- Mencetak di dalam loop pembaca. Akibatnya kata-katanya keluar dalam
  urutan saat diketik.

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

    4 7 1 9

`result` bertambah seiring berjalannya loop:

| `number` | Ada di `result`? | `result` sesudahnya |
|---|---|---|
| 4 | tidak | 4 |
| 7 | tidak | 4 7 |
| 4 | ya | 4 7 |
| 1 | tidak | 4 7 1 |
| 7 | ya | 4 7 1 |
| 7 | ya | 4 7 1 |
| 9 | tidak | 4 7 1 9 |

`without_duplicates` menerima vector sebagai reference `const` dan
mengembalikan vector baru. Vector milik pemanggil tidak diubah. `main`
lalu bisa memutuskan apakah menyimpan yang lama, menggantinya, atau
langsung mencetak yang baru, seperti di sini.

`contains` langsung kembali begitu menemukan nilainya. Fungsi itu
melihat setiap elemen hanya kalau nilainya tidak ada.

**Kesalahan umum.**

- Hanya membandingkan dengan nilai terakhir yang ditambahkan:

  ```cpp
  std::vector<int> without_duplicates(const std::vector<int>& numbers) {
      std::vector<int> result;
      for (int number : numbers) {
          if (result.empty() || result.back() != number) {
              result.push_back(number);
          }
      }
      return result;
  }
  ```

      4 7 4 1 7 9

  Cara itu hanya membuang duplikat yang bersebelahan, seperti dua angka 7
  di akhir. Angka 4 yang kedua dan angka 7 yang kedua datang sesudah
  angka yang berbeda, jadi tetap ada. Versi ini akan bekerja pada vector
  yang sudah diurutkan, tempat nilai-nilai yang sama bersebelahan. Bab 16
  menunjukkan cara mengurutkan.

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

Lapangannya adalah `std::vector<std::string>`. Setiap string adalah
satu baris, dan `field[r][c]` adalah karakter `c` dari baris `r`, sama
seperti pada vector berisi vector. Menulis baris-barisnya sebagai
string membuat lapangannya mudah dibaca di source file.

Untuk kotak di baris 0, kolom 1, sembilan posisi yang diperiksa adalah:

| | kolom 0 | kolom 1 | kolom 2 |
|---|---|---|---|
| baris -1 | di luar | di luar | di luar |
| baris 0 | `*`, dihitung | dirinya sendiri | `.` |
| baris 1 | `.` | `.` | `.` |

Jadi kotak itu mendapat 1. Tiga dari sembilan posisi ada di luar dan
dilewati oleh `inside`.

**Kesalahan umum.**

- Memakai `std::size_t` untuk `row` dan `column`. Untuk baris pertama,
  `row - 1` menjadi angka yang sangat besar. Solusi ini mengonversi
  ukurannya ke `int` dan menghitung dengan itu.
- Membaca `field[r][c]` sebelum menguji `inside`. Pada `&&`, urutannya
  penting.
- Tidak menguji sama sekali. Bagian tengah lapangan bekerja, tetapi
  tepinya tidak:

  ```cpp
  int count_mines(const std::vector<std::string>& field, int row, int column) {
      int count = 0;
      for (int r = row - 1; r <= row + 1; ++r) {
          for (int c = column - 1; c <= column + 1; ++c) {
              if (field[r][c] == '*') {
                  ++count;
              }
          }
      }
      return count;
  }
  ```

  `main` memanggilnya untuk satu kotak di tengah dan satu kotak di tepi
  atas:

  ```cpp
  std::cout << count_mines(field, 1, 1) << "\n";
  std::cout << count_mines(field, 0, 1) << "\n";
  ```

  ```bash
  ./life-no-check
  ```

  Output:

      2
      /usr/include/c++/15/bits/stl_vector.h:1282: ... Assertion '__n < this->size()' failed.
      Aborted (core dumped)

  `count_mines(field, 0, 1)` membaca baris -1. `int` -1 diubah menjadi
  tipe posisi yang unsigned dan menjadi angka yang sangat besar. g++ 15
  memeriksa `[]` pada build yang tidak dioptimasi dan berhenti. g++ 13
  dan 14 tidak memeriksa, dan programnya membaca apa pun yang ada di
  memori di sana. Angka 2 dari panggilan pertama, yang benar, tetap
  muncul: baris itu diakhiri newline, dan di terminal output diteruskan
  di setiap newline.
