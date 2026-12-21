# 23. Membersihkan, menyalin, dan memindahkan

Kamu sudah melihat bahwa destructor berjalan sendiri di kurung kurawal
penutup. Bab ini memanfaatkannya untuk segala macam pembersihan, dan
menjelaskan apa yang terjadi saat object disalin atau dipindahkan.

Bab ini punya tiga gagasan yang kamu perlukan untuk sisa buku: destructor
yang membersihkan (RAII), perbedaan antara menyalin dan memindahkan,
dan rule of zero, yang mengatakan bahwa sebagian besar class tidak
memerlukan satu pun fungsi khusus yang ditunjukkan di sini. Dua bagian
hanya menambah detail: bagian "std::move tidak selalu memindahkan" dan
paragraf tentang copy elision. Keduanya diberi tanda; lewati saja pada
bacaan pertama kalau bab ini terasa berat. PR-nya tidak memerlukan
keduanya.

## RAII

Banyak hal harus dikembalikan setelah dipakai: memori, file, koneksi
jaringan. Cara C++ adalah mengikatnya ke sebuah object:

- **constructor** mengambil sumber dayanya
- **destructor** mengembalikannya

Ini disebut **RAII**, singkatan dari "resource acquisition is
initialization". Namanya rumit, tetapi gagasannya sederhana: pembersihan
tidak mungkin terlupa.

```cpp
class Section {
public:
    explicit Section(std::string title) : title_(std::move(title)) {
        std::cout << "<" << title_ << ">\n";
    }
    ~Section() { std::cout << "</" << title_ << ">\n"; }

    Section(const Section&) = delete;
    Section& operator=(const Section&) = delete;

private:
    std::string title_;
};

void report(int score) {
    Section section("report");
    if (score < 0) {
        std::cout << "no score\n";
        return;
    }
    std::cout << "score " << score << "\n";
}
```

Memanggil `report(10)` dan `report(-1)` menghasilkan:

    <report>
    score 10
    </report>
    <report>
    no score
    </report>

Panggilan kedua keluar lebih awal dengan `return`, dan baris penutupnya
tetap dicetak. Hal yang sama berlaku saat sebuah error membuat program
keluar dari fungsi, seperti di Bab 27.

Selama ini kamu sudah memakai RAII. `std::vector` dan `std::string`
melepaskan memorinya dengan cara ini, `std::unique_ptr` melepaskan
object-nya, dan di Bab 28 sebuah file menutup dirinya sendiri.

`= delete` melarang penyalinan. Dua salinan dari satu `Section` akan
mencetak baris penutupnya dua kali.

Mengapa ini lebih baik daripada menulis pembersihannya sendiri? Tanpa
RAII, setiap jalan keluar dari sebuah fungsi butuh baris pembersihannya
sendiri: setiap `return`, akhir fungsi, dan setiap error. Setiap kali
ada yang menambahkan `return`, ia harus ingat. Dengan RAII,
pembersihannya ditulis sekali, di destructor, dan compiler menyisipkan
pemanggilannya di setiap jalan keluar.

### Penjaga untuk std::cout

Sumber daya tidak harus berupa memori. Apa pun yang harus dikembalikan
seperti semula juga termasuk sumber daya. `std::cout.precision(n)` mengatur berapa digit
yang didapat sebuah `double`, dengan menghitung digit di depan dan di
belakang titik bersama-sama, dan pengaturan itu bertahan sampai ada
yang mengubahnya kembali. Fungsi yang mengubahnya untuk output-nya
sendiri sebaiknya memulihkannya. Penjaga ini melakukannya:

```cpp
class Precision {
public:
    explicit Precision(int digits) : old_(std::cout.precision(digits)) {}
    ~Precision() { std::cout.precision(old_); }

    Precision(const Precision&) = delete;
    Precision& operator=(const Precision&) = delete;

private:
    std::streamsize old_;
};

void print_price(double price) {
    Precision guard(4);
    std::cout << "price: " << price << "\n";
}

int main() {
    double pi = 3.14159265;
    std::cout << pi << "\n";
    print_price(12.3456);
    std::cout << pi << "\n";
```

    3.14159
    price: 12.35
    3.14159

