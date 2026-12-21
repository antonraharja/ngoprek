# 09. Keputusan — Solusi PR

File solusinya ada di `exercises/09/homework/solutions/`. Percobaan
yang salah di halaman ini ada di `exercises/09/`, bernomor mulai dari
15, jadi kamu bisa meng-compile dan menjalankannya sendiri.

## Soal 1 — Nilai huruf

**Cara memikirkannya.** Tangani skor yang tidak valid lebih dulu. Lalu
mulai dari nilai tertinggi ke bawah. Setiap langkah hanya butuh satu
perbandingan, karena skor yang lebih tinggi sudah tersaring.

Sebelum menulis kode, gambar garis skor dari 0 sampai 100 dan tandai
tempat jawabannya berubah: 70, 80, 90, dan kedua ujungnya. Setiap tanda
adalah sebuah tepi, dan setiap daerah di antara dua tanda adalah satu
cabang. Rangkaian `else if` yang berjalan dari satu ujung garis ke
ujung lainnya cocok dengan gambar itu.

```cpp
if (score < 0 || score > 100) {
    std::cout << "Not a valid score\n";
} else if (score >= 90) {
    std::cout << "A\n";
} else if (score >= 80) {
    std::cout << "B\n";
} else if (score >= 70) {
    std::cout << "C\n";
} else {
    std::cout << "D\n";
}
```

Input:

```text
90
```

Output:

    Score: 90
    A

Input:

```text
101
```

Output:

    Score: 101
    Not a valid score

Saat program sampai di `score >= 80`, ia sudah tahu skornya antara 0
dan 89. Jadi baris itu tidak perlu `&& score < 90`. Menulisnya juga
tidak salah, tetapi itu satu tempat lagi untuk salah ketik.

| Skor | Kondisi benar pertama | Output |
|---|---|---|
| -1 | `score < 0` | Not a valid score |
| 95 | `score >= 90` | A |
| 85 | `score >= 80` | B |
| 70 | `score >= 70` | C |
| 69 | tidak ada, jadi `else` | D |
| 101 | `score > 100` | Not a valid score |

**Percobaan yang salah: urutan yang salah.** Di sini rangkaiannya
dimulai dari ujung bawah:

```cpp
if (score >= 70) {
    std::cout << "C\n";
} else if (score >= 80) {
    std::cout << "B\n";
} else if (score >= 90) {
    std::cout << "A\n";
} else {
    std::cout << "D\n";
}
```

Input:

```text
95
```

Output:

    Score: 95
    C

95 paling sedikit 70, jadi kondisi pertama benar, dan rangkaiannya
berhenti di situ. Cabang A dan B tidak akan pernah dijalankan: setiap
skor yang sampai ke sana sudah tertangkap oleh `score >= 70`. Compiler
tidak memberi warning soal ini. Hanya testing yang bisa menunjukkannya.

**Percobaan yang salah: tanpa else.** Beberapa `if` terpisah
masing-masing diperiksa sendiri-sendiri:

```cpp
if (score >= 90) {
    std::cout << "A\n";
}
if (score >= 80) {
    std::cout << "B\n";
}
if (score >= 70) {
    std::cout << "C\n";
```

Input:

```text
95
```

Output:

    Score: 95
    A
    B
    C

Ketiga kondisi benar untuk 95, jadi ketiga huruf tercetak.

**Kesalahan umum.**

- Memulai dengan `score >= 70`. Akibatnya 95 menjadi C, karena kondisi
  benar yang pertama menang.
- Beberapa `if` terpisah tanpa `else`. Akibatnya 95 mencetak A, B, dan
  C.
- `>` alih-alih `>=`. Uji batas-batasnya: 70, 80, dan 90.
- `score < 0 && score > 100` untuk pemeriksaan skor tidak valid. Tidak
  ada angka yang sekaligus di bawah 0 dan di atas 100, jadi ini tidak
  pernah benar. Kata "atau" di "di bawah 0 atau di atas 100" adalah
  `||`.

## Soal 2 — Tahun kabisat

**Cara memikirkannya.** Tulis aturannya sebagai satu kalimat: habis
dibagi 400, atau habis dibagi 4 tetapi tidak habis dibagi 100. "Habis
dibagi" berarti sisa baginya 0.

Teks soalnya menggambarkan aturan ini sebagai aturan dengan
pengecualian, dan pengecualian dari pengecualian itu. Mengubahnya
menjadi satu kalimat butuh sedikit berpikir. Mulai dari kasus yang
paling khusus: tahun yang habis dibagi 400 selalu kabisat. Untuk
sisanya, tahun itu harus habis dibagi 4, dan tidak boleh habis dibagi
100.

```cpp
bool leap = year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
```

