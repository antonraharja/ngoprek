# 12. Fungsi — Solusi PR

File solusinya ada di `exercises/12/homework/solutions/`. File yang
namanya mengandung `wrong`, `print`, `long`, atau `no-stop` adalah
kesalahan-kesalahan yang dibahas di halaman ini, supaya kamu bisa
menjalankannya sendiri.

## Soal 1 — Fungsi kecil

**Cara memikirkannya.** Tentukan dulu tipenya. Apa yang masuk, dan apa
yang keluar? `is_even` menerima bilangan bulat dan menjawab ya atau
tidak, jadi fungsi itu menerima `int` dan mengembalikan `bool`.
`celsius_to_fahrenheit` menerima suhu yang mungkin punya angka di
belakang koma dan mengembalikan suhu juga, jadi fungsi itu menerima dan
mengembalikan `double`. Setelah baris pertamanya ditulis, isi
masing-masing cukup satu perhitungan.

```cpp
bool is_even(int number) {
    return number % 2 == 0;
}

double celsius_to_fahrenheit(double celsius) {
    return celsius * 9 / 5 + 32;
}
```

    true false
    32 212

`number % 2` adalah sisa bagi dengan 2: 0 untuk bilangan genap.
Perbandingan `number % 2 == 0` sudah bernilai `true` atau `false`, jadi
bisa langsung dikembalikan.

Untuk suhu, urutan operasinya penting. `celsius * 9 / 5` dihitung dari
kiri ke kanan: `celsius * 9` adalah `double`, dan `double` yang dibagi 5
tetap punya angka di belakang koma. Berikut versi yang di atas kertas
terlihat sama:

```cpp
double celsius_to_fahrenheit(double celsius) {
    return celsius * (9 / 5) + 32;
}
```

    32 132

0 °C benar karena kebetulan, tetapi 100 °C seharusnya 212 °F. Tanda
kurung membuat `9 / 5` dihitung lebih dulu, dan keduanya `int`, jadi
hasilnya `int` 1, seperti yang ditunjukkan Bab 6. Fungsinya lalu
menghitung `celsius * 1 + 32`. Tulis `9.0 / 5`, atau hilangkan tanda
kurungnya seperti pada solusi.

**Kesalahan umum.**

- `if (number % 2 == 0) { return true; } else { return false; }`. Ini
  benar tetapi panjang. Perbandingannya sendiri sudah berupa `bool`.
