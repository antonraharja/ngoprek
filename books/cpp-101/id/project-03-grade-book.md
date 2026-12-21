# Mini-proyek Bagian 4: Buku Nilai

Buat program kecil dengan perintah-perintah yang menyimpan nilai siswa
dan menampilkan statistiknya. Program ini memakai fungsi, reference, map,
vector, dan algoritma.

## Apa yang harus dibuat

    Commands: add NAME SCORE, list, top, quit
    > add Keiko 88
    > add Keiko 94
    > add Arif 79.5
    > add Budi 91
    > add Budi 120
    A score goes from 0 to 100.
    > add Arif ninety
    Usage: add NAME SCORE
    > list
    Name         Scores  Average   Best
    Arif              1     79.5   79.5
    Budi              1     91.0   91.0
    Keiko             2     91.0   94.0
    > top
    1. Budi (91.0)
    2. Keiko (91.0)
    3. Arif (79.5)
    > quit

Persyaratan:

- `add NAME SCORE` menyimpan satu nilai. Seorang siswa bisa punya banyak
  nilai.
- `list` menampilkan setiap siswa dengan jumlah nilai, rata-rata, dan
  nilai terbaiknya, dalam kolom yang rapi.
- `top` menampilkan tiga rata-rata terbaik.
- Nilai yang tidak valid dan perintah yang tidak dikenal menghasilkan
  pesan. Programnya tetap berjalan.
- `main` hanya membaca perintah dan memanggil fungsi untuk perintah itu.

## File

`projects/03-grade-book/` berisi `starter.cpp`, dengan loop perintahnya,
dan `finished.cpp`.

    $ g++ -std=c++20 -Wall -Wextra -pedantic -o grade-book projects/03-grade-book/starter.cpp
    $ ./grade-book

## Rancangan

Keputusan utamanya adalah cara menyimpan data. Seorang siswa punya nama
dan daftar nilai, dan kamu mencari siswa berdasarkan nama:

```cpp
using GradeBook = std::map<std::string, std::vector<double>>;
```

`using` memberi nama pendek untuk tipe yang panjang.

Lalu tulis satu fungsi untuk setiap perintah:

| Fungsi | Parameter | Alasan |
|---|---|---|
| `add_score` | `GradeBook&` | mengubah buku nilai |
| `list_students` | `const GradeBook&` | hanya membaca |
| `print_top` | `const GradeBook&` | hanya membaca |

## Petunjuk

- `book[name].push_back(score)` membuat data siswanya kalau belum ada.
- Tulis `average` dulu. `list` dan `top` sama-sama memakainya.
- Untuk `top`, buat vector berisi nama dan rata-rata, lalu urutkan
  seperti di tantangan Bab 16.
- Setelah pembacaan yang gagal, pulihkan `std::cin` dan lewati barisnya,
  seperti di Bab 10. `finished.cpp` punya fungsi kecil untuk itu,
  `skip_line`.

## Ide pengembangan

- Perintah `remove NAME`.
- Perintah `show NAME` yang menampilkan semua nilai satu siswa.
- Batang dari karakter `#` di samping setiap rata-rata.

Nama di sini hanya satu kata, dan semuanya hilang saat program berakhir.
Menyimpan ke file dibahas di Bagian 7.

Berikutnya [Bab 17, Struct dan enum](17-structs-and-enums.html).
