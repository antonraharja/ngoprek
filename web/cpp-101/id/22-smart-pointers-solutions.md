# 22. Smart pointer — Solusi PR

File solusinya ada di `exercises/22/homework/solutions/`.

## Soal 1 — Tanpa delete

**Cara memikirkannya.** `new Player{"Keiko"}` membuat object dan
mengembalikan pointer biasa yang memilikinya.
`std::make_unique<Player>(...)` membuat object yang sama dan
mengembalikan `unique_ptr` yang memilikinya. Pemilik itu menghapusnya di
akhir `main`, jadi baris `delete` tidak punya tugas lagi.

```cpp
auto player = std::make_unique<Player>("Keiko");
--player->lives;
std::cout << player->name << " " << player->lives << "\n";
```

    Keiko 2

Hanya pembuatannya yang berubah, dan `delete`-nya hilang. `->` bekerja
seperti sebelumnya.

`Player` tidak punya constructor. Ia adalah aggregate, yaitu struct yang
member-nya diisi berurutan, seperti di Bab 17. `make_unique` meneruskan
`"Keiko"` di dalam tanda kurung biasa, `Player("Keiko")`, dan C++20 juga
mengizinkan tanda kurung biasa untuk aggregate. `lives` tetap memakai
nilai default-nya, 3.

Sejujurnya, jawaban terbaiknya adalah `Player player{"Keiko"};`. Di sini
tidak ada yang memerlukan heap.

### Percobaan yang salah

Tetap memakai `new` dan hanya mengganti tipenya:

```cpp
std::unique_ptr<Player> player = new Player{"Keiko"};
```

    exercises/22/homework/solutions/01-no-delete-assign.cpp: In function ‘int main()’:
    exercises/22/homework/solutions/01-no-delete-assign.cpp:17:38: error: conversion from ‘Player*’ to non-scalar type ‘std::unique_ptr<Player>’ requested
       17 |     std::unique_ptr<Player> player = new Player{"Keiko"};
          |                                      ^~~~~~~~~~~~~~~~~~~

`unique_ptr` bisa dibuat dari pointer biasa, tetapi tidak dengan `=`.
Library sengaja membuat konversi itu **explicit**, supaya pointer biasa
tidak pernah dimiliki secara tidak sengaja.
`std::unique_ptr<Player> player(new Player{"Keiko"});` bisa di-compile,
tetapi `make_unique` lebih pendek dan tidak pernah punya `new` yang bisa
terpisah dari pemiliknya.

**Kesalahan umum.**

- `std::make_unique<Player>{"Keiko"}` dengan kurung kurawal.
  `make_unique` adalah fungsi, jadi argumennya ditulis di dalam tanda
  kurung biasa.
- Tetap menulis `delete player;` di akhir. `player` bukan lagi pointer
  biasa, jadi compiler menolaknya.

## Soal 2 — Serah terima

**Cara memikirkannya.** Mengambil alih kepemilikan berarti parameternya
berupa `unique_ptr` yang diterima sebagai nilai. Pemanggilnya jadi harus
menulis `std::move`, sehingga semua orang bisa melihat bahwa mobilnya
sudah berpindah tangan.

Garasi ini harus bisa menampung mobil berapa pun banyaknya dan
mengembalikan yang terakhir lebih dulu.
`std::vector<std::unique_ptr<Car>>` bisa melakukan keduanya: `push_back`
menambah di akhir, dan `back` serta `pop_back` bekerja di akhir.

```cpp
class Garage {
public:
    void park(std::unique_ptr<Car> car) { cars_.push_back(std::move(car)); }

    std::unique_ptr<Car> leave() {
        if (cars_.empty()) {
            return nullptr;
        }
        std::unique_ptr<Car> car = std::move(cars_.back());
        cars_.pop_back();
        return car;
    }

private:
    std::vector<std::unique_ptr<Car>> cars_;
};
```

```cpp
Garage garage;
garage.park(std::make_unique<Car>("D 1234 AB"));
auto mine = std::make_unique<Car>("B 77 KO");
garage.park(std::move(mine));

while (auto car = garage.leave()) {
    std::cout << car->plate << " leaves\n";
}
std::cout << "empty\n";
```

    B 77 KO leaves
    D 1234 AB leaves
    empty

`leave` bekerja dalam dua langkah. `std::move(cars_.back())` mengambil
mobil dari elemen terakhir, yang setelah itu menjadi `unique_ptr`
kosong. `pop_back` membuang elemen kosong itu. `return car;` menyerahkan
mobilnya kepada pemanggil. Di sana tidak perlu `std::move`: variabel
lokal yang di-return di-move secara otomatis.

