# 27. Menangani error

File tidak ditemukan, orang mengetik sembarangan, dan angka terlalu
besar. Fungsi yang tidak bisa melakukan tugasnya butuh cara untuk
memberitahukannya. C++ punya beberapa cara.

Cara tertua adalah nilai khusus. Fungsi yang membaca angka mengembalikan
-1 kalau teksnya bukan angka. Cara itu berhasil sampai -1 juga menjadi
jawaban yang sah. `exercises/27/03-magic-value.cpp`:

```cpp
int main() {
    std::cout << parse_or_minus_one("25") << "\n";
    std::cout << parse_or_minus_one("abc") << "\n";
    std::cout << parse_or_minus_one("-1") << "\n";
    return 0;
}
```

    25
    -1
    -1

Baris kedua dan ketiga sama, tetapi yang satu adalah kesalahan dan yang
lain jawaban yang benar. Pemanggilnya tidak bisa membedakan keduanya.
Lagi pula, tidak ada apa pun di tipe `int` yang mengingatkan pemanggil
untuk memeriksa. Bab ini menunjukkan dua alat yang memperbaiki kedua
masalah itu: `std::optional`, untuk "mungkin tidak ada hasil", dan
exception, untuk "ini tidak bisa dilanjutkan".

Bab ini punya tiga gagasan yang kamu perlukan untuk sisa buku:
`std::optional`, dengan fungsi `parse_int` yang dipakai lagi oleh Bab
28 dan proyek akhir; `throw` dengan `try` dan `catch`; dan
`catch` untuk `std::exception` di `main`. Dua bagian hanya menambah
detail: bagian "Urutan blok catch" dan "Tipe exception buatan sendiri".
Keduanya diberi tanda; lewati saja pada bacaan pertama kalau bab ini
terasa berat. PR-nya tidak memerlukan keduanya.

## Tidak ada hasil: std::optional

Kalau "tidak ada jawaban" adalah hasil yang wajar, kembalikan
`std::optional<T>`. Isinya sebuah nilai atau tidak ada apa-apa:

```cpp
std::optional<int> parse_int(std::string_view text) {
    int value = 0;
    const char* end = text.data() + text.size();
    auto [stopped, error] = std::from_chars(text.data(), end, value);
    if (error != std::errc{} || stopped != end) {
        return std::nullopt;
    }
    return value;
}
```

Isi `parse_int` memakai `std::from_chars`, yang membawa beberapa hal
baru sekaligus. Bagian "Membaca angka dengan aman" di bawah membahasnya
baris demi baris. Untuk sekarang, bacalah sebagai: "ubah seluruh teks
menjadi `int`, atau kembalikan nilai kosong". `main` di
`exercises/27/01-optional.cpp` mencobanya pada lima teks:

```cpp
int main() {
    for (const std::string text : {"42", "-7", "12abc", "", "99999999999"}) {
        if (std::optional<int> number = parse_int(text)) {
            std::cout << "[" << text << "] is " << *number << "\n";
        } else {
            std::cout << "[" << text << "] is not an int\n";
        }
    }
    std::cout << parse_int("oops").value_or(0) << "\n";
    return 0;
}
```

    [42] is 42
    [-7] is -7
    [12abc] is not an int
    [] is not an int
    [99999999999] is not an int
    0

- `std::nullopt` berarti kosong.
- Optional di dalam kondisi bernilai benar kalau ada isinya.
- `if` itu mendeklarasikan `number` di dalam kondisinya, bentuk yang
  sama dengan `player` di Bab 21, jadi `number` hanya ada di dalam `if`
  dan `else`-nya.
- `*number` adalah nilainya. Memakainya pada optional yang kosong adalah
  undefined behaviour, jadi periksa dulu.
- `value_or(0)` memberikan nilainya, atau 0 kalau kosong.

Tipe kembaliannya sendiri sudah memperingatkan pemanggil. `int` yang
kadang-kadang bernilai -1 tidak begitu. Pemanggil yang menulis
`int n = parse_int(text);` mendapat error dari compiler, karena optional
tidak berubah menjadi `int` dengan sendirinya. Pemanggil harus
memutuskan apa yang dilakukan kalau tidak ada nilai.

