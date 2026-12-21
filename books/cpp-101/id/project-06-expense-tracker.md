# Proyek akhir: Pencatat Pengeluaran

Proyek terakhir adalah tool yang benar-benar bisa kamu pakai: `expenses`
mencatat pengeluaranmu di sebuah file teks. Proyek ini menggabungkan
sebagian besar isi buku: struct dan class, beberapa file, map dan
algoritma, error, file, argumen, CMake, dan test.

Proyek ini lebih besar daripada proyek-proyek sebelumnya, jadi halaman
ini sebagian besar membahas **cara** membuatnya: dengan urutan apa, apa
yang diuji di setiap tahap, dan mengapa bagian-bagiannya dipisah seperti
ini. Baca sekali sampai selesai sebelum kamu mulai.

## Apa yang harus dibuat

Versi jadinya belum di-build, jadi konfigurasikan dan build sekali dulu
dari `~/Workspace/cpp` (output kedua perintah `cmake` tidak
ditampilkan):

```bash
cd projects/06-expense-tracker/finished
cmake -S . -B build
cmake --build build
./build/expenses add 2026-03-09 25000 food "lunch with Arif"
./build/expenses add 2026-03-08 15000 transport bus
./build/expenses add 2026-03-11 18000 food
./build/expenses list
```

Output:

      1  2026-03-08       15000  transport   bus
      2  2026-03-09       25000  food        lunch with Arif
      3  2026-03-11       18000  food

```bash
./build/expenses summary
```

Output:

    food             43000
    transport        15000
    total            58000

```bash
./build/expenses remove 1
./build/expenses summary
```

Output:

    food             43000
    total            43000

`add` tidak mencetak apa pun kalau berhasil, seperti kebanyakan tool
Linux: tidak ada kabar berarti kabar baik. Pengeluarannya ditambahkan
tidak berurutan, tetapi `list` tetap menampilkannya terurut menurut
tanggal. Perjalanan naik bus bernomor 1 karena paling awal, jadi
`remove 1` menghapusnya.

Kesalahan menghasilkan satu pesan yang jelas dan exit status 1:

```bash
./build/expenses add 2026-02-31 5000 food
```

Output:

    expenses: not a date: 2026-02-31

```bash
./build/expenses add 2026-03-12 cheap food
```

Output:

    expenses: not an amount: cheap

```bash
./build/expenses remove 9
```

Output:

    expenses: there is no expense 9

```bash
./build/expenses
```

Output:

    usage: expenses COMMAND
      add DATE AMOUNT CATEGORY [NOTE]   add an expense, date as YYYY-MM-DD
      list                              show every expense with its number
      summary                           show the total of each category
      remove NUMBER                     remove an expense

Setiap pesan diawali nama programnya dan menyebutkan apa yang salah
dengan nilai yang mana. Tanpa perintah, tool ini mencetak cara
pemakaiannya, jadi pengguna yang lupa perintah-perintahnya bisa
menemukannya.

Persyaratan:

- Datanya ada di `expenses.txt`, di folder tempat kamu menjalankan tool
  ini. Kalau file-nya tidak ada, daftarnya dianggap kosong.
- Pengeluaran diurutkan menurut tanggal. Nomor di `list` adalah posisi.
- File yang rusak dilaporkan beserta nomor barisnya, dan file itu
  **tidak** ditimpa.
- Test-nya lolos, dan sanitizer tidak mengeluarkan pesan.

## Format file-nya

Satu baris untuk setiap pengeluaran, dengan `|` di antara bagiannya:

```bash
cat expenses.txt
```

Output:

    2026-03-09|25000|food|lunch with Arif
    2026-03-11|18000|food|

Catatannya adalah semua yang ada setelah `|` ketiga, jadi catatan itu
sendiri boleh berisi `|`. Kamu bisa membuka file-nya di editor.

Kenapa format ini? Beberapa pilihan, dan alasannya:

| Pilihan | Alasan |
|---|---|
| teks biasa, satu baris per pengeluaran | kamu bisa membaca dan memperbaikinya di editor apa pun, dan baris yang rusak tidak memengaruhi baris lain |
| `\|` di antara bagian-bagiannya | jarang muncul di kategori atau catatan, tidak seperti spasi atau koma |
| catatan sebagai bagian terakhir | boleh berisi apa saja, termasuk `\|`, karena ia berlanjut sampai akhir baris |
| tanggal sebagai `YYYY-MM-DD` | mengurutkan teksnya berarti mengurutkan tanggalnya: `2026-03-08` berada sebelum `2026-03-11` huruf demi huruf |
| jumlah dalam rupiah bulat di `long long` | tanpa pecahan, jadi tanpa masalah pembulatan seperti `0.1 + 0.2` di Bab 29, dan ada ruang untuk jumlah yang sangat besar |

