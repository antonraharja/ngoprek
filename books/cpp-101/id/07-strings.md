# 07. String

`std::string` menyimpan teks dengan panjang berapa pun. Ukurannya
bertambah dan menyusut sesuai kebutuhan, dan ia punya fungsi untuk
mencari dan memotong teks.

String adalah deretan `char`, satu setelah yang lain, masing-masing
dengan posisinya sendiri. String juga mengingat berapa karakter yang
disimpannya. Karena itulah string bisa langsung memberi tahu panjangnya,
dan tahu di mana teksnya berakhir. Saat kamu menambahkan teks, string
menyediakan tempat sendiri, jadi kamu tidak pernah perlu menentukan
lebih dulu seberapa panjang teksnya nanti.

Gagasan yang kamu perlukan untuk sisa buku adalah: menggabung, mengukur
dan mengindeks string, membandingkan dua string, `find`, `substr` dan
`replace` beserta pemeriksaan `npos`, dan konversi antara teks dan
angka. Dua paragraf hanya menjelaskan kenapa sesuatu yang aneh terjadi:
kenapa `"Level " + 5` mencetak spasi, dan apa yang dilakukan `npos +
1`. Keduanya diberi tanda; lewati saja pada bacaan pertama kalau bab
ini terasa berat. PR-nya tidak memerlukan keduanya.

## Menggabung, mengukur, mengindeks

Dari `exercises/07/01-strings.cpp`:

```cpp
std::string first = "Keiko";
std::string last = "Tanaka";

std::string full = first + " " + last;
full += "!";

std::cout << full << "\n";
std::cout << "length: " << full.size() << "\n";
std::cout << "first character: " << full[0] << "\n";
std::cout << "last character: " << full.back() << "\n";

full[0] = 'R';
```

Program lengkapnya mencetak `full` sekali lagi sesudah baris terakhir
itu.

Output:

    Keiko Tanaka!
    length: 13
    first character: K
    last character: !
    Reiko Tanaka!

- `+` menggabung string, dan `+=` menambahkan ke ujungnya.
- `full.size()` adalah jumlah karakternya. Tanda titik berarti "panggil
  fungsi ini pada string ini". Fungsi seperti itu disebut **member
  function**.
- `full[0]` adalah karakter pertama. **Hitungan dimulai dari 0**, jadi
  karakter terakhir ada di posisi `full.size() - 1`. `full.back()` lebih
  pendek.
- `full[0] = 'R';` mengganti satu karakter. Satu karakter bertipe
  `char`, jadi ditulis dengan tanda kutip tunggal.

Posisi-posisi di `"Keiko Tanaka!"` terlihat seperti ini:

| Posisi | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Karakter | K | e | i | k | o | (spasi) | T | a | n | a | k | a | ! |

Ada 13 karakter, di posisi 0 sampai 12. Spasi adalah karakter seperti
yang lain dan ikut dihitung. Kenapa mulai dari 0? Posisi menyatakan
seberapa jauh sebuah karakter dari awal. Karakter pertama berjarak 0
langkah. Hampir semua bahasa pemrograman menghitung dengan cara ini,
jadi ada gunanya membiasakan diri.

::: warn
`full[100]` pada string yang pendek adalah undefined behaviour. Program
bisa mencetak sampah, crash, atau tampak berjalan normal.
`full.at(100)` memeriksa posisinya dan menghentikan program dengan pesan
error.
:::

`[]` tidak memeriksa, karena pemeriksaan butuh sedikit waktu di setiap
akses, dan C++ membiarkanmu memutuskan apakah kamu mau membayarnya.
`at()` memeriksa. Dari `exercises/07/04-at.cpp`, sebuah kata lima huruf:

```cpp
std::string word = "Keiko";
std::cout << word.at(4) << "\n";
std::cout << word.at(5) << "\n";
std::cout << "not reached\n";
```

Output:

    o
    terminate called after throwing an instance of 'std::out_of_range'
      what():  basic_string::at: __n (which is 5) >= this->size() (which is 5)
    Aborted (core dumped)

Posisi 4 adalah huruf terakhir, `o`. Posisi 5 berada satu langkah
setelah akhir. Pesannya mengatakan persis itu: posisinya, 5, tidak lebih
kecil dari ukurannya, 5. Program berhenti di situ dan baris terakhir
tidak pernah dijalankan. `Aborted (core dumped)` berasal dari shell.
Pesan itu melaporkan bahwa program tidak berakhir dengan normal. Program
yang berhenti dengan pesan yang jelas jauh lebih mudah diperbaiki
daripada program yang terus berjalan dengan sampah. Bab 27 menunjukkan
cara menangkap error seperti itu alih-alih berhenti.