`return value;` di akhir `parse_int` mengembalikan `int` dari fungsi yang
mengembalikan `std::optional<int>`. Itu diperbolehkan: `int`-nya
dibungkus dalam optional yang menyimpannya. `return std::nullopt;`
mengembalikan optional yang kosong.

### Cara melihat isinya

Optional bisa menyimpan tipe apa pun, termasuk struct.
`exercises/27/04-find.cpp` mencari seorang siswa berdasarkan nama:

```cpp
std::optional<Student> find(const std::vector<Student>& students, const std::string& name) {
    for (const Student& student : students) {
        if (student.name == name) {
            return student;
        }
    }
    return std::nullopt;
}

int main() {
    const std::vector<Student> students = {{"Keiko", 88}, {"Arif", 79}};

    std::optional<Student> found = find(students, "Arif");
    if (found.has_value()) {
        std::cout << found->name << " has " << found->score << "\n";
    }

    std::optional<Student> missing = find(students, "Budi");
    std::cout << std::boolalpha << missing.has_value() << "\n";
    std::cout << find(students, "Budi").value_or(Student{"nobody", 0}).name << "\n";
```

    Arif has 79
    false
    nobody

`found->name` bekerja seperti `->` pada pointer: ia menjangkau member
dari nilai di dalamnya. `has_value()` mengatakan hal yang sama dengan
optional di dalam kondisi, tetapi dengan kata-kata. Pakai mana yang lebih
mudah dibaca.

Ada satu cara lagi: `value()`. Berbeda dengan `*`, cara ini memeriksa.
Pada optional yang kosong, ia melempar exception
`std::bad_optional_access`, yang dijelaskan di bagian berikutnya.
`exercises/27/11-optional-value.cpp` menangkapnya. Untuk sekarang,
bacalah `try { ... } catch (...) { ... }` sebagai: "jalankan blok
pertama, dan kalau blok itu melempar exception jenis ini, jalankan blok
kedua":

```cpp
std::optional<int> nothing;
try {
    std::cout << nothing.value() << "\n";
} catch (const std::bad_optional_access& error) {
    std::cout << "error: " << error.what() << "\n";
}
std::cout << nothing.value_or(-1) << "\n";
```

    error: bad optional access
    -1

| Ditulis sebagai | Pada optional yang berisi nilai | Pada optional yang kosong |
|---|---|---|
| `if (number)`, `number.has_value()` | `true` | `false` |
| `*number`, `number->member` | nilainya | undefined behaviour |
| `number.value()` | nilainya | melempar `std::bad_optional_access` |
| `number.value_or(x)` | nilainya | `x` |

Pola yang biasa adalah baris pertama diikuti baris kedua: uji, lalu
pakai `*`. Uji dan pemakaiannya bersebelahan, jadi mudah terlihat bahwa
`*`-nya aman.

### Membaca angka dengan aman

`parse_int` layak disimpan. Ini dia sekali lagi, baris demi baris:

```cpp
int value = 0;
const char* end = text.data() + text.size();
auto [stopped, error] = std::from_chars(text.data(), end, value);
if (error != std::errc{} || stopped != end) {
```

- `text.data()` adalah pointer ke karakter pertama teks, sebuah
  `const char*` seperti di Bab 21.
- `text.data() + text.size()` memajukan pointer itu sebanyak jumlah
  karakternya, jadi `end` menunjuk tepat setelah karakter terakhir.
  Menambahkan angka ke pointer adalah pointer arithmetic yang disebut di
  Bab 21. `end` hanya dibandingkan, tidak pernah dibaca dengan `*`.
- `std::from_chars(first, last, value)`, dari `<charconv>`, membaca
  angka dari karakter-karakter di antara `first` dan `last` ke dalam
  `value`. Fungsi ini mengembalikan struct kecil dengan dua member: di
  mana ia berhenti, dan kode error bertipe `std::errc`.
