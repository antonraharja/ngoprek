# 13. Reference dan const

Bab ini menjawab satu pertanyaan: saat kamu memberikan variabel ke
sebuah fungsi, apakah fungsi itu mendapat variabelnya atau salinannya?

Jawabannya menentukan dua hal. Bisakah fungsi itu mengubah variabelmu?
Dan apakah komputer harus menyalin nilainya dulu, yang untuk teks
panjang atau daftar sejuta angka memakan waktu dan memori? C++
membiarkanmu memilih, untuk setiap parameter, dan pilihan itu ditulis
di tipenya.

## Secara default, salinan

```cpp
void heal_copy(int health) {
    health += 20;
}

void heal(int& health) {
    health += 20;
}

int main() {
    int health = 50;
    heal_copy(health);
    std::cout << "after heal_copy: " << health << "\n";
    heal(health);
    std::cout << "after heal: " << health << "\n";
```

    after heal_copy: 50
    after heal: 70

`heal_copy` menerima **salinan** (copy). Yang diubahnya adalah salinan
itu, yang hilang ketika fungsinya berakhir. Variabel di `main` tidak
tersentuh.

`heal` punya `&` setelah tipenya. Parameternya adalah **reference**:
nama lain untuk variabel milik pemanggil. Apa yang dilakukan fungsi
terhadapnya terjadi pada variabel aslinya.

Bab 12 menunjukkan bahwa setiap panggilan mendapat variabelnya sendiri.
Untuk `heal_copy`, artinya sebuah `int` baru bernama `health` dibuat,
dan 50 disalin ke dalamnya. Sekarang ada dua variabel bernilai 50, satu
di `main` dan satu di `heal_copy`. Menambah 20 mengubah yang kedua.
Ketika fungsinya kembali, variabel kedua itu dihancurkan, dan 70-nya
hilang.

Untuk `heal`, tidak ada `int` baru yang dibuat. Nama `health` di dalam
fungsi merujuk ke variabel milik `main` itu sendiri. Hanya ada satu
variabel, dan akhirnya berisi 70.

Menyalin secara default adalah pilihan yang aman. Ketika kamu memanggil
sebuah fungsi, kamu bisa yakin fungsi itu tidak mengubah variabelmu,
kecuali tipe parameternya menyebut `&`. Kamu bisa melihatnya dari
deklarasinya saja, tanpa membaca isinya.

Contoh klasiknya adalah menukar dua nilai. Dengan salinan, fungsinya
menukar dua variabel miliknya sendiri dan tidak ada yang lain:

```cpp
void swap_copies(int a, int b) {
    int old_a = a;
    a = b;
    b = old_a;
}

void swap_values(int& a, int& b) {
    int old_a = a;
    a = b;
    b = old_a;
}

int main() {
    int left = 1;
    int right = 2;
    swap_copies(left, right);
    std::cout << "after swap_copies: " << left << " " << right << "\n";
    swap_values(left, right);
    std::cout << "after swap_values: " << left << " " << right << "\n";
```

    after swap_copies: 1 2
    after swap_values: 2 1

Kedua fungsi punya isi yang persis sama. Hanya tipe parameternya yang
berbeda, dan karena itu hasilnya juga berbeda. Standard library sudah menyediakan
fungsi ini sebagai `std::swap`, di `<utility>`.

## Apa itu reference

```cpp
int score = 10;
int& same = score;
int copy = score;

same += 5;
copy += 100;

std::cout << "score " << score << ", same " << same << ", copy " << copy << "\n";
```

    score 15, same 15, copy 110

`same` dan `score` adalah dua nama untuk satu tempat di memori. `copy`
punya tempatnya sendiri. Reference harus dihubungkan saat dibuat, dan
tetap terhubung ke variabel yang sama.

Bayangkan memori sebagai deretan kotak. `score` adalah satu kotak.
`copy` adalah kotak kedua, yang menerima salinan isi kotak pertama.
`same` sama sekali bukan kotak. Ia label kedua yang ditempel di kotak
`score`. Apa pun yang kamu lakukan lewat salah satu label terjadi pada
kotak yang sama.