`while (auto car = garage.leave())` mendefinisikan `car` dan
memeriksanya dalam satu langkah. Loop berjalan selama `leave`
mengembalikan mobil, dan berhenti di `nullptr` yang pertama. Setiap
`car` berakhir di akhir putarannya, jadi setiap mobil dihancurkan
setelah ia keluar.

Mengapa `B 77 KO` lebih dulu? Mobil itu diparkir paling akhir, dan yang
diparkir paling akhir adalah yang pertama keluar.

### Percobaan yang salah

Memanggil `park` tanpa `std::move`:

```cpp
auto mine = std::make_unique<Car>("B 77 KO");
garage.park(mine);
```

Baris-baris pertama pesannya (dipersingkat):

    exercises/22/homework/solutions/02-hand-over-no-move.cpp: In function ‘int main()’:
    exercises/22/homework/solutions/02-hand-over-no-move.cpp:37:16: error: use of deleted function ‘std::unique_ptr<_Tp, _Dp>::unique_ptr(const std::unique_ptr<_Tp, _Dp>&) [with _Tp = Car; _Dp = std::default_delete<Car>]’
       37 |     garage.park(mine);
          |     ~~~~~~~~~~~^~~~~~

Parameter `park` adalah `unique_ptr` baru. Untuk mengisinya dari `mine`,
compiler harus meng-copy `mine`, dan itu dilarang. Di sini error-nya
bekerja sebagaimana mestinya: pemanggil harus menyatakan serah
terimanya. Dengan `garage.park(std::move(mine))`, mobilnya menjadi milik
garasi, dan `mine` kosong.

**Kesalahan umum.**

- `return cars_.back();` adalah penyalinan, jadi tidak bisa di-compile.
- `pop_back()` sebelum mobilnya dikeluarkan. Itu menghancurkan mobilnya.
- `void park(std::unique_ptr<Car>& car)`, sebuah reference. Kode ini
  bisa di-compile, tetapi pemanggil tidak bisa melihat bahwa mobilnya
  diambil, dan `park(std::make_unique<Car>(...))` tidak bisa
  di-compile lagi, karena object sementara tidak bisa terikat ke
  reference yang bukan `const`.

## Soal 3 — Siapa pemiliknya?

**Cara memikirkannya.** `report` membaca data seorang musuh. Fungsi itu
tidak peduli di mana musuhnya berada atau siapa pemiliknya. Jadi
parameternya `const Enemy&`, dan dengan begitu fungsinya bisa dipakai
untuk musuh mana pun, termasuk variabel biasa.

Lalu tanyakan berapa pemiliknya. Hanya `main` yang menyimpan musuh itu,
jadi `unique_ptr` sudah cukup. `shared_ptr` akan menambah penghitung
yang tidak dibutuhkan siapa pun.

```cpp
struct Enemy {
    std::string name;
    int health = 30;
};

void report(const Enemy& enemy) {
    std::cout << enemy.name << " " << enemy.health << "\n";
}

int main() {
    auto enemy = std::make_unique<Enemy>("Slime");
    report(*enemy);
```

    Slime 30

`*enemy` memberikan object-nya, dan parameter reference merujuk ke
object itu tanpa copy. Versi aslinya mengirim `shared_ptr` sebagai
nilai. Setiap pemanggilan membuat copy dari pointer itu, menambah 1 pada
hitungannya, lalu menguranginya lagi di akhir `report`. Itu pekerjaan
yang sia-sia, dan tipenya menjanjikan kepada pembaca bahwa `report`
mungkin menyimpan musuh itu.

| Parameter | Yang dikatakan kepada pembaca |
|---|---|
| `const Enemy&` | aku hanya melihat |
| `Enemy&` | aku mungkin mengubahnya |
| `const Enemy*` | aku hanya melihat, dan mungkin tidak ada musuhnya |
| `std::unique_ptr<Enemy>` | aku mengambil alihnya |
| `std::shared_ptr<Enemy>` | aku menjadi satu pemilik tambahan |

**Kesalahan umum.**

- `void report(std::unique_ptr<Enemy> enemy)`. Itu mengambil musuhnya
  dari `main`, dan musuh itu dihancurkan di akhir `report`.
- `void report(const std::unique_ptr<Enemy>& enemy)`. Ini bekerja,
  tetapi hanya untuk musuh di dalam `unique_ptr`. `const Enemy&` bekerja
  untuk semuanya.

