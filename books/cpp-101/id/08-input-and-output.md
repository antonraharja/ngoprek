# 08. Input dan output terformat

Sejauh ini nilai-nilainya diketik langsung di dalam kode. Bab ini
membacanya dari keyboard, lalu mencetak hasilnya dalam kolom yang rapi.

## Membaca dengan std::cin

```cpp
#include <iostream>
#include <string>

int main() {
    std::string name;
    int age = 0;

    std::cout << "Name: ";
    std::cin >> name;
    std::cout << "Age: ";
    std::cin >> age;

    std::cout << name << " will be " << age + 1 << " next year.\n";
    return 0;
}
```

Input:

```text
Keiko
16
```

Output:

    Name: Keiko
    Age: 16
    Keiko will be 17 next year.

`std::cin` adalah input standar, biasanya keyboard. `>>` membaca sebuah
nilai dan menyimpannya di variabel. Tipe variabelnya menentukan cara
teks itu dibaca: untuk `int`, yang diharapkan adalah digit.

`>>` melewati spasi dan baris baru, lalu membaca sampai spasi
berikutnya. Jadi ia membaca satu **kata**. Kalau kamu mengetik
`Keiko Tanaka` sebagai nama, `Keiko` masuk ke `name` dan `Tanaka`
tertinggal untuk pertanyaan berikutnya.

### Tempat teks yang diketik menunggu

Apa yang kamu ketik tidak dikirim ke program huruf demi huruf. Terminal
mengumpulkan barisnya, supaya kamu masih bisa memperbaikinya dengan
Backspace. Baru saat kamu menekan **Enter**, seluruh baris diserahkan ke
program, termasuk karakter baris baru yang dihasilkan Enter. Baris itu
masuk ke **input buffer**, tempat tunggu di dalam `std::cin`.

`>>` mengambil apa yang dibutuhkannya dari depan buffer dan membiarkan
sisanya. Kalau buffer-nya kosong, program menunggu baris berikutnya. Ini
menjelaskan sebagian besar kejutan seputar input:

- Satu baris bisa menjawab beberapa pertanyaan, karena `>>` yang kedua
  menemukan teksnya sudah menunggu.
- Teks yang tersisa setelah `>>` tetap ada untuk pembacaan berikutnya,
  termasuk baris baru dari Enter.

Beberapa `>>` berturut-turut membaca beberapa nilai. Dari
`exercises/08/05-two-values.cpp`, pertama dengan kedua angka di satu
baris, lalu dengan Enter setelah masing-masing:

```cpp
std::cin >> width >> height;
```

Input:

```text
3 4
```

Output:

    Width and height: 3 4
    Area: 12

Input:

```text
3
4
```

Output:

    Width and height: 3
    4
    Area: 12

Kedua percobaan memberi hasil yang sama. `>>` tidak peduli apakah
nilainya dipisahkan spasi atau Enter. Di percobaan kedua, program
menunggu input lagi, karena setelah `3` buffer-nya hanya berisi baris
baru, dan `>>` melewatinya.

::: note
Pertanyaan-pertanyaannya diakhiri tanpa `\n`, tetapi tetap muncul
sebelum program menunggu. Output biasanya dikumpulkan dan dicetak dalam
potongan yang lebih besar, tetapi `std::cin` memastikan semua yang
dikirim ke `std::cout` sudah dicetak sebelum menunggu input. Jadi
pertanyaannya selalu muncul tepat waktu.
:::

## Membaca satu baris penuh

`std::getline(std::cin, text)` membaca semuanya sampai **Enter**,
termasuk spasi.

Ada satu jebakan saat kamu mencampurnya dengan `>>`. Setelah
`std::cin >> year`, baris baru dari tombol Enter masih menunggu. Sebuah
`getline` tepat sesudahnya langsung menemukan baris baru itu dan
mengembalikan string kosong. `std::ws` melewati spasi dan baris baru
yang masih menunggu. Dari `exercises/08/02-getline.cpp`:

```cpp
int year = 0;
std::string title;

std::cout << "Year: ";
std::cin >> year;
std::cout << "Title: ";
std::getline(std::cin >> std::ws, title);

std::cout << title << " (" << year << ")\n";
```

Input:

```text
1999
The Iron Giant
```

Output:

    Year: 1999
    Title: The Iron Giant
    The Iron Giant (1999)

Untuk melihat jebakannya, ikuti buffer-nya langkah demi langkah untuk
kode yang sama **tanpa** `std::ws`, yaitu dengan
`std::getline(std::cin, title)`. `\n` mewakili baris baru dari Enter:

| Langkah | Buffer sebelum | Mengambil | Buffer sesudah |
|---|---|---|---|
| kamu mengetik `1999` dan Enter | (kosong) | | `1999\n` |
| `std::cin >> year` | `1999\n` | `1999` | `\n` |
| `std::getline(std::cin, title)` | `\n` | tidak ada, sampai `\n` | (kosong) |

Tanpa `std::ws`, `getline` melihat baris baru lebih dulu dan berhenti di
situ, dengan judul kosong. Ia tidak menunggu, karena dari sudut
pandangnya barisnya sudah lengkap. `std::cin >> std::ws` membuang spasi
dan baris baru dari depan buffer, dan baru setelah itu `getline` mulai.
Sekarang buffer-nya kosong, jadi `getline` menunggu kamu mengetik
judulnya.

Kenapa `>>` meninggalkan baris baru? `>>` berhenti di karakter pertama
yang tidak mungkin menjadi bagian dari nilainya, dan membiarkan karakter
itu untuk siapa pun yang membaca berikutnya. Itu juga yang membuat
`3 4` bisa menjawab dua pertanyaan. `>>` sendiri tidak pernah
terganggu oleh baris baru yang tersisa, karena ia melewati spasi dan
baris baru sebelum membaca. Hanya `getline` yang menganggapnya sebagai
satu baris.

Aturan sederhananya: setelah `>>`, tulis
`std::getline(std::cin >> std::ws, text)`.

| Dibaca dengan | Membaca | Berhenti di | Melewati spasi dulu |
|---|---|---|---|
| `std::cin >> word` | satu kata atau angka | spasi atau baris baru pertama | ya |
| `std::getline(std::cin, text)` | satu baris penuh, termasuk spasi | baris baru, yang ikut dibuang | tidak |
| `std::getline(std::cin >> std::ws, text)` | satu baris penuh, termasuk spasi | baris baru, yang ikut dibuang | ya |

Ada satu hal yang tidak bisa dilakukan `std::ws`: membaca baris kosong
dengan sengaja. Baris kosong juga dilewatinya. Di buku ini hal itu tidak
pernah dibutuhkan.

## Memformat dengan std::format

Menggabung banyak potongan dengan `<<` jadi sulit dibaca. `std::format`
membuat string dari sebuah pola. Setiap `{}` diisi dengan nilai
berikutnya. Dari `exercises/08/03-format.cpp`:

```cpp
std::string item = "Noodles";
int count = 3;
double price = 12.5;

std::cout << std::format("{} x {} = {}\n", count, item, count * price);
std::cout << std::format("{:.2f}\n", count * price);
std::cout << std::format("[{:>10}]\n", item);
std::cout << std::format("[{:<10}]\n", item);
std::cout << std::format("[{:^10}]\n", item);
std::cout << std::format("[{:05}]\n", count);
```

Output:

    3 x Noodles = 37.5
    37.50
    [   Noodles]
    [Noodles   ]
    [ Noodles  ]
    [00003]

Di dalam kurung kurawal, setelah titik dua, kamu bisa menentukan cara
nilainya ditampilkan:

| Pola | Arti |
|---|---|
| `{:.2f}` | dua digit di belakang tanda desimal |
| `{:>10}` | lebar 10, rata kanan |
| `{:<10}` | lebar 10, rata kiri |
| `{:^10}` | lebar 10, rata tengah |
| `{:05}` | lebar 5, diisi dengan nol |
| `{:->10}` | lebar 10, diisi dengan `-` |
| `{:>10.2f}` | lebar dan desimal sekaligus |