"Tetap terhubung" punya akibat yang mengejutkan banyak orang. `=`
dengan reference di sebelah kiri tidak memindahkan labelnya. Ia
menyalin sebuah nilai ke dalam kotak:

```cpp
int keiko = 10;
int arif = 20;
int& player = keiko;

player = arif;
player += 1;

std::cout << "keiko " << keiko << ", arif " << arif << "\n";
```

    keiko 21, arif 20

`player = arif;` tidak membuat `player` menjadi nama untuk `arif`.
Pernyataan itu menyimpan 20 di variabel yang dinamai `player`, yaitu
`keiko`. Lalu `+= 1` membuatnya 21. `arif` tidak pernah disentuh. Tidak
ada cara untuk menghubungkan reference ke variabel lain belakangan, dan
karena itulah reference harus dihubungkan saat dibuat: `int& player;`
saja tidak bisa di-compile.

Reference juga harus dihubungkan ke sebuah variabel, sesuatu yang punya
tempat di memori. Coba berikan angka biasa ke `heal`:

```cpp
void heal(int& health) {
    health += 20;
}

int main() {
    heal(50);
    return 0;
}
```

    exercises/13/06-no-variable.cpp: In function ‘int main()’:
    exercises/13/06-no-variable.cpp:12:10: error: cannot bind non-const lvalue reference of type ‘int&’ to an rvalue of type ‘int’
       12 |     heal(50);
          |          ^~
    exercises/13/06-no-variable.cpp:7:16: note: initializing argument 1 of ‘void heal(int&)’
        7 | void heal(int& health) {
          |           ~~~~~^~~~~~

Kata-katanya teknis, tetapi artinya sederhana. **Lvalue** adalah
sesuatu yang punya tempat di memori, misalnya variabel. Ia bisa berdiri
di sebelah kiri `=`. **Rvalue** adalah nilai tanpa tempat, misalnya
angka 50 atau hasil `a + b`. `heal` membutuhkan tempat untuk menulis
`health` yang baru, dan `50` tidak punya tempat. `note` menunjuk ke
parameter yang menyebabkan masalahnya.

## Reference const

Menyalin sebuah `int` hampir tanpa biaya. Menyalin teks sejuta karakter
tidak. Reference menghindari penyalinan itu, tetapi juga mengizinkan
fungsi mengubah aslinya. `const` mencabut izin itu:

```cpp
int count_letter(const std::string& text, char wanted) {
    int count = 0;
    for (char letter : text) {
        if (letter == wanted) {
            ++count;
        }
    }
    return count;
}

int main() {
    std::string story = "the cat sat on the mat";
    std::cout << count_letter(story, 't') << "\n";
    std::cout << count_letter("tattoo", 't') << "\n";
    return 0;
}
```

`const std::string&` berarti: jangan salin, dan berjanji tidak mengubah.
Compiler memastikan kamu menepati janji itu. Tipe ini juga menerima teks
yang diketik langsung di dalam panggilan, seperti
`count_letter("tattoo", 't')`, sedangkan `&` biasa tidak.

    5
    3

Untuk `count_letter("tattoo", 't')`, tidak ada variabel `std::string`
yang bisa dihubungkan. Compiler membuat string sementara dari teks dalam
tanda kutip itu, menghubungkan `text` ke string itu, dan
menghancurkannya sesudah panggilan. Itu diizinkan untuk reference
`const`, karena fungsinya tidak bisa menulis ke string sementara itu.
Untuk `&` biasa, itu ditolak, seperti pada `heal(50)`, karena perubahan
pada string sementara akan hilang tanpa ada yang menyadarinya.

Janji itu diperiksa. Fungsi yang menerima reference `const` lalu
mencoba mengubahnya tidak bisa di-compile:

```cpp
#include <string>

void shout(const std::string& text) {
    text += "!";
}

int main() {
    std::string word = "goal";
    shout(word);
    return 0;
}
```

Baris-baris pertama dari pesannya (dipendekkan):

    exercises/13/07-const-promise.cpp: In function ‘void shout(const std::string&)’:
    exercises/13/07-const-promise.cpp:10:10: error: no match for ‘operator+=’ (operand types are ‘const std::string’ {aka ‘const std::__cxx11::basic_string<char>’} and ‘const char [2]’)
       10 |     text += "!";
          |     ~~~~~^~~~~~
    exercises/13/07-const-promise.cpp:10:10: note: there are 5 candidates

Pesannya panjang, karena `std::string` punya nama asli yang panjang.
Cari kata-kata yang penting: tipe operand-nya adalah `const std::string`
dan `const char [2]`. Yang kedua adalah teks berkutip `"!"`: dua
karakter, `!` dan penanda akhir tak terlihat dari Bab 7. Tidak ada `+=`
untuk string `const`, karena `+=` mengubahnya. Baris-baris sesudah error
pertama mendaftar fungsi-fungsi `+=` yang memang ada dan menjelaskan
mengapa masing-masing tidak cocok. Biasanya kamu bisa berhenti membaca
setelah dua baris pertama.

Inilah jenis compiler error yang paling berguna. Kesalahannya ditemukan
ketika kamu mem-build programnya, bukan oleh pengguna berminggu-minggu
kemudian, dan pesannya menunjuk ke baris yang tepat.

## Mana yang dipakai

| Parameter | Dipakai untuk |
|---|---|
| `int x` | nilai kecil: `int`, `double`, `bool`, `char` |
| `const std::string& x` | membaca string; nanti juga vector (Bab 14) dan tipe buatanmu sendiri (Bab 17) |
| `std::string& x` | mengubah variabel milik pemanggil |

Mengapa tidak memberikan semuanya sebagai reference `const`? Untuk nilai
kecil, salinan sama murahnya dengan reference, atau lebih murah.
Reference diberikan sebagai alamat variabelnya, dan setiap pemakaian di
dalam fungsi harus mengikuti alamat itu. Sebuah `int` tidak lebih besar
dari sebuah alamat. Menyalinnya adalah hal paling sederhana yang bisa
dilakukan komputer.

Untuk `std::string`, menyalin berarti meminta memori baru dan menyalin
setiap karakter. Untuk teks beberapa huruf itu cepat, tetapi tidak
pernah gratis, dan di dalam loop biayanya menumpuk. `const&` biayanya
sama, berapa pun panjang teksnya.

Lebih baik mengembalikan hasil daripada mengubah parameter.
`score = with_bonus(score, 50);` menunjukkan perubahannya di baris yang
memanggil. `add_bonus(score, 50);` menyembunyikannya.

```cpp
int with_bonus(int score, int bonus) {
    return score + bonus;
}

void add_bonus(int& score, int bonus) {
    score += bonus;
}

int main() {
    int a = 100;
    a = with_bonus(a, 50);
    int b = 100;
    add_bonus(b, 50);
    int c = with_bonus(100, 50);
    std::cout << a << " " << b << " " << c << "\n";
```

    150 150 150

Ketiganya menghasilkan 150, tetapi cara membacanya berbeda.
`a = with_bonus(a, 50);` mengatakan di baris yang memanggil bahwa `a`
berubah. `add_bonus(b, 50);` terlihat sama seperti panggilan yang hanya
membaca `b`; kamu harus mengenal fungsinya untuk tahu bahwa `b` berubah.
Dan hanya `with_bonus` yang bisa dipakai dengan angka biasa, seperti
untuk `c`, atau di tengah sebuah perhitungan.

Pakai reference yang bukan `const` kalau mengubah variabel pemanggil
memang tujuan utama fungsinya, seperti pada `swap`, atau pada `order`
dari Soal 3 PR, atau kalau object-nya besar dan kamu hanya mengubah
sebagian kecilnya.

## std::string_view

`std::string_view` dibuat untuk membaca teks. Ia adalah nilai kecil yang
mengatakan "teks ini, dari sini sampai sana", siapa pun pemiliknya:

```cpp
bool is_command(std::string_view text) {
    return text.starts_with('/');
}

int main() {
    std::string typed = "/help me";
    std::cout << std::boolalpha;
    std::cout << is_command(typed) << "\n";
    std::cout << is_command("hello") << "\n";
    return 0;
}
```

    true
    false

Ia bekerja dengan `std::string` dan dengan teks dalam tanda kutip, tidak
pernah menyalin karakternya, dan diberikan tanpa `&`. Ia punya `size`,
`find`, `substr`, dan sebagian besar fungsi pembaca lain milik
`std::string`.

Di dalamnya, sebuah `std::string_view` hanyalah dua angka: tempat teks
itu mulai di memori, dan berapa karakter panjangnya. Menyalin sebuah
view menyalin kedua angka itu, bukan teksnya. Karena itulah view
diberikan sebagai nilai, seperti `int`.

`substr` pada sebuah view mengembalikan view lain ke bagian dari teks
yang sama. Tidak ada karakter yang disalin:

```cpp
std::string_view first_word(std::string_view text) {
    auto space = text.find(' ');
    if (space == std::string_view::npos) {
        return text;
    }
    return text.substr(0, space);
}

int main() {
    std::string line = "copy this text";
    std::string_view word = first_word(line);
    std::cout << "[" << word << "] has " << word.size() << " characters\n";
    std::cout << "[" << first_word("single") << "]\n";

    std::string owned{word};
    owned += "!";
    std::cout << owned << " " << line << "\n";
```

    [copy] has 4 characters
    [single]
    copy! copy this text

`first_word` mengembalikan view ke empat karakter pertama `line`. Kalau
kamu butuh string milikmu sendiri, untuk disimpan atau diubah, buat
string dari view itu: `std::string owned{word};`. Lalu `owned` punya
salinan karakternya sendiri, dan menambahkan `!` tidak memengaruhi
`line`.

`find` pada sebuah view mengembalikan `std::string_view::npos` kalau
tidak menemukan apa-apa, ide yang sama dengan `std::string::npos` di
Bab 7.

`std::string_view` tidak memiliki teksnya. Pakai untuk parameter.
Jangan menyimpannya setelah string yang dilihatnya sudah tidak ada. Akhir bagian berikutnya
menunjukkan apa yang terjadi kalau itu dilanggar.

| Kamu ingin | Pakai |
|---|---|
| membaca teks di dalam fungsi | `std::string_view` atau `const std::string&` |
| mengubah teks milik pemanggil | `std::string&` |
| menyimpan teks untuk dipakai nanti | `std::string` |
| mengembalikan teks baru | `std::string` |

## Reference yang hidup lebih lama dari variabelnya

Jangan pernah mengembalikan reference ke variabel milik fungsi itu
sendiri:

```cpp
const std::string& broken() {
    std::string text = "hello";
    return text;
}
```

    exercises/13/09-dangling.cpp: In function ‘const std::string& broken()’:
    exercises/13/09-dangling.cpp:12:12: warning: reference to local variable ‘text’ returned [-Wreturn-local-addr]
       12 |     return text;
          |            ^~~~
    exercises/13/09-dangling.cpp:11:17: note: declared here
       11 |     std::string text = "hello";
          |                 ^~~~

`text` dihancurkan ketika fungsinya berakhir, jadi reference-nya
menunjuk ke sesuatu yang sudah tidak ada. Ini disebut **dangling
reference**, dan memakainya adalah undefined behaviour. Program ini
menanyakan ukuran string lewat dangling reference itu:

```bash
./dangling
```

Output:

    Segmentation fault (core dumped)

Di sini programnya crash. Bisa saja program itu malah mencetak angka
yang salah, atau 5 karena kebetulan, lalu gagal di hari lain. Undefined
behaviour berarti aturan C++ tidak lagi mengatakan apa yang dilakukan
program. Karena itulah compiler memberi warning. Perlakukan warning itu
sebagai error.

Perbaikannya adalah mengembalikan nilai: `std::string fine() { ... }`.
Compiler pandai menghindari penyalinan di situ. Ia membangun string itu
langsung di tempat yang diinginkan pemanggil.

Mengembalikan reference boleh saja kalau variabelnya hidup lebih lama
dari panggilannya. Fungsi yang menerima reference lalu mengembalikan
reference yang sama itu aman kalau pemanggilnya memberikan variabel,
karena variabel itu masih ada. Parameter `const&` juga menerima nilai
sementara, seperti `"hello"` atau hasil fungsi lain. Nilai itu
dihancurkan di akhir barisnya, jadi reference yang dikembalikan tidak
boleh disimpan. Fungsi yang mengembalikan reference ke variabel
lokalnya sendiri tidak pernah aman.

Masalah yang sama ada pada `std::string_view`, dan di sini compiler
tidak memberi warning. View ke string yang sudah dihancurkan adalah
**dangling view**. `make_name` mengembalikan string baru. Tidak ada
yang menyimpan string itu, jadi ia dihancurkan di akhir baris, dan
`name` tinggal melihat memori yang tidak lagi berisi teksnya:

```cpp
std::string make_name() {
    return "Keiko Tanaka, class 10A";
}

int main() {
    std::string_view name = make_name();
    std::cout << "[" << name << "]\n";

    std::string kept = make_name();
    std::string_view safe = kept;
    std::cout << "[" << safe << "]\n";
    return 0;
}
```

Program ini ada di `exercises/13/12-dangling-view.cpp`. Di komputer yang
dipakai untuk buku ini, baris pertama mencetak karakter acak diikuti
`ass 10A]`, dan bagian acaknya berubah setiap kali dijalankan. Baris
kedua benar, `[Keiko Tanaka, class 10A]`, karena `kept` masih ada selama
`safe` dipakai. Aturannya: string-nya harus disimpan di variabel yang
hidup setidaknya selama view-nya.

View ke teks dalam tanda kutip, seperti `first_word("single")`, aman,
karena teks dalam tanda kutip ada selama program berjalan.

::: try-this
Hapus `&` dari `heal` di `exercises/13/01-copy-or-reference.cpp` dan
jalankan. Lalu kembalikan dan panggil `heal(50)`. Baca error-nya: tidak
ada variabel yang bisa dihubungkan.
:::

::: try-this
Di `exercises/13/11-two-names.cpp`, tambahkan `arif += 5;` di akhir dan
cetak keduanya lagi. Apakah `player` ikut berubah? Lalu ubah
`int& player = keiko;` menjadi `int player = keiko;` dan tebak
output-nya sebelum kamu menjalankannya.
:::

## PR

::: homework
### Soal 1 — Menambah bonus

Buka `exercises/13/homework/01-add-bonus.cpp`. Program ini seharusnya
mencetak 150 tetapi mencetak 100. Perbaiki dengan satu karakter.

### Soal 2 — Parameter yang tepat

Buka `exercises/13/homework/02-right-parameter.cpp`. Program ini sudah
bekerja. Untuk setiap fungsi, putuskan apakah tipe parameternya pilihan
terbaik, dan ubah yang bukan. Kalau tipe parameter yang baru
membutuhkannya, kamu boleh juga mengubah isi fungsinya. Output-nya harus
tetap sama.

### Soal 3 — Mengurutkan

Buka `exercises/13/homework/03-order.cpp`. Tulis `order(a, b)`, yang
menukar dua variabel milik pemanggil kalau yang pertama lebih besar.

### Tantangan — Trim

Buka `exercises/13/homework/04-trim.cpp`. Kembalikan sebuah teks tanpa
spasi di kedua ujungnya. `std::string_view` punya `remove_prefix(n)` dan
`remove_suffix(n)`, yang memperkecil view-nya tanpa menyentuh teksnya.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](13-references-solutions.html).