`+` membutuhkan setidaknya satu `std::string`. `"Level " + 5` bisa
di-compile tetapi melakukan hal yang sama sekali berbeda, karena teks
dalam tanda kutip saja bukan `std::string`. Ubah dulu angkanya menjadi
teks, seperti ditunjukkan di bawah.

Dari `exercises/07/05-text-plus-number.cpp`:

```cpp
std::cout << "[" << "Level " + 5 << "]\n";
std::cout << "[" << "Level " + std::to_string(5) << "]\n";

std::string label = "Level ";
label += std::to_string(5);
std::cout << "[" << label << "]\n";
```

Output:

    [ ]
    [Level 5]
    [Level 5]

Baris pertama mencetak satu spasi, bukan `Level 5`, dan g++ tidak
memberi warning. Dua baris lainnya mengubah angka menjadi teks dengan
`std::to_string`, lalu `+` menggabung dua potong teks.

*Detail; paragraf ini boleh kamu lewati pada bacaan pertama.* Teks dalam
tanda kutip adalah tipe teks dasar dari Bab 5, yang hanya tahu di mana
karakter pertamanya. `+ 5` menggeser posisi itu 5 karakter ke depan, ke
spasi setelah `Level`, dan pencetakan dimulai dari situ.

Dua potong teks dalam tanda kutip sama sekali tidak bisa digabung dengan
`+`. Dari `exercises/07/06-two-literals-error.cpp`:

    exercises/07/06-two-literals-error.cpp: In function ‘int main()’:
    exercises/07/06-two-literals-error.cpp:11:38: error: invalid operands of types ‘const char [8]’ and ‘const char [6]’ to binary ‘operator+’
       11 |     std::string greeting = "Hello, " + "Keiko";
          |                            ~~~~~~~~~ ^ ~~~~~~~
          |                            |           |
          |                            |           const char [6]
          |                            const char [8]

Tidak ada sisi yang berupa `std::string`, jadi tidak ada `+` yang bisa
menggabungkan keduanya. Perbaikannya adalah menjadikan salah satu
sisinya `std::string`. Menulis kedua potong itu sebagai satu teks,
`"Hello, Keiko"`, juga berhasil.

*Detail; paragraf ini boleh kamu lewati pada bacaan pertama.* `const
char [8]` adalah tipe dari `"Hello, "`: 8 karakter, tujuh yang terlihat
ditambah satu penanda akhir yang tidak terlihat. Di Bab 5, teks yang
sama jenisnya muncul sebagai `const char*`. Kedua nama itu
menggambarkan teks dalam tanda kutip: `const char [8]` adalah deretan
karakternya sendiri. Saat teks itu disimpan dengan `auto`, atau saat
sebuah angka ditambahkan kepadanya seperti di `"Level " + 5`, C++ hanya
memakai posisi karakter pertamanya, yaitu `const char*`.

## Membandingkan string

`==` bernilai benar kalau dua string punya karakter yang persis sama,
dan `!=` kalau keduanya berbeda. Dari `exercises/07/07-compare.cpp`:

```cpp
std::string password = "dragon7";

std::cout << std::boolalpha;
std::cout << (password == "dragon7") << "\n";
std::cout << (password == "Dragon7") << "\n";
std::cout << (password == "dragon7 ") << "\n";
std::cout << (password != "tiger") << "\n";
```

Output:

    true
    false
    false
    true

"Persis" berarti karakter demi karakter. `D` dan `d` adalah karakter
berbeda dengan kode yang berbeda, jadi `"Dragon7"` tidak cocok. Spasi di
akhir juga sebuah karakter. Kalau perbandingan yang kamu kira benar
ternyata salah, cetak kedua string di antara `[` dan `]`: spasi yang
tersembunyi jadi terlihat.

## Mencari dan memotong

Dari `exercises/07/02-search-and-cut.cpp`:

```cpp
std::string email = "budi@example.com";

auto at_sign = email.find('@');
std::string user = email.substr(0, at_sign);
std::string host = email.substr(at_sign + 1);
std::cout << "user: " << user << "\n";
std::cout << "host: " << host << "\n";

std::cout << std::boolalpha;
std::cout << "ends with .com: " << email.ends_with(".com") << "\n";
std::cout << "has a space: " << (email.find(' ') != std::string::npos) << "\n";

email.replace(0, at_sign, "arif");
std::cout << email << "\n";
```

