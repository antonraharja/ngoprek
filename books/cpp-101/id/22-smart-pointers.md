# 22. Smart pointer

Variabel biasa hidup sampai akhir bloknya. Kadang itu terlalu singkat,
atau ukurannya baru diketahui saat program berjalan. Object seperti itu
hidup di **heap**, yaitu memori yang bisa kamu minta kapan saja.

## Cara lama, dan alasan tidak memakainya

```cpp
Robot* robot = new Robot("R1");   // create on the heap
// ...
delete robot;                     // give the memory back
```

`new` membuat object dan `delete` menghancurkannya. Setiap `new` perlu
tepat satu `delete`, di setiap jalur yang bisa dilewati program. Kalau
lupa, memorinya hilang: ini disebut **memory leak**. Kalau dilakukan dua
kali, atau object-nya dipakai lagi sesudahnya, hasilnya undefined
behaviour.

Kamu akan menemukannya di kode lama. Di C++ modern, kamu tidak
menulisnya.

## std::unique_ptr

`std::unique_ptr` dari `<memory>` adalah pointer yang **memiliki**
object-nya. Saat pointer-nya dihancurkan, object-nya ikut dihancurkan:

```cpp
#include <iostream>
#include <memory>
#include <string>
#include <utility>

struct Robot {
    std::string name;

    explicit Robot(std::string robot_name) : name(std::move(robot_name)) {
        std::cout << "build " << name << "\n";
    }
    ~Robot() { std::cout << "scrap " << name << "\n"; }
};

std::unique_ptr<Robot> make_robot(bool wanted) {
    if (!wanted) {
        return nullptr;
    }
    return std::make_unique<Robot>("R1");
}

int main() {
    std::unique_ptr<Robot> first = make_robot(true);
    std::cout << first->name << " is ready\n";

    std::unique_ptr<Robot> second = std::move(first);
    std::cout << "first is empty: " << std::boolalpha << (first == nullptr) << "\n";
    std::cout << second->name << " has a new owner\n";
    return 0;
}
```

    build R1
    R1 is ready
    first is empty: true
    R1 has a new owner
    scrap R1

`std::make_unique<Robot>("R1")` membuat object-nya. Nilai di dalam tanda
kurung diteruskan ke constructor-nya. Kamu memakai pointer ini seperti
pointer lain, dengan `*`, `->`, dan pemeriksaan `nullptr`. Tidak ada
`delete` di mana pun, dan robotnya tetap dibongkar.

*Unique* berarti pemiliknya tepat satu. Karena itu, pointer ini tidak
bisa disalin:

    exercises/22/04-copy-error.cpp: In function ‘int main()’:
    exercises/22/04-copy-error.cpp:11:19: error: use of deleted function ‘std::unique_ptr<_Tp, _Dp>::unique_ptr(co...

Pesan lengkapnya panjang. `use of deleted function` yang muncul bersama
`unique_ptr` berarti "kamu mencoba menyalin sebuah pemilik".
Kepemilikannya bisa kamu serahkan dengan `std::move`. Setelah itu,
pointer yang lama berisi `nullptr`.

## Pemilik dan pengunjung

Untuk setiap pointer, tanyakan: apakah ini pemiliknya, atau hanya
melihat?

| Peran | Tipe |
|---|---|
| satu-satunya pemilik | `std::unique_ptr<T>` |
| fungsi yang memakai object-nya | `T&` atau `const T&` |
| hanya melihat, mungkin tidak ada isinya | `T*` |
| mengambil alih kepemilikan | `std::unique_ptr<T>` sebagai parameter |

Di C++ modern, pointer biasa `T*` tidak pernah memiliki apa pun. Kamu
bisa mendapatkannya dari smart pointer dengan `owner.get()`.

## Object yang berisi jenisnya sendiri

Struct tidak bisa punya member dengan tipenya sendiri, karena ukurannya
akan menjadi tak terhingga. Yang bisa adalah pointer ke tipe itu. Contoh
ini adalah **linked list**, tempat setiap node memiliki node berikutnya:

```cpp
struct Node {
    std::string text;
    std::unique_ptr<Node> next;
};
```

```cpp
std::unique_ptr<Node> head;
for (const std::string text : {"third", "second", "first"}) {
    auto node = std::make_unique<Node>(text);
    node->next = std::move(head);
    head = std::move(node);
}

for (const Node* node = head.get(); node != nullptr; node = node->next.get()) {
    std::cout << node->text << "\n";
}
```

    first
    second
    third

Saat `head` dihancurkan, ia menghancurkan node pertama, yang
menghancurkan node berikutnya, dan seterusnya. Dalam program sungguhan,
pakai `std::vector`, yang lebih cepat untuk hampir semua hal. List ini
dibahas karena gagasan yang sama bisa dipakai untuk membuat tree, seperti
di bagian tantangan.

## std::shared_ptr

Kadang sebuah object punya beberapa pemilik, dan harus tetap hidup
selama masih ada salah satunya. `std::shared_ptr` menghitung jumlah
pemiliknya:

```cpp
auto picture = std::make_shared<std::string>("tree.png");
std::cout << "owners: " << picture.use_count() << "\n";
{
    std::vector<std::shared_ptr<std::string>> sprites(3, picture);
    std::cout << "owners: " << picture.use_count() << "\n";
}
std::cout << "owners: " << picture.use_count() << "\n";
return 0;
```

    owners: 1
    owners: 4
    owners: 1

Pointer ini boleh disalin. Setiap salinan menambah satu pemilik, dan
pemilik terakhir yang pergi menghancurkan object-nya.

Kepemilikan bersama membuat kita sulit mengatakan kapan sesuatu
berakhir. Dua object yang saling memiliki tidak akan pernah berakhir.
Pakai `std::shared_ptr` hanya kalau pemiliknya memang ada beberapa.

## Apakah kamu memang perlu pointer?

Biasanya tidak. Pilih dengan urutan ini:

1. Variabel biasa.
2. `std::vector`, `std::string`, atau `std::map`. Ketiganya mengurus
   pemakaian heap untukmu.
3. `std::unique_ptr`.
4. `std::shared_ptr`.

::: try-this
Di `exercises/22/01-unique.cpp`, ganti panggilannya menjadi
`make_robot(false)`. Apa yang terjadi di `first->name`? Tambahkan
pemeriksaan.
:::

## PR

::: homework
### Soal 1 — Tanpa delete

Buka `exercises/22/homework/01-no-delete.cpp`. Ganti `new` dan `delete`
dengan `std::make_unique`.

### Soal 2 — Serah terima

Buka `exercises/22/homework/02-hand-over.cpp`. Tulis class `Garage`.
`park(car)` mengambil alih kepemilikan sebuah mobil. `leave()`
mengembalikan mobil yang terakhir masuk, atau `nullptr` kalau garasinya
kosong.

### Soal 3 — Siapa pemiliknya?

Buka `exercises/22/homework/03-who-owns.cpp`. Program itu memakai
`shared_ptr` di mana-mana. Padahal pemiliknya satu, dan `report` hanya
melihat. Pilih tipe yang lebih tepat.

### Tantangan — Search tree

Buka `exercises/22/homework/04-tree.cpp`. Di dalam search tree, nilai
yang lebih kecil ditaruh di kiri sebuah node dan nilai lainnya di kanan.
Tulis `insert` dan `print_sorted`, keduanya rekursif. Kalau 50, 30, 70,
20, 40, 60 dimasukkan, program mencetaknya secara berurutan.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](22-smart-pointers-solutions.html).
