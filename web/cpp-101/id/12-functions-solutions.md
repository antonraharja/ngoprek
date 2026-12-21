# 12. Fungsi — Solusi PR

File solusinya ada di `exercises/12/homework/solutions/`.

## Soal 1 — Fungsi kecil

**Cara memikirkannya.** Tentukan dulu tipenya. Apa yang masuk, dan apa
yang keluar?

```cpp
bool is_even(int number) {
    return number % 2 == 0;
}

double celsius_to_fahrenheit(double celsius) {
    return celsius * 9 / 5 + 32;
}
```

**Kesalahan umum.**

- `if (number % 2 == 0) { return true; } else { return false; }`. Ini
  benar tetapi panjang. Perbandingannya sendiri sudah berupa `bool`.
- Mencetak di dalam fungsi. Akibatnya hasilnya tidak bisa dipakai di
  dalam `if`.

## Soal 2 — Hilangkan pengulangannya

**Cara memikirkannya.** Cari apa yang sama, yaitu kotaknya, dan apa yang
berbeda, yaitu labelnya. Yang sama masuk ke isi fungsi. Yang berbeda
menjadi parameter.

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
sampai sepuluh karakter.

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

`std::size_t` adalah tipe yang dikembalikan `size()`: bilangan bulat
yang tidak pernah negatif. Memakainya untuk `i` menghindari warning
tentang membandingkan tipe angka yang berbeda.

**Kesalahan umum.**

- `return true` di dalam loop setelah pasangan sama yang pertama.
  Akibatnya `lexal` lolos, karena huruf pertama dan terakhirnya sama.
  Kembalikan lebih awal hanya untuk jawaban yang sudah pasti.
- `text[text.size() - i]`. Untuk `i` = 0, itu satu posisi melewati
  akhir.

## Tantangan — Menara Hanoi

**Cara memikirkannya.** Anggap kamu sudah bisa memindahkan menara
setinggi dua. Maka tiga menjadi mudah: pindahkan dua cakram teratas ke
tiang cadangan, pindahkan cakram terbesar, lalu pindahkan dua cakram
tadi ke atasnya. Menara setinggi nol tidak butuh langkah apa pun, dan
itulah kasus yang menghentikannya.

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

Setiap tambahan cakram menggandakan jumlah langkah dan menambah satu: 1,
3, 7, 15.

**Kesalahan umum.**

- Lupa kasus penghentinya. Fungsinya lalu memanggil dirinya sendiri
  sampai memori untuk panggilan habis, dan program crash dengan
  `Segmentation fault`.