- `auto [stopped, error] = ...` adalah structured binding, seperti di
  Bab 15: baris itu memberi nama pada kedua member.
- `std::errc{}` adalah kode error untuk "tidak ada error". Nilai lain
  berarti tidak ada `int` yang bisa dibaca: tidak ada angka di awal,
  atau angkanya tidak muat di `int`.
- `stopped != end` berarti masih ada karakter tersisa setelah angkanya.

Kalau salah satunya terjadi, tidak ada `int`, dan fungsinya
mengembalikan `std::nullopt`. `exercises/27/05-from-chars.cpp`
menunjukkan apa yang dilaporkan `from_chars` untuk berbagai teks:

    text          error      value  characters read
    [42]          ok         42     2
    [-7]          ok         -7     2
    [12abc]       ok         12     2
    []            no number  0      0
    [ 5]          no number  0      0
    [99999999999] too large  0      11

- Untuk `12abc`, `from_chars` melaporkan berhasil. Ia menemukan angka 12
  dan berhenti setelah dua karakter. Hanya pemeriksaan `stopped != end`
  di `parse_int` yang menyadari sisanya.
- Untuk teks kosong dan untuk ` 5`, tidak ada angka di awal, jadi
  error-nya `std::errc::invalid_argument`. `from_chars` tidak melewati
  spasi.
- Untuk `99999999999`, error-nya `result_out_of_range`: angkanya tidak
  muat di `int`. Semua digitnya terbaca, dan `value` dibiarkan seperti
  semula.

Sebaliknya, `std::stoi("12abc")` mengembalikan 12 tanpa protes.
`exercises/27/06-stoi.cpp` menunjukkan seberapa banyak yang diterimanya:

    12
    7
    3

`std::stoi` melewati spasi di depan, membaca digit sebanyak yang ia bisa,
dan mengabaikan sisanya, termasuk `.9`. Itu praktis untuk program cepat
dan keliru untuk memeriksa apa yang diketik seseorang. Fungsi ini memang
melempar exception kalau sama sekali tidak ada angka, dan itulah Soal 2
di PR.

## Tidak bisa lanjut: exception

Kadang sebuah fungsi tidak punya cara yang masuk akal untuk melanjutkan.
Constructor, misalnya, tidak bisa mengembalikan apa pun. Dalam keadaan
itu, fungsi bisa **melempar** (throw) sebuah exception:

```cpp
class Fraction {
public:
    Fraction(int top, int bottom) : top_(top), bottom_(bottom) {
        if (bottom == 0) {
            throw std::invalid_argument("the bottom of a fraction cannot be 0");
        }
    }
    double value() const { return static_cast<double>(top_) / bottom_; }

private:
    int top_;
    int bottom_;
};
```

Kode lain di tingkat pemanggil **menangkapnya** (catch):

```cpp
double half_of(int top, int bottom) {
    Fraction fraction(top, bottom);
    std::cout << "(created)\n";
    return fraction.value() / 2;
}

int main() {
    try {
        std::cout << half_of(3, 4) << "\n";
        std::cout << half_of(1, 0) << "\n";
        std::cout << "never printed\n";
    } catch (const std::invalid_argument& error) {
        std::cout << "error: " << error.what() << "\n";
    }
    std::cout << "the program goes on\n";
```

    (created)
    0.375
    error: the bottom of a fraction cannot be 0
    the program goes on

`throw` langsung keluar dari fungsi, lalu dari fungsi yang memanggilnya,
dan seterusnya, sampai menemukan `catch` yang cocok. `(created)` hanya
muncul sekali: di panggilan kedua, constructor `Fraction` melempar
exception, jadi sisa `half_of` tidak pernah dijalankan, begitu juga
baris `never printed` di blok `try`. Setelah blok `catch`, program
berjalan seperti biasa.

Object yang constructor-nya melempar exception tidak pernah selesai
dibuat. Tidak ada `Fraction` dengan penyebut 0, bahkan sesaat pun. Itulah
kekuatan constructor yang melempar exception: setiap object yang ada
pasti valid.

