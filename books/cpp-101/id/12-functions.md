# 12. Fungsi

**Fungsi** adalah blok kode yang punya nama. Kamu sudah memanggil
banyak fungsi: `std::sqrt`, `text.find`, `std::format`. Sekarang kamu
menulis fungsimu sendiri.

Sampai sekarang, setiap program berupa satu `main` yang panjang. Itu
masih bisa untuk dua puluh baris. Pada dua ratus baris, tidak lagi:
langkah yang sama muncul tiga kali, satu perubahan harus dibuat di tiga
tempat, dan tidak ada yang bisa melihat apa yang dikerjakan program
tanpa membaca semuanya. Fungsi menyelesaikan masalah ini. Kamu memberi
nama pada sebuah pekerjaan, menulisnya sekali, lalu memakai nama itu di
mana pun pekerjaan itu dibutuhkan.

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

Nilai di dalam panggilan disebut **argumen**. Variabel di dalam definisi
disebut **parameter**. Pada `area(4.5, 3)`, argumennya `4.5` dan `3`,
dan parameternya `width` dan `height`. Keduanya dipasangkan menurut
posisi, bukan menurut nama: argumen pertama masuk ke parameter pertama.
`3` adalah `int`, dan nilai itu diubah menjadi `double` saat masuk,
karena `height` bertipe `double`.

`greeting` menerima `const std::string&`. Untuk sekarang, baca sebagai
"string yang hanya dilihat". Bab berikutnya menjelaskan `const` dan `&`
itu.

`print_line` mengembalikan `void`. Fungsi itu mengerjakan sesuatu, yaitu
mencetak satu baris, dan tidak punya hasil untuk diserahkan kembali.
Fungsi `void` boleh memakai `return;` tanpa nilai untuk berhenti lebih
awal, atau cukup berjalan sampai kurung kurawal penutupnya.

## Apa yang terjadi saat pemanggilan

Ketika program sampai pada sebuah panggilan, program berhenti di tempat
itu, melompat ke dalam fungsi, menjalankan isinya, lalu kembali tepat ke
tempat yang tadi ditinggalkan. Program ini mencetak satu baris di setiap
langkah:

```cpp
int doubled(int number) {
    std::cout << "  doubled starts with " << number << "\n";
    int result = number * 2;
    std::cout << "  doubled returns " << result << "\n";
    return result;
}

int main() {
    std::cout << "main starts\n";
    int a = doubled(5);
    std::cout << "main got " << a << "\n";
    int b = doubled(a) + 1;
    std::cout << "main got " << b << "\n";
    std::cout << "main ends\n";
```

    main starts
      doubled starts with 5
      doubled returns 10
    main got 10
      doubled starts with 10
      doubled returns 20
    main got 21
    main ends

Ikuti panggilan kedua, `doubled(a) + 1`. Nilai `a`, yaitu 10, disalin ke
`number`. Isi fungsinya berjalan dan mengembalikan 20. Kembali di
`main`, panggilan itu diganti dengan 20, dan `20 + 1` menghasilkan 21.

Setiap panggilan mendapat variabel yang baru. `number` dan `result`
dibuat ketika `doubled` mulai dan dihancurkan ketika fungsi itu kembali.
Panggilan kedua tidak melihat apa yang ditinggalkan panggilan pertama.
Komputer menyimpan variabel milik setiap panggilan yang sedang berjalan
di satu bagian memori yang disebut **stack**. Sebuah panggilan
menambahkan satu blok untuk variabelnya di atas. Kembalinya fungsi
membuang blok itu. Karena itulah sebuah fungsi bisa dipanggil dari banyak
tempat: fungsi itu selalu tahu ke mana harus kembali, dan selalu mulai
dari keadaan bersih.

::: try-this
Di `exercises/12/04-call-order.cpp`, ubah panggilan kedua menjadi
`doubled(doubled(a))`. Tebak urutan baris-barisnya sebelum kamu
menjalankannya. Panggilan di dalam harus selesai sebelum panggilan di
luar bisa mulai, karena panggilan di luar membutuhkan hasilnya.
:::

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

Nama fungsi biasanya berupa kata kerja atau pertanyaan: `print_line`,
`read_number`, `is_even`, `count_vowels`. Fungsi yang mengembalikan
`bool` enak dibaca kalau namanya diawali `is_` atau `has_`, karena
panggilannya lalu terbaca seperti kalimat: `if (is_even(n))`.

