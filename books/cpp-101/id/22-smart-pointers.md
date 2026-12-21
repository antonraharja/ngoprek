# 22. Smart pointer

Variabel biasa hidup sampai akhir bloknya. Kadang itu terlalu singkat,
atau ukurannya baru diketahui saat program berjalan. Object seperti itu
hidup di **heap**, yaitu memori yang bisa kamu minta kapan saja.

## Stack dan heap

Program yang sedang berjalan memakai dua area memori utama untuk
object-object-nya.

**Stack** menyimpan variabel lokal. Saat sebuah fungsi dipanggil,
variabel-variabelnya mendapat tempat di puncak stack. Saat fungsi itu
selesai, tempat itu diambil kembali, sekaligus. Cara ini cepat dan
tidak perlu pencatatan, tetapi setiap object jadi terikat pada satu
blok. Stack juga kecil, hanya beberapa megabyte di Linux.

**Heap** adalah kolam besar yang bisa diambil dan dikembalikan oleh
program dalam urutan apa pun. Object di heap hidup sampai ada yang
menyatakan bahwa object itu tidak dibutuhkan lagi. Itu berguna, dan
sekaligus itulah masalahnya: harus ada yang menyatakannya, tepat satu
kali.

| | Stack | Heap |
|---|---|---|
| menyimpan | variabel lokal, parameter | object yang kamu minta |
| masa hidup | berakhir di kurung kurawal penutup | sampai dilepaskan |
| ukuran | kecil, beberapa MB | sebagian besar memori komputer |
| kecepatan mendapat tempat | sangat cepat | lebih lambat, library harus mencari |
| siapa yang membersihkan | otomatis | kamu, atau object yang memilikinya |

Selama ini kamu sudah memakai heap tanpa melihatnya. `std::vector`
menyimpan sebagian kecil dirinya di stack, dan elemen-elemennya di heap.
`std::string` melakukan hal yang sama untuk teks yang panjang; teks yang
pendek muat di dalam object string itu sendiri (Bab 5). Saat vector
atau string itu berakhir, ia melepaskan memori tersebut. Bab ini menunjukkan cara melakukan hal
yang sama untuk satu object.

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

"Setiap jalur" adalah bagian yang sulit. Fungsi ini menyerah lebih awal
saat baterainya lemah. `Robot` adalah struct yang constructor-nya
mencetak `build` dan destructor-nya mencetak `scrap`; bagian berikutnya
menunjukkannya secara lengkap. Program lengkapnya ada di
`exercises/22/05-early-return.cpp`:

```cpp
void test(int battery) {
    Robot* robot = new Robot("R" + std::to_string(battery));
    if (battery < 20) {
        std::cout << "battery low, stop\n";
        return;  // the delete below never runs
    }
    std::cout << robot->name << " passes\n";
    delete robot;
}

int main() {
    test(80);
    test(10);
    std::cout << "end of main\n";
```

    build R80
    R80 passes
    scrap R80
    build R10
    battery low, stop
    end of main

Robot pertama dibuat lalu dibongkar. Robot kedua dibuat dan tidak pernah
dibongkar. Memorinya tetap terpakai sampai program berakhir, dan tidak
ada lagi yang bisa menjangkaunya, karena satu-satunya pointer ke sana,
`robot`, sudah hilang. Dalam program yang berjalan berhari-hari, seperti
server atau game, leak kecil terus bertambah sampai memorinya penuh.

Kamu bisa menambahkan `delete robot;` sebelum `return`. Lalu setiap
`return` baru juga membutuhkannya, begitu pula setiap error yang keluar
dari fungsi, seperti yang ditunjukkan Bab 27. Mudah sekali melewatkan
satu, dan compiler tidak membantu.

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

Bagaimana cara kerjanya? `unique_ptr` adalah class kecil yang menyimpan
sebuah pointer biasa. Destructor-nya memanggil `delete` pada pointer
itu. Karena `unique_ptr` adalah variabel lokal, destructor-nya berjalan
di kurung kurawal penutup, di setiap jalur. Ini aturan yang sama dengan
yang kamu lihat pada `Noisy` di Bab 21. Berikut pengujian baterai tadi
sekali lagi, dengan `unique_ptr`:

```cpp
void test(int battery) {
    auto robot = std::make_unique<Robot>("R" + std::to_string(battery));
    if (battery < 20) {
        std::cout << "battery low, stop\n";
        return;  // robot is scrapped here too
    }
    std::cout << robot->name << " passes\n";
```

    build R80
    R80 passes
    scrap R80
    build R10
    battery low, stop
    scrap R10
    end of main

Sekarang `R10` juga dibongkar, di `return` yang lebih awal itu.
`unique_ptr` sama kecil dan sama cepatnya dengan pointer biasa.
Keamanannya tidak memakan biaya apa pun saat program berjalan.

*Unique* berarti pemiliknya tepat satu. Karena itu, pointer ini tidak
bisa disalin:

```cpp
auto first = std::make_unique<int>(5);
auto second = first;
```

    exercises/22/04-copy-error.cpp: In function ‘int main()’:
    exercises/22/04-copy-error.cpp:11:19: error: use of deleted function ‘std::unique_ptr<_Tp, _Dp>::unique_ptr(const std::unique_ptr<_Tp, _Dp>&) [with _Tp = int; _Dp = std::default_delete<int>]’
       11 |     auto second = first;
          |                   ^~~~~
    In file included from /usr/include/c++/15/memory:80,
                     from exercises/22/04-copy-error.cpp:7:
    /usr/include/c++/15/bits/unique_ptr.h:524:7: note: declared here
      524 |       unique_ptr(const unique_ptr&) = delete;
          |       ^~~~~~~~~~
    exercises/22/04-copy-error.cpp:11:19: note: use ‘-fdiagnostics-all-candidates’ to display considered candidates
       11 |     auto second = first;
          |                   ^~~~~

Baca baris error pertama. `use of deleted function` yang muncul bersama
`unique_ptr(const std::unique_ptr<...>&)`, yaitu fungsi yang membuat
copy (Bab 23 menjelaskannya), berarti "kamu mencoba menyalin sebuah
pemilik". Baris `note: declared
here` menunjuk ke dalam library, tempat copy itu ditandai `= delete`.
Kepemilikannya bisa kamu serahkan dengan `std::move`. Setelah itu,
pointer yang lama berisi `nullptr`.

Mengapa copy dilarang? Kalau dua `unique_ptr` menyimpan alamat yang
sama, kedua destructor-nya akan men-`delete` object yang sama. Menghapus
dua kali adalah undefined behaviour. Dengan melarang copy, kesalahan itu
menjadi mustahil di-compile.

### Menyerahkan dan melepaskan

Sebuah fungsi bisa mengambil alih sebuah object dengan menerima
`unique_ptr` sebagai nilai. Dengan begitu object itu menjadi milik
fungsi tersebut dan berakhir bersamanya:

```cpp
void recycle(std::unique_ptr<Robot> robot) {
    std::cout << "recycling " << robot->name << "\n";
}  // robot is the owner here, so the robot ends here

