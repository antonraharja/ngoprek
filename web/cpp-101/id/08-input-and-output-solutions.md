# 08. Input dan output terformat — Solusi PR

File solusinya ada di `exercises/08/homework/solutions/`.

## Soal 1 — Persegi panjang

**Cara memikirkannya.** Input, olah, output. Ukurannya bisa punya
desimal, jadi keduanya `double`.

Sebagian besar program di bagian ini punya bentuk seperti itu. Pertama
baca semua nilai, lalu hitung, lalu cetak. Memisahkan ketiga langkah itu
membuat masing-masing mudah diperiksa. Rumusnya: luas = lebar × tinggi,
keliling = 2 × (lebar + tinggi).

```cpp
double width = 0;
double height = 0;

std::cout << "Width: ";
std::cin >> width;
std::cout << "Height: ";
std::cin >> height;

std::cout << "Area: " << width * height << "\n";
std::cout << "Perimeter: " << 2 * (width + height) << "\n";
```

Kedua variabel dimulai dari 0, seperti yang disarankan Bab 5, walaupun
`>>` akan menimpanya. `>>` yang gagal menyimpan 0 dengan sendirinya,
jadi nilai awalnya hanya berpengaruh kalau `std::cin` sudah gagal
sebelum pembacaan ini. Saat itu `>>` tidak melakukan apa-apa, dan
variabelnya tetap memegang nilai awalnya, bukan sampah.

**Percobaan yang salah.** Program yang sama dengan ukuran bertipe `int`,
dari `exercises/08/10-rectangle-int.cpp`, dengan `4.5` diketik sebagai
lebarnya.

Input:

```text
4.5
```

Output:

    Width: 4.5
    Height: Area: 0
    Perimeter: 8

Programnya tidak menunggu tinggi. `>>` untuk `int` membaca `4` dan
berhenti di titik, yang tidak bisa menjadi bagian dari `int`. `.5`
tertinggal di buffer. `>>` berikutnya menemukan `.5`, yang tidak diawali
digit, jadi pembacaannya gagal dan `height` menjadi 0. Luasnya 4 × 0 dan
kelilingnya 2 × (4 + 0). Penyebabnya ada di baris pertama, dan gejalanya
di baris kedua.

**Kesalahan umum.**

- Memakai `int`. Mengetik `4.5` akan menyimpan 4 dan menyisakan `.5`,
  yang merusak pembacaan berikutnya.
- `2 * width + height` tanpa tanda kurung. Untuk 4.5 dan 2 hasilnya 11,
  bukan 13, karena `*` dikerjakan sebelum `+`.
- Menghitung sebelum membaca: `double area = width * height;` di atas
  baris-baris `>>` memakai nilai awalnya, 0 dan 0. Nilai awal `area`
  dihitung sekali, pada saat itu, dan tidak mengikuti perubahan `width`
  dan `height` sesudahnya, seperti yang ditunjukkan Bab 5.

## Soal 2 — Pertanyaan yang terlewat

**Cara memikirkannya.** Baris baru setelah umur masih menunggu, dan
`getline` menganggapnya sebagai baris kosong. Lewati dengan `std::ws`.

Jalankan dulu program aslinya dan perhatikan apa yang terjadi, dengan
`16` diketik sebagai umur.

Input:

```text
16
```

Output:

    Age: 16
    City: 16, from

Program berakhir tepat setelah umur. `City: ` dicetak, tetapi jawabannya
sudah ditentukan: baris kosong. Tabel buffer di bab ini menunjukkan
langkah yang sama dengan `1999`. Lalu perbaikannya:

```cpp
std::getline(std::cin >> std::ws, city);
```

Input:

```text
16
Banda Aceh
```

Output:

    Age: 16
    City: Banda Aceh
    16, from Banda Aceh

`std::cin >> std::ws` membuang baris baru yang tertinggal. Buffer-nya
lalu kosong, jadi `getline` menunggu, dan membaca seluruh baris,
termasuk spasinya.

**Kesalahan umum.**

