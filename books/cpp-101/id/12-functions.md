# 12. Fungsi

**Fungsi** adalah blok kode yang punya nama. Kamu sudah memanggil
banyak fungsi: `std::sqrt`, `text.find`, `std::format`. Sekarang kamu
menulis fungsimu sendiri.

## Mendefinisikan dan memanggil

```cpp
#include <format>
#include <iostream>
#include <string>

double area(double width, double height) {
    return width * height;
}

std::string greeting(const std::string& name) {
    return "Hello, " + name;
}

void print_line(int length) {
    for (int i = 0; i < length; ++i) {
        std::cout << "-";
    }
    std::cout << "\n";
}

int main() {
    std::cout << greeting("Keiko") << "\n";
    print_line(12);
    double room = area(4.5, 3);
    std::cout << std::format("The room is {} square metres\n", room);
    return 0;
}
```

    Hello, Keiko
    ------------
    The room is 13.5 square metres

Sebuah definisi punya empat bagian:

```cpp
double area(double width, double height) {
    return width * height;
}
```

1. **Tipe kembalian** (return type): apa yang dikembalikan. `void`
   berarti tidak ada.
2. Namanya.
3. **Parameter**: variabel yang menerima nilai dari pemanggil.
4. Isinya. `return` mengakhiri fungsi dan menyerahkan kembali sebuah
   nilai.

Panggilan `area(4.5, 3)` menaruh 4.5 di `width` dan 3 di `height`,
menjalankan isinya, lalu panggilan itu mewakili hasilnya, 13.5.

`greeting` menerima `const std::string&`. Untuk sekarang, baca sebagai
"string yang hanya dilihat". Bab berikutnya menjelaskan `const` dan `&`
itu.

## Mengapa memakai fungsi

- **Tidak ada pengulangan.** Tulis kodenya sekali dan panggil
  berkali-kali. Bug pun cukup diperbaiki di satu tempat.
- **Nama.** `print_line(12)` mengatakan apa yang terjadi. Loop di
  dalamnya tidak perlu dibaca.
- **Potongan kecil.** Fungsi sepuluh baris bisa dipahami dan diuji
  sendiri.

Fungsi yang baik melakukan satu hal, dan namanya mengatakan hal apa itu.
Kalau kamu butuh kata "dan" untuk menjelaskannya, mungkin itu sebenarnya
dua fungsi.

## Mengembalikan dan mencetak itu berbeda

`area` tidak mencetak apa-apa. Fungsi itu mengembalikan angka, dan
pemanggilnya yang memutuskan apakah angka itu dicetak, disimpan, atau
dipakai menghitung. Pisahkan perhitungan dari pencetakan. Fungsi yang
hanya mengembalikan nilai bisa dipakai di mana saja, dan Bab 29 akan
menguji fungsi seperti itu secara otomatis.

Sebuah fungsi boleh punya beberapa `return`. Yang pertama kali dicapai
mengakhiri fungsinya. Kalau fungsi yang seharusnya mengembalikan nilai
bisa sampai ke akhir tanpa `return`, compiler memberimu warning. Jangan
abaikan warning itu.

## Urutan di dalam file

Compiler membaca dari atas ke bawah, jadi sebuah fungsi harus sudah
dikenal sebelum dipakai. Definisikan di atas `main`, seperti di sini,
atau **deklarasikan** di sana dan definisikan belakangan:

```cpp
double area(double width, double height);  // declaration, ends with ;

int main() { /* may call area */ }

double area(double width, double height) { return width * height; }
```

Deklarasi menjadi penting ketika sebuah program punya beberapa file, di
Bab 20.

## Scope

Sebuah variabel ada sejak definisinya sampai kurung kurawal penutup
bloknya. Inilah **scope**-nya. Parameter dan variabel milik satu fungsi
tidak terlihat oleh fungsi lain, jadi dua fungsi bisa sama-sama memakai
variabel bernama `i`. Masukkan nilai lewat parameter dan keluarkan
dengan `return`.