- Mencetak di dalam fungsi. Akibatnya hasilnya tidak bisa dipakai di
  dalam `if`:

  ```cpp
  void is_even(int number) {
      std::cout << (number % 2 == 0) << "\n";
  }

  int main() {
      if (is_even(4)) {
          std::cout << "4 is even\n";
      }
  ```

      exercises/12/homework/solutions/01-is-even-print.cpp: In function ‘int main()’:
      exercises/12/homework/solutions/01-is-even-print.cpp:15:16: error: could not convert ‘is_even(4)’ from ‘void’ to ‘bool’
         15 |     if (is_even(4)) {
            |         ~~~~~~~^~~
            |                |
            |                void

  Compiler membutuhkan `bool` untuk `if` dan menemukan `void`, panggilan
  yang tidak punya nilai.

- `number % 2 == 1` untuk bilangan ganjil. Untuk bilangan negatif, `%`
  memberi sisa bagi negatif, jadi `-3 % 2` adalah `-1`, bukan `1`.
  Menguji `== 0` menghindari masalah ini.

## Soal 2 — Hilangkan pengulangannya

**Cara memikirkannya.** Cari apa yang sama, yaitu kotaknya, dan apa yang
berbeda, yaitu labelnya. Yang sama masuk ke isi fungsi. Yang berbeda
menjadi parameter.

Letakkan ketiga tombol berdampingan dan bandingkan baris demi baris.
Baris pertama dan ketiga setiap tombol sama persis. Hanya baris tengah
yang berubah, dan di baris tengah hanya katanya. Jadi fungsinya butuh
tepat satu parameter, yaitu labelnya. Selebihnya tetap.

```cpp
void print_button(const std::string& label) {
    std::cout << "+----------+\n";
    std::cout << std::format("|{:^10}|\n", label);
    std::cout << "+----------+\n";
}

int main() {
    print_button("START");
    print_button("OPTIONS");
    print_button("QUIT");
```

    +----------+
    |  START   |
    +----------+
    +----------+
    | OPTIONS  |
    +----------+
    +----------+
    |   QUIT   |
    +----------+

`{:^10}` menaruh label di tengah, jadi ini bekerja untuk label apa pun
sampai sepuluh karakter. Di file aslinya, spasinya diketik dengan
tangan, dan jumlahnya sedikit berbeda untuk setiap label. Dengan
`std::format`, fungsinya yang menghitung spasi itu.

Label yang lebih panjang dari sepuluh karakter tidak dipotong:

```cpp
int main() {
    print_button("OK");
    print_button("HIGH SCORES");
```

    +----------+
    |    OK    |
    +----------+
    +----------+
    |HIGH SCORES|
    +----------+

Lebar di `{:^10}` adalah batas minimum, bukan maksimum. Kotaknya jadi
rusak. Untuk menanganinya, fungsi itu bisa mengukur label dengan
`label.size()` dan membuat kotaknya lebih lebar. Itu pengembangan yang
bagus: lebarnya lalu menjadi perhitungan di dalam fungsi, dan
pemanggilnya tetap hanya memberikan label.

**Kesalahan umum.**

- Satu parameter untuk setiap baris dari ketiga baris. Pemanggilnya
  lalu harus memberikan garis tepinya dua kali, dan tidak ada untungnya
  dibandingkan aslinya.
- `void print_button(std::string label)`. Ini bekerja, tetapi teksnya
  disalin di setiap panggilan. Bab 13 menjelaskan mengapa
  `const std::string&` adalah pilihan yang biasa.

## Soal 3 — Palindrom

**Cara memikirkannya.** Bandingkan karakter pertama dengan yang
terakhir, yang kedua dengan yang kedua dari belakang, dan seterusnya
sampai tengah. Satu perbedaan sudah cukup untuk memutuskan. Baru setelah
semua pasangan sama, jawabannya `true`.

```cpp
bool is_palindrome(const std::string& text) {
    for (std::size_t i = 0; i < text.size() / 2; ++i) {
        if (text[i] != text[text.size() - 1 - i]) {
            return false;
        }
    }
    return true;
}
```

    level: true
    noon: true
    lever: false
    a: true

Untuk `level`, yang punya 5 karakter, loop berjalan selama `i < 2`:

| `i` | `text[i]` | `text[size - 1 - i]` | Sama |
|---|---|---|---|
| 0 | `l` | `l` | ya |
| 1 | `e` | `e` | ya |

`v` di tengah tidak dibandingkan, karena ia pasangan bagi dirinya
sendiri. Loop selesai, dan fungsinya mengembalikan `true`. Untuk
`lever`, pasangan pada `i` = 1 adalah `e` dan `e`, tetapi pada `i` = 0
pasangannya `l` dan `r`, jadi fungsinya langsung mengembalikan `false`.

`std::size_t` adalah tipe yang dikembalikan `size()`: bilangan bulat
yang tidak pernah negatif. Memakainya untuk `i` menghindari warning
tentang membandingkan tipe angka yang berbeda.

Teks satu huruf memberi `size() / 2` = 0, jadi loop tidak berjalan dan
jawabannya `true`. Teks kosong juga begitu. Keduanya benar.

**Kesalahan umum.**

- `return true` di dalam loop setelah pasangan sama yang pertama.
  Akibatnya `lexal` lolos, karena huruf pertama dan terakhirnya sama:

  ```cpp
  bool is_palindrome(const std::string& text) {
      for (std::size_t i = 0; i < text.size() / 2; ++i) {
          if (text[i] != text[text.size() - 1 - i]) {
              return false;
          }
          return true;
      }
      return true;
  }
  ```

      level: true
      lexal: true

  Loop tidak pernah sampai ke `i` = 1, tempat `e` dan `a` berbeda.
  Kembalikan lebih awal hanya untuk jawaban yang sudah pasti. Satu
  pasangan yang tidak sama membuktikan "tidak". Satu pasangan yang sama
  tidak membuktikan apa-apa.

- `text[text.size() - i]`. Untuk `i` = 0, itu satu posisi melewati
  akhir.
- Membuat salinan terbalik lalu membandingkannya dengan `==`. Itu
  bekerja dan pendek, tetapi membuat string kedua. Loop membandingkan
  di tempat dan berhenti di perbedaan pertama.

## Tantangan — Menara Hanoi

**Cara memikirkannya.** Anggap kamu sudah bisa memindahkan menara
setinggi dua. Maka tiga menjadi mudah: pindahkan dua cakram teratas ke
tiang cadangan, pindahkan cakram terbesar, lalu pindahkan dua cakram
tadi ke atasnya. Menara setinggi nol tidak butuh langkah apa pun, dan
itulah kasus yang menghentikannya.

Fungsinya perlu tahu berapa cakram yang dipindahkan dan tiang mana
memegang peran apa: tempat cakram berada, tempat tujuannya, dan tiang
yang kosong. Di setiap panggilan rekursif, perannya berganti. Untuk
menyingkirkan cakram-cakram atas, tiang cadangan menjadi tujuan, dan
tiang tujuan menjadi cadangan.

```cpp
void hanoi(int disks, char from, char to, char spare) {
    if (disks == 0) {
        return;
    }
    hanoi(disks - 1, from, spare, to);
    std::cout << from << " -> " << to << "\n";
    hanoi(disks - 1, spare, to, from);
}
```

    A -> C
    A -> B
    C -> B
    A -> C
    B -> A
    B -> C
    A -> C

Jejak untuk dua cakram, dari A ke C dengan B kosong, menunjukkan
bagaimana perannya berganti:

| Panggilan | Pertama | Mencetak | Lalu |
|---|---|---|---|
| `hanoi(2, A, C, B)` | `hanoi(1, A, B, C)` | `A -> C` | `hanoi(1, B, C, A)` |
| `hanoi(1, A, B, C)` | `hanoi(0, ...)`, tidak ada | `A -> B` | `hanoi(0, ...)`, tidak ada |
| `hanoi(1, B, C, A)` | `hanoi(0, ...)`, tidak ada | `B -> C` | `hanoi(0, ...)`, tidak ada |

Langkah-langkahnya keluar dengan urutan `A -> B`, `A -> C`, `B -> C`:
cakram kecil ke B, cakram besar ke C, lalu cakram kecil ke atasnya. Ini
juga tiga langkah pertama dari solusi tiga cakram, dengan B dan C
bertukar.

Setiap tambahan cakram menggandakan jumlah langkah dan menambah satu: 1,
3, 7, 15. Perubahan kecil membuat fungsinya menghitung langkah alih-alih
mencetaknya:

```cpp
long long hanoi_moves(int disks) {
    if (disks == 0) {
        return 0;
    }
    return hanoi_moves(disks - 1) + 1 + hanoi_moves(disks - 1);
}
```

    disks: 1, moves: 1
    disks: 2, moves: 3
    disks: 3, moves: 7
    disks: 4, moves: 15
    disks: 5, moves: 31

Jumlah langkah untuk `n` cakram adalah 2 pangkat `n`, dikurangi satu.
Sebuah `int` hanya bisa menampung jumlah itu sampai 31 cakram, jadi
fungsinya mengembalikan `long long`, yang bisa menampungnya sampai 63
cakram. Untuk 64 cakram, jumlahnya lebih dari 18 miliar miliar, terlalu
besar bahkan untuk `long long`; jumlah itu butuh `unsigned long long`.
Menghitung langkah sebanyak itu dengan cara ini juga tidak akan pernah
selesai, karena fungsinya memanggil dirinya sendiri kira-kira dua kali
untuk setiap langkah.

**Kesalahan umum.**

- Lupa kasus penghentinya. g++ menyadari bahwa fungsinya tidak akan
  pernah bisa berhenti:

      exercises/12/homework/solutions/04-hanoi-no-stop.cpp: In function ‘void hanoi(int, char, char, char)’:
      exercises/12/homework/solutions/04-hanoi-no-stop.cpp:10:6: warning: infinite recursion detected [-Winfinite-recursion]
         10 | void hanoi(int disks, char from, char to, char spare) {
            |      ^~~~~
      exercises/12/homework/solutions/04-hanoi-no-stop.cpp:11:10: note: recursive call
         11 |     hanoi(disks - 1, from, spare, to);
            |     ~~~~~^~~~~~~~~~~~~~~~~~~~~~~~~~~~

  ```bash
  ./hanoi-no-stop
  ```

  Output:

      Segmentation fault (core dumped)

  Fungsinya memanggil dirinya sendiri sampai memori untuk panggilan habis,
  dan program crash dengan `Segmentation fault`. Tidak ada yang dicetak,
  karena `std::cout` pertama datang sesudah panggilan rekursif pertama,
  yang tidak pernah kembali.

- Menukar peran tiang dengan urutan yang salah. Programnya lalu tetap
  mencetak langkah, tetapi langkah-langkah itu menaruh cakram besar di
  atas cakram kecil. Periksa output untuk dua cakram dengan tangan
  sebelum memercayainya untuk tiga.
