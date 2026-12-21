# 22. Smart pointer — Solusi PR

File solusinya ada di `exercises/22/homework/solutions/`.

## Soal 1 — Tanpa delete

```cpp
auto player = std::make_unique<Player>("Keiko");
--player->lives;
std::cout << player->name << " " << player->lives << "\n";
```

Hanya pembuatannya yang berubah, dan `delete`-nya hilang. `->` bekerja
seperti sebelumnya.

Sejujurnya, jawaban terbaiknya adalah `Player player{"Keiko"};`. Di sini
tidak ada yang memerlukan heap.

## Soal 2 — Serah terima

**Cara memikirkannya.** Mengambil alih kepemilikan berarti parameternya
berupa `unique_ptr` yang diterima sebagai nilai. Pemanggilnya jadi harus
menulis `std::move`, sehingga semua orang bisa melihat bahwa mobilnya
sudah berpindah tangan.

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

    B 77 KO leaves
    D 1234 AB leaves
    empty

**Kesalahan umum.**

- `return cars_.back();` adalah penyalinan, jadi tidak bisa di-compile.
- `pop_back()` sebelum mobilnya dikeluarkan. Itu menghancurkan mobilnya.

## Soal 3 — Siapa pemiliknya?

**Cara memikirkannya.** `report` membaca data seorang musuh. Fungsi itu
tidak peduli di mana musuhnya berada atau siapa pemiliknya. Jadi
parameternya `const Enemy&`, dan dengan begitu fungsinya bisa dipakai
untuk musuh mana pun, termasuk variabel biasa.

```cpp
void report(const Enemy& enemy) {
    std::cout << enemy.name << " " << enemy.health << "\n";
}

int main() {
    auto enemy = std::make_unique<Enemy>("Slime");
    report(*enemy);
```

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
```

    20 30 40 50 60 70

`insert` menerima reference ke `unique_ptr`, karena fungsi itu harus
bisa mengisi pointer yang kosong. `print_sorted` hanya melihat, jadi
parameternya pointer biasa.

`std::map` dan `std::set` dibangun dengan cara ini, ditambah pekerjaan
ekstra supaya tree-nya tetap seimbang.
