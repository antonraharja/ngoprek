# 25. Pewarisan

Sebuah program gambar punya lingkaran, persegi panjang, dan bentuk lain
yang akan menyusul. Cara menghitung luasnya berbeda-beda, tetapi program
ingin memperlakukan semuanya dengan cara yang sama: memasukkannya ke satu
daftar, mencetaknya, menjumlahkan luasnya. **Pewarisan** (inheritance)
memungkinkan hal itu.

Tanpa pewarisan, kamu perlu vector terpisah untuk setiap jenis bentuk,
dan setiap loop ada sekali untuk tiap jenis. Atau kamu memberi satu
struct sebuah field `kind` lalu menulis
`if (kind == "circle") ... else if ...` di setiap fungsi yang menyentuh
bentuk. Menambahkan segitiga berarti mencari dan mengubah semua tempat
itu. Terlewat satu saja, segitiganya diam-diam diperlakukan sebagai
bentuk lain. Dengan pewarisan, bentuk baru adalah class baru, dan kode
yang memakai bentuk tidak berubah.

Bab ini punya empat gagasan yang kamu perlukan untuk sisa buku: base
class dengan fungsi `virtual` dan class turunan yang meng-`override`
fungsi itu, panggilan lewat reference atau pointer yang sampai ke versi
milik tipe sebenarnya, `std::vector` berisi `std::unique_ptr<Base>`
untuk object dari class yang berbeda-beda, dan destructor virtual di
setiap base class. Bab 27 membangun exception-nya di atas gagasan yang
sama. Dua bagian hanya menambah detail: paragraf tentang ukuran pointer
tersembunyi dan bagian "Cara lain: std::variant". Keduanya diberi
tanda; lewati saja pada bacaan pertama kalau bab ini terasa berat.
PR-nya tidak memerlukan keduanya.

## Sebuah interface

**Base class** (class dasar) menyatakan apa yang bisa dilakukan semua
bentuk:

```cpp
class Shape {
public:
    virtual ~Shape() = default;
    virtual double area() const = 0;
    virtual std::string name() const = 0;
};
```

- `virtual` berarti: class yang dibangun di atas class ini boleh punya
  versinya sendiri.
- `= 0` berarti: di sini tidak ada versinya, jadi class turunannya
  **harus** punya. Fungsi seperti itu disebut **pure virtual**, dan class
  yang memilikinya disebut **abstract**. Kamu tidak bisa membuat `Shape`
  begitu saja, dan itu masuk akal, karena bentuk yang tidak jelas
  jenisnya tidak punya luas.
- Destructor virtual diperlukan saat object dihancurkan lewat pointer ke
  base class. Beri setiap base class satu destructor virtual. Bagian
  "Membuat dan menghancurkan" di bawah menunjukkan apa yang terjadi
  tanpanya.

Class seperti ini, yang selain destructor virtual-nya hanya berisi fungsi
pure virtual dan tidak punya data, disebut **interface**. Ia adalah sebuah janji: setiap bentuk bisa
menyebutkan luas dan namanya. Ia tidak mengatakan apa pun tentang
caranya.

