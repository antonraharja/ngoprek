# 18. Class

Pada struct, siapa pun bisa mengubah member apa pun kapan pun. Untuk
sebuah titik di peta, itu tidak masalah. Untuk rekening bank, itu
masalah: tidak boleh ada kode yang bisa mengisi saldo sesukanya. Sebuah
**class** mengatur apa yang boleh dilakukan dengan datanya.

## Mengapa struct tidak cukup

Berikut sebuah rekening sebagai struct, dengan fungsi yang memeriksa
setiap penarikan.

Dari `exercises/18/04-open-account.cpp`:

```cpp
struct Account {
    std::string owner;
    int balance = 0;
};

bool withdraw(Account& account, int amount) {
    if (amount <= 0 || amount > account.balance) {
        return false;
    }
    account.balance -= amount;
    return true;
}

int main() {
    Account account{"Keiko", 100};
    withdraw(account, 250);  // refused, as it should be

    account.balance -= 250;  // nothing stops this line
    std::cout << account.owner << " has " << account.balance << "\n";
```

    Keiko has -150

`withdraw` menolak penarikan 250, sebagaimana mestinya. Tetapi baris
berikutnya tetap mengambil uangnya, langsung dari member-nya.
Pemeriksaannya ada, tetapi tidak ada yang dipaksa memakainya. Di program
50 baris, kamu bisa melihat hal ini. Di program 50.000 baris yang ditulis
beberapa orang, seseorang akan menulis `account.balance -= amount` di
suatu tempat, karena lebih pendek. Lalu saldonya negatif, dan bug-nya
muncul jauh dari baris yang menyebabkannya.

Aturan "saldo tidak pernah negatif" butuh lebih dari sekadar fungsi yang
mematuhinya. Aturan itu butuh tipe yang membuat semua cara lain tidak
mungkin dilakukan.

## Class dengan aturan

Dari `exercises/18/01-account.cpp`:

```cpp
class Account {
public:
    explicit Account(std::string owner) : owner_(std::move(owner)) {}

    bool deposit(int amount) {
        if (amount <= 0) {
            return false;
        }
        balance_ += amount;
        return true;
    }

    bool withdraw(int amount) {
        if (amount <= 0 || amount > balance_) {
            return false;
        }
        balance_ -= amount;
        return true;
    }

    int balance() const { return balance_; }
    const std::string& owner() const { return owner_; }

private:
    std::string owner_;
    int balance_ = 0;
};
```

```cpp
Account account("Keiko");
account.deposit(100);

if (!account.withdraw(250)) {
    std::cout << "Not enough money.\n";
}
account.withdraw(30);
std::cout << account.owner() << " has " << account.balance() << "\n";
```

    Not enough money.
    Keiko has 70

Yang baru:

- **`public:`** adalah bagian yang boleh dipakai semua orang.
  **`private:`** hanya untuk class itu sendiri.
- Fungsi di dalam class disebut **member function**. Fungsi ini dipanggil
  dengan titik dan bisa memakai member private secara langsung.
- Nama member private diakhiri `_`. Itu konvensi buku ini, supaya kamu
  bisa membedakannya dari parameter.
- `Account(std::string owner) : owner_(std::move(owner)) {}` adalah
  **constructor**: fungsi ini berjalan saat sebuah rekening dibuat, dan
  bagian setelah `:` memberi `owner_` nilai pertamanya. `explicit` di
  depannya dan `std::move` di dalamnya dijelaskan lebih jauh di bawah,
  di "Constructor" dan "explicit". Untuk sekarang, baca baris itu
  sebagai "rekening dibuat dengan nama pemiliknya".
- `const` setelah `balance()` dan `owner()` menjanjikan bahwa
  fungsi-fungsi itu hanya membaca rekeningnya. "Member function const"
  di bawah menjelaskan mengapa hal itu penting.
- `owner()` mengembalikan `const std::string&`, sebuah reference `const`
  ke member `owner_`, jadi pemanggilnya bisa membaca nama itu tanpa
  salinan, tetapi tidak bisa mengubahnya lewat hasil tersebut. Itu aman
  di sini karena namanya hidup selama rekeningnya hidup.