## Mengembalikan dan mencetak itu berbeda

`area` tidak mencetak apa-apa. Fungsi itu mengembalikan angka, dan
pemanggilnya yang memutuskan apakah angka itu dicetak, disimpan, atau
dipakai menghitung. Pisahkan perhitungan dari pencetakan. Fungsi yang
hanya mengembalikan nilai bisa dipakai di mana saja, dan Bab 29 akan
menguji fungsi seperti itu secara otomatis.

Inilah yang terjadi kalau sebuah fungsi mencetak jawabannya alih-alih
mengembalikannya, lalu pemanggilnya mencoba menghitung dengan jawaban
itu:

```cpp
#include <iostream>

void print_area(double width, double height) {
    std::cout << width * height << "\n";
}

int main() {
    double total = print_area(4.5, 3) + print_area(2, 2);
    std::cout << total << "\n";
    return 0;
}
```

    exercises/12/05-print-or-return.cpp: In function ‘int main()’:
    exercises/12/05-print-or-return.cpp:14:39: error: invalid operands of types ‘void’ and ‘void’ to binary ‘operator+’
       14 |     double total = print_area(4.5, 3) + print_area(2, 2);
          |                    ~~~~~~~~~~~~~~~~~~ ^ ~~~~~~~~~~~~~~~~
          |                              |                    |
          |                              void                 void

`print_area` mengembalikan `void`, jadi panggilannya tidak punya nilai.
Tidak ada yang bisa dijumlahkan. Compiler menggarisbawahi setiap
panggilan dan menulis `void` di bawahnya: kedua sisi `+` adalah "tidak
ada". Perbaikannya: buat fungsi itu mengembalikan `double`, dan cetak
di `main`.

Sebuah fungsi boleh punya beberapa `return`. Yang pertama kali dicapai
mengakhiri fungsinya:

```cpp
char letter_grade(int score) {
    if (score >= 90) {
        return 'A';
    }
    if (score >= 80) {
        return 'B';
    }
    if (score >= 70) {
        return 'C';
    }
    return 'D';
}

int main() {
    for (int score : {95, 80, 79, 12}) {
        std::cout << score << " -> " << letter_grade(score) << "\n";
    }
    return 0;
}
```

    95 -> A
    80 -> B
    79 -> C
    12 -> D

`for (int score : {95, 80, 79, 12})` menjalankan loop sekali untuk
setiap nilai di dalam kurung kurawal, seperti range-based `for` untuk
huruf-huruf sebuah string.

Untuk 80, tes pertama gagal dan tes kedua berhasil, jadi fungsinya
mengembalikan `'B'` dan baris-baris sisanya tidak pernah dijalankan.
Tidak perlu `else`: setelah `return`, tidak ada lagi "selain itu" yang
perlu dijaga. Baris terakhir menangani setiap nilai yang tidak lolos
satu tes pun.

Kalau fungsi yang seharusnya mengembalikan nilai bisa sampai ke akhir
tanpa `return`, compiler memberimu warning. Jangan abaikan warning itu.
Di sini nol terlupakan. Dari `exercises/12/06-missing-return.cpp`:

```cpp
int sign(int number) {
    if (number > 0) {
        return 1;
    }
    if (number < 0) {
        return -1;
    }
}

int main() {
    std::cout << sign(5) << " " << sign(-3) << " " << sign(0) << "\n";
    return 0;
}
```

    exercises/12/06-missing-return.cpp: In function ‘int sign(int)’:
    exercises/12/06-missing-return.cpp:16:1: warning: control reaches end of non-void function [-Wreturn-type]
       16 | }
          | ^

"Control reaches end of non-void function" artinya: program bisa
berjalan melewati kurung kurawal penutup sebuah fungsi yang menjanjikan
`int`. Apa yang terjadi sesudahnya adalah undefined behaviour. Dengan
g++ 15, program berhenti di titik itu:

```bash
./missing-return
```

Output:

    Illegal instruction (core dumped)