Variabel juga bisa didefinisikan di luar semua fungsi. **Variabel
global** seperti itu bisa diubah dari mana saja, sehingga bug sulit
dicari. Pakai hanya *konstanta* global.

## Satu yang berguna

Pemeriksaan input dari Bab 10 cocok dijadikan fungsi:

```cpp
int read_number(const std::string& prompt, int lowest, int highest) {
    while (true) {
        std::cout << prompt;
        int value = 0;
        if (std::cin >> value && value >= lowest && value <= highest) {
            return value;
        }
        if (std::cin.eof()) {
            std::cout << "\nNo more input.\n";
            std::exit(1);
        }
        std::cout << "Please type a number from " << lowest << " to " << highest << ".\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}
```

```cpp
int day = read_number("Day: ", 1, 31);
int month = read_number("Month: ", 1, 12);
```

    Day: 45
    Please type a number from 1 to 31.
    Day: 17
    Month: 8
    17/8

`return value;` keluar dari loop dan fungsinya sekaligus. `std::exit(1)`
dari `<cstdlib>` mengakhiri seluruh program, bukan hanya fungsinya.

## Overload dan argumen default

```cpp
int larger(int a, int b) {
    return a > b ? a : b;
}

std::string larger(const std::string& a, const std::string& b) {
    return a.size() > b.size() ? a : b;
}

void cheer(const std::string& name, int times = 2) {
```

Beberapa fungsi boleh punya nama yang sama kalau parameternya berbeda.
Ini disebut **overload**, dan compiler memilih yang cocok dengan
nilainya. Pada `void cheer(const std::string& name, int times = 2)`,
parameter terakhir punya **argumen default** (default argument), jadi
`cheer("Arif")` bersorak dua kali.

    9
    banana
    Go Arif! Go Arif!
    Go Keiko! Go Keiko! Go Keiko!

## Fungsi yang memanggil dirinya sendiri

Sebuah fungsi boleh memanggil dirinya sendiri. Ini disebut **rekursi**
(recursion). Fungsi seperti ini butuh kasus yang menghentikannya:

```cpp
int factorial(int n) {
    if (n <= 1) {
        return 1;
    }
    return n * factorial(n - 1);
}
```

`factorial(4)` adalah `4 * factorial(3)`, yang sama dengan
`4 * 3 * factorial(2)`, dan seterusnya sampai 1. Loop sering lebih
sederhana. Rekursi cocok untuk masalah yang berisi salinan lebih kecil
dari dirinya sendiri, misalnya folder di dalam folder.

::: try-this
Tambahkan fungsi `perimeter(width, height)` ke
`exercises/12/01-functions.cpp` dan cetak hasilnya untuk ruangan yang
sama.
:::

## PR

::: homework
### Soal 1 — Fungsi kecil

Buka `exercises/12/homework/01-is-even.cpp`. Tulis `is_even`, yang
mengembalikan `bool`, dan `celsius_to_fahrenheit`. Panggil masing-masing
dengan dua nilai.

### Soal 2 — Hilangkan pengulangannya

Buka `exercises/12/homework/02-repeat.cpp`. Program ini mencetak tiga
tombol dengan sembilan pernyataan. Tulis fungsi `print_button(label)`
dan panggil tiga kali. Output-nya harus tetap hampir sama, dengan setiap
label di tengah.

### Soal 3 — Palindrom

Buka `exercises/12/homework/03-palindrome.cpp`. Tulis `is_palindrome`,
yang mengembalikan `true` kalau sebuah teks terbaca sama dari kedua
arah.

### Tantangan — Menara Hanoi

Buka `exercises/12/homework/04-hanoi.cpp`. Tiga cakram berada di tiang
A, dengan yang terbesar paling bawah. Pindahkan ke tiang C. Kamu boleh
memindahkan satu cakram setiap kali, dan tidak boleh menaruh cakram yang
lebih besar di atas yang lebih kecil. Cetak langkah-langkahnya, misalnya
`A -> C`. Pakai rekursi: untuk memindahkan menara setinggi 3, pindahkan
dulu 2 cakram teratas supaya tidak menghalangi.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](12-functions-solutions.html).