Compiler menegakkan aturan "tidak bisa dibuat" itu.
`exercises/25/04-abstract-error.cpp` mencoba membuat `Shape` biasa:

    exercises/25/04-abstract-error.cpp: In function ‘int main()’:
    exercises/25/04-abstract-error.cpp:16:11: error: cannot declare variable ‘shape’ to be of abstract type ‘Shape’
       16 |     Shape shape;
          |           ^~~~~
    exercises/25/04-abstract-error.cpp:9:7: note:   because the following virtual functions are pure within ‘Shape’:
        9 | class Shape {
          |       ^~~~~
    exercises/25/04-abstract-error.cpp:12:20: note:     ‘virtual double Shape::area() const’
       12 |     virtual double area() const = 0;
          |                    ^~~~

Baris pertama mengatakan apa yang salah, dan catatan di bawahnya
mengatakan alasannya: `area` masih pure di `Shape`. Pesan yang sama
muncul untuk class turunan yang lupa menulis salah satu fungsi pure
virtual. `Circle` tanpa `area` juga akan menjadi abstract, dan
catatannya akan menyebutkan fungsi yang belum ada. Dengan begitu pesan
itu menjadi daftar periksa tentang apa yang masih harus kamu tulis.

**Derived class** (class turunan) mengisi sisanya:

```cpp
class Circle : public Shape {
public:
    explicit Circle(double radius) : radius_(radius) {}
    double area() const override { return std::numbers::pi * radius_ * radius_; }
    std::string name() const override { return "circle"; }

private:
    double radius_;
};
```

Baca `: public Shape` sebagai "adalah sebuah bentuk". `Circle` sekarang
punya semua yang dimiliki `Shape`, ditambah member-nya sendiri,
`radius_`. Ia menulis kedua fungsi pure virtual, jadi ia tidak abstract,
dan kamu bisa membuat lingkaran.

`override` memberi tahu compiler bahwa kamu bermaksud mengganti sebuah
fungsi virtual. Kalau nama atau tipenya tidak cocok, kamu mendapat
error. Selalu tulis `override`. Berikut nama yang salah ketik, di
`exercises/25/05-override-typo.cpp`. `Shape` di file ini tidak
abstract: `area` punya versi yang mengembalikan 0, jadi class tanpa
`area` sendiri tetap bisa dibuat:

```cpp
class Shape {
public:
    virtual ~Shape() = default;
    virtual double area() const { return 0; }
};

class Square : public Shape {
public:
    double aera() const override { return 4; }
};
```

    exercises/25/05-override-typo.cpp:17:12: error: ‘double Square::aera() const’ marked ‘override’, but does not override
       17 |     double aera() const override { return 4; }
          |            ^~~~

Tanpa `override`, kode ini berhasil di-compile. `Square` lalu hanya punya
satu fungsi tambahan, `aera`, yang tidak pernah dipanggil siapa pun, dan
setiap persegi melaporkan luas dari base class: 0. Soal 2 di PR
menunjukkan versi kesalahan ini yang hanya kekurangan sebuah `const`.

## Satu panggilan, banyak perilaku

```cpp
void print(const Shape& shape) {
    std::cout << std::format("{}: {:.2f}\n", shape.name(), shape.area());
}
```

```cpp
std::vector<std::unique_ptr<Shape>> shapes;
shapes.push_back(std::make_unique<Circle>(1.5));
shapes.push_back(std::make_unique<Rectangle>(4, 2.5));

for (const auto& shape : shapes) {
    print(*shape);
}
```

    circle: 7.07
    rectangle: 10.00

`print` hanya mengenal `Shape`. `area` mana yang dijalankan baru
ditentukan saat program berjalan, menurut tipe object yang sebenarnya.
Ini disebut **polymorphism**, dari bahasa Yunani yang berarti "banyak
bentuk". Bentuk baru tidak memerlukan perubahan di `print` atau di
loop-nya.

### Apa yang diubah oleh `virtual`

Ada dua tipe yang penting untuk setiap panggilan lewat reference atau
pointer:

- **Static type**: apa yang tertulis di kode. Di `print`, `shape` adalah
  `const Shape&`. Compiler mengetahuinya saat meng-compile.
- **Dynamic type**: object itu sebenarnya apa, `Circle` atau
  `Rectangle`. Ini baru diketahui saat program berjalan.

Untuk fungsi biasa, compiler memilih versinya dari static type. Untuk
fungsi virtual, program memilihnya dari dynamic type, pada saat
panggilan terjadi. `exercises/25/06-virtual-or-not.cpp` punya satu
fungsi dari tiap jenis, dengan nama yang sama di kedua class:

```cpp
class Shape {
public:
    virtual ~Shape() = default;
    std::string kind() const { return "shape"; }             // normal
    virtual std::string name() const { return "shape"; }     // virtual
};

class Circle : public Shape {
public:
    std::string kind() const { return "circle"; }
    std::string name() const override { return "circle"; }
};

void describe(const Shape& shape) {
    std::cout << "kind: " << shape.kind() << ", name: " << shape.name() << "\n";
}

int main() {
    Circle circle;
    std::cout << "kind: " << circle.kind() << ", name: " << circle.name() << "\n";
    describe(circle);
```

    kind: circle, name: circle
    kind: shape, name: circle

| Tempat panggilan | Static type | Dynamic type | `kind()` (biasa) | `name()` (virtual) |
|---|---|---|---|---|
| `main`, pada `circle` | `Circle` | `Circle` | `circle` | `circle` |
| `describe`, lewat `shape` | `Shape` | `Circle` | `shape` | `circle` |

Kalau dipanggil langsung pada lingkarannya, keduanya mengatakan
`circle`. Kalau dipanggil lewat `Shape&` di `describe`, hanya yang
virtual yang begitu. `kind` biasa di `Circle` tidak menggantikan apa
pun. Ia hanya **menyembunyikan** (hide) yang ada di `Shape` saat kamu
memanggilnya pada sebuah `Circle`. Ini sumber bug yang diam-diam: tidak
ada warning, karena menyembunyikan fungsi itu diperbolehkan.

### Bagaimana program menemukan fungsi yang benar

Kamu tidak memerlukan ini untuk memakai `virtual`, tetapi ini menjelaskan
aturannya. Untuk setiap class yang punya fungsi virtual, compiler
membuat sebuah tabel kecil berisi alamat versi-versi milik class itu:
satu tabel untuk `Circle`, satu untuk `Rectangle`. Setiap object dari
class seperti itu mendapat pointer tersembunyi ke tabel class-nya
sendiri. Panggilan virtual mengikuti pointer itu dan memanggil fungsi
yang ditemukannya di sana.

*Detail; paragraf ini boleh kamu lewati pada bacaan pertama.* Pointer
tersembunyi itu memakan tempat. `exercises/25/10-hidden-pointer.cpp`
mencetak ukuran dua class, `Plain` dan `WithVirtual`, dengan `sizeof` dari
Bab 21. Di Linux 64-bit, sebuah
pointer berukuran 8 byte:

    Plain:       8 bytes
    WithVirtual: 16 bytes

Kedua class menyimpan satu `double`. Yang punya fungsi virtual dua kali
lebih besar. Untuk beberapa ratus bentuk, ini tidak masalah. Inilah
alasan C++ tidak menjadikan setiap fungsi virtual secara default: kamu
hanya membayarnya di tempat kamu memintanya.

### Hanya lewat reference atau pointer

Polymorphism hanya bekerja lewat reference atau pointer. Sebuah
`std::vector<Shape>` harus menyimpan bentuk biasa, dan kamu tidak bisa
memasukkan apa pun ke dalamnya, karena `Shape` yang abstract tidak bisa
dibuat. Karena itulah vector-nya menyimpan `unique_ptr`: masing-masing
menunjuk ke sebuah lingkaran atau persegi panjang yang hidup di heap,
dan vector-nya hanya menyimpan pointer-pointer itu, yang ukurannya sama
semua.

Dengan base class yang tidak abstract, menyalin ke object base class
berhasil di-compile, dan itu jebakan. `exercises/25/07-slicing.cpp`
mengirim sebuah `Dragon` ke fungsi dengan dua cara:

```cpp
void by_reference(const Monster& monster) {
    std::cout << "by reference: " << monster.attack() << "\n";
}

void by_value(Monster monster) {
    std::cout << "by value:     " << monster.attack() << "\n";
}

int main() {
    Dragon dragon;
    by_reference(dragon);
    by_value(dragon);

    Monster copy = dragon;
    std::cout << "copy:         " << copy.attack() << "\n";
```

    by reference: 20
    by value:     5
    copy:         5

Variabel `Monster` punya ruang untuk sebuah `Monster` dan tidak lebih.
Menyalin `Dragon` ke dalamnya hanya menyalin bagian `Monster` dan
memotong sisanya. Ini disebut **slicing**. Hasil copy-nya adalah
`Monster` sungguhan, pointer tersembunyinya menunjuk ke tabel `Monster`,
dan ia menyerang dengan 5. Berikan object dari satu keluarga class
sebagai `const Base&`, atau simpan di `std::unique_ptr<Base>`.

## Base class dengan data

Base class juga boleh punya data dan fungsi biasa, yang otomatis dimiliki
oleh class turunannya:

```cpp
class Monster {
public:
    Monster(std::string name, int health) : name_(std::move(name)), health_(health) {}
    virtual ~Monster() = default;

    virtual int attack() const { return 5; }

    void hurt(int damage) { health_ -= damage; }
    bool alive() const { return health_ > 0; }
    const std::string& name() const { return name_; }

private:
    std::string name_;
    int health_;
};

class Slime : public Monster {
public:
    Slime() : Monster("Slime", 20) {}
};

class Dragon : public Monster {
public:
    Dragon() : Monster("Dragon", 120) {}
    int attack() const override { return 4 * Monster::attack(); }
};

int main() {
    std::vector<std::unique_ptr<Monster>> monsters;
    monsters.push_back(std::make_unique<Slime>());
    monsters.push_back(std::make_unique<Dragon>());

    for (const auto& monster : monsters) {
        monster->hurt(30);
        std::cout << monster->name() << " attacks with " << monster->attack()
                  << (monster->alive() ? "" : ", but it is defeated") << "\n";
    }
```

    Slime attacks with 5, but it is defeated
    Dragon attacks with 20

- Constructor `Slime` memanggil constructor `Monster` di initialiser
  list-nya. `name_` dan `health_` bersifat private bagi `Monster`, jadi
  `Slime` tidak bisa mengisinya sendiri. Ia menyerahkan nilainya ke
  constructor yang boleh melakukannya.
- `attack` adalah fungsi virtual yang punya versi default. `Slime`
  memakainya apa adanya, `Dragon` menggantinya dan memanggil versi
  aslinya dengan `Monster::attack()`. Tanpa `Monster::`, panggilannya
  akan menjadi `attack()` milik `Dragon` lagi, yang akan memanggil
  dirinya sendiri tanpa henti.
- `hurt` tidak virtual. Cara kerjanya sama untuk semua monster, jadi
  tidak ada alasan membiarkan class turunan mengubahnya.

Telusuri loop-nya. Health kedua monster berkurang 30:

| Monster | Health sebelum | Setelah `hurt(30)` | `attack()` yang jalan | Dicetak |
|---|---|---|---|---|
| Slime | 20 | -10 | `Monster::attack` | 5, kalah |
| Dragon | 120 | 90 | `Dragon::attack` | 4 * 5 = 20 |

::: note
Selain `public` dan `private` ada `protected`: member yang boleh dipakai
oleh class itu sendiri dan class turunannya, tetapi tidak oleh yang
lain. Ini menggoda untuk data, supaya `Dragon` bisa mengubah `health_`
secara langsung. Lebih baik pakai data `private` dengan fungsi seperti
`hurt`. Dengan begitu aturan tentang health tetap di satu tempat, di
`Monster`.
:::

## Membuat dan menghancurkan

Object dari derived class dibangun berlapis. Bagian base dibuat lebih
dulu, lalu bagian turunannya. Penghancuran berjalan dengan urutan
sebaliknya. `exercises/25/08-lifetime.cpp` mencetak satu baris di setiap
constructor dan destructor:

```cpp
class Monster {
public:
    Monster() { std::cout << "Monster part made\n"; }
    virtual ~Monster() { std::cout << "Monster part destroyed\n"; }
};

class Dragon : public Monster {
public:
    Dragon() { std::cout << "Dragon part made\n"; }
    ~Dragon() { std::cout << "Dragon part destroyed\n"; }
};

int main() {
    std::unique_ptr<Monster> monster = std::make_unique<Dragon>();
    std::cout << "-- using the dragon --\n";
```

    Monster part made
    Dragon part made
    -- using the dragon --
    Dragon part destroyed
    Monster part destroyed

Urutan ini adalah yang akan kamu pilih sendiri. Constructor `Dragon`
boleh memakai semua yang ada di `Monster`, jadi `Monster` harus sudah
siap. Destructor `Dragon` masih boleh memakai `Monster`, jadi `Monster`
harus dihancurkan paling akhir.

`unique_ptr`-nya bertipe `std::unique_ptr<Monster>`. Saat menghancurkan
object-nya, ia memanggil destructor lewat sebuah `Monster*`. Panggilan
destructor itu sama seperti panggilan lainnya: karena virtual, program
mencari destructor milik tipe sebenarnya, `Dragon`, yang lalu
dilanjutkan dengan destructor milik `Monster`.

`exercises/25/09-forgotten-destructor.cpp` adalah program yang sama tanpa
`virtual` di depan `~Monster`. Program ini berhasil di-compile tanpa
warning:

    Monster part made
    Dragon part made
    -- using the dragon --
    Monster part destroyed

Bagian `Dragon` tidak pernah dihancurkan. Kalau bagian itu memiliki
string atau vector, memory-nya akan bocor. Standar C++ menyebut ini
undefined behaviour, jadi bahkan tidak pasti akibatnya tetap tidak
berbahaya seperti ini. Satu kata di base class mencegahnya:
`virtual ~Monster() = default;`.

::: note
Dua aturan lagi untuk keluarga class. Fungsi virtual yang dipanggil di
constructor atau destructor tidak sampai ke versi class turunan. Selama
bagian `Monster` sedang dibuat, bagian `Dragon` belum ada, dan selama
bagian `Monster` dihancurkan, bagian `Dragon` sudah tidak ada. Jadi
panggilan itu menjalankan versi `Monster`. Lalu class yang diberi
`final`, seperti `class Dragon final : public Monster`, tidak bisa
dipakai sebagai base class. Class yang mencoba `: public Dragon`
mendapat error "cannot derive from ‘final’ base".
:::

## Pewarisan atau member?

Pakai pewarisan untuk "adalah": lingkaran *adalah* sebuah bentuk. Pakai
member untuk "punya": mobil *punya* mesin, jadi `Car` mendapat member
bertipe `Engine`. Kalau ragu, pakai member. Pohon keluarga class yang
dalam sulit diubah: perubahan di base class menjangkau setiap class di
bawahnya, dan class yang mewarisi dari class yang mewarisi dari class
ketiga sulit dipahami tanpa membaca ketiganya.

Satu uji yang berguna: apakah setiap fungsi base class bisa dipanggil
pada object turunannya, dengan hasil yang dijanjikan base class?
`Square` yang mewarisi dari `Rectangle` yang punya `set_width` gagal
dalam uji ini, karena mengubah lebarnya saja membuat persegi tidak lagi
persegi.

### Cara lain: std::variant

*Detail; bagian ini boleh kamu lewati pada bacaan pertama.*

Kalau semua tipenya sudah diketahui sebelumnya, ada cara lain.
`std::variant<Circle, Rectangle>` menyimpan tepat satu dari tipe-tipe
yang disebutkan, tanpa base class dan tanpa pointer. Lihat
`exercises/25/03-variant.cpp` untuk program yang sama dengan gaya itu:

```cpp
struct Circle {
    double radius = 0;
};

struct Rectangle {
    double width = 0;
    double height = 0;
};

using Shape = std::variant<Circle, Rectangle>;

double area(const Circle& c) { return std::numbers::pi * c.radius * c.radius; }
double area(const Rectangle& r) { return r.width * r.height; }

int main() {
    std::vector<Shape> shapes = {Circle{1.5}, Rectangle{4, 2.5}};
    for (const Shape& shape : shapes) {
        std::cout << std::visit([](const auto& s) { return area(s); }, shape) << "\n";
    }
```

    7.06858
    10

`std::visit` melihat tipe mana yang sedang disimpan variant itu, lalu
memanggil lambda-nya dengan nilai tersebut. Lambda-nya punya parameter
`auto`, jadi ia bekerja untuk keduanya, dan `area` yang benar dipilih
lewat overload. Bab 26 menunjukkan bahwa lambda seperti itu adalah
template: compiler menulis satu versinya untuk `Circle` dan satu untuk
`Rectangle`. Setiap elemen vector sebesar tipe terbesar di daftar,
ditambah sebuah angka kecil yang menyatakan tipe mana yang disimpannya.
Tidak perlu heap dan tidak perlu `unique_ptr`.

| | Pewarisan dengan `virtual` | `std::variant` |
|---|---|---|
| Daftar tipe | terbuka: siapa pun bisa menambah class nanti | tetap, di satu baris |
| Penyimpanan | lewat pointer atau reference | nilainya sendiri |
| Tipe baru | class baru, tidak ada yang lain berubah | tambahkan ke daftar, dan setiap visit harus menanganinya |
| Operasi baru | fungsi virtual baru di setiap class | fungsi baru, class-nya tetap |
| Pemakaian umum | plugin, object game, strategi | pesan, token, hasil dari sekumpulan jenis yang tetap |

Keduanya alat yang bagus. Di sisa buku ini, pewarisan dipakai saat
program harus bekerja dengan tipe yang belum ia kenal, seperti para
pemain di PR.

::: try-this
Tambahkan class `Ghost` ke `exercises/25/02-base-data.cpp` yang
menyerang dengan 15. Bagian program mana saja yang tidak perlu kamu
sentuh?
:::

::: try-this
Di `exercises/25/06-virtual-or-not.cpp`, tulis `virtual` di depan `kind`
di `Shape`. Compile dan jalankan. Baris output mana yang berubah? Lalu
tambahkan `override` ke `kind` di `Circle`, yang sekarang diperbolehkan.
:::

::: try-this
Yang ini terkait dengan paragraf detail tentang ukuran. Di
`exercises/25/10-hidden-pointer.cpp`, tambahkan fungsi virtual kedua
ke `WithVirtual`. Apakah ukurannya berubah? Pikirkan di mana alamat
fungsi-fungsi itu disimpan.
:::

## PR

::: homework
### Soal 1 — Hewan

Buka `exercises/25/homework/01-animals.cpp`. Tulis class abstract
`Animal` dengan `sound()`, dan dua hewan. Masukkan keduanya ke satu
vector dan buat masing-masing mengeluarkan suaranya.

### Soal 2 — Fungsi yang salah

`exercises/25/homework/02-missing-override.cpp` seharusnya mencetak
`half price: 50`, tetapi yang dicetak 100. Baca warning dari compiler,
jelaskan apa yang terjadi, dan perbaiki.

### Soal 3 — Segitiga

Buka `exercises/25/homework/03-add-triangle.cpp`. Tambahkan `Triangle`.
Luasnya adalah alas kali tinggi dibagi 2. Lalu cetak luas total semua
bentuk.

### Tantangan — Strategi

Buka `exercises/25/homework/04-game-of-strategies.cpp`. Buat para pemain
komputer bermain batu, kertas, gunting melawan satu sama lain. Tulis
class abstract `Player` dengan `choose()`, dan paling sedikit dua
strategi, misalnya "selalu batu" dan "acak". Mainkan 1000 ronde dan
cetak skornya.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](25-inheritance-solutions.html).
