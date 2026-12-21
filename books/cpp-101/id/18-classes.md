# 18. Class

Pada struct, siapa pun bisa mengubah member apa pun kapan pun. Untuk
sebuah titik di peta, itu tidak masalah. Untuk rekening bank, itu
masalah: tidak boleh ada kode yang bisa mengisi saldo sesukanya. Sebuah
**class** mengatur apa yang boleh dilakukan dengan datanya.

## Class dengan aturan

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

Satu-satunya cara mengubah saldo adalah `deposit` dan `withdraw`, dan
keduanya memeriksa jumlahnya. Jadi saldonya tidak pernah bisa negatif.
Aturan yang selalu berlaku untuk sebuah class disebut **invariant**.
Melindunginya adalah alasan utama memakai class.

Melanggar aturannya tidak akan lolos compile. Dari
`exercises/18/02-private-error.cpp`:

    exercises/18/02-private-error.cpp: In function ‘int main()’:
    exercises/18/02-private-error.cpp:18:13: error: ‘int Counter::value_’ is private within this context
       18 |     counter.value_ = 1000;
          |             ^~~~~~

## Member function const

`int balance() const` berjanji bahwa fungsi itu tidak mengubah
object-nya. Itu penting: lewat `const Account&`, hanya fungsi `const`
yang bisa dipanggil. Beri `const` pada setiap member function yang hanya
melihat.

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

`explicit` mencegah compiler mengubah string menjadi rekening secara
tidak sengaja. Pasang pada constructor dengan satu parameter.

Sebuah `Account` tanpa pemilik tidak masuk akal, dan sekarang tidak ada
cara untuk membuatnya: `Account account;` tidak bisa di-compile.

## Menyembunyikan detail

```cpp
class Dice {
public:
    explicit Dice(int sides) : distribution_(1, sides) {}

    int roll() { return distribution_(generator_); }

private:
    std::mt19937 generator_{std::random_device{}()};
    std::uniform_int_distribution<int> distribution_;
};
```

Bandingkan dengan Bab 11. Semua bagian dari `<random>` ada di dalam, dan
pemakainya hanya melihat `die.roll()`. Kalau nanti kamu mengubah cara
angkanya dibuat, tidak ada kode lain yang perlu berubah. Pemisahan antara
apa yang dilakukan sebuah class dan bagaimana class itu melakukannya
disebut **enkapsulasi** (*encapsulation*).

`roll` tidak `const`, karena generatornya berubah setiap kali menghasilkan
angka.

## struct atau class?

Di C++ keduanya hampir sama. Satu-satunya perbedaan adalah member sebuah
`struct` secara default public, sedangkan member sebuah `class` private.
Konvensi yang umum adalah:

- **`struct`** untuk data biasa, yang kombinasi nilai apa pun boleh.
- **`class`** kalau ada aturan yang harus dilindungi.

Tidak semuanya butuh class. Fungsi dan struct juga merupakan rancangan
yang baik.

::: try-this
Tambahkan member function `transfer_to(Account& other, int amount)` ke
`Account`. Gunakan `withdraw` dan `deposit`, dan kembalikan apakah
transfernya berhasil.
:::

## PR

::: homework
### Soal 1 — Penghitung

Buka `exercises/18/homework/01-counter.cpp`. Tulis class `Counter` dengan
`increment()`, `reset()`, dan `value()`. Nilainya harus tidak mungkin
diubah menjadi nilai lain dari luar.

### Soal 2 — Termostat

Buka `exercises/18/homework/02-thermostat.cpp`. Ubah struct-nya menjadi
class yang menjaga suhu antara 10 dan 30. Nilai di luar rentang itu
menjadi batas yang terdekat.

### Soal 3 — Playlist

Buka `exercises/18/homework/03-playlist.cpp`. Tulis class `Playlist`
dengan `add(song)`, `current()`, dan `next()`. Setelah lagu terakhir
kembali ke lagu pertama. Playlist kosong tidak boleh membuat program
crash.

### Tantangan — Papan tic-tac-toe

Buka `exercises/18/homework/04-tic-tac-toe.cpp`. Tulis class `Board`
dengan `place(row, column, mark)`, yang menolak kotak yang sudah terisi
atau di luar papan, `winner()`, dan `print()`.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](18-classes-solutions.html).