Output:

    user: budi
    host: example.com
    ends with .com: true
    has a space: false
    arif@example.com

- `find` mengembalikan posisi kecocokan pertama. `rfind` mengembalikan
  posisi yang terakhir.
- `substr(start, count)` menyalin satu bagian. Tanpa `count`, bagian itu
  berlanjut sampai akhir string.
- `replace(start, count, text)` mengubah string itu sendiri.
- `starts_with` dan `ends_with` memberikan `bool`. Keduanya baru ada
  sejak C++20.

Telusuri dengan posisinya. Di `budi@example.com`, tanda `@` ada di
posisi 4. `substr(0, 4)` menyalin 4 karakter mulai dari posisi 0:
`budi`. `substr(5)` menyalin semuanya mulai dari posisi 5:
`example.com`. `+ 1` melompati `@` itu sendiri. `replace(0, 4, "arif")`
membuang 4 karakter `budi` dan meletakkan `arif` di tempatnya. Teks baru
boleh lebih panjang atau lebih pendek dari bagian yang digantinya.

Perhatikan bahwa angka kedua di `substr` dan `replace` adalah
**jumlah**, bukan posisi akhir. `substr(2, 3)` berarti "3 karakter mulai
dari posisi 2", bukan "dari posisi 2 sampai posisi 3".

Kalau `find` tidak menemukan apa-apa, ia mengembalikan nilai khusus
`std::string::npos`. `!=` berarti "tidak sama dengan", jadi
`email.find(' ') != std::string::npos` bernilai benar kalau ada spasi.
Periksa `npos` sebelum kamu memakai sebuah posisi. Bab 9 menunjukkan
caranya.

### Cara lain untuk mencari

`find` bisa mulai mencari dari posisi tertentu, dan bisa mencari
potongan teks selain satu karakter. Dari
`exercises/07/09-find-more.cpp`:

```cpp
std::string path = "home/budi/notes/todo.txt";

std::cout << "first /: " << path.find('/') << "\n";
std::cout << "second /: " << path.find('/', 5) << "\n";
std::cout << "last /: " << path.rfind('/') << "\n";
std::cout << "\"budi\" at: " << path.find("budi") << "\n";
std::cout << "no #: " << path.find('#') << "\n";
std::cout << "npos: " << std::string::npos << "\n";
```

Output:

    first /: 4
    second /: 9
    last /: 15
    "budi" at: 5
    no #: 18446744073709551615
    npos: 18446744073709551615

- `find('/', 5)` mulai di posisi 5, jadi ia melewati `/` di posisi 4
  dan menemukan yang berikutnya di posisi 9.
- `find("budi")` mengembalikan posisi tempat kecocokannya dimulai.
- `npos` adalah angka terbesar yang bisa disimpan tipe posisi. Tidak ada
  string sepanjang itu, jadi `npos` tidak mungkin menjadi posisi yang
  sungguhan.

Tipe posisi itu adalah `std::size_t`, tipe bilangan bulat yang tidak
bisa negatif. Bab 10 menjelaskannya lebih lanjut. Contoh-contoh di sini
menyimpan posisi dengan `auto`, jadi posisi itu mendapat tipe ini tanpa
perlu ditulis. Jangan simpan posisi di `int`: `npos` tidak muat dan
menjadi -1, dan membandingkan `int` itu dengan `std::string::npos`
memberi warning tentang signedness yang berbeda.

*Detail; paragraf ini boleh kamu lewati pada bacaan pertama.* `npos`
yang tidak diperiksa sering menyebabkan hasil yang aneh, bukan error
yang jelas. `npos + 1` berputar menjadi 0, jadi di contoh email tanpa
`@`, `email.substr(at_sign + 1)` akan menyalin seluruh string.

### Mengubah string di tempatnya

Dari `exercises/07/08-change-text.cpp`:

```cpp
std::string text = "Hello world";

text.insert(5, ",");
std::cout << text << "\n";

text.erase(0, 7);
std::cout << text << "\n";

std::string line(10, '-');
std::cout << line << "\n";

std::cout << std::boolalpha << "empty: " << text.empty() << "\n";
text.clear();
std::cout << "empty: " << text.empty() << ", size " << text.size() << "\n";
```

Output:

    Hello, world
    world
    ----------
    empty: false
    empty: true, size 0