Bagian-bagian setelah titik dua selalu datang dalam urutan yang sama:
karakter pengisi, perataan, tanda (`{:+}`, dibahas di bawah), sebuah `0`
untuk mengisi dengan nol, lebar, lalu titik dan presisi, dan terakhir
huruf tipe seperti `f`. Setiap bagian boleh tidak ditulis. Baca
`{:->10.2f}` sebagai "isi dengan `-`, rata kanan, lebar 10, 2 desimal,
fixed-point (jumlah desimal tetap)".

Desimalnya dibulatkan, bukan dipotong: `{:.2f}` menampilkan 37.456
sebagai `37.46`, dan 37.5 sebagai `37.50`. Nilai yang tersimpan tidak
berubah. Hanya teksnya yang dibulatkan. Biasanya inilah tempat yang
tepat untuk membulatkan: simpan nilai lengkapnya untuk perhitungan, dan
bulatkan hanya yang dilihat pembaca.

`std::format` membutuhkan `#include <format>`. Compiler mencocokkan
polanya dengan nilai-nilainya. Karena itulah polanya harus ditulis di
kode sebagai teks berkutip: pola yang disimpan di variabel
`std::string` tidak bisa di-compile. Pola yang salah menjadi error saat
compile, walaupun pesannya panjang dan membingungkan. Kalau kamu
mendapat error berhalaman-halaman yang menyebut `format`, periksa dulu
kurung kurawalmu.