`std::cout.precision(digits)` memasang nilai baru dan mengembalikan
nilai lama, yang disimpan constructor di `old_`. Tipenya,
`std::streamsize`, adalah tipe bilangan bulat yang dipakai library
stream untuk ukuran dan presisi. Destructor memasangnya kembali. Dengan 4 digit, 12.3456 menjadi `12.35`: dua digit
di depan titik dan dua di belakangnya. Nilai bawaannya 6, yang
menghasilkan `3.14159`. Tanpa penjaga itu, pengaturan dari
`print_price` masih berlaku setelah fungsi itu selesai. Pemanggil
akan melihat perubahan yang tidak pernah dimintanya.

Class yang tugasnya hanya membatalkan sesuatu di akhir sebuah blok
disebut **guard** (penjaga). PR punya satu lagi.

## Menyalin

Untuk tipe biasa, salinan adalah object kedua yang berdiri sendiri.
Mengubah yang satu tidak mengubah yang lain. Compiler menuliskan proses
penyalinan untuk struct dan class buatanmu dengan menyalin setiap
member.

```cpp
struct Team {
    std::string name;
    std::vector<std::string> members;
};

int main() {
    Team red{"Red", {"Keiko", "Arif"}};
    Team blue = red;  // a copy of each member
    blue.name = "Blue";
    blue.members.push_back("Sari");

    std::cout << red.name << ": " << red.members.size() << " members\n";
    std::cout << blue.name << ": " << blue.members.size() << " members\n";
    return 0;
```

    Red: 2 members
    Blue: 3 members

`blue` dimulai sebagai salinan `red`: string-nya sendiri berisi "Red"
dan vector-nya sendiri berisi dua nama. Lalu `blue` berubah. `red` tidak
terpengaruh. Ini bisa terjadi karena `std::string` dan `std::vector`
tahu cara menyalin dirinya sendiri, dan penyalinan `Team` buatan
compiler hanya meminta setiap member menyalin dirinya.

Fungsi yang melakukannya adalah **copy constructor**,
`Note(const Note&)` untuk class `Note`, dan untuk object yang sudah
ada, **copy assignment**, `operator=`. Mana yang berjalan bergantung
pada apakah tujuannya sudah ada:

```cpp
class Note {
public:
    explicit Note(std::string text) : text_(std::move(text)) {}

    Note(const Note& other) : text_(other.text_) {
        std::cout << "copy constructor: " << text_ << "\n";
    }

    Note& operator=(const Note& other) {
        std::cout << "copy assignment: " << text_ << " becomes " << other.text_ << "\n";
        text_ = other.text_;
        return *this;
    }

private:
    std::string text_;
};

int main() {
    Note a("buy rice");
    Note b = a;       // a new object: constructor
    Note c("call Arif");
    c = a;            // c exists already: assignment
```

    copy constructor: buy rice
    copy assignment: call Arif becomes buy rice

`Note b = a;` terlihat seperti assignment, tetapi `b` sedang dibuat,
jadi constructor-lah yang berjalan. `c = a;` mengubah object yang sudah
ada, jadi assignment-lah yang berjalan. Assignment punya pekerjaan lebih
banyak: ia harus mengganti isi yang lama. Tanda `=` saja tidak memberi
tahu yang mana; tanyakan apakah ada object baru yang sedang dibuat.

### Saat penyalinan buatan compiler salah

Menyalin setiap member sudah benar kalau setiap member menyalin dirinya
dengan benar. Pointer biasa tidak. Menyalin pointer berarti menyalin
alamatnya, bukan object yang ditunjuknya. Akibatnya dua object menunjuk
ke memori yang sama:

```cpp
class Scores {
public:
    explicit Scores(std::size_t count) : data_(new int[count]{}), count_(count) {}
    ~Scores() { delete[] data_; }

    void set(std::size_t index, int value) { data_[index] = value; }
    int get(std::size_t index) const { return data_[index]; }

private:
    int* data_;
    std::size_t count_;
};

int main() {
    Scores today(3);
    Scores copy = today;  // copies the pointer, not the numbers
    copy.set(0, 99);
    std::cout << "today[0] is " << today.get(0) << std::endl;
    return 0;
}  // both destructors delete the same memory
```

`new int[count]{}` meminta `count` buah `int` berdampingan dari heap,
semuanya diisi 0 oleh `{}`, dan mengembalikan pointer ke yang pertama.
`data_[index]` mencapai elemen di posisi itu, seperti pada vector,
tetapi tanpa pemeriksaan apa pun. Memori dari `new[]` harus
dikembalikan dengan `delete[]`, lengkap dengan kurung sikunya. Ini gaya
lama dari Bab 22; kamu cukup mengenalinya.

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o shallow-copy exercises/23/07-shallow-copy.cpp
./shallow-copy
```

Output:

    today[0] is 99
    free(): double free detected in tcache 2
    Aborted (core dumped)

Ada dua hal yang salah. Pertama, `copy.set(0, 99)` ikut mengubah
`today`, karena keduanya memakai angka-angka yang sama. Kedua, di akhir
`main` kedua destructor menjalankan `delete[]` pada alamat yang sama.
Melepaskan memori dua kali adalah undefined behaviour. Di sini library C
menyadarinya dan menghentikan program dengan `Aborted`. Library itu
tidak selalu menyadarinya. Di pesan itu, `free()` adalah fungsi library
C yang mengembalikan memori, dan `tcache` adalah nama salah satu daftar
internalnya untuk memori yang bebas. Yang perlu kamu perhatikan hanya
kata `double free`: memori yang sama dilepaskan dua kali.

Salinan seperti ini disebut salinan **shallow** (dangkal): pointer-nya
disalin, data di belakangnya dipakai bersama. Salinan **deep** (dalam)
membuat data baru untuk salinannya. `std::vector` dan `std::string`
membuat salinan deep, dan itu satu alasan lagi untuk memakai keduanya
sebagai ganti pointer dan `new[]`.

## Memindahkan

Menyalin vector dengan sejuta elemen berarti menyalin sejuta elemen.
Sering kali yang asli tidak diperlukan lagi sesudahnya. Kalau begitu,
cukup serahkan memorinya. Itulah **move**:

```cpp
std::vector<std::string> names = {"Keiko", "Arif", "Sari"};

std::vector<std::string> copy = names;
std::cout << "after copy: " << names.size() << " and " << copy.size() << "\n";

std::vector<std::string> moved = std::move(names);
std::cout << "after move: moved has " << moved.size() << "\n";