- Mengganti `getline` dengan `std::cin >> city`. Program memang
  menunggu, tetapi hanya membaca `Banda`.

## Soal 3 — Struk

**Cara memikirkannya.** Hitung dalam sen, lalu ubah setiap jumlah
menjadi teks dengan dua digit setelah titik, dan taruh teks itu di
sebuah kolom. Dua kolom: lebar 12 rata kiri, dan lebar 10 rata kanan.
Garis putus-putusnya adalah string kosong yang diisi `-` sampai 22,
yaitu lebar totalnya.

2 mi seharga 1250 sen adalah 2500 sen. `2500 / 100` adalah 25, bagian
utuhnya, dan `2500 % 100` adalah 0, sen-nya, seperti di Bab 6. Kalau
dicetak dengan `{}.{:02}`, sen-nya selalu mendapat dua digit, jadi 0
menjadi `00` dan teksnya `25.00`. Celah inilah yang dibiarkan terbuka
oleh Bab 6: tanpa `:02`, 5 sen akan dicetak sebagai `.5`.

Rencanakan lebarnya dari nilai terpanjang di setiap kolom. Label
terpanjang adalah `Iced tea x1`, 11 karakter, jadi 12 menyisakan
setidaknya satu spasi. Jumlah terbesar adalah totalnya, 33.50, yaitu 5
karakter. Lebar 10 memberi ruang untuk total yang lebih besar.
12 + 10 = 22 adalah lebar garisnya.

```cpp
int noodle_price = 1250;
int tea_price = 850;
int noodle_count = 2;
int tea_count = 1;

int noodles = noodle_count * noodle_price;
int tea = tea_count * tea_price;
int total = noodles + tea;

std::string noodles_label = std::format("Noodles x{}", noodle_count);
std::string tea_label = std::format("Iced tea x{}", tea_count);

std::string noodles_amount = std::format("{}.{:02}", noodles / 100, noodles % 100);
std::string tea_amount = std::format("{}.{:02}", tea / 100, tea % 100);
std::string total_amount = std::format("{}.{:02}", total / 100, total % 100);

std::cout << std::format("{:<12}{:>10}\n", noodles_label, noodles_amount);
std::cout << std::format("{:<12}{:>10}\n", tea_label, tea_amount);
std::cout << std::format("{:-<22}\n", "");
std::cout << std::format("{:<12}{:>10}\n", "Total", total_amount);
```

Ini adalah format dua langkah dari bab ini: buat dulu sepotong teks,
lalu taruh seluruh potongan itu di sebuah kolom. Jumlahnya dihitung
dari harga dan banyaknya, jadi perubahan salah satunya juga mengubah
totalnya. Labelnya juga memakai banyaknya, jadi angka `2` hanya ditulis
sekali. Garisnya adalah `std::format("{:-<22}", "")`: nilai kosong,
rata kiri dalam 22 karakter, dengan `-` sebagai pengisi.

**Percobaan yang salah.** Sen tanpa `:02`, dari
`exercises/08/13-receipt-no-zero.cpp`:

```cpp
std::string noodles_amount = std::format("{}.{}", noodles / 100, noodles % 100);
```

Output:

    [      25.0]
    [      8.50]
    [     33.50]

2500 % 100 adalah 0, dan `{}` mencetaknya sebagai satu digit, jadi
25.00 menjadi `25.0`. Dua jumlah lainnya kebetulan punya sen dua digit
dan tampak benar. Karena itulah nilai untuk menguji sebaiknya mencakup
jumlah yang bulat.

**Kesalahan umum.**

- Menyimpan harganya sebagai `double`, seperti `12.5`. Untuk harga-harga
  ini hasilnya tampak sama, tetapi kebiasaan dari Bab 6 adalah uang yang
  harus dijumlahkan dengan persis disimpan dalam sen utuh.
- Mengetik `25.00` dan `33.50` sebagai teks. Struknya tampak benar,
  tetapi programnya tidak menghitung apa-apa, dan perubahan harga tidak
  akan terlihat.
- Lebar yang berbeda di baris yang berbeda, sehingga totalnya tidak
  sejajar dengan jumlah-jumlah di atasnya.