## Tantangan — Search tree

**Cara memikirkannya.** Setiap bagian dari tree adalah tree juga. Tempat
yang kosong diisi node baru. Kalau tidak kosong, teruskan tugasnya ke
bagian kiri atau kanan. Untuk mencetak secara berurutan: semua yang di
kiri, lalu node ini, lalu semua yang di kanan.

```cpp
void insert(std::unique_ptr<Node>& node, int value) {
    if (!node) {
        node = std::make_unique<Node>();
        node->value = value;
    } else if (value < node->value) {
        insert(node->left, value);
    } else {
        insert(node->right, value);
    }
}

void print_sorted(const Node* node) {
    if (node == nullptr) {
        return;
    }
    print_sorted(node->left.get());
    std::cout << node->value << " ";
    print_sorted(node->right.get());
}

int main() {
    std::unique_ptr<Node> root;
    for (int value : {50, 30, 70, 20, 40, 60}) {
        insert(root, value);
    }
    print_sorted(root.get());
    std::cout << "\n";
```

    20 30 40 50 60 70

`insert` menerima reference ke `unique_ptr`, karena fungsi itu harus
bisa mengisi pointer yang kosong. `print_sorted` hanya melihat, jadi
parameternya pointer biasa.

Jalur setiap nilai, dari akar ke bawah:

| Dimasukkan | Dibandingkan dengan | Masuk ke |
|---|---|---|
| 50 | (tree kosong) | akar |
| 30 | 50 | kiri 50 |
| 70 | 50 | kanan 50 |
| 20 | 50, lalu 30 | kiri 30 |
| 40 | 50, lalu 30 | kanan 30 |
| 60 | 50, lalu 70 | kiri 70 |

Tree yang terbentuk:

```
        50
       /  \
     30    70
    /  \   /
  20   40 60
```

`print_sorted(50)` mula-mula mencetak seluruh bagian kiri, yaitu
`print_sorted(30)`: 20, 30, 40. Lalu ia mencetak 50. Lalu bagian kanan,
`print_sorted(70)`: 60, 70. Setiap pemanggilan berhenti di anak yang
kosong, tempat `node` bernilai `nullptr`. Itulah kasus dasarnya.

### Percobaan yang salah

Pointer biasa sebagai parameter `insert`:

```cpp
void insert(Node* node, int value) {
    if (node == nullptr) {
        node = std::make_unique<Node>();
        node->value = value;
    } else if (value < node->value) {
        insert(node->left.get(), value);
    } else {
        insert(node->right.get(), value);
    }
```

    exercises/22/homework/solutions/04-tree-plain.cpp: In function ‘void insert(Node*, int)’:
    exercises/22/homework/solutions/04-tree-plain.cpp:19:38: error: cannot convert ‘std::__detail::__unique_ptr_t<Node>’ to ‘Node*’ in assignment
       19 |         node = std::make_unique<Node>();
          |                ~~~~~~~~~~~~~~~~~~~~~~^~
          |                                      |
          |                                      std::__detail::__unique_ptr_t<Node>

`std::__detail::__unique_ptr_t<Node>` adalah nama internal library
untuk hasil `make_unique`, yaitu `std::unique_ptr<Node>`. Compiler
menolak mengubah pemilik menjadi pointer biasa. Bahkan kalau
dipaksa dengan `.release()`, gagasannya tetap salah: `node` adalah copy
dari pointer milik pemanggil. Mengubah copy itu tidak mengisi tempat
kosong milik pemanggil, dan akarnya akan tetap kosong. Fungsinya harus
mengubah `unique_ptr` milik pemanggil, jadi ia butuh reference ke
`unique_ptr` itu.

**Kesalahan umum.**

- `void insert(std::unique_ptr<Node> node, int value)`, sebagai nilai.
  Itu sebuah copy, jadi tidak bisa di-compile, dan dengan `std::move`
  pemanggilnya akan kehilangan tree-nya.
- Mencetak node sebelum bagian kiri. Hasilnya 50 30 20 40 70 60, yaitu
  urutan yang kamu pakai untuk meng-copy tree, bukan urutan yang
  tersortir.

`std::map` dan `std::set` dibangun dengan cara ini, ditambah pekerjaan
ekstra supaya tree-nya tetap seimbang. Masukkan 10, 20, 30, 40 ke tree jenis ini
yang masih kosong, dan setiap node hanya punya anak kanan: tree-nya menjadi list, dan
pencarian menjadi lambat. Tree yang seimbang menyusun ulang dirinya
untuk menghindari hal itu.
