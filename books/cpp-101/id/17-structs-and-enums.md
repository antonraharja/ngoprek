# 17. Struct dan enum

Benda nyata punya beberapa sifat. Sebuah buku punya judul, jumlah
halaman, dan sudah selesai kamu baca atau belum. Dengan vector terpisah
untuk judul dan halaman, isinya mudah tertukar. Sebuah **struct**
menyatukan semuanya dalam satu tipe baru.

## Mendefinisikan struct

```cpp
struct Book {
    std::string title;
    int pages = 0;
    bool finished = false;
};
```

Ini mendefinisikan tipe bernama `Book` dengan tiga **member**. Perhatikan
titik koma setelah kurung kurawal penutup. Nilai default berlaku kalau
tidak ada nilai yang diberikan. Belum ada buku apa pun; ini baru
rancangannya.

Nama tipe di buku ini diawali huruf besar, supaya mudah dibedakan dari
variabel.

## Memakainya

```cpp
void print(const Book& book) {
    std::cout << std::format("{} ({} pages){}\n", book.title, book.pages,
                             book.finished ? ", finished" : "");
}

int main() {
    Book first{"Laskar Pelangi", 529, true};
    Book second{.title = "Dune", .pages = 612};

    second.pages = 688;
    second.finished = true;

    std::vector<Book> shelf = {first, second, {"Emma", 474}};
    for (const Book& book : shelf) {
        print(book);
    }
```

    Laskar Pelangi (529 pages), finished
    Dune (688 pages), finished
    Emma (474 pages)

- `Book first{"Laskar Pelangi", 529, true};` mengisi member-nya secara
  berurutan.
- `Book second{.title = "Dune", .pages = 612};` menyebut namanya. Ini
  disebut **designated initialiser**, baru ada di C++20. Urutan namanya
  harus sama dengan di struct, dan yang tidak ditulis mendapat nilai
  default-nya.
- Titik dipakai untuk mengakses member: `second.pages`.

Struct adalah tipe seperti tipe lainnya. Kamu bisa menyalinnya,
mengirimnya ke fungsi, mengembalikannya, dan menaruhnya di dalam vector.
Kirim sebagai reference `const` kalau fungsinya hanya membaca.

Mengembalikan struct juga merupakan cara yang rapi untuk mengembalikan
beberapa nilai dari sebuah fungsi.

## Mengurutkan berdasarkan member

Algoritma dari `std::ranges` menerima **projection**: bagian mana dari
elemen yang dilihat.

```cpp
std::vector<Player> players = {{"Keiko", 70}, {"Arif", 95}, {"Sari", 82}};

std::ranges::sort(players, {}, &Player::name);
for (const auto& [name, score] : players) {
    std::cout << name << " ";
}
std::cout << "\n";

std::ranges::sort(players, std::ranges::greater(), &Player::score);
for (const auto& [name, score] : players) {
    std::cout << name << " " << score << "\n";
}
```

    Arif Keiko Sari
    Arif 95
    Sari 82
    Keiko 70

`&Player::score` berarti "member `score` dari sebuah `Player`". Argumen
kedua adalah perbandingannya. `{}` memakai perbandingan biasa, dari yang
terkecil.

## enum class

Beberapa nilai berasal dari daftar yang pendek dan tetap: warna lampu
lalu lintas, jenis kartu remi, status sebuah game. Kamu bisa memakai
angka atau string, tetapi tidak ada yang mencegahmu menulis 7 atau
`"gren"`. Sebuah `enum class` mendefinisikan tipe dengan tepat
nilai-nilai yang kamu tulis:

```cpp
enum class Light { red, yellow, green };

Light next(Light light) {
    switch (light) {
    case Light::red:
        return Light::green;
    case Light::green:
        return Light::yellow;
    case Light::yellow:
        return Light::red;
    }
    return Light::red;
}
```

    red
    green
    yellow
    red

Kamu menulis tipenya di depan nilainya: `Light::red`. Nilai yang salah
ketik adalah error compile.

`enum class` dan `switch` cocok dipakai bersama. Kalau kamu melupakan
satu nilai dan tidak punya `default`, g++ memberi warning bahwa nilai itu
tidak ditangani. Itulah sebabnya di sini tidak ada `default`. `return`
terakhir ada untuk memenuhi tuntutan compiler, yang memperhitungkan bahwa
sebuah enum bisa berisi nilai di luar daftar.

Enum tidak bisa mencetak dirinya sendiri, jadi contoh ini punya
`to_string` sendiri.

::: try-this
Tambahkan nilai `flashing` ke `Light` lalu compile. Baca warning-nya.
Warning itu menyebutkan setiap `switch` yang harus diubah.
:::

## PR

::: homework
### Soal 1 — Persegi panjang

Buka `exercises/17/homework/01-rectangle.cpp`. Definisikan struct
`Rectangle` dengan lebar dan tinggi, serta fungsi `area` dan `is_square`.
Coba dengan layar 1920 kali 1080 dan ubin 32 kali 32.

### Soal 2 — Hari

Buka `exercises/17/homework/02-weekday.cpp`. Definisikan sebuah
`enum class Day` serta fungsi `is_weekend` dan `next_day`. Setelah Minggu
adalah Senin.

### Soal 3 — Kontak

Buka `exercises/17/homework/03-contacts.cpp`. Cetak semua orang yang
tinggal di Bandung, lalu kontak yang tertua.

### Tantangan — Setumpuk kartu

Buka `exercises/17/homework/04-cards.cpp`. Definisikan `Suit` dan `Card`,
susun tumpukan berisi 52 kartu, kocok, lalu bagikan lima. Cetak seperti
`queen of hearts`. `std::ranges::shuffle(deck, generator)` dari
`<algorithm>` mengocok dengan generator dari Bab 11.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](17-structs-and-enums-solutions.html).