| Fungsi | Melakukan |
|---|---|
| `insert(pos, text)` | menyisipkan teks di depan posisi `pos` |
| `erase(pos, count)` | membuang `count` karakter mulai dari `pos` |
| `replace(pos, count, text)` | membuang dan menyisipkan dalam satu langkah |
| `std::string(n, c)` | membuat string berisi `n` salinan karakter `c` |
| `empty()` | benar kalau ukurannya 0 |
| `clear()` | membuang semuanya |

`insert`, `erase`, `replace`, dan `clear` mengubah string tempat fungsi
itu dipanggil, jadi baris seperti `text.erase(0, 7);` sudah lengkap
dengan sendirinya. `substr` tidak mengubah apa pun: fungsi itu membuat
string baru dan membiarkan aslinya apa adanya. `text.substr(0, 5);` di
barisnya sendiri tidak berguna, karena string barunya langsung dibuang.
Simpan hasilnya, seperti di `std::string start = text.substr(0, 5);`,
atau cetak. g++ 15 memberi warning untuk baris seperti itu dengan
`ignoring return value`.

`std::string line(10, '-');` menulis nilai awal dengan cara keempat,
selain tiga cara di Bab 5: nilai di dalam tanda kurung diberikan ke
`std::string`, yang membuat teksnya dari nilai itu, di sini 10 salinan
`-`. Kurung kurawal tidak melakukan hal yang sama: `std::string
line{10, '-'};` membuat string yang hanya berisi dua karakter, karakter
berkode 10 dan `-`.

## Teks dan angka

Teks `"42"` dan angka `42` adalah dua hal yang berbeda. Dari
`exercises/07/03-numbers-and-text.cpp`:

```cpp
std::string typed = "42";
std::cout << typed + typed << "\n";

int number = std::stoi(typed);
std::cout << number + number << "\n";

double price = std::stod("12.75");
std::cout << price * 2 << "\n";

std::string label = "Level " + std::to_string(number);
std::cout << label << "\n";
```

Output:

    4242
    84
    25.5
    Level 42

`typed + typed` menggabung dua potong teks, jadi `"42"` dan `"42"`
menjadi `"4242"`. Setelah `std::stoi`, `+` yang sama menjumlahkan dua
angka. Tipelah yang menentukan apa yang dilakukan sebuah operator.

| Dari | Ke | Gunakan |
|---|---|---|
| string | `int` | `std::stoi(text)` |
| string | `double` | `std::stod(text)` |
| angka | string | `std::to_string(number)` |

`std::stoi("hello")` menghentikan program dengan error. Bab 27 membahas
cara menanganinya.

### Apa yang diterima oleh konversi

`std::stoi` membaca digit sebanyak mungkin dari awal, dan mengabaikan
sisanya. Dari `exercises/07/10-stoi-edges.cpp`:

```cpp
std::cout << std::stoi("42abc") << "\n";
std::cout << std::stoi("   7") << "\n";
std::cout << std::stoi("-15") << "\n";
std::cout << std::stoi("3.99") << "\n";
std::cout << std::to_string(3.5) << "\n";
std::cout << std::stoi("abc") << "\n";
std::cout << "not reached\n";
```

Output:

    42
    7
    -15
    3
    3.500000
    terminate called after throwing an instance of 'std::invalid_argument'
      what():  stoi
    Aborted (core dumped)

- `"42abc"` menghasilkan 42. Hurufnya diabaikan tanpa pesan apa pun.
- Spasi di awal dilewati, dan tanda minus dipahami.
- `"3.99"` menghasilkan 3. Titik bukan digit, jadi pembacaan berhenti
  di situ.
- `std::to_string(3.5)` menghasilkan `3.500000`, dengan enam desimal.
  Bab 8 menunjukkan cara memilih jumlah desimalnya.
- `"abc"` tidak punya digit di awal, jadi tidak ada angka yang bisa
  diberikan. Program berhenti dengan `invalid_argument`, dan
  `what(): stoi` menyebut fungsi yang gagal.

Jadi `std::stoi` longgar terhadap teks tambahan setelah angka, dan ketat
kalau tidak ada angka sama sekali. Itu penting saat teksnya berasal dari
pengguna. Bab 27 menunjukkan cara konversi yang lebih ketat.

## Catatan tentang karakter

`size()` sebenarnya menghitung **byte**. Huruf Latin dasar (a sampai z),
angka, dan tanda baca umum masing-masing memakan satu byte. Huruf
seperti `é` dan aksara seperti Jepang memakan dua byte atau lebih per
huruf dalam UTF-8, encoding yang dipakai Linux. Mencetaknya tidak ada
masalah, tetapi `size()` lebih besar dari perkiraanmu dan `[]` bisa
mengembalikan potongan sebuah karakter. Contoh di buku ini memakai huruf
Latin dasar di tempat yang terpengaruh oleh hal itu.