int main() {
    auto first = std::make_unique<Robot>("R1");
    recycle(std::move(first));
    std::cout << "back in main\n";

    auto second = std::make_unique<Robot>("R2");
    second.reset();  // destroy it now
    std::cout << "second is empty: " << std::boolalpha << (second == nullptr) << "\n";

    second = std::make_unique<Robot>("R3");
    std::cout << "end of main\n";
```

    build R1
    recycling R1
    scrap R1
    back in main
    build R2
    scrap R2
    second is empty: true
    build R3
    end of main
    scrap R3

`recycle(std::move(first))` memindahkan kepemilikannya ke parameter.
Saat `recycle` selesai, parameternya berakhir, dan begitu pula `R1`.
Pada saat itu `first` di `main` sudah kosong. `second.reset()`
menghancurkan object-nya saat itu juga dan membuat pointer-nya kosong.
Meng-assign `unique_ptr` baru, seperti pada `R3`, lebih dulu
menghancurkan object yang lama kalau ada.

| Kode | Efek |
|---|---|
| `auto p = std::make_unique<T>(...)` | membuat object yang dimiliki `p` |
| `p->member`, `*p` | memakai object-nya |
| `if (p)` | adakah object-nya? |
| `p.get()` | pointer biasa ke object itu, hanya untuk melihat |
| `p.reset()` | hancurkan object-nya sekarang, `p` menjadi kosong |
| `q = std::move(p)` | `q` memilikinya, `p` kosong |

### unique_ptr di dalam vector

Vector berisi `unique_ptr` memiliki semua object-nya. Menambah elemen
sama seperti pada vector lain, asalkan kamu menyerahkan kepemilikannya:

```cpp
std::vector<std::unique_ptr<Robot>> robots;
for (const std::string name : {"R1", "R2", "R3"}) {
    robots.push_back(std::make_unique<Robot>(name));
}

for (const auto& robot : robots) {
    std::cout << robot->name << " reports\n";
}

robots.erase(robots.begin() + 1);
std::cout << robots.size() << " robots left\n";
```

    build R1
    build R2
    build R3
    R1 reports
    R2 reports
    R3 reports
    scrap R2
    2 robots left
    scrap R1
    scrap R3

`push_back(std::make_unique<Robot>(name))` tidak memerlukan `std::move`:
hasil `make_unique` adalah object sementara, dan object sementara
di-move secara otomatis. `erase` menghancurkan elemennya, dan bersamanya
`R2`. Yang lain pergi di akhir `main`. Dengan g++ mereka pergi sesuai
urutan di vector, dari depan ke belakang; standard tidak menetapkan
urutan ini.

Loop-nya harus memakai reference. Tanpa `&`, loop itu meng-copy setiap
elemen, padahal `unique_ptr` tidak bisa di-copy:

```cpp
for (auto number : numbers) {
    std::cout << *number << "\n";
```

Baris-baris pertama pesannya (dipersingkat):

    exercises/22/08-loop-copy-error.cpp: In function ‘int main()’:
    exercises/22/08-loop-copy-error.cpp:14:24: error: use of deleted function ‘std::unique_ptr<_Tp, _Dp>::unique_ptr(const std::unique_ptr<_Tp, _Dp>&) [with _Tp = int; _Dp = std::default_delete<int>]’
       14 |     for (auto number : numbers) {
          |                        ^~~~~~~

Pesannya menyebutkan baris loop dan copy yang di-delete, sama seperti
sebelumnya. `for (const auto& number : numbers)` memperbaikinya.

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

Aturan ini membuat kode mudah dibaca. Fungsi dengan parameter
`const Robot&` hanya melihat sebuah robot, dan bisa dipakai untuk robot
mana pun, di mana pun robot itu hidup. Fungsi dengan parameter
`std::unique_ptr<Robot>` menyimpan robotnya, dan pemanggilnya harus
menulis `std::move`, sehingga serah terimanya terlihat. Kamu tidak
pernah perlu bertanya apakah sebuah `Robot*` harus di-delete. Tidak
perlu.

::: warn
Pengunjung tidak boleh hidup lebih lama daripada pemiliknya. `T*` yang
didapat dengan `get()` menjadi dangling begitu `unique_ptr`-nya di-reset
atau dihancurkan, persis seperti pointer-pointer di Bab 21.
:::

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

Loop pertama membangun list dari depan. Setiap putaran membuat node
baru, menggantungkan list yang lama di belakangnya, dan menjadikannya
head yang baru. Itulah sebabnya teks-teksnya diberikan dalam urutan
terbalik. Tiga baris dalam satu putaran:

| Baris | Apa yang terjadi |
|---|---|
| `auto node = std::make_unique<Node>(text);` | node baru, `next`-nya kosong |
| `node->next = std::move(head);` | node baru mengambil alih seluruh list yang lama |
| `head = std::move(node);` | head sekarang memiliki node baru itu |

`Node` tidak punya constructor, jadi nilai di dalam
`make_unique<Node>(text)` mengisi member-nya secara berurutan, seperti
`Node{text}`. Tanda kurung biasa bisa dipakai untuk itu sejak C++20.
Member yang tidak diberi nilai, di sini `next`, mulai dalam keadaan
kosong.

Loop kedua hanya membaca, jadi ia berjalan dengan `const Node*` biasa
dari `head.get()`, mengikuti setiap `next.get()` sampai bertemu
`nullptr`.

Saat `head` dihancurkan, ia menghancurkan node pertama, yang
menghancurkan node berikutnya, dan seterusnya. Setiap node dihancurkan
di dalam destructor node sebelumnya, jadi list dengan beberapa ratus
ribu node bisa menghabiskan stack yang kecil itu dan crash. Dalam
program sungguhan,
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
```

    owners: 1
    owners: 4
    owners: 1

Pointer ini boleh disalin. Setiap salinan menambah satu pemilik, dan
pemilik terakhir yang pergi menghancurkan object-nya. Hitungannya
disimpan di samping object itu. Meng-copy `shared_ptr` menambah satu
pada hitungan itu, dan menghancurkan satu `shared_ptr` menguranginya
satu. Saat hitungannya mencapai 0, object-nya dihapus. Pencatatan itu
membuat `shared_ptr` lebih besar dan lebih lambat daripada `unique_ptr`.

Kepemilikan bersama membuat kita sulit mengatakan kapan sesuatu
berakhir. Dua object yang saling memiliki tidak akan pernah berakhir:

```cpp
struct Person {
    std::string name;
    std::shared_ptr<Person> best_friend;

    explicit Person(std::string person_name) : name(std::move(person_name)) {}
    ~Person() { std::cout << "goodbye " << name << "\n"; }
};

int main() {
    {
        auto keiko = std::make_shared<Person>("Keiko");
        auto arif = std::make_shared<Person>("Arif");
        keiko->best_friend = arif;
        std::cout << "Arif has " << arif.use_count() << " owners\n";
    }
    std::cout << "after the first block\n";
    {
        auto sari = std::make_shared<Person>("Sari");
        auto budi = std::make_shared<Person>("Budi");
        sari->best_friend = budi;
        budi->best_friend = sari;  // now they own each other
        std::cout << "Sari has " << sari.use_count() << " owners\n";
    }
    std::cout << "after the second block\n";
```

    Arif has 2 owners
    goodbye Keiko
    goodbye Arif
    after the first block
    Sari has 2 owners
    after the second block

Keiko dan Arif mengucapkan goodbye di akhir blok pertama. Keiko memiliki
Arif, tetapi tidak ada yang memiliki Keiko selain variabel lokal
`keiko`. Saat variabel itu berakhir, Keiko pergi, dan bersamanya pergi
pula pemilik terakhir Arif.

Sari dan Budi tidak pernah mengucapkan goodbye. Di akhir blok kedua,
variabel lokal `sari` dan `budi` berakhir, dan setiap hitungan turun
dari 2 menjadi 1. Pemilik Sari yang tersisa adalah Budi, dan pemilik
Budi yang tersisa adalah Sari. Tidak ada hitungan yang mencapai 0. Kedua
object tetap ada di memori, dan tidak ada yang bisa menjangkaunya: leak,
tanpa satu `new` pun.

Perbaikannya adalah aturan dari bagian sebelumnya. Tentukan siapa
memiliki siapa. Kalau pertemanannya dua arah, object ketiga, misalnya
daftar semua orang, yang memiliki mereka, dan hubungan di antara mereka
berupa pointer biasa yang hanya melihat.

::: note
Standard library juga punya `std::weak_ptr`, pointer yang mengamati
object milik `shared_ptr` tanpa dihitung sebagai pemilik. Itulah cara
yang biasa untuk memutus lingkaran kalau kamu memang butuh `shared_ptr`.
Buku ini tidak memakainya.
:::

## Apakah kamu memang perlu pointer?

Biasanya tidak. Pilih dengan urutan ini:

1. Variabel biasa.
2. `std::vector`, `std::string`, atau `std::map`. Ketiganya mengurus
   pemakaian heap untukmu.
3. `std::unique_ptr`.
4. `std::shared_ptr`.

Alasan yang sungguhan untuk memakai `unique_ptr`: object-nya harus hidup
lebih lama daripada blok yang membuatnya, object-nya sangat besar, atau
object lain menyimpan pointer ke sana sehingga object itu tidak boleh
berpindah, seperti ruangan-ruangan di mini-proyek Bagian 6. Bab 25
menambahkan satu alasan lagi: vector yang menyimpan object dari
class-class yang berbeda.

::: try-this
Di `exercises/22/01-unique.cpp`, ganti panggilannya menjadi
`make_robot(false)`. Apa yang terjadi di `first->name`? Tambahkan
pemeriksaan. `second` mengambil alih pointer yang kosong itu, jadi
`second->name` juga perlu diperiksa; satu `if (first) { ... }` di sekitar
semua baris sesudah `make_robot` mencakup keduanya.
:::

::: try-this
Di `exercises/22/07-vector-of-unique.cpp`, tambahkan `robots.clear();`
sebelum baris yang mencetak berapa robot yang tersisa. Tebak baris mana
yang muncul dan dalam urutan apa, lalu jalankan.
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