- Menulis `2` di label dan sekali lagi di perhitungan. Saat banyaknya
  berubah, salah satunya mudah terlupa.

## Tantangan — Suhu

**Cara memikirkannya.** Hitung dulu kedua hasilnya, lalu cetak tiga
baris dengan pola yang sama.

Sebelum menulis kodenya, periksa rumusnya dengan nilai yang kamu
ketahui. Air mendidih pada 100 °C, yaitu 212 °F: 100 × 9 / 5 + 32 =
180 + 32 = 212. Untuk contoh di soal, 31.5 × 9 / 5 + 32 = 88.7 dan
31.5 + 273.15 = 304.65. Output yang diharapkan menampilkan 304.6, bukan
304.7. `double` yang tersimpan sedikit di bawah 304.65, seperti yang
dijelaskan Bab 6, jadi pembulatan ke satu desimal turun. Karena itu
hitunganmu dengan tangan dan hasil program bisa berbeda di digit
terakhir.

```cpp
double celsius = 0;
std::cout << "Celsius: ";
std::cin >> celsius;

double fahrenheit = celsius * 9 / 5 + 32;
double kelvin = celsius + 273.15;

std::cout << std::format("{:<12}{:>8.1f}\n", "Celsius", celsius);
std::cout << std::format("{:<12}{:>8.1f}\n", "Fahrenheit", fahrenheit);
std::cout << std::format("{:<12}{:>8.1f}\n", "Kelvin", kelvin);
```

Ketiga baris output memakai satu pola, `{:<12}{:>8.1f}`. Hanya label dan
nilainya yang berubah, jadi baris-barisnya pasti sejajar.

**Percobaan yang salah.** Menyalin rumusnya sebagai "Celsius kali 9/5"
dengan pecahannya di dalam tanda kurung. Dari
`exercises/08/12-temperature-int-division.cpp`, yang mencetak kedua
versinya:

```cpp
double wrong = celsius * (9 / 5) + 32;
double right = celsius * 9 / 5 + 32;
```

Input:

```text
31.5
```

Output:

    Celsius: 31.5
    wrong 63.5, right 88.7

`(9 / 5)` dikerjakan lebih dulu, dengan dua `int`, yang menghasilkan 1.
Jadi rumus yang salah itu adalah `celsius * 1 + 32`. Tanpa tanda kurung,
operatornya dikerjakan dari kiri ke kanan: `celsius * 9` adalah
`double`, dan `double` itu dibagi 5 tetap mempertahankan desimalnya.

**Kesalahan umum.**

- `celsius * (9 / 5) + 32`. Bagian di dalam tanda kurung adalah
  pembagian bilangan bulat dan hasilnya 1. `celsius * 9 / 5` aman,
  karena `celsius * 9` sudah berupa `double`.
- Membaca suhunya ke dalam `int`. Lalu `31.5` berhenti di titik, seperti
  di Soal 1, dan `celsius` bernilai 31. `celsius * 9 / 5` sekarang
  adalah pembagian dua `int`: 279 / 5 hasilnya 55, jadi Fahrenheit
  menjadi 87.0, bukan 87.8 yang seharusnya untuk 31 derajat. (Baris
  Celsius juga perlu pola baru, karena `.1f` tidak bisa di-compile untuk
  `int`.)
- `{:>8.1}` tanpa `f`. Artinya satu *angka penting* (significant digit),
  jadi 31.5 ditampilkan sebagai `3e+01`. Dengan dua digit, kesalahan ini
  lebih tersembunyi. Dari `exercises/08/11-receipt-no-f.cpp`, yang
  mencetak 25.0, 33.5 dan 33.5 lagi dengan `{:10.2}`, `{:10.2}` dan
  `{:10.2f}`:

      [        25]
      [        34]
      [     33.50]

  Dua yang pertama tampak seperti bilangan bulat. Tanpa huruf tipe,
  presisi menghitung semua digit, sebelum dan sesudah titik. Dengan `f`,
  presisi hanya menghitung digit setelah titik.