Tanpa `catch` sama sekali, program berakhir. Kamu sudah melihatnya di Bab
14, dengan `at`.

- Tipe yang umum ada di `<stdexcept>`: `std::invalid_argument`,
  `std::out_of_range`, dan `std::runtime_error`.
- Tangkap dengan reference `const`.
- Semuanya adalah `std::exception`. `catch (const std::exception&
  error)` menangkap semua jenis, dan tempatnya di tingkat paling atas,
  di `main`.

### Apa yang terjadi di sepanjang jalan

Semua object yang dilewati dihancurkan dengan benar, jadi RAII tetap
membereskan semuanya. `exercises/27/07-unwinding.cpp` punya tiga
tingkat, masing-masing dengan object yang mencetak sesuatu saat dibuat
dan saat dihancurkan:

```cpp
void inner() {
    Guard guard("inner");
    throw std::runtime_error("something failed in inner");
    std::cout << "end of inner\n";
}

void middle() {
    Guard guard("middle");
    inner();
    std::cout << "end of middle\n";
}

int main() {
    try {
        Guard guard("try block");
        middle();
    } catch (const std::runtime_error& error) {
        std::cout << "caught: " << error.what() << "\n";
```

    enter try block
    enter middle
    enter inner
    leave inner
    leave middle
    leave try block
    caught: something failed in inner

Ikuti output-nya:

| Langkah | Apa yang terjadi | Dicetak |
|---|---|---|
| 1 | `main` masuk ke blok `try`, `middle` memanggil `inner` | `enter` tiga kali |
| 2 | `inner` melempar exception | tidak ada |
| 3 | `inner` ditinggalkan; `guard`-nya dihancurkan | `leave inner` |
| 4 | `middle` ditinggalkan sebelum `end of middle`; `guard`-nya dihancurkan | `leave middle` |
| 5 | blok `try` ditinggalkan; `guard`-nya dihancurkan | `leave try block` |
| 6 | `catch` yang cocok dijalankan | `caught: ...` |

Ini disebut **stack unwinding**. Baik `end of inner` maupun `end of
middle` tidak dicetak. File yang dibuka di `middle` dengan
`std::ifstream` akan ditutup di langkah 4, dan `std::unique_ptr` akan
membebaskan object-nya. Kalau `middle` memakai `new` dan berencana
memanggil `delete` di akhir, `delete` itu akan terlewati. Inilah alasan
utama RAII dari Bab 23: dengan exception, akhir sebuah fungsi tidak
selalu tercapai.

### Kalau tidak ada yang menangkap

`exercises/27/09-uncaught.cpp` melempar exception tanpa `try` di mana
pun:

    starting
    terminate called after throwing an instance of 'std::runtime_error'
      what():  cannot open settings.txt
    Aborted (core dumped)

`terminate called` berarti exception-nya keluar dari `main` dan tidak
ada yang menangkapnya. Program langsung dihentikan. Baris terakhir
berasal dari shell: program itu di-abort, yang bukan akhir yang normal,
dan exit status-nya menyatakan hal itu. "Core dumped" berarti sistem
mungkin sudah menyimpan isi memory program itu untuk debugger. Tipe dan
teks exception-nya ditampilkan, dan itu membantu, tetapi pengguna
melihat program yang crash. Dalam keadaan ini object-object bahkan
mungkin tidak dihancurkan. Karena itulah `main` sebaiknya punya `catch`
untuk `std::exception`.

### Urutan blok catch

*Detail; bagian ini boleh kamu lewati pada bacaan pertama.*

