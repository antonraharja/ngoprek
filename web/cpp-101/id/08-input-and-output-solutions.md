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
`>>` akan menimpanya. Kalau pembacaannya gagal, variabelnya punya nilai
yang diketahui, bukan sampah.

**Percobaan yang salah.** Program yang sama dengan ukuran bertipe `int`,
dari `exercises/08/10-rectangle-int.cpp`, dengan `4.5` diketik sebagai
lebarnya:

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
  baris-baris `>>` memakai nilai awalnya, 0 dan 0. Assignment menghitung
  sekali, pada saat itu, seperti yang ditunjukkan Bab 5.

## Soal 2 — Pertanyaan yang terlewat

**Cara memikirkannya.** Baris baru setelah umur masih menunggu, dan
`getline` menganggapnya sebagai baris kosong. Lewati dengan `std::ws`.

Jalankan dulu program aslinya dan perhatikan apa yang terjadi. Dengan
`16` diketik sebagai umur:

    Age: 16
    City: 16, from

Program berakhir tepat setelah umur. `City: ` dicetak, tetapi jawabannya
sudah ditentukan: baris kosong. Tabel buffer di bab ini menunjukkan
langkah yang sama dengan `1999`. Lalu perbaikannya:

```cpp
std::getline(std::cin >> std::ws, city);
```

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

**Cara memikirkannya.** Dua kolom: lebar 12 rata kiri, dan lebar 10 rata
kanan dengan dua desimal. Garis putus-putusnya adalah string kosong yang
diisi `-` sampai 22, yaitu lebar totalnya.

Rencanakan lebarnya dari nilai terpanjang di setiap kolom. Label
terpanjang adalah `Iced tea x1`, 11 karakter, jadi 12 menyisakan
setidaknya satu spasi. Jumlah terbesar adalah totalnya, 33.50, yaitu 5
karakter. Lebar 10 memberi ruang untuk total yang lebih besar.
12 + 10 = 22 adalah lebar garisnya.

```cpp
double noodles = 2 * 12.5;
double tea = 8.5;

std::cout << std::format("{:<12}{:>10.2f}\n", "Noodles x2", noodles);
std::cout << std::format("{:<12}{:>10.2f}\n", "Iced tea x1", tea);
std::cout << std::format("{:-<22}\n", "");
std::cout << std::format("{:<12}{:>10.2f}\n", "Total", noodles + tea);
```

Jumlahnya dihitung dari harganya, jadi perubahan harga juga mengubah
totalnya. Garisnya adalah `std::format("{:-<22}", "")`: nilai kosong,
rata kiri dalam 22 karakter, dengan `-` sebagai pengisi.

**Kesalahan umum.**

- `{:10.2}` tanpa `f`. Artinya dua digit *penting* (significant digits),
  jadi 25 tampil benar tetapi 33.5 menjadi 34. Dari
  `exercises/08/11-receipt-no-f.cpp`:

```
[        25]
[        34]
[     33.50]
```

  Dua yang pertama tampak seperti bilangan bulat. Tanpa huruf tipe,
  presisi menghitung semua digit, sebelum dan sesudah titik. Dengan `f`,
  presisi hanya menghitung digit setelah titik. Kesalahan ini mudah
  tersembunyi, karena sebagian nilai tampak benar.

- Mengetik `25.00` dan `33.50` sebagai teks. Struknya tampak benar,
  tetapi programnya tidak menghitung apa-apa, dan perubahan harga tidak
  akan terlihat.
- Lebar yang berbeda di baris yang berbeda, sehingga totalnya tidak
  sejajar dengan jumlah-jumlah di atasnya.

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
  di Soal 1, dan hasilnya untuk 31 derajat.