- `Account account("Keiko");` memberikan nilai di dalam kurung ke
  constructor. Kurung kurawal, `Account account{"Keiko"};`, melakukan
  hal yang sama di sini. Buku ini memakai kurung biasa untuk constructor
  dan kurung kurawal untuk struct yang diisi member demi member, seperti
  di Bab 17. Kedua bentuk itu bisa berbeda: `std::vector<int> a(3);`
  berisi tiga angka nol, `std::vector<int> b{3};` berisi satu elemen,
  yaitu 3.

Satu-satunya cara mengubah saldo adalah `deposit` dan `withdraw`, dan
keduanya memeriksa jumlahnya. Jadi saldonya tidak pernah bisa negatif.
Aturan yang selalu berlaku untuk sebuah class disebut **invariant**.
Melindunginya adalah alasan utama memakai class.

`withdraw` mengembalikan `bool` untuk memberi tahu apakah penarikannya
berhasil. Class-nya sendiri tidak mencetak pesan. Pemanggilnyalah yang
memutuskan apa yang disampaikan kepada pengguna. Dengan begitu aturan
rekening terpisah dari cara program berbicara, dan class yang sama bisa
dipakai di program tanpa terminal.

Melanggar aturannya tidak akan lolos compile. Dari
`exercises/18/02-private-error.cpp`:

    exercises/18/02-private-error.cpp: In function ‘int main()’:
    exercises/18/02-private-error.cpp:18:13: error: ‘int Counter::value_’ is private within this context
       18 |     counter.value_ = 1000;
          |             ^~~~~~
    exercises/18/02-private-error.cpp:12:9: note: declared private here
       12 |     int value_ = 0;
          |         ^~~~~~

Pesannya mengatakan bahwa `value_` bersifat private "within this
context" (di dalam konteks ini). Konteksnya adalah `main`, yang disebut
di baris pertama, dan `main` bukan bagian dari class itu. `note:`
menunjukkan baris tempat `value_` dideklarasikan, di bagian
`private:`. Compiler memeriksa aturan ini saat meng-compile. Member
private tidak memakan biaya apa pun saat program berjalan; programnya
sama cepatnya dengan struct. Perlindungan ini hanya untuk orang yang
menulis dan membaca kodenya, karena dari sanalah bug berasal.

::: note
`private` berkaitan dengan nama di dalam kode, bukan dengan keamanan.
Ia mencegah programmer memakai sebuah member secara tidak sengaja. Ia
tidak menyembunyikan data dari orang yang melihat isi memori program,
jadi bukan tempat untuk mengamankan password.
:::

## Member function const

`int balance() const` berjanji bahwa fungsi itu tidak mengubah
object-nya. Itu penting: lewat `const Account&`, hanya fungsi `const`
yang bisa dipanggil. Beri `const` pada setiap member function yang hanya
melihat.

Berikut yang terjadi kalau `const`-nya tidak ada. Di
`exercises/18/05-const-error.cpp`, `value()` hanya membaca, tetapi tidak
ditandai `const`, dan sebuah fungsi menerima penghitungnya sebagai
`const Counter&`:

```cpp
class Counter {
public:
    void add() { ++value_; }
    int value() { return value_; }  // const is missing

private:
    int value_ = 0;
};

void report(const Counter& counter) {
    std::cout << counter.value() << "\n";
```

    exercises/18/05-const-error.cpp: In function ‘void report(const Counter&)’:
    exercises/18/05-const-error.cpp:19:31: error: passing ‘const Counter’ as ‘this’ argument discards qualifiers [-fpermissive]
       19 |     std::cout << counter.value() << "\n";
          |                  ~~~~~~~~~~~~~^~
    exercises/18/05-const-error.cpp:12:9: note:   in call to ‘int Counter::value()’
       12 |     int value() { return value_; }  // const is missing
          |         ^~~~~

Pesan ini perlu sedikit diterjemahkan:

- **`this`** mewakili object tempat member function dipanggil. Di
  `counter.value()`, `this` mewakili `counter`. Tepatnya, `this` adalah
  pointer ke object itu; Bab 19 memakainya sebagai `*this`, dan Bab 21
  menjelaskan pointer. Untuk membaca pesan ini, "object-nya" sudah
  cukup.
- **"discards qualifiers"** artinya memanggil fungsi itu akan membuang
  `const`-nya. Compiler tidak bisa tahu bahwa `value` hanya membaca,
  karena hal itu tidak dijanjikan. Jadi compiler menolak.
- `note:` menunjuk ke fungsi yang perlu diperbaiki.
- `[-fpermissive]` di bagian akhir menyebut opsi g++ yang akan mengubah
  error ini menjadi warning. Jangan menambahkannya. Perbaiki kodenya.

Menambahkan `const` setelah `value()` memperbaikinya. Di dalam member
function `const`, compiler memeriksa janji itu: `++value_;` di sana akan
menjadi error.

Kesalahan ini muncul belakangan, sering kali baru ketika seseorang
pertama kali mengirim object itu sebagai reference `const`. Itulah
sebabnya kebiasaan ini penting: putuskan untuk setiap member function
apakah ia mengubah object-nya, pada saat kamu menulisnya.

## Constructor

Sebuah **constructor** berjalan saat object dibuat. Namanya sama dengan
nama class dan tidak punya tipe kembalian:

```cpp
explicit Account(std::string owner) : owner_(std::move(owner)) {}
```

Bagian setelah `:` adalah **member initialiser list**. Bagian ini memberi
member nilai pertamanya. `balance_` tidak ada di dalamnya, jadi yang
dipakai adalah nilai default-nya, 0.

`std::move(owner)` menyerahkan teksnya ke `owner_`, bukan menyalinnya
sekali lagi. Bab 23 menjelaskannya. `owner_(owner)` juga bisa dipakai.

Member selalu dibuat sesuai urutan deklarasinya di dalam class, bukan
sesuai urutan di list. Tulis list-nya dengan urutan yang sama. Kalau
urutannya tercampur, `-Wall` memberi warning (`-Wreorder`), dan member
yang memakai member lain untuk nilai awalnya bisa memakainya sebelum
member itu ada.

Mengapa memakai list setelah `:`, dan bukan assignment di dalam badan
constructor? Saat badan `{ ... }` berjalan, semua member sudah ada.
Assignment di sana akan lebih dulu membuat `owner_` kosong, lalu
mengganti teksnya. List membuatnya langsung dengan nilai yang benar.
Untuk `int` bedanya kecil. Untuk member yang tidak bisa diubah
belakangan, seperti member `const`, list adalah satu-satunya cara
memberinya nilai yang berasal dari argumen constructor.