Format tanggalnya layak diperhatikan lagi. Tanggal seperti `09-03-2026`
akan mengelompokkan tanggal 9 setiap bulan, apa pun tahunnya. Dengan
tahun di depan, urutan teks dan urutan waktu menjadi sama, jadi ledger
bisa mengurutkan berdasarkan tanggal sebagai string.

## File yang rusak

Seseorang menyunting `expenses.txt` dengan tangan dan mengetik `lots`
sebagai pengganti jumlah. Tool ini melaporkan barisnya dan tidak
mengubah apa pun:

```bash
echo "2026-03-10|lots|food|cake" >> expenses.txt
./build/expenses list; echo $?
```

Output:

    expenses: line 3 is not a valid expense
    1

```bash
./build/expenses add 2026-03-12 5000 food; echo $?
```

Output:

    expenses: line 3 is not a valid expense
    1

```bash
cat expenses.txt
```

Output:

    2026-03-09|25000|food|lunch with Arif
    2026-03-11|18000|food|
    2026-03-10|lots|food|cake

`add` juga menolak, dan file-nya masih berisi baris yang rusak itu dan
tidak ada baris baru. Itulah persyaratan terpenting proyek ini. Pikirkan
apa yang akan dilakukan program yang paling sederhana: memuat file,
melewati baris yang tidak bisa dibaca, menambahkan pengeluaran baru, lalu
menyimpan. Penyimpanan itu hanya akan menulis baris-baris yang
dipahami, dan pengeluaran yang rusak akan hilang selamanya, tanpa
sepatah kata pun. Tool yang menyimpan datamu tidak boleh menghancurkan
data itu demi menyelesaikan pekerjaannya.

Desainnya membuat hal ini mudah. `add` selalu berupa "muat, ubah,
simpan", dan pemuatan melempar exception di baris rusak pertama.
Exception itu keluar dari `add` sebelum penyimpanan tercapai, dan `main`
mencetak pesannya. Pengguna lalu bisa membuka file-nya di baris 3,
memperbaikinya, dan mencoba lagi.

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

Di `ledger.h`, `load` dideklarasikan sebagai
`static Ledger load(std::istream& in);`. Bab 18 memakai `static` untuk
konstanta yang dimiliki class, bukan oleh satu object. **Static member
function** adalah gagasan yang sama untuk fungsi: ia dipanggil pada nama
class-nya, `Ledger::load(file)`, tanpa object di depannya, jadi tidak
ada `this` dan tidak ada member object yang bisa dipakai. Itu cocok
untuk `load`: sebelum dimuat, ledger-nya belum ada. Fungsi itu
membuatnya, mengisinya, lalu mengembalikannya.

Pembagiannya mengikuti satu aturan: makin ke bawah, makin sedikit yang
diketahui sebuah bagian tentang dunia luar. `Expense` tidak tahu apa-apa
tentang file atau command line. `Ledger` tahu tentang baris teks, tetapi
tidak tahu dari mana asalnya. Hanya `main.cpp` yang tahu tentang
`expenses.txt`, `argv`, dan `std::cerr`. Semua yang ada di bawah
`main.cpp` bisa diuji dengan beberapa string, dan semua yang ada di
`main.cpp` cukup tipis untuk dicoba dengan tangan.

`Ledger` menjaga vector-nya tetap private dan menyediakan `expenses()`
untuk membacanya. Kode di luar bisa melihat pengeluarannya, tetapi tidak
bisa menambahkan satu pun tanpa `add`, yang menjaga semuanya tetap
terurut. Itulah class dari Bab 18 yang menjaga sebuah aturan.

## Starter

`projects/06-expense-tracker/starter/` adalah kerangka yang lengkap:
header, test, dan `CMakeLists.txt` sudah selesai. Isi `expense.cpp`,
`ledger.cpp`, dan `main.cpp` adalah tugasmu. Kerangka ini sudah bisa
di-build apa adanya, dan hampir semua test gagal:

```bash
cd ../starter
cmake -S . -B build
cmake --build build
```

Output perintah pertama tidak ditampilkan:

Output:

    [ 14%] Building CXX object CMakeFiles/ledger.dir/expense.cpp.o
    [ 28%] Building CXX object CMakeFiles/ledger.dir/ledger.cpp.o
    [ 42%] Linking CXX static library libledger.a
    [ 42%] Built target ledger
    [ 57%] Building CXX object CMakeFiles/expenses.dir/main.cpp.o
    [ 71%] Linking CXX executable expenses
    [ 71%] Built target expenses
    [ 85%] Building CXX object CMakeFiles/ledger_test.dir/ledger_test.cpp.o
    [100%] Linking CXX executable ledger_test
    [100%] Built target ledger_test

```bash
./build/ledger_test
```

Output:

    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:10: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:11: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:12: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:13: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:20: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:21: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:23: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:24: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:29: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:30: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:32: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:33: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:42: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:43: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:44: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:46: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:48: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:49: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:57: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:66: check failed

Build-nya membuat tiga target: library `ledger` dengan `expense.cpp` dan
`ledger.cpp`, program `expenses`, dan program test `ledger_test`. Kedua
program di-link ke library yang sama, seperti di Bab 29.

Setiap pemeriksaan yang gagal mencetak file dan barisnya. Buka
`ledger_test.cpp` di samping output-nya, dan nomor-nomor baris itu
mengarah ke pemeriksaannya. Beberapa pemeriksaan sudah lolos, karena isi
fungsi di starter kebetulan memberi jawaban yang benar untuknya. Buat
sisanya lolos dari atas ke bawah:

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

`SANITIZE` adalah sebuah `option` di `CMakeLists.txt`: sakelar dengan
nilai default, di sini `ON`, yang bisa diubah dengan `-D` di command
line. `if(SANITIZE)` lalu menambahkan opsi-opsi dari Bab 24:
`add_compile_options` ke setiap compile, seperti di Bab 29, dan
`add_link_options` ke setiap link.

## Membangunnya bertahap

Setelah setiap tahap, jalankan `cmake --build build` dan
`./build/ledger_test`. Daftar kegagalannya makin pendek. Jangan pindah ke
tahap berikutnya selama masih ada pemeriksaan tahap ini yang gagal:
tahap-tahap berikutnya dibangun di atas tahap sebelumnya.

### Tahap 1: jumlah uang

Pemeriksaan untuk `parse_amount` adalah lima baris pertama test-nya.
Pemeriksaan itu meminta angka di atas 0, tanpa apa pun lagi di teksnya.
`parse_int` dari Bab 27 sudah melakukan hampir semua ini. Ada dua
perbedaan: tipenya `long long`, dan 0 serta bilangan negatif ditolak.

`expense.cpp` versi jadi menulis bagian pembacaan angka satu kali saja,
sebagai template `parse_number<T>`, dan memakainya untuk jumlah uang dan
untuk tiga bagian tanggal. Tipenya ditulis di panggilan,
`parse_number<long long>(text)`, seperti `larger<double>` di Bab 26,
karena `T` tidak bisa ditebak dari sebuah teks. Template itu ada di
dalam `namespace { ... }`, sebuah **unnamed namespace**: isinya hanya
bisa dipakai di file itu, jadi tidak bisa bentrok dengan fungsi bernama
sama di file lain.

Selesai kalau: daftar kegagalan tidak lagi memuat baris 10 sampai 14.

### Tahap 2: tanggal

Tanggal harus berbentuk `YYYY-MM-DD`, dengan tanda hubung di posisi 4
dan 7, dan tanggal itu harus ada. Periksa bentuknya dulu: panjangnya,
lalu tanda hubungnya, lalu bahwa ketiga bagiannya angka. Baru setelah itu
tanyakan apakah tanggalnya ada. Pemeriksaannya mencakup 29 Februari di
tahun kabisat dan di tahun yang bukan kabisat, `2026-3-9`, yang
merupakan tanggal yang ada tetapi bentuknya salah, serta `-026-03-09`,
yang tahunnya diawali tanda minus.

`std::chrono::year_month_day` dibuat dari sebuah `std::chrono::year`,
sebuah `std::chrono::month`, dan sebuah `std::chrono::day`, dan `ok()`
mengatakan apakah hari itu ada. 2026 bukan tahun kabisat:

```cpp
std::chrono::year_month_day date{std::chrono::year{2026}, std::chrono::month{2}, std::chrono::day{29}};
std::cout << std::boolalpha << date.ok() << "\n";
```

    false

Di `is_date`, ketiga angka itu berasal dari teks, sebagai `int` untuk
tahun dan `unsigned` untuk bulan dan hari, tipe yang diterima
constructor-constructor ini. `std::from_chars` membaca `-026` sebagai
`int` -26, jadi tahun di bawah 0 juga harus ditolak. Kalau itu terlalu
banyak bagian library baru sekaligus, `days_in_month` dan `is_leap` milikmu dari Bab 27
melakukan pekerjaan yang sama.

Selesai kalau: daftar kegagalan tidak lagi memuat baris-baris
`test_is_date`.

### Tahap 3: satu baris teks

`to_line` cukup satu `std::format`. `from_line` adalah kebalikannya, dan
yang lebih sulit. Pakai `std::getline` dengan `'|'` untuk tiga bagian
pertama dan `std::getline` biasa untuk sisanya, seperti di PR CSV Bab 28.
Lalu periksa setiap bagian: tanggal yang ada, jumlah di atas 0, kategori
yang tidak kosong. Catatannya boleh kosong.

Pemeriksaan `from_line(to_line(lunch)) == lunch` adalah **round trip**
(perjalanan pulang-pergi): apa pun yang ditulis harus kembali tanpa
berubah. Ini bekerja karena `Expense` punya `==` default, yang
membandingkan keempat member-nya.

Selesai kalau: `test_lines` tidak mengeluarkan pesan.

### Tahap 4: ledger

`add` harus menjaga vector-nya tetap terurut menurut tanggal. Cara
paling sederhana adalah menambahkan di akhir lalu mengurutkan lagi.
Pakai pengurutan yang mempertahankan urutan penambahan untuk pengeluaran
dengan tanggal yang sama, seperti `std::ranges::stable_sort`. Pengurutan
biasa mungkin menukarnya, dan nomor-nomor di `list` akan berubah tanpa
alasan yang terlihat.

`remove` menghitung mulai dari 1, sama seperti `list`. Posisi 0 dan
posisi setelah yang terakhir harus mengembalikan `false` dan tidak
mengubah apa pun. Itulah batas-batas yang diperiksa test-nya.

`totals_by_category` adalah pola menghitung dengan `std::map`, dari Bab
15.

Selesai kalau: `test_ledger` tidak mengeluarkan pesan.

### Tahap 5: muat dan simpan

`save` menulis satu baris per pengeluaran. `load` membaca baris demi
baris, membuat setiap pengeluaran dengan `from_line`, dan melempar
`std::runtime_error` untuk baris pertama yang tidak valid. Pesannya
harus memuat `line` dan nomornya, dihitung mulai dari 1, karena test-nya
mencari `line 2`.

Test untuk `save` menulis ke `std::ostringstream`, versi output dari
`std::istringstream` dari Bab 28. Cara kerjanya seperti `std::cout`,
tetapi teksnya disimpan, dan `out.str()` mengembalikannya sebagai
string, yang dibandingkan test-nya dengan baris yang diharapkan.

Putuskan apa yang dilakukan terhadap baris kosong, misalnya baris yang
ditinggalkan editor di akhir file. Versi jadinya melewatinya. Apa pun
keputusanmu, nomor baris tetap harus menghitungnya, kalau tidak pesannya
akan menunjuk ke baris yang salah.

Selesai kalau: program test mencetak `all checks passed`.

### Tahap 6: perintah-perintahnya

Sekarang `main.cpp`. Tulis satu fungsi per perintah dan coba
masing-masing dengan tangan sebelum menulis yang berikutnya. Rencana
untuk mencobanya:

| Coba | Yang diharapkan |
|---|---|
| `list` tanpa `expenses.txt` | tidak ada apa-apa, exit status 0 |
| `add` dengan pengeluaran yang valid, lalu `list` | pengeluaran itu, nomor 1 |
| tiga `add` dengan tanggal tidak berurutan, lalu `list` | terurut menurut tanggal |
| `add 2026-02-31 5000 food` | `not a date`, exit status 1, file tidak berubah |
| `add 2026-03-12 cheap food` | `not an amount`, exit status 1 |
| `add` dengan argumen terlalu sedikit atau terlalu banyak | pesan yang mendaftar argumen `add`, exit status 1 |
| `remove 0`, `remove 9`, `remove x` | sebuah pesan, exit status 1, file tidak berubah |
| `summary` | satu baris per kategori, terurut, dan totalnya |
| baris rusak di `expenses.txt`, lalu `list` dan `add` | nomor barisnya, exit status 1, file tidak berubah |