Sebuah `try` bisa punya beberapa blok `catch`. Blok-blok itu dicoba dari
atas ke bawah, dan yang pertama cocok yang menang. `catch` untuk
`std::exception` cocok dengan setiap exception standar, karena semuanya
mewarisi darinya, seperti di Bab 25. Taruh di urutan pertama, maka
blok-blok di bawahnya tidak pernah dijalankan. g++ memberi warning, di
`exercises/27/08-catch-order.cpp`:

    exercises/27/08-catch-order.cpp: In function ‘int main()’:
    exercises/27/08-catch-order.cpp:15:7: warning: exception of type ‘std::invalid_argument’ will be caught by earlier handler [-Wexceptions]
       15 |     } catch (const std::invalid_argument& error) {
          |       ^~~~~
    exercises/27/08-catch-order.cpp:13:7: note: for type ‘std::exception’
       13 |     } catch (const std::exception& error) {
          |       ^~~~~

    general: bad input

Aturannya: tipe yang paling spesifik lebih dulu, `std::exception`
paling akhir.

### Tipe exception buatan sendiri

*Detail; bagian ini boleh kamu lewati pada bacaan pertama.*

Exception bisa membawa lebih dari sekadar pesan. Turunkan sebuah class
dari `std::runtime_error` dan tambahkan member.
`exercises/27/10-own-exception.cpp` melaporkan nomor baris yang salah:

```cpp
class LineError : public std::runtime_error {
public:
    LineError(int line, const std::string& message)
        : std::runtime_error(std::format("line {}: {}", line, message)), line_(line) {}
    int line() const { return line_; }

private:
    int line_;
};

void check_lines(const std::vector<std::string>& lines) {
    for (int i = 0; i < static_cast<int>(lines.size()); ++i) {
        if (lines[i].empty()) {
            throw LineError(i + 1, "empty line");
        }
    }
}
```

```cpp
int main() {
    try {
        check_lines({"Keiko 88", "Arif 79", "", "Sari 91"});
    } catch (const LineError& error) {
        std::cout << error.what() << "\n";
        std::cout << "go to line " << error.line() << " and fix it\n";
    }

    try {
        check_lines({""});
    } catch (const std::exception& error) {
        std::cout << "as a std::exception: " << error.what() << "\n";
    }
    return 0;
}
```

    line 3: empty line
    go to line 3 and fix it
    as a std::exception: line 1: empty line

Constructor-nya meneruskan pesan ke `std::runtime_error`, di initialiser
list-nya, seperti `Slime` meneruskan namanya ke `Monster` di Bab 25.
`what()` lalu bekerja tanpa kode tambahan. `catch` untuk `LineError`
bisa memakai `line()`. `catch` untuk `std::exception` juga menangkap
`LineError`, karena `LineError` adalah sebuah `std::exception`, tetapi di
sana hanya `what()` yang tersedia.

::: note
Kamu bisa melempar (`throw`) tipe apa pun, bahkan `int`. Jangan lakukan
itu. `catch (const
std::exception&)` di `main` tidak akan melihatnya, dan `int` tidak
mengatakan apa pun tentang apa yang salah. Lemparkan
`std::runtime_error`, salah satu kerabatnya, atau class yang diturunkan
dari mereka.
:::

## Pilih yang mana?

| Situasi | Pakai |
|---|---|
| wajar kalau tidak ada hasil: pencarian, mengurai input | `std::optional` |
| cukup ya atau tidak | `bool` |
| tidak bisa melakukan tugasnya: file tidak ada, nilai yang mustahil | exception |
| kesalahan di programmu sendiri | `assert` |

Jangan pakai exception untuk hal yang terjadi terus-menerus. Dan jangan
pernah menulis `catch` yang tidak melakukan apa-apa. Itu menyembunyikan
masalah dan membuatnya lebih sulit ditemukan.

Beberapa contoh, untuk melatih tabel itu:

| Fungsi | Pilihan yang baik | Alasan |
|---|---|---|
| mencari siswa berdasarkan nama | `std::optional<Student>` | nama yang tidak ada adalah jawaban yang wajar |
| `is_leap(year)` | `bool` | jawabannya ya atau tidak, tidak ada error |
| constructor `Date` dengan bulan 13 | exception | constructor tidak bisa mengembalikan "tidak", dan object-nya tidak boleh ada |
| membaca file pengaturan yang wajib ada | exception | program tidak bisa lanjut tanpanya |
| `average(values)`, yang hanya dipanggil program dengan nilai | `assert` | vector kosong di sana adalah bug di kodemu sendiri |

Pertanyaan yang perlu diajukan: siapa yang membuat kesalahan, dan siapa
yang bisa berbuat sesuatu terhadapnya? Kalau pengguna salah mengetik,
program harus mengatakannya lalu lanjut: optional, atau exception yang
ditangkap di dekatnya. Kalau programmer yang membuat kesalahan, program
sebaiknya berhenti sedini mungkin, dan `assert` dari Bab 24 melakukan
itu.

::: note
C++23 menambahkan `std::expected`, yaitu optional yang juga bisa
menyebutkan *mengapa* nilainya tidak ada. Fitur ini butuh `-std=c++23`,
sedangkan buku ini memakai C++20, jadi buku ini tidak memakainya.
:::

## Pesan yang membantu

Pesan error yang baik menyebutkan apa yang gagal, pada apa, dan kalau
bisa apa yang harus dilakukan: `cannot open scores.txt` lebih baik
daripada `error 3`. Tulis error ke `std::cerr`, bukan ke `std::cout`. Bab
28 menunjukkan alasannya.

Bandingkan dua pesan untuk masalah yang sama:

```text
error: invalid input
error: line 3 of scores.txt: "eighty" is not a score, expected a whole number from 0 to 100
```

Pesan kedua memberi tahu pembaca di mana harus mencari, apa yang
ditemukan, dan apa yang diharapkan. `std::format` memudahkan membuat
pesan seperti itu, dan teks sebuah exception adalah tempat yang wajar
untuknya:
`throw std::runtime_error(std::format("line {}: ...", number))`.

Pesan ditulis untuk orang yang membacanya. Pengguna perlu tahu apa yang
harus diubah. Detail internal, seperti nama sebuah fungsi, tempatnya di
kode dan bukan di pesan.

::: try-this
Ganti `const std::invalid_argument&` dengan `const std::out_of_range&`
di `exercises/27/02-exceptions.cpp`. Apa yang terjadi sekarang, dan
mengapa?
:::

::: try-this
Di `exercises/27/07-unwinding.cpp`, pindahkan `try` dan `catch` dari
`main` ke `middle`, di sekitar panggilan `inner`. Baris `leave` mana saja
yang sekarang muncul sebelum `caught`, dan apakah `end of middle`
muncul?
:::

::: try-this
Tambahkan `"0x1A"` dan `"+5"` ke daftar di
`exercises/27/05-from-chars.cpp`. Tebak apa yang dilaporkan `from_chars`,
lalu jalankan.
:::

## PR

::: homework
### Soal 1 — Pembagian yang aman

Buka `exercises/27/homework/01-safe-divide.cpp`. Buat `divide`
mengembalikan optional yang kosong kalau pembaginya 0.

### Soal 2 — Umur

Buka `exercises/27/homework/02-age.cpp`. `std::stoi` melempar
`std::invalid_argument` untuk teks yang bukan angka dan
`std::out_of_range` untuk angka yang terlalu besar. Tangkap keduanya,
dengan pesan masing-masing.

### Soal 3 — Hanya tanggal yang valid

Buka `exercises/27/homework/03-date.cpp`. Ubah struct-nya menjadi class
dengan constructor yang menolak tanggal yang tidak ada, misalnya 31
Februari. Jangan lupa tahun kabisat.

### Tantangan — Kalkulator satu baris penuh

Buka `exercises/27/homework/04-calculator.cpp`. Hitung baris seperti
`3 + 4 * 2` dari kiri ke kanan, jadi tanpa mendahulukan `*`.
`std::istringstream` dari `<sstream>` memungkinkan kamu membaca dari
string dengan `>>`, seolah-olah string itu `std::cin`. Kesalahan
menghasilkan pesan, dan programnya tetap berjalan. Ctrl + D di baris
kosong mengakhirinya.

Input:

```text
3 + 4 * 2
8 / 0
5 +
2 ? 3
```

Output:

    > 3 + 4 * 2
    14
    > 8 / 0
    error: division by zero
    > 5 +
    error: a number is missing
    > 2 ? 3
    error: unknown operation ?
    >
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](27-handling-errors-solutions.html).