Dari `exercises/07/12-utf8.cpp`:

    Cafe: 4
    Café: 5

`Café` punya empat huruf tetapi lima byte, karena `é` memakan dua byte.
Terminal menyatukan kembali kedua byte itu saat mencetaknya, jadi
teksnya terlihat benar. Hanya kode yang menghitung atau mengindeks yang
menyadarinya.

### Huruf besar dan huruf kecil

`<cctype>` punya fungsi untuk satu karakter. `std::toupper(c)` memberi
versi huruf besar dari sebuah huruf, dan `std::tolower(c)` versi huruf
kecilnya. Karakter dasar lainnya, seperti digit dan tanda baca,
dikembalikan tanpa diubah. Dari
`exercises/07/11-chars.cpp`:

```cpp
std::string name = "budi";

name[0] = static_cast<char>(std::toupper(name[0]));
std::cout << name << "\n";

char last = static_cast<char>(std::toupper(name.back()));
std::cout << last << "\n";
std::cout << std::toupper('x') << "\n";
```

Output:

    Budi
    I
    88

Karena alasan sejarah, fungsi-fungsi ini menerima dan mengembalikan
`int`, bukan `char`. Karena itulah baris terakhir mencetak 88, kode
`X`, dan karena itu pula baris-baris lainnya memakai `static_cast<char>`
untuk mengubah hasilnya kembali menjadi karakter. Fungsi-fungsi ini
bekerja pada satu karakter setiap kali. Bab 10 menunjukkan loop yang
mendatangi setiap posisi sebuah string. Dengan `name[i]` sebagai ganti
`name[0]`, baris yang sama lalu mengubah setiap karakter.

Fungsi-fungsi ini hanya mengenal huruf Latin dasar. Jangan berikan
byte dari karakter seperti `é` kepadanya: kalau disimpan di `char`,
byte-byte itu adalah angka negatif, dan bagi fungsi-fungsi ini angka
negatif, kecuali satu nilai khusus, adalah undefined behaviour. Untuk
teks yang mungkin berisi karakter seperti itu, ubah dulu:
`std::toupper(static_cast<unsigned char>(c))`. Dengan begitu `é`
dibiarkan apa adanya.

::: try-this
Di `exercises/07/02-search-and-cut.cpp`, ganti email-nya dengan yang
nama penggunanya lebih panjang. Apakah sisanya tetap bekerja? Lalu hapus
`@`-nya dan lihat apa yang dicetak. `find` lalu mengembalikan `npos`,
jadi `substr(0, at_sign)` dan `replace(0, at_sign, "arif")` mengambil
semuanya sampai akhir. Paragraf *Detail* tentang `npos + 1` di "Cara
lain untuk mencari" menjelaskan baris `host`.
:::

::: try-this
Di `exercises/07/01-strings.cpp`, cetak `full.size() - 1` dan
`full[full.size() - 1]`. Bandingkan dengan `full.back()`. Lalu coba
`full.at(full.size())` dan baca pesannya.
:::

::: try-this
Di `exercises/07/10-stoi-edges.cpp`, tambahkan baris berisi
`std::stoi("99999999999")`, angka yang terlalu besar untuk `int`.
Letakkan sebelum baris `"abc"`. Apa kata error-nya kali ini?
:::

## PR

::: homework
### Soal 1 — Nama pengguna

Buka `exercises/07/homework/01-username.cpp`. Susun nama pengguna dari
huruf pertama nama depan, nama belakang, dan dua digit terakhir
tahunnya: `bsantoso09`.

### Soal 2 — Nama file

Buka `exercises/07/homework/02-file-name.cpp`. Pecah
`holiday.photo.jpg` menjadi nama `holiday.photo` dan ekstensi `jpg`.

### Soal 3 — Sensor

Buka `exercises/07/homework/03-censor.cpp`. Ganti kata rahasia di dalam
teks dengan bintang sebanyak jumlah karakternya.

### Tantangan — Menukar nama

Buka `exercises/07/homework/04-swap-names.cpp`. Ubah `Tanaka, Keiko`
menjadi `Keiko Tanaka`. Programnya harus bekerja untuk nama apa pun yang
ditulis sebagai `Last, First` (nama belakang, koma, nama depan).
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](07-strings-solutions.html).