| Tahun | `% 400 == 0` | `% 4 == 0` | `% 100 != 0` | Kabisat |
|---|---|---|---|---|
| 2023 | tidak | tidak | ya | tidak |
| 2024 | tidak | ya | ya | ya |
| 1900 | tidak | ya | tidak | tidak |
| 2000 | ya | ya | tidak | ya |

Input:

```text
1900
```

Output:

    Year: 1900
    1900 is not a leap year

Input:

```text
2000
```

Output:

    Year: 2000
    2000 is a leap year

**Tanpa tanda kurung.** Karena `&&` dikerjakan sebelum `||`, aturan
yang sama juga bekerja tanpa tanda kurung, dengan urutan lain:

```cpp
bool leap = year % 4 == 0 && year % 100 != 0 || year % 400 == 0;
```

Ini memberi jawaban yang benar untuk setiap tahun. g++ tetap memberi
warning:

    exercises/09/17-leap-no-parentheses.cpp: In function ‘int main()’:
    exercises/09/17-leap-no-parentheses.cpp:14:31: warning: suggest parentheses around ‘&&’ within ‘||’ [-Wparentheses]
       14 |     bool leap = year % 4 == 0 && year % 100 != 0 || year % 400 == 0;
          |                 ~~~~~~~~~~~~~~^~~~~~~~~~~~~~~~~~

Warning itu tidak mengatakan kodenya salah. Yang dikatakannya adalah
pembaca mungkin tidak tahu operator mana yang dikerjakan lebih dulu.
Tambahkan tanda kurungnya dan warning-nya hilang.

**Kesalahan umum.**

- Hanya `year % 4 == 0`. Akibatnya 1900 menjadi tahun kabisat, padahal
  bukan.
- `year / 4 == 0` alih-alih `year % 4 == 0`. `/` adalah pembagian, `%`
  adalah sisa bagi. `2024 / 4` adalah 506, bukan 0.

## Soal 3 — Kalkulator

**Cara memikirkannya.** Operasinya adalah satu `char` dari daftar yang
tetap, jadi cocok dengan `switch`. Pembagian punya kasus khusus di dalam
case-nya sendiri.

`std::cin >> left >> operation >> right` membaca tiga nilai
berturut-turut. Spasi di `7 / 2` dilewati, dan `7/2` tanpa spasi juga
bisa, karena pembacaan `char` mengambil tepat satu karakter.

```cpp
switch (operation) {
case '+':
    std::cout << left + right << "\n";
    break;
case '-':
    std::cout << left - right << "\n";
    break;
case '*':
    std::cout << left * right << "\n";
    break;
case '/':
    if (right == 0) {
        std::cout << "cannot divide by zero\n";
    } else {
        std::cout << left / right << "\n";
    }
    break;
default:
    std::cout << "unknown operation: " << operation << "\n";
    break;
}
```

Input:

```text
7 / 2
```

Output:

    Calculate: 7 / 2
    3.5

Input:

```text
7 / 0
```

Output:

    Calculate: 7 / 0
    cannot divide by zero

Input:

```text
7 % 2
```

Output:

    Calculate: 7 % 2
    unknown operation: %

Angkanya bertipe `double`, jadi `7 / 2` adalah 3.5, bukan 3. Tes
`right == 0` membandingkan `double` dengan `==`, yang sudah diperingatkan
di Bab 6. Di sini tidak masalah: pengguna mengetik 0, dan 0 disimpan
dengan persis. Masalah `==` berlaku untuk hasil perhitungan, seperti
`0.1 + 0.2`.

**Percobaan yang salah: break yang hilang.**

```cpp
switch (operation) {
case '+':
    std::cout << left + right << "\n";
case '-':
    std::cout << left - right << "\n";
    break;
default:
    std::cout << "unknown operation: " << operation << "\n";
    break;
}
```

Input:

```text
7 + 2
```

Output:

    Calculate: 7 + 2
    9
    5

Case `'+'` mencetak 9, lalu jatuh ke case `'-'`, yang mencetak 5, dan
berhenti di `break`-nya. Compiler menunjuk tempatnya:

    exercises/09/18-calculator-no-break.cpp: In function ‘int main()’:
    exercises/09/18-calculator-no-break.cpp:19:38: warning: this statement may fall through [-Wimplicit-fallthrough=]
       19 |         std::cout << left + right << "\n";
          |                                      ^~~~
    exercises/09/18-calculator-no-break.cpp:20:5: note: here
       20 |     case '-':
          |     ^~~~