names = {"Budi"};
std::cout << "names was filled again: " << names.size() << "\n";
```

    after copy: 3 and 3
    after move: moved has 3
    names was filled again: 1

`std::move(names)` sendiri tidak memindahkan apa pun. Artinya: "kamu
boleh mengambil isinya, aku sudah selesai memakainya". Yang boleh kamu
lakukan dengan `names` sesudahnya: memberinya nilai baru, atau
membiarkannya dihancurkan. Jangan mengandalkan isinya.

Apa yang terjadi di dalamnya? Vector adalah object kecil yang menyimpan
pointer ke elemen-elemennya di heap, ditambah ukuran dan capacity-nya.
Penyalinan meminta potongan memori heap yang baru dan menyalin setiap
elemen ke sana. Move hanya menyalin pointer, ukuran, dan capacity, lalu
membuat milik vector yang lama menjadi kosong. Elemen-elemennya sendiri
tetap di tempatnya. Itulah sebabnya biaya move sama untuk 3 elemen dan
untuk 50 juta elemen.

Perbedaan waktunya, untuk 50 juta angka di satu komputer:

    copy: 55937.1 microseconds
    move: 0.045 microseconds

Fungsi yang melakukan ini adalah **move constructor**, `Name(Name&&)`,
dan **move assignment**, `operator=(Name&&)`, dengan `Name` sebagai nama
class-nya. `&&` berarti "reference ke
sesuatu yang boleh dibongkar". Kamu akan jarang menulis keduanya
sendiri. Tipe-tipe standard library sudah memilikinya, dan compiler
menuliskannya untuk class buatanmu dengan me-move setiap member. Kalau
kamu memang menulis move constructor, beri tanda `noexcept`, janji
bahwa ia tidak bisa gagal: `Name(Name&&) noexcept`. Bagian Detail di
bawah menunjukkan mengapa vector memedulikan janji itu.

### Mengapa nilai sementara dipindahkan tanpa diminta

Compiler hanya memindahkan dengan sendirinya kalau ia yakin tidak ada
yang akan melihat object itu lagi. Nilai sementara, seperti hasil
pemanggilan fungsi, tidak punya nama, jadi tidak ada yang bisa
melihatnya. Variabel yang punya nama bisa saja dipakai di baris
berikutnya, jadi compiler menyalinnya, kecuali kamu menulis `std::move`
dan berjanji tidak akan memakainya.

| Sumber | Salin atau pindahkan? |
|---|---|
| variabel bernama, `b = a` | salin |
| `b = std::move(a)` | pindahkan |
| nilai sementara ke object baru, `auto b = make_names();` | tidak ada sama sekali |
| nilai sementara ke object yang sudah ada, `b = make_names();` | pindahkan |
| variabel lokal di `return result;` | pindahkan, atau tidak ada sama sekali |
| `std::move` dari object `const` | salin |

### std::move tidak selalu memindahkan

*Detail; bagian ini boleh kamu lewati pada bacaan pertama.*

Baris terakhir tabel itu sering mengejutkan. Move mengubah sumbernya:
isinya diambil. Object `const` tidak boleh diubah, jadi isinya tidak
bisa dipindahkan. `std::move` tetap bisa di-compile, dan yang berjalan
justru copy constructor:

```cpp
struct Big {
    Big() = default;
    Big(const Big&) { std::cout << "copy\n"; }
    Big(Big&&) noexcept { std::cout << "move\n"; }  // noexcept: cannot fail
};