Bahkan `1 -1` tidak muncul, padahal `sign(5)` dan `sign(-3)` berjalan
dengan benar. Output-nya masih menunggu di buffer ketika programnya
mati. Compiler lain, atau compiler yang sama dengan opsi lain, mungkin
malah mencetak angka acak. Keduanya tidak kamu inginkan, jadi
perlakukan warning ini sebagai error. g++ bisa melakukannya untukmu:
dengan `-Werror`, setiap warning menjadi error, dan tidak ada program
yang dibuat.

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -Werror -o missing-return exercises/12/06-missing-return.cpp
```

Output:

    exercises/12/06-missing-return.cpp: In function ‘int sign(int)’:
    exercises/12/06-missing-return.cpp:16:1: error: control reaches end of non-void function [-Werror=return-type]
       16 | }
          | ^
    cc1plus: all warnings being treated as errors

## Urutan di dalam file

Compiler membaca dari atas ke bawah, jadi sebuah fungsi harus sudah
dikenal sebelum dipakai. Di sini `main` memanggil `cube`, yang
didefinisikan di bawahnya:

    exercises/12/07-not-declared.cpp: In function ‘int main()’:
    exercises/12/07-not-declared.cpp:10:18: error: ‘cube’ was not declared in this scope
       10 |     std::cout << cube(3) << "\n";
          |                  ^~~~

Ketika compiler sampai pada panggilan di `main`, ia belum melihat
`cube`. Compiler tidak melihat ke depan. Definisikan fungsinya di atas
`main`, seperti pada contoh-contoh lain, atau **deklarasikan** di sana
dan definisikan belakangan:

```cpp
double area(double width, double height);  // declaration, ends with ;

int main() { /* may call area */ }

double area(double width, double height) { return width * height; }
```

Deklarasi adalah baris pertama fungsi dengan `;` sebagai pengganti
isinya. Deklarasi memberi tahu compiler nama, tipe parameter, dan tipe
kembalian, dan hanya itu yang dibutuhkan untuk memeriksa sebuah
panggilan. Isinya boleh datang di mana saja sesudahnya. Deklarasi
menjadi penting ketika sebuah program punya beberapa file, di Bab 20.

Karena compiler sudah tahu tipe parameternya sebelum panggilan, ia
memeriksa setiap panggilan. Memanggil `area` dengan satu argumen,
bukan dua, langsung ketahuan:

    exercises/12/08-wrong-arguments.cpp: In function ‘int main()’:
    exercises/12/08-wrong-arguments.cpp:14:22: error: too few arguments to function ‘double area(double, double)’
       14 |     std::cout << area(4.5) << "\n";
          |                  ~~~~^~~~~
    exercises/12/08-wrong-arguments.cpp:9:8: note: declared here
        9 | double area(double width, double height) {
          |        ^~~~

Baris `note: declared here` menunjuk ke definisinya, jadi kamu bisa
melihat apa yang diharapkan fungsi itu: `double area(double, double)`.

## Scope

Sebuah variabel ada sejak definisinya sampai kurung kurawal penutup
bloknya. Inilah **scope**-nya. Parameter dan variabel milik satu fungsi
tidak terlihat oleh fungsi lain, jadi dua fungsi bisa sama-sama memakai
variabel bernama `i`. Masukkan nilai lewat parameter dan keluarkan
dengan `return`.

```cpp
constexpr int max_health = 100;

int heal(int health) {
    int amount = 30;
    health += amount;
    if (health > max_health) {
        health = max_health;
    }
    return health;
}