Pakai `cat expenses.txt` setelah setiap perintah yang mengubah sesuatu,
dan `echo $?` setelah setiap perintah yang seharusnya gagal. Kalau
semuanya sudah bekerja, versi jadinya, yang sudah di-build di awal
halaman ini, lolos test yang sama:

```bash
cd ../finished
./build/ledger_test
```

Output:

    all checks passed

```bash
ctest --test-dir build
```

Output:

    Test project /home/budi/Workspace/cpp/projects/06-expense-tracker/finished/build
        Start 1: ledger
    1/1 Test #1: ledger ...........................   Passed    0.01 sec

    100% tests passed, 0 tests failed out of 1

    Total Test time (real) =   0.01 sec

## Petunjuk

- Biarkan fungsi-fungsi di `main.cpp` melempar `std::runtime_error`
  dengan sebuah pesan, dan tangkap semuanya di satu tempat di `main`.
- `add` selalu berupa: muat file, ubah ledger, simpan file.
- Periksa lagi file-nya setelah menulis. Disk yang penuh baru ketahuan
  saat itu.
- Setelah membuat `Expense` dari argumen, ubah menjadi baris lalu ubah
  kembali. Kalau hasilnya berbeda, kategorinya berisi sesuatu yang akan
  merusak file.

Beberapa detail di balik petunjuk-petunjuk ini:

- Dengan satu `catch` di `main`, setiap perintah bisa berhenti dengan
  sebuah pesan dari mana pun masalahnya ditemukan, dan `main` mengubahnya
  menjadi satu baris di `std::cerr` dan exit status 1. Tidak ada fungsi
  yang harus meneruskan kode error ke atas secara manual.
- `expenses.txt` yang tidak ada bukanlah error. `std::filesystem::exists`
  dari Bab 28 membedakan "belum ada file", yang berarti ledger kosong,
  dari "file yang tidak bisa dibuka", yang merupakan error.
- Round trip di petunjuk terakhir menangkap kategori seperti
  `food|drinks`. Kalau ditulis ke file, kategori itu akan menjadi dua
  bagian, dan `load` berikutnya akan gagal di baris itu. Menolaknya di
  `add` menjaga file-nya tetap valid.

## Ide pengembangan

- `summary 2026-03` untuk satu bulan saja.
- Anggaran untuk setiap kategori, dengan peringatan kalau kamu
  melampauinya.
- Tanggal hari ini kalau tanggalnya tidak diberikan. Lihat
  `std::chrono::system_clock::now()`.
- Tulis ke file baru dulu dan ganti namanya setelah lengkap, supaya crash
  tidak pernah merusak datamu.

Tulis sebuah test sebelum mengerjakan setiap ide.

Untuk tanggal hari ini: `system_clock::now()` adalah waktu sekarang,
`std::chrono::floor<std::chrono::days>` memotongnya menjadi hari, dan
`year_month_day` yang dibuat dari situ dicetak oleh `std::format` sebagai
`YYYY-MM-DD`. Dijalankan pada 21 Desember 2026:

```cpp
const auto now = std::chrono::system_clock::now();
const std::chrono::year_month_day today{std::chrono::floor<std::chrono::days>(now)};
std::cout << std::format("{}", today) << "\n";
```

    2026-12-21

Jam itu menghitung dalam UTC. Waktu Indonesia 7 sampai 9 jam lebih
cepat dari UTC, jadi pada jam-jam pertama setelah tengah malam hasilnya
masih tanggal hari sebelumnya.

Untuk ide terakhir: saat ini, `save` mengosongkan `expenses.txt` lalu
menulisnya lagi. Kalau program terhenti di tengah jalan, misalnya karena
listrik padam, file-nya tertinggal setengah tertulis. Menulis ke
`expenses.txt.new` lalu mengganti namanya dengan
`std::filesystem::rename` menggantikan file lama dalam satu langkah, jadi
file-nya selalu berupa versi lama atau versi baru.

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