int main() {
    Big normal;
    const Big fixed;

    std::vector<Big> box;
    box.reserve(2);  // room for two, so the vector does not grow in between
    box.push_back(std::move(normal));
    box.push_back(std::move(fixed));  // const cannot be moved from
```

    move
    copy

`Big` mencetak constructor mana yang berjalan. `noexcept` menjanjikan
bahwa move-nya tidak bisa gagal. Saat vector membesar, ia hanya
memindahkan elemennya kalau move elemen itu punya janji tersebut, dan
menyalinnya kalau tidak. `box.reserve(2)` menyiapkan tempat untuk dua
elemen sejak awal (Bab 21). Tanpa itu, `push_back` yang kedua akan
membuat vector membesar dan memindahkan elemen pertama, sehingga ada
satu `move` lagi di output. Program lengkapnya ada di
`exercises/23/08-const-move.cpp`. Tidak ada warning. Kalau sebuah move
sepertinya tidak berpengaruh pada kecepatan, periksa apakah sumbernya `const`.

## Kapan menulis std::move

- Untuk menyerahkan `unique_ptr` ke pemilik baru.
- Untuk menyimpan parameter yang kamu terima sebagai nilai:
  `name_(std::move(name))` di dalam constructor.
- Untuk memasukkan object besar yang tidak kamu perlukan lagi ke dalam
  sebuah container.

**Jangan** menulisnya di `return result;`. Compiler sudah menghindari
penyalinan di situ, dan `std::move` justru bisa membuatnya lebih lambat.
Dengan `-Wall`, g++ mengatakannya:

```cpp
std::vector<std::string> make_names() {
    std::vector<std::string> names = {"Keiko", "Arif"};
    return std::move(names);
}
```

    exercises/23/09-return-move.cpp: In function ‘std::vector<std::__cxx11::basic_string<char> > make_names()’:
    exercises/23/09-return-move.cpp:13:21: warning: moving a local object in a return statement prevents copy elision [-Wpessimizing-move]
       13 |     return std::move(names);
          |            ~~~~~~~~~^~~~~~~
    exercises/23/09-return-move.cpp:13:21: note: remove ‘std::move’ call

`std::vector<std::__cxx11::basic_string<char> >` di baris pertama adalah
`std::vector<std::string>`, ditulis dengan nama lengkap library untuk
`std::string`.

*Detail; paragraf ini boleh kamu lewati pada bacaan pertama.* **Copy
elision** berarti compiler membangun hasilnya langsung di tempat
yang diinginkan pemanggil, sehingga tidak ada yang perlu disalin atau
dipindahkan. `std::move(names)` mengubah nama itu menjadi "sesuatu yang
boleh dibongkar", yang bukan lagi variabel lokal biasa seperti yang
dibutuhkan elision. Hasilnya adalah sebuah move di tempat yang
seharusnya tidak ada apa-apa.

Nilai sementara dipindahkan secara otomatis. Kalau `make_names()`
mengembalikan vector, `names = make_names();` tidak menyalin apa pun.

::: warn
Setelah `std::move(x)`, anggap `x` kosong. Memakai nilainya bukan
undefined behaviour untuk tipe-tipe library, tetapi nilainya tidak
ditentukan. Dengan g++, vector yang sudah dipindahkan kebetulan kosong,
dan library lain bisa berbeda. Beri nilai baru sebelum kamu membacanya
lagi.
:::

## Rule of zero

Kalau class-mu memakai member seperti `std::string`, `std::vector`, dan
`std::unique_ptr`, penyalinan, pemindahan, dan penghancuran semuanya
bekerja tanpa satu baris pun darimu. Jadi jangan tulis **satu pun** dari
fungsi-fungsi itu. Ini disebut **rule of zero** (aturan nol), dan
berlaku untuk hampir semua class.

```cpp
class Playlist {
public:
    explicit Playlist(std::string name) : name_(std::move(name)) {}

    void add(std::string song) { songs_.push_back(std::move(song)); }

    void print() const {
        std::cout << name_ << ":";
        for (const std::string& song : songs_) {
            std::cout << " " << song;
        }
        std::cout << "\n";
    }

private:
    std::string name_;
    std::vector<std::string> songs_;
};

int main() {
    Playlist morning("morning");
    morning.add("Bengawan Solo");
    morning.add("Kopi Dangdut");

    Playlist copy = morning;  // copy: works, independent
    copy.add("Rayuan Pulau Kelapa");

    Playlist moved = std::move(morning);  // move: works, cheap

    copy.print();
    moved.print();
```

    morning: Bengawan Solo Kopi Dangdut Rayuan Pulau Kelapa
    morning: Bengawan Solo Kopi Dangdut

`Playlist` tidak punya destructor, copy constructor, maupun move
constructor, dan ketiganya bekerja. Salinannya mendapat vector-nya
sendiri, jadi menambah lagu ke `copy` tidak mengubah `moved`. Move
mengambil alih vector milik `morning` tanpa menyalin satu lagu pun.

Untuk menyalin, memindahkan, dan menghancurkan, compiler menuliskan
sampai lima fungsi untuk setiap class:

| Fungsi | Ditulis sebagai | Berjalan saat |
|---|---|---|
| destructor | `~Name()` | object-nya berakhir |
| copy constructor | `Name(const Name&)` | object baru dibuat dari object yang sudah ada |
| copy assignment | `Name& operator=(const Name&)` | object yang sudah ada mendapat nilai object lain |
| move constructor | `Name(Name&&)` | object baru dibuat dari nilai sementara atau `std::move` |
| move assignment | `Name& operator=(Name&&)` | sama, untuk object yang sudah ada |

Setiap fungsi yang ditulisnya melakukan hal yang sama pada setiap
member. Jadi class itu bisa melakukan apa pun yang bisa dilakukan
member-nya. Dengan member `std::unique_ptr`, class itu bisa dipindahkan
tetapi tidak bisa disalin, karena member-nya tidak bisa disalin.
Biasanya itulah yang kamu inginkan untuk class yang memiliki sesuatu
yang unik.

Compiler hanya menuliskan kedua fungsi move kalau kamu tidak menulis
satu pun dari destructor, copy constructor, dan copy assignment
sendiri. Tulis salah satu dari ketiganya, dan `std::move` pada class-mu
diam-diam menyalin, karena copy constructor juga menerima nilai
sementara. Kalau penyalinan dilarang dengan `= delete`, kode itu tidak
bisa di-compile.

Kalau kamu memang perlu menulis destructor, pikirkan juga soal
penyalinan. Larang, seperti yang dilakukan `Section`, atau tulis dengan
benar. Dalam kasus itu, penyalinan buatan compiler kemungkinan besar
salah, seperti yang ditunjukkan `Scores` di atas. Nama lama untuk ini
adalah **rule of three** (aturan tiga): class yang butuh destructor
biasanya juga butuh copy constructor dan copy assignment. Perbaikan yang
lebih baik adalah tidak membutuhkan destructor sama sekali, dengan
memakai member yang membersihkan dirinya sendiri.

| Class-mu menyimpan | Yang kamu tulis |
|---|---|
| hanya nilai, string, container, smart pointer | tidak ada (rule of zero) |
| sesuatu yang harus dikembalikan, dan salinan tidak masuk akal | constructor, destructor, `= delete` untuk penyalinan |
| pointer mentah dari `new` | tulis ulang dengan `std::vector` atau `std::unique_ptr` |

::: try-this
Di `exercises/23/01-raii.cpp`, tambahkan `Section inner("details");`
sebagai baris kedua `report`. Tebak urutan baris yang dicetak, lalu
jalankan.
:::

::: try-this
Di `exercises/23/04-cout-guard.cpp`, hapus baris `Precision guard(4);`
dan taruh `std::cout.precision(4);` di tempatnya. Jalankan dan
bandingkan baris terakhirnya.
:::

## PR

::: homework
### Soal 1 — Copy atau move?

Baca `exercises/23/homework/01-copy-or-move.cpp`. `Tracker` mencetak
sebuah kata saat disalin atau dipindahkan. Tulis apa yang dicetak oleh
masing-masing dari keenam langkahnya. Setelah itu, jalankan.

### Soal 2 — Penjaga indentasi

Buka `exercises/23/homework/02-guard.cpp`. Tulis class `Indent` yang
menaikkan `depth` saat dibuat dan menurunkannya saat dihancurkan. Pakai
class itu untuk mencetak:

    shopping
      fruit
        apples
      bread

### Soal 3 — Rule of zero

Buka `exercises/23/homework/03-rule-of-zero.cpp`. Class di dalamnya
mengelola memorinya secara manual dan tidak bisa disalin. Tulis ulang
dengan `std::vector`, supaya penyalinan bisa dilakukan dan setiap
salinan berdiri sendiri.

### Tantangan — Undo

Buka `exercises/23/homework/04-undo.cpp`. Tulis class `Editor` dengan
`type(text)`, yang menambahkan teks di akhir, `undo()`, yang membatalkan
perubahan terakhir dan mengembalikan `false` kalau tidak ada lagi yang
bisa dibatalkan, dan `text()`, yang mengembalikan teks saat ini. Undo harus bisa dilakukan berapa kali
pun.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](23-raii-and-moving-solutions.html).