**Percobaan yang salah: tanda kutip ganda.** `'+'` adalah `char`. `"+"`
adalah teks, dan sebuah `case` tidak bisa berupa teks:

    exercises/09/19-case-double-quotes.cpp: In function ‘int main()’:
    exercises/09/19-case-double-quotes.cpp:13:10: error: conversion from ‘const char*’ to ‘int’ in a converted constant expression
       13 |     case "+":
          |          ^~~
    exercises/09/19-case-double-quotes.cpp:13:10: error: could not convert ‘"+"’ from ‘const char [2]’ to ‘int’
       13 |     case "+":
          |          ^~~
          |          |
          |          const char [2]

"converted constant expression" adalah sebutan compiler untuk nilai
sesudah `case`. Nilai itu harus bilangan bulat yang sudah diketahui
saat compile, dan teks dalam tanda kutip ganda bukan nilai seperti itu.
Error kedua mengatakan hal yang sama dengan kata lain: `"+"` adalah
teks, dan teks tidak bisa menjadi `int`.

**Kesalahan umum.**

- `break` yang terlupa. `7 + 2` lalu mencetak 9 dan juga 5.
- `case "+"` dengan tanda kutip ganda, yang merupakan string dan tidak
  diperbolehkan.
- Membagi dulu lalu memeriksa nol sesudahnya. Pemeriksaannya harus
  dilakukan sebelum pembagian.

## Tantangan — Baris tic-tac-toe

**Cara memikirkannya.** Periksa dulu apakah input-nya valid. Setelah
itu, kasus-kasus sisanya hanya perlu menangani data yang benar. Kalau
ketiganya sama, pemenangnya adalah `line[0]`.

Urutan pemeriksaan sisanya juga berpengaruh. Baris yang menang tidak
mengandung `.`, jadi pemeriksaan pemenang dan pemeriksaan "still open"
tidak pernah cocok bersamaan. "nobody" adalah yang tersisa: tiga tanda,
tanpa titik, tidak semuanya sama. Karena itulah ia bisa menjadi `else`.

```cpp
if (line.size() != 3 || line.find_first_not_of("XO.") != std::string::npos) {
    std::cout << "not a valid line\n";
} else if (line == "XXX" || line == "OOO") {
    std::cout << line[0] << " wins\n";
} else if (line.find('.') != std::string::npos) {
    std::cout << "still open\n";
} else {
    std::cout << "nobody\n";
}
```

Input:

```text
OOO
```

Output:

    Three characters (X, O or .): OOO
    O wins

Input:

```text
XOX
```

Output:

    Three characters (X, O or .): XOX
    nobody

Input:

```text
X.Y
```

Output:

    Three characters (X, O or .): X.Y
    not a valid line

Kondisi pertama memakai `||` dan short-circuit evaluation. Kalau
ukurannya salah, bagian kedua tidak diperiksa. Kedua bagian dibutuhkan:
`XY` ukurannya salah, dan `X.Y` ukurannya benar tetapi ada karakter
yang salah.

**Percobaan yang salah: tiga karakter yang sama.** Rasanya menggoda
untuk menguji "ketiganya sama" alih-alih membandingkan dengan `"XXX"`
dan `"OOO"`:

```cpp
if (line[0] == line[1] && line[1] == line[2]) {
    std::cout << line[0] << " wins\n";
} else if (line.find('.') != std::string::npos) {
    std::cout << "still open\n";
} else {
    std::cout << "nobody\n";
}
```

Input:

```text
...
```

Output:

    Three characters (X, O or .): ...
    . wins

Baris berisi tiga titik juga punya tiga karakter yang sama, jadi `.`
menang. Versi ini juga melewatkan pemeriksaan input, jadi ia percaya
saja bahwa `line` punya setidaknya tiga karakter. Input yang lebih
pendek memberi jawaban yang salah:

Input:

```text
X
```

Output:

    Three characters (X, O or .): X
    nobody

Untuk `X`, `line[1]` adalah posisi tepat setelah karakter terakhir.
`std::string` mengizinkan membaca satu posisi itu, dan isinya karakter
dengan nomor 0. Itu bukan `X`, jadi `&&` berhenti di situ dan `line[2]`
tidak pernah dibaca. `line[2]` berada melewati akhir teks, dan C++ tidak
mendefinisikan apa yang terjadi kalau begitu. Short-circuit evaluation
menghindarinya di sini karena kebetulan, bukan karena program memeriksa
ukurannya.

**Kesalahan umum.**

- Memeriksa `.` sebelum pemenang tidak masalah di sini, karena baris
  yang menang tidak mengandung `.`. Tetapi memeriksa
  `line[0] == line[1] && line[1] == line[2]` tanpa mengecualikan `...`
  membuat `.` menjadi pemenang.
- `line[0] == line[1] == line[2]`. Seperti `0 <= x <= 10`, ini
  membandingkan hasil `bool` dari `==` pertama dengan karakter ketiga.