Sebuah `Account` tanpa pemilik tidak masuk akal, dan sekarang tidak ada
cara untuk membuatnya: `Account account;` tidak bisa di-compile. Dari
`exercises/18/06-no-default.cpp`:

    exercises/18/06-no-default.cpp: In function ‘int main()’:
    exercises/18/06-no-default.cpp:20:13: error: no matching function for call to ‘Account::Account()’
       20 |     Account account;
          |             ^~~~~~~
    exercises/18/06-no-default.cpp:20:13: note: there are 3 candidates
    exercises/18/06-no-default.cpp:12:14: note: candidate 1: ‘Account::Account(std::string)’
       12 |     explicit Account(std::string owner) : owner_(std::move(owner)) {}
          |              ^~~~~~~
    exercises/18/06-no-default.cpp:12:14: note: candidate expects 1 argument, 0 provided
    exercises/18/06-no-default.cpp:10:7: note: candidate 2: ‘constexpr Account::Account(const Account&)’
       10 | class Account {
          |       ^~~~~~~
    exercises/18/06-no-default.cpp:10:7: note: candidate expects 1 argument, 0 provided
    exercises/18/06-no-default.cpp:10:7: note: candidate 3: ‘constexpr Account::Account(Account&&)’
    exercises/18/06-no-default.cpp:10:7: note: candidate expects 1 argument, 0 provided

`Account::Account()` adalah constructor tanpa argumen, yang dibutuhkan
baris itu. Note-note-nya mendaftar constructor yang memang ada. Kandidat
1 adalah milikmu, dan ia "expects 1 argument" (mengharapkan 1 argumen).
Kandidat 2 dan 3 adalah constructor yang ditulis compiler untuk class
ini, untuk meng-copy dan me-move sebuah object; Bab 23 menjelaskannya.
Masing-masing juga butuh satu argumen, dan baris itu tidak memberikan
apa pun.

Kalau kamu tidak menulis constructor sama sekali, compiler menuliskan
satu constructor tanpa argumen untukmu, yang memberi setiap member nilai
default-nya. Itulah sebabnya `Counter counter;` berjalan. Begitu kamu
menulis constructor sendiri, constructor gratis itu hilang, karena
compiler menganggap constructor-mu menyatakan apa yang dibutuhkan sebuah
object.

## explicit

`explicit` mencegah compiler mengubah sebuah nilai menjadi object secara
tidak sengaja. Berikut class tanpa `explicit`.

Dari `exercises/18/07-implicit.cpp`:

```cpp
class Die {
public:
    Die(int sides) : sides_(sides) {}  // no explicit
    int sides() const { return sides_; }

private:
    int sides_ = 6;
};

void describe(const Die& die) {
    std::cout << "a die with " << die.sides() << " sides\n";
}

int main() {
    Die normal(6);
    describe(normal);
    describe(3);  // meant "three dice"? This makes a die with 3 sides.
```

    a die with 6 sides
    a die with 3 sides

`describe` meminta sebuah `Die`, dan ia mendapat angka 3. Compiler
melihat constructor yang menerima `int`, jadi diam-diam ia membuat `Die`
sementara bersisi 3 dan mengirimkannya. Mungkin maksud pemanggilnya
"jelaskan tiga dadu". Programnya ter-compile dan melakukan hal lain.

Dengan `explicit`, dari `exercises/18/08-explicit-error.cpp`:

    exercises/18/08-explicit-error.cpp: In function ‘int main()’:
    exercises/18/08-explicit-error.cpp:24:14: error: invalid initialization of reference of type ‘const Die&’ from expression of type ‘int’
       24 |     describe(3);
          |              ^
    exercises/18/08-explicit-error.cpp:18:26: note: in passing argument 1 of ‘void describe(const Die&)’
       18 | void describe(const Die& die) {
          |               ~~~~~~~~~~~^~~

Sekarang compiler mengatakan bahwa ia tidak bisa membuat `const Die&`
dari `int`. Konversinya masih ada, tetapi hanya kalau kamu memintanya.
`describe(Die(6))` tetap berjalan, karena di sana `Die` dibuat dengan
sengaja. Hanya konversi tersembunyinya yang hilang. Pasang `explicit`
pada constructor dengan satu parameter, kecuali konversi itu memang yang
kamu inginkan.

## Menjaga invariant

Invariant untuk `Account` sederhana. Berikut class yang butuh kerja
lebih: jam yang menunjukkan waktu dalam sehari. Di dalamnya, jam ini
menyimpan jumlah menit sejak tengah malam, dan invariant-nya adalah
"selalu dari 0 sampai 1439".

Dari `exercises/18/09-clock.cpp`:

```cpp
class Clock {
public:
    Clock(int hours, int minutes) { set(hours * 60 + minutes); }

    void add_minutes(int minutes) { set(since_midnight_ + minutes); }

    int hours() const { return since_midnight_ / 60; }
    int minutes() const { return since_midnight_ % 60; }
    std::string text() const { return std::format("{:02}:{:02}", hours(), minutes()); }

private:
    static constexpr int minutes_per_day = 24 * 60;

    // Brings any number of minutes into the range 0 to 1439.
    void set(int total) {
        since_midnight_ = (total % minutes_per_day + minutes_per_day) % minutes_per_day;
    }

    int since_midnight_ = 0;  // always 0 to 1439
};
```

```cpp
Clock alarm(6, 30);
std::cout << "alarm      " << alarm.text() << "\n";

alarm.add_minutes(45);
std::cout << "+45 min    " << alarm.text() << "\n";

alarm.add_minutes(-8 * 60);
std::cout << "-8 hours   " << alarm.text() << "\n";

Clock odd(25, 70);
std::cout << "25:70 is   " << odd.text() << "\n";
```

    alarm      06:30
    +45 min    07:15
    -8 hours   23:15
    25:70 is   02:10

Setiap perubahan melewati member function private `set`, yang membawa
angka apa pun ke dalam rentang. Member function juga bisa private: ia
menjadi pembantu bagi class-nya, dan kode di luar tidak bisa
memanggilnya.

Constructor memanggil `set`, padahal `set` baru muncul lebih bawah di
dalam class. Di dalam class hal itu boleh: compiler membaca seluruh
class sebelum meng-compile isi member function-nya. Di luar class,
seperti di Bab 12, sebuah fungsi harus dideklarasikan sebelum baris yang
memanggilnya.

Parameter constructor bernama `hours` dan `minutes`, sama dengan member
function `hours()` dan `minutes()`. Di dalam constructor, nama itu
berarti parameternya, dan member function dengan nama yang sama
tertutup di sana. Hal itu boleh, dan constructor tidak membutuhkan
member function itu. Hal yang sama berlaku untuk parameter `minutes`
milik `add_minutes`.

Perhitungan di `set` juga menangani angka di bawah 0. Di C++, `%` dari
bilangan negatif bernilai negatif atau 0, jadi satu `%` tidak cukup.
Langkah-langkah untuk baris `-8 hours`:

| Langkah | Nilai |
|---|---|
| `since_midnight_ + minutes` | 435 − 480 = −45 |
| `% minutes_per_day` | −45 |
| `+ minutes_per_day` | 1395 |
| `% minutes_per_day` | 1395, yaitu 23:15 |

Dan untuk `Clock odd(25, 70)`: 25 × 60 + 70 = 1570, lalu 130 setelah
`%`, lalu 1570 lagi setelah `+ 1440`, lalu 130, yaitu 02:10. Constructor
juga memakai `set`, jadi waktu awal yang aneh pun tetap menghasilkan jam
yang valid.

`static constexpr int minutes_per_day` adalah konstanta milik class.
`static` artinya hanya ada satu untuk seluruh class, bukan satu salinan
di setiap object. Konstanta ini private, karena ia detail tentang cara
jam itu menghitung.

Karena setiap fungsi yang mengubah jam menjaga invariant-nya, fungsi
lain bisa mengandalkannya. `hours()` tidak perlu memeriksa apakah
angkanya valid. Itulah manfaat sebuah invariant: diperiksa di beberapa
tempat, dipercaya di semua tempat lain.

## Menyembunyikan detail

Dari `exercises/18/03-dice.cpp`:

```cpp
class Die {
public:
    explicit Die(int sides) : distribution_(1, sides) {}

    int roll() { return distribution_(generator_); }

private:
    std::mt19937 generator_{std::random_device{}()};
    std::uniform_int_distribution<int> distribution_;
};
```

```cpp
int main() {
    Die die(6);
    Die big_die(20);
    std::cout << die.roll() << " " << die.roll() << " " << big_die.roll() << "\n";
    return 0;
}
```

    2 4 20

Angkanya berubah setiap kali program dijalankan.

`std::random_device{}()` adalah seed dari Bab 11 dalam satu ekspresi.
`std::random_device{}` membuat `random_device` sementara tanpa nama, dan
`()` setelahnya meminta satu angka darinya. Generator-nya mulai dari
angka itu. Object sementara itu langsung dihancurkan setelahnya; ia hanya
dibutuhkan sekali.

Bandingkan dengan Bab 11. Semua bagian dari `<random>` ada di dalam, dan
pemakainya hanya melihat `die.roll()`. Kalau nanti kamu mengubah cara
angkanya dibuat, tidak ada kode lain yang perlu berubah. Pemisahan antara
apa yang dilakukan sebuah class dan bagaimana class itu melakukannya
disebut **enkapsulasi** (*encapsulation*).

`roll` tidak `const`, karena generatornya berubah setiap kali menghasilkan
angka.

`Clock` menunjukkan gagasan yang sama. Class itu bisa saja menyimpan
`hours_` dan `minutes_` sebagai dua member. Kalau begitu, `add_minutes`
harus memindahkan kelebihan menit ke jam, dan kelebihan jam melewati
tengah malam. Kode yang memakai jam itu tidak akan melihat bedanya: ia
tetap memanggil `add_minutes`, `hours()`, dan `text()`. Fungsi public
adalah sebuah janji; member private adalah pilihan yang boleh kamu ubah
nanti.

| Bagian class | Siapa yang melihatnya | Bisa diubah nanti tanpa merusak kode lain |
|---|---|---|
| member function public | semua orang | tidak, setiap pemanggil bergantung padanya |
| member function private | class itu | ya |
| data member private | class itu | ya |

## struct atau class?

Di C++ keduanya hampir sama. Satu-satunya perbedaan adalah member sebuah
`struct` secara default public, sedangkan member sebuah `class` private.
Konvensi yang umum adalah:

- **`struct`** untuk data biasa, yang kombinasi nilai apa pun boleh.
- **`class`** kalau ada aturan yang harus dilindungi.

`Point` dengan `x` dan `y` adalah struct: setiap pasangan angka adalah
titik yang valid. `Clock` adalah class: 25:70 bukan waktu yang valid,
jadi harus ada yang mencegahnya.

Tanda bahwa sebuah class salah arah adalah sepasang fungsi untuk setiap
member, misalnya `get_balance()` dan `set_balance(int)`. `set_balance`
yang menerima angka apa pun tidak melindungi apa-apa, dan class itu
hanyalah struct dengan ketikan tambahan. Tanyakan saja apa yang perlu
dilakukan pemakainya: menyetor dan menarik, bukan mengisi.

Tidak semuanya butuh class. Fungsi dan struct juga merupakan rancangan
yang baik.

::: try-this
Di `exercises/18/01-account.cpp`, tambahkan member function
`transfer_to(Account& other, int amount)` ke `Account`. Gunakan
`withdraw` dan `deposit`, dan kembalikan apakah transfernya berhasil.
:::

::: try-this
Di `exercises/18/09-clock.cpp`, tambahkan member function
`bool is_morning() const` yang bernilai true sebelum pukul 12:00. Lalu
hapus `const` dari `hours()` dan compile. Fungsi mana yang sekarang
gagal, dan mengapa?
:::

## PR

::: homework
### Soal 1 — Penghitung

Buka `exercises/18/homework/01-counter.cpp`. Tulis class `Counter` dengan
`increment()`, `reset()`, dan `value()`. Kode di luar class tidak boleh
bisa mengubah nilainya menjadi nilai lain.

### Soal 2 — Termostat

Buka `exercises/18/homework/02-thermostat.cpp`. Ubah struct-nya menjadi
class yang menjaga suhu antara 10 dan 30. Nilai di luar rentang itu
menjadi batas yang terdekat.

### Soal 3 — Playlist

Buka `exercises/18/homework/03-playlist.cpp`. Tulis class `Playlist`
dengan `add(song)`, `current()`, dan `next()`. Setelah lagu terakhir
kembali ke lagu pertama. Playlist kosong tidak boleh membuat program
crash: pada playlist kosong, `current()` mengembalikan teks `(empty)`,
dan `next()` tidak melakukan apa-apa.

### Tantangan — Papan tic-tac-toe

Buka `exercises/18/homework/04-tic-tac-toe.cpp`. Tulis class `Board`
dengan `place(row, column, mark)`, yang menolak kotak yang sudah terisi
atau di luar papan, `winner()`, dan `print()`.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](18-classes-solutions.html).
