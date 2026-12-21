# 09. Keputusan — Solusi PR

File solusinya ada di `exercises/09/homework/solutions/`.

## Soal 1 — Nilai huruf

**Cara memikirkannya.** Tangani skor yang tidak valid lebih dulu. Lalu
mulai dari nilai tertinggi ke bawah. Setiap langkah hanya butuh satu
perbandingan, karena skor yang lebih tinggi sudah tersaring.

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

**Kesalahan umum.**

- Memulai dengan `score >= 70`. Akibatnya 95 menjadi C, karena kondisi
  benar yang pertama menang.
- Beberapa `if` terpisah tanpa `else`. Akibatnya 95 mencetak A, B, dan
  C.
- `>` alih-alih `>=`. Uji batas-batasnya: 70, 80, dan 90.

## Soal 2 — Tahun kabisat

**Cara memikirkannya.** Tulis aturannya sebagai satu kalimat: habis
dibagi 400, atau habis dibagi 4 tetapi tidak habis dibagi 100. "Habis
dibagi" berarti sisa baginya 0.

```cpp
bool leap = year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
```

| Tahun | `% 400 == 0` | `% 4 == 0` | `% 100 != 0` | Kabisat |
|---|---|---|---|---|
| 2023 | tidak | tidak | ya | tidak |
| 2024 | tidak | ya | ya | ya |
| 1900 | tidak | ya | tidak | tidak |
| 2000 | ya | ya | tidak | ya |

## Soal 3 — Kalkulator

**Cara memikirkannya.** Operasinya adalah satu `char` dari daftar yang
tetap, jadi cocok dengan `switch`. Pembagian punya kasus khusus di dalam
case-nya sendiri.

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

**Kesalahan umum.**

- `break` yang terlupa. `7 + 2` lalu mencetak 9 dan juga 5.
- `case "+"` dengan tanda kutip ganda, yang merupakan string dan tidak
  diperbolehkan.

## Tantangan — Baris tic-tac-toe

**Cara memikirkannya.** Periksa dulu apakah input-nya valid. Setelah
itu, kasus-kasus sisanya hanya perlu menangani data yang benar. Kalau
ketiganya sama, pemenangnya adalah `line[0]`.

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

**Kesalahan umum.**

- Memeriksa `.` sebelum pemenang tidak masalah di sini, karena baris
  yang menang tidak mengandung `.`. Tetapi memeriksa
  `line[0] == line[1] && line[1] == line[2]` tanpa mengecualikan `...`
  membuat `.` menjadi pemenang.
