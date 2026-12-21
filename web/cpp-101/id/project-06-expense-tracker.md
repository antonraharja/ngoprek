# Proyek akhir: Pencatat Pengeluaran

Proyek terakhir adalah tool yang benar-benar bisa kamu pakai: `expenses`
mencatat pengeluaranmu di sebuah file teks. Proyek ini menggabungkan
sebagian besar isi buku: struct dan class, beberapa file, map dan
algoritma, error, file, argumen, CMake, dan test.

## Apa yang harus dibuat

    $ cd projects/06-expense-tracker/finished
    $ ./build/expenses add 2026-03-09 25000 food "lunch with Arif"
    $ ./build/expenses add 2026-03-08 15000 transport bus
    $ ./build/expenses add 2026-03-11 18000 food
    $ ./build/expenses list
      1  2026-03-08       15000  transport   bus
      2  2026-03-09       25000  food        lunch with Arif
      3  2026-03-11       18000  food
    $ ./build/expenses summary
    food             43000
    transport        15000
    total            58000
    $ ./build/expenses remove 1
    $ ./build/expenses summary
    food             43000
    total            43000

Kesalahan menghasilkan satu pesan yang jelas dan exit status 1:

    $ ./build/expenses add 2026-02-31 5000 food
    expenses: not a date: 2026-02-31
    $ ./build/expenses add 2026-03-12 cheap food
    expenses: not an amount: cheap
    $ ./build/expenses remove 9
    expenses: there is no expense 9
    $ ./build/expenses
    usage: expenses COMMAND
      add DATE AMOUNT CATEGORY [NOTE]   add an expense, date as YYYY-MM-DD
      list                              show every expense with its number
      summary                           show the total of each category
      remove NUMBER                     remove an expense

Persyaratan:

- Datanya ada di `expenses.txt`, di folder tempat kamu menjalankan tool
  ini. Kalau file-nya tidak ada, daftarnya dianggap kosong.
- Pengeluaran diurutkan menurut tanggal. Nomor di `list` adalah posisi.
- File yang rusak dilaporkan beserta nomor barisnya, dan file itu
  **tidak** ditimpa.
- Test-nya lolos, dan sanitizer tidak mengeluarkan pesan.

## Format file-nya

Satu baris untuk setiap pengeluaran, dengan `|` di antara bagiannya:

    $ cat expenses.txt
    2026-03-09|25000|food|lunch with Arif
    2026-03-11|18000|food|

Catatannya adalah semua yang ada setelah `|` ketiga, jadi catatan itu
sendiri boleh berisi `|`. Kamu bisa membuka file-nya di editor.

## Bagian-bagiannya

| File | Tugas | Membaca atau mencetak? |
|---|---|---|
| `expense.h`, `.cpp` | satu pengeluaran, dan baris teksnya | tidak |
| `ledger.h`, `.cpp` | daftar, total, muat dan simpan | hanya lewat stream yang diberikan kepadanya |
| `main.cpp` | perintah, pesan, membuka file | ya |
| `ledger_test.cpp`, `check.h` | test-nya | |
| `CMakeLists.txt` | build-nya | |

`Ledger::load` menerima `std::istream&`, bukan nama file. Program
memberinya sebuah file, dan test memberinya `std::istringstream`. Jadi
test-nya tidak membutuhkan file apa pun.

## Starter

`projects/06-expense-tracker/starter/` adalah kerangka yang lengkap:
header, test, dan `CMakeLists.txt` sudah selesai. Isi `expense.cpp`,
`ledger.cpp`, dan `main.cpp` adalah tugasmu. Kerangka ini sudah bisa
di-build apa adanya, dan hampir semua test gagal:

    $ cd projects/06-expense-tracker/starter
    $ cmake -S . -B build
    $ cmake --build build
    $ ./build/ledger_test

Setiap pemeriksaan yang gagal mencetak file dan barisnya. Buat semuanya
lolos dari atas ke bawah:

1. `parse_amount`, dengan `std::from_chars` seperti di Bab 27.
2. `is_date`. `std::chrono::year_month_day` dari `<chrono>` punya `ok()`,
   yang mengenal kalender. Atau pakai lagi kodemu sendiri dari Bab 27.
3. `to_line` dan `from_line`.
4. `add`, `remove`, `total`, dan `totals_by_category`.
5. `load` dan `save`.
6. Perintah-perintah di `main.cpp`, satu per satu, dicoba dengan tangan.

`CMakeLists.txt` menyalakan sanitizer. Untuk versi yang lebih cepat tanpa
sanitizer, jalankan `cmake -S . -B release -DSANITIZE=OFF` dan build
folder `release`.

## Petunjuk

- Biarkan fungsi-fungsi di `main.cpp` melempar `std::runtime_error`
  dengan sebuah pesan, dan tangkap semuanya di satu tempat di `main`.
- `add` selalu berupa: muat file, ubah ledger, simpan file.
- Periksa lagi file-nya setelah menulis. Disk yang penuh baru ketahuan
  saat itu.
- Setelah membuat `Expense` dari argumen, ubah menjadi baris lalu ubah
  kembali. Kalau hasilnya berbeda, kategorinya berisi sesuatu yang akan
  merusak file.

## Ide pengembangan

- `summary 2026-03` untuk satu bulan saja.
- Anggaran untuk setiap kategori, dengan peringatan kalau kamu
  melampauinya.
- Tanggal hari ini kalau tanggalnya tidak diberikan. Lihat
  `std::chrono::system_clock::now()`.
- Tulis ke file baru dulu dan ganti namanya setelah lengkap, supaya crash
  tidak pernah merusak datamu.

Tulis sebuah test sebelum mengerjakan setiap ide.

## Apa selanjutnya

Sekarang kamu bisa menulis program yang berguna dalam C++. Beberapa arah
dari sini:

- **Buat sesuatu milikmu sendiri.** Tidak ada cara belajar yang lebih
  efektif. Pilih sesuatu yang kecil dan akan kamu pakai.
- **Struktur data dan algoritma**, kalau kamu suka teka-teki dan lomba.
- **Grafik dan game**, dengan library seperti SFML atau raylib.
- **Thread**: melakukan beberapa hal sekaligus, dengan `std::jthread`.
- **Baca kode yang baik.** Buka source code sebuah tool open source kecil
  dan ikuti satu perintah mulai dari `main`.

Untuk mencari rujukan, pakai <https://en.cppreference.com>. Isinya tepat
dan lengkap, dan setelah buku ini kamu bisa membacanya.