Sebagai contoh, `exercises/08/08-format-error.cpp` punya tiga `{}`
tetapi hanya dua nilai (dipersingkat):

    exercises/08/08-format-error.cpp: In function ‘int main()’:
    exercises/08/08-format-error.cpp:11:30: error: call to consteval function ‘std::basic_format_string<...
       11 |     std::cout << std::format("{} x {} = {}\n", 3, 12.5);
          |                              ^~~~~~~~~~~~~~~~
    In file included from exercises/08/08-format-error.cpp:7:
    exercises/08/08-format-error.cpp:11:30:   in ‘constexpr’ expansion of ‘std::basic_format_string<char...
    /usr/include/c++/15/format:4810:19:   in ‘constexpr’ expansion of ‘__scanner.std::__format::_Checkin...
    /usr/include/c++/15/format:4504:30:   in ‘constexpr’ expansion of ‘((std::__format::_Scanner<char>*)...
    /usr/include/c++/15/format:4537:28:   in ‘constexpr’ expansion of ‘((std::__format::_Scanner<char>*)...
    /usr/include/c++/15/format:313:56: error: call to non-‘constexpr’ function ‘void std::__format::__in...
      313 |             __format::__invalid_arg_id_in_format_string();

Baris-baris yang panjang dipotong di `...`. Sebagian besar isinya tentang
bagian dalam library, dan ada dua baris yang penting. Error pertama
menyebut barismu, 11, dan menunjuk ke polanya. Lengkapnya, baris itu
diakhiri dengan "is not a constant expression", yang merupakan cara g++
melaporkan bahwa pemeriksaan polanya gagal. Lebih ke bawah, nama sebuah
fungsi di library menyebut apa yang salah:
`invalid_arg_id_in_format_string`, kurung kurawal yang merujuk ke nilai
yang tidak ada. Teks persisnya berbeda antara versi g++, tetapi error
pertama selalu menunjuk ke polamu.

::: note
C++23 menambahkan `std::println("{}", x)`, yang memformat dan mencetak
dalam satu langkah. Di C++20 kamu menulis
`std::cout << std::format(...)`.
:::

### Lebih jauh dengan std::format

Dari `exercises/08/07-format-more.cpp`:

```cpp
std::string line = std::format("{} scored {}", "Arif", 42);
std::cout << line << "\n";
std::cout << "length: " << line.size() << "\n";

std::cout << std::format("{0} and {1}, {1} and {0}\n", "tea", "coffee");
std::cout << std::format("{:+} {:+}\n", 5, -5);
std::cout << std::format("{} {}\n", true, 2.50);
std::cout << std::format("{{}} shows a pair of braces\n");
```

Output:

    Arif scored 42
    length: 14
    tea and coffee, coffee and tea
    +5 -5
    true 2.5
    {} shows a pair of braces

- `std::format` mengembalikan `std::string`. Kamu bisa mencetaknya,
  menyimpannya, atau mengukurnya, seperti string lainnya.
- `{0}` dan `{1}` memilih nilai berdasarkan posisinya, mulai dari 0.
  Satu nilai bisa dipakai lebih dari sekali. Kamu tidak boleh mencampur
  `{}` bernomor dan `{}` polos dalam satu pola. Compiler menolaknya.
- `{:+}` selalu menampilkan tanda, juga untuk angka positif.
- `bool` ditampilkan sebagai `true` atau `false`, tanpa
  `std::boolalpha`.
- `double` tanpa pola ditampilkan sependek mungkin, jadi 2.50 menjadi
  `2.5`.
- `{{` dan `}}` mewakili satu `{` dan `}`.

Karena hasilnya berupa string, pemformatan bisa dilakukan dalam dua
langkah: pertama buat sepotong teks, lalu masukkan seluruh potongan itu
ke dalam sebuah kolom. Proyek di akhir bagian ini membutuhkan persis
itu.

## Tabel

Pakai lebar yang sama di setiap baris, dan kolomnya akan sejajar. Dari
`exercises/08/04-table.cpp`:

```cpp
std::cout << std::format("{:<10}{:>5}{:>10}\n", "Item", "Qty", "Price");
std::cout << std::format("{:<10}{:>5}{:>10.2f}\n", "Noodles", 3, 12.5);
std::cout << std::format("{:<10}{:>5}{:>10.2f}\n", "Iced tea", 10, 8.0);
```

Output:

    Item        Qty     Price
    Noodles       3     12.50
    Iced tea     10      8.00

Teks biasanya rata kiri dan angka rata kanan.

Setiap baris punya tiga lebar yang sama: 10, 5, dan 10 karakter, total
25. Angka yang rata kanan menempatkan titik desimalnya saling bertumpuk,
jadi `12.50` dan `8.00` mudah dibandingkan. Judul kolom memakai lebar
yang sama dengan baris-barisnya, dengan perataan yang sama, sehingga
setiap judul berada di atas kolomnya.

Untuk merencanakan tabel, tulis nilai terlebar dari setiap kolom lalu
tambahkan beberapa karakter ruang. Garis yang dibuat dengan `{:-<25}`
dan string kosong menggambar garis yang persis selebar tabelnya,
seperti yang dilakukan struk di PR.

### Saat nilainya tidak muat

Lebar adalah ukuran minimum. Nilai yang lebih panjang tidak dipotong.
Nilai itu mendorong sisa barisnya ke kanan. Dari
`exercises/08/09-too-narrow.cpp`:

```cpp
std::cout << std::format("[{:<5}][{:>4}]\n", "Tea", 3);
std::cout << std::format("[{:<5}][{:>4}]\n", "Noodles", 12345);
```

Output:

    [Tea  ][   3]
    [Noodles][12345]

`Noodles` punya 7 karakter, di kolom selebar 5, jadi kolom kedua
bergeser dua tempat ke kanan. Tidak ada yang hilang, tetapi tabelnya
tidak lagi sejajar. Pilih lebar untuk nilai terpanjang yang kamu
perkirakan.

## Bagaimana kalau input-nya salah?

Kalau kamu mengetik `abc` padahal yang diharapkan `int`, pembacaannya
gagal. Variabelnya menjadi 0, dan setiap `>>` sesudahnya ikut gagal
tanpa menunggu. Program tampak melaju begitu saja melewati sisa
pertanyaannya. Bab 10 menunjukkan cara mendeteksi hal ini dan bertanya
lagi. Sampai saat itu, ketiklah apa yang diharapkan program.

Dari `exercises/08/06-bad-input.cpp`, yang menanyakan dua angka.

Input:

```text
abc
```

Output:

    First number: abc
    Second number: 0 + 0 = 0

Pertanyaan kedua bahkan tidak ditunggu. Setelah pembacaan yang gagal,
`std::cin` berada dalam **fail state** (keadaan gagal), dan setiap `>>`
tidak melakukan apa-apa sampai program memulihkannya. `abc` juga masih
ada di buffer, karena tidak pernah dibaca.

Input yang diawali angka dibaca sebagian.

Input:

```text
12abc
```

Output:

    First number: 12abc
    Second number: 12 + 0 = 12

`>>` membaca `12` dan berhenti di `a`, seperti ia berhenti di karakter
apa pun yang tidak bisa menjadi bagian dari `int`. `abc` tertinggal di
buffer. `>>` yang kedua menemukannya di sana, gagal, dan membuat
`second` bernilai 0. Satu salah ketik memengaruhi dua pertanyaan.

::: try-this
Jalankan `exercises/08/01-cin.cpp` dan ketik `sixteen` sebagai umurnya.
Lalu jalankan lagi dan ketik `Keiko 16` sebagai namanya. Jelaskan kedua
hasilnya.
:::

## Mengetik lebih sedikit saat menguji

Mengetik jawaban yang sama setiap kali menguji lama-lama membosankan.
Shell bisa mengirim input-nya untukmu. `printf` mencetak teks, `\n`
adalah baris baru, dan `|` mengirim output satu program ke input program
berikutnya:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o cin exercises/08/01-cin.cpp
printf 'Keiko\n16\n' | ./cin
```

Output:

    Name: Age: Keiko will be 17 next year.

Programnya tidak bisa membedakannya: input buffer-nya menerima karakter
yang sama seperti saat kamu mengetik. Jawabannya tidak muncul di layar,
karena tidak ada yang mengetiknya, dan terminal hanya menampilkan apa
yang kamu ketik. Karena itu output-nya menyambung dalam satu baris, dan
itu normal.

Ini buffer yang sama seperti sebelumnya, jadi aturannya juga sama.
`printf 'Keiko 16\n' | ./cin` mengirim kedua jawaban dalam satu baris,
dan programnya memberi hasil yang sama.

::: try-this
Compile `exercises/08/02-getline.cpp` dan kirimkan
`printf '1999\nThe Iron Giant\n'` kepadanya. Lalu hapus `>> std::ws`
dari programnya, compile lagi, dan kirim input yang sama. Apa yang
terjadi pada judulnya? Pakai tabel buffer di atas untuk menjelaskannya.
:::

## PR

::: homework
### Soal 1 — Persegi panjang

Buka `exercises/08/homework/01-rectangle.cpp`. Tanyakan lebar dan
tinggi, lalu cetak luas dan kelilingnya.

Input:

```text
4.5
2
```

Output:

    Width: 4.5
    Height: 2
    Area: 9
    Perimeter: 13

### Soal 2 — Pertanyaan yang terlewat

Buka `exercises/08/homework/02-skipped-question.cpp`. Program ini
menanyakan kota tetapi tidak menunggu jawabannya. Perbaiki, sehingga
kota yang namanya mengandung spasi juga bisa dibaca.

### Soal 3 — Struk

Buka `exercises/08/homework/03-receipt.cpp`. Harga mi 12.50 per porsi
dan es teh 8.50. Starter-nya menyimpan harga dalam sen, seperti yang
disarankan Bab 6 untuk uang, beserta banyaknya: 2 mi dan 1 es teh.
Cetak struk ini, dan biarkan program yang menghitung jumlahnya:

    Noodles x2       25.00
    Iced tea x1       8.50
    ----------------------
    Total            33.50

### Tantangan — Suhu

Buka `exercises/08/homework/04-temperature.cpp`. Baca suhu dalam Celsius
dan cetak dalam tiga skala, dengan satu desimal. Fahrenheit adalah
Celsius kali 9/5 ditambah 32. Kelvin adalah Celsius ditambah 273.15.

Input:

```text
31.5
```

Output:

    Celsius: 31.5
    Celsius         31.5
    Fahrenheit      88.7
    Kelvin         304.6
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](08-input-and-output-solutions.html).