int main() {
    int health = 80;
    int amount = 5;
    int healed = heal(health);
    std::cout << "health " << health << ", healed " << healed << ", amount " << amount << "\n";
    for (int i = 0; i < 2; ++i) {
        int step = i * 10;
        std::cout << "step " << step << "\n";
    }
    // step and i do not exist here any more.
```

    health 80, healed 100, amount 5
    step 0
    step 10

Ada dua variabel bernama `health` dan dua bernama `amount`. Yang ada di
`heal` dan yang ada di `main` hanya sama namanya. `heal` mengubah
`health` miliknya sendiri, dan yang di `main` tetap berisi 80
sesudahnya. Satu-satunya jalan bagi angka 100 untuk sampai ke `main`
adalah lewat `return`. `amount` di `main` tetap 5, karena `heal`
mengisi `amount` miliknya sendiri dengan 30.

Aturan yang sama berlaku untuk blok yang lebih kecil. `step` dibuat
baru di setiap putaran loop `for` dan hilang di kurung kurawal penutup
loop itu. `i` milik loop hanya ada di dalam loop. Memakai salah satunya
sesudah loop adalah compile error, `was not declared in this scope`,
pesan yang sama seperti untuk `cube` di atas.

Variabel juga bisa didefinisikan di luar semua fungsi. **Variabel
global** seperti itu bisa diubah dari mana saja, sehingga bug sulit
dicari. Kalau sebuah variabel global punya nilai yang salah, fungsi
mana pun di program itu bisa jadi pelaku yang menulisnya. Pakai hanya
*konstanta* global, seperti `max_health` di sini. Konstanta tidak bisa
ditulis, jadi tidak ada yang perlu dicari.

## Fungsi yang berguna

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
std::cout << day << "/" << month << "\n";
```

Input:

```text
45
17
8
```

Output:

    Day: 45
    Please type a number from 1 to 31.
    Day: 17
    Month: 8
    17/8

`return value;` keluar dari loop dan fungsinya sekaligus. `std::exit(1)`
dari `<cstdlib>` mengakhiri seluruh program, bukan hanya fungsinya.

Bandingkan `main` dengan bentuknya kalau tanpa fungsi: dua salinan loop
lima belas baris, satu dengan 31 dan satu dengan 12. Dengan fungsi,
setiap pertanyaan cukup satu baris, dan batas-batasnya terlihat di
panggilannya. Kalau nanti kamu ingin pesan error yang lebih baik, kamu
mengubahnya di satu tempat, dan kedua pertanyaan ikut mendapatkannya.

Parameter membuat fungsi menjadi umum. `prompt`, `lowest`, dan
`highest` adalah bagian yang berbeda di antara kedua pertanyaan.
Menemukan bagian-bagian itu adalah sebagian besar pekerjaan menulis
fungsi: lihat dua potong kode yang mirip, lalu jadikan setiap
perbedaannya parameter.

## Overload dan argumen default

```cpp
int larger(int a, int b) {
    return a > b ? a : b;
}

std::string larger(const std::string& a, const std::string& b) {
    return a.size() > b.size() ? a : b;
}

void cheer(const std::string& name, int times = 2) {
    for (int i = 0; i < times; ++i) {
        std::cout << "Go " << name << "! ";
    }
    std::cout << "\n";
}

int main() {
    std::cout << larger(4, 9) << "\n";
    std::cout << larger("pear", "banana") << "\n";
    cheer("Arif");
    cheer("Keiko", 3);
    return 0;
}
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

Compiler memutuskan `larger` mana yang dipanggil dengan melihat tipe
argumennya: dua `int` ke yang pertama, dua potong teks ke yang kedua.
Tipe kembalian tidak berperan dalam pilihan ini. Dua fungsi yang hanya
berbeda tipe kembaliannya adalah error.

Overload hanya membantu kalau fungsi-fungsinya mengerjakan jenis
pekerjaan yang sama. Di sini keduanya mengembalikan yang "lebih besar"
dari dua hal, dalam arti yang cocok untuk tipenya. Fungsi dengan nama
yang sama tetapi mengerjakan hal lain hanya akan membingungkan
pembacanya.

Argumen mengisi parameter dari kiri ke kanan: argumen pertama masuk ke
parameter pertama, argumen kedua ke parameter kedua. Kalau panggilan
punya lebih sedikit argumen daripada parameter fungsinya, parameter di
akhir yang tidak mendapat apa-apa memakai default-nya. Pada
`cheer("Arif")`, `"Arif"` mengisi `name`, dan `times` memakai 2.

Argumen default harus berada paling akhir. `cheer(int times = 2, const
std::string& name)` tidak diperbolehkan, karena pada panggilan
`cheer("Arif")` compiler tidak bisa tahu teks itu untuk parameter yang
mana. Begitu satu parameter punya default, semua parameter sesudahnya
juga harus punya.

Compiler mengubah tipe argumen kalau bisa, dan melakukannya tanpa
bertanya. Ini bisa mengejutkan:

```cpp
int main() {
    std::cout << larger(4, 9) << "\n";
    std::cout << larger(4, 9.7) << "\n";
    return 0;
}
```

    9
    9

`9.7` adalah `double`, dan tidak ada `larger` untuk `double`. Compiler
mengubahnya menjadi `int` 9, dan angka di belakang koma hilang. Opsi
warning yang biasa tidak mengatakan apa-apa. `-Wconversion`
mengatakannya:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -Wconversion -o overload-surprise exercises/12/11-overload-surprise.cpp
```

Output:

    exercises/12/11-overload-surprise.cpp: In function ‘int main()’:
    exercises/12/11-overload-surprise.cpp:15:28: warning: conversion from ‘double’ to ‘int’ changes value from ‘9.6999999999999993e+0’ to ‘9’ [-Wfloat-conversion]
       15 |     std::cout << larger(4, 9.7) << "\n";
          |                            ^~~

Perbaikannya: berikan nilai dengan tipe yang benar, atau tambahkan
overload untuk `double`.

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

Versi di bawah ini mencetak satu baris ketika sebuah panggilan mulai dan
ketika panggilan itu kembali. Parameter kedua, `depth`, hanya ada untuk
menjorokkan setiap tingkat:

```cpp
int factorial(int n, int depth) {
    std::string indent(depth * 2, ' ');
    std::cout << indent << "factorial(" << n << ")\n";
    if (n <= 1) {
        std::cout << indent << "returns 1\n";
        return 1;
    }
    int result = n * factorial(n - 1, depth + 1);
    std::cout << indent << "returns " << result << "\n";
    return result;
}

int main() {
    int result = factorial(4, 0);
    std::cout << "4! = " << result << "\n";
    return 0;
}
```

    factorial(4)
      factorial(3)
        factorial(2)
          factorial(1)
          returns 1
        returns 2
      returns 6
    returns 24
    4! = 24

Setiap panggilan menunggu panggilan di bawahnya. Empat panggilan
`factorial` berjalan pada saat yang sama, masing-masing dengan `n`
miliknya sendiri di stack. Baru ketika `factorial(1)` kembali, yang
lain bisa selesai, dari bawah ke atas:

| Panggilan | Menunggu | Lalu menghitung | Mengembalikan |
|---|---|---|---|
| `factorial(4)` | `factorial(3)` | `4 * 6` | 24 |
| `factorial(3)` | `factorial(2)` | `3 * 2` | 6 |
| `factorial(2)` | `factorial(1)` | `2 * 1` | 2 |
| `factorial(1)` | tidak ada | kasus berhenti | 1 |

Baca tabelnya dari baris paling bawah ke atas untuk melihat urutan
kembalinya panggilan-panggilan itu.

Untuk menulis fungsi rekursif, jawab dua pertanyaan. Apa kasus
terkecil, yang bisa kamu jawab langsung? Dan bagaimana kasus besar
menjadi kasus yang sedikit lebih kecil? Untuk jumlah digit sebuah
bilangan, kasus terkecilnya adalah bilangan di bawah 10, yang jumlah
digitnya adalah dirinya sendiri. Bilangan yang lebih besar adalah digit
terakhirnya ditambah jumlah digit sisanya:

```cpp
int sum_digits_loop(int number) {
    int sum = 0;
    while (number > 0) {
        sum += number % 10;
        number /= 10;
    }
    return sum;
}

int sum_digits(int number) {
    if (number < 10) {
        return number;
    }
    return number % 10 + sum_digits(number / 10);
}

int main() {
    std::cout << sum_digits_loop(4096) << " " << sum_digits(4096) << "\n";
    return 0;
}
```

    19 19

Kedua versi menghasilkan 19 untuk 4096. Versi loop adalah yang biasanya
kamu tulis. Versi rekursif menunjukkan idenya lebih langsung: `4096`
adalah `6 + sum_digits(409)`.

::: warn
Tanpa kasus berhenti, atau dengan kasus berhenti yang tidak pernah
tercapai, fungsi rekursif memanggil dirinya sendiri sampai stack penuh.
Programnya lalu crash, biasanya dengan `Segmentation fault`. Setiap
panggilan harus membawa argumennya lebih dekat ke kasus berhenti:
`n - 1` melakukannya, `n + 1` tidak.
:::

::: try-this
Tambahkan fungsi `perimeter(width, height)` ke
`exercises/12/01-functions.cpp` dan cetak hasilnya untuk ruangan yang
sama.
:::

::: try-this
Di `exercises/12/12-factorial.cpp`, panggil `factorial(6, 0)`, dan ubah
label `"4! = "` menjadi `"6! = "` supaya baris terakhirnya cocok. Berapa
baris jejaknya? Lalu ubah tes berhentinya menjadi `n == 0` dan jalankan
`factorial(4, 0)` lagi. Panggilan mana yang bertambah, dan apakah
hasilnya berubah?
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
dan panggil tiga kali. Output-nya harus tetap sama, dengan setiap label
di tengah.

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
