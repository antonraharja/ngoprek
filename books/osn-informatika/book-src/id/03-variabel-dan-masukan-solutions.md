# 03. Variabel, tipe data, dan masukan — Pembahasan PR

Berkas `.cpp` jawabannya ada di `exercises/03/homework/solutions/`.

## Soal 1 — Jumlah dua bilangan

**Soal.** Baca dua bilangan bulat, cetak jumlahnya, tanpa teks tambahan.

**Cara berpikir.** Bentuk baku semua soal penilai daring: deklarasikan
variabel, baca dengan `cin`, cetak hasil dengan `cout`. Yang membedakan
jawaban benar dan salah di sini bukan logikanya, melainkan disiplin format —
satu kalimat pengantar saja sudah membuat nilainya nol.

**Pembahasan.**

```cpp
int a, b;
cin >> a >> b;
cout << a + b << "\n";
```

**Kesalahan umum.**

- Menambahkan `cout << "Masukkan dua bilangan: ";`.
- Mencetak `"Jumlahnya adalah "` sebelum angkanya.
- Memakai `int` padahal soal aslinya bisa saja menyebut batas sampai 10⁹
  untuk masing-masing bilangan; jumlah dua bilangan sebesar itu masih muat
  di `int`, tetapi begitu batasnya naik, ganti ke `long long`.

## Soal 2 — Rata-rata tiga nilai

**Soal.** Baca tiga bilangan bulat, cetak rata-rata dengan dua desimal.

**Cara berpikir.** Jebakannya pembagian bulat. `(80 + 85 + 91) / 3` memberi
`85`, bukan `85.33`, karena semua bilangannya bulat. Bagi dengan `3.0` supaya
C++ menghitung secara pecahan. Untuk mengatur jumlah desimal, pakai `fixed`
dan `setprecision(2)` dari `<iomanip>`.

**Pembahasan.**

```cpp
int a, b, c;
cin >> a >> b >> c;

double rata = (a + b + c) / 3.0;
cout << fixed << setprecision(2) << rata << "\n";
```

**Kesalahan umum.**

- Menulis `/ 3` lalu heran hasilnya tidak ada koma.
- Memakai `setprecision(2)` tanpa `fixed`. Tanpa `fixed`, angka 2 berarti
  "dua digit berarti", sehingga `85.33` tercetak `85`.

## Soal 3 — Ubah detik

**Soal.** `3725` detik menjadi `1 2 5`.

**Cara berpikir.** Satu jam 3600 detik, satu menit 60 detik. Pakai `/` untuk
mengambil banyaknya satuan besar dan `%` untuk menyimpan sisanya:

- jam = total / 3600
- sisa setelah jam = total % 3600
- menit = sisa / 60
- detik = total % 60

**Pembahasan.**

```cpp
int total;
cin >> total;

int jam = total / 3600;
int menit = (total % 3600) / 60;
int detik = total % 60;

cout << jam << " " << menit << " " << detik << "\n";
```

**Kesalahan umum.**

- Menulis `menit = total / 60` tanpa membuang jamnya lebih dulu; untuk
  `3725` hasilnya `62`, bukan `2`.
- Lupa bahwa `detik = total % 60` sudah benar tanpa perantara, karena `%`
  60 tidak terpengaruh jam.

## Soal 4 — Digit terakhir dan sisanya

**Soal.** `4071` menjadi `1` lalu `407`.

**Cara berpikir.** Dua operasi yang akan kamu pakai terus menerus di soal
teori bilangan: `n % 10` mengambil digit terakhir, `n / 10` membuangnya.
Menggabungkan keduanya di dalam perulangan adalah cara memproses semua digit
sebuah bilangan (Bab 05).

**Pembahasan.**

```cpp
long long n;
cin >> n;

cout << n % 10 << "\n";
cout << n / 10 << "\n";
```

**Kesalahan umum.**

- Mengubah bilangan menjadi `string` untuk mengambil karakter terakhir. Bisa,
  tetapi lebih panjang dan lebih mudah salah daripada `% 10`.
- Memakai `int` untuk bilangan yang soalnya mengizinkan sampai 10¹⁸.

## Tantangan — Deteksi luapan

**Soal.** Perbaiki perkalian yang hasilnya salah.

**Cara berpikir.** `2000000 * 1500000` bernilai 3 × 10¹², jauh di atas batas
`int` (sekitar 2,1 × 10⁹). Hasilnya "berputar" dan mencetak angka yang tidak
masuk akal tanpa pesan error apa pun.

Yang sering terlewat: mengubah **variabel penampung** saja tidak cukup.

```cpp
int a = 2000000, b = 1500000;
long long hasil = a * b;     // masih salah
```

Perkaliannya tetap dihitung sebagai `int` dulu, baru hasil yang sudah rusak
disalin ke `long long`. Perbaikan yang benar: jadikan operandnya `long long`.

**Pembahasan.**

```cpp
long long a = 2000000;
long long b = 1500000;
long long hasil = a * b;

cout << hasil << "\n";       // 3000000000000
```

Kalau `a` dan `b` harus tetap `int` (misalnya karena dibaca dari masukan
sebagai `int`), paksa satu sisinya:

```cpp
long long hasil = (long long)a * b;
```

**Kesalahan umum.**

- Mengira hasil yang salah berarti compiler rusak. Compiler tidak memeriksa
  luapan bilangan bulat; program tetap berjalan dengan angka yang salah.
- Memakai `double` sebagai jalan pintas. `double` hanya menyimpan sekitar 15
  digit berarti, sehingga untuk bilangan bulat besar hasilnya bisa meleset.
