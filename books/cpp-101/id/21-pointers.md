# 21. Pointer dan masa hidup

Setiap variabel menempati suatu tempat di memori. Tempat itu punya
**alamat**, yaitu sebuah angka. **Pointer** adalah variabel yang
menyimpan alamat. Dengan pointer, object bisa saling merujuk, misalnya
ruangan-ruangan dalam sebuah game.

Bab ini juga mengajukan pertanyaan yang bisa diabaikan di bab-bab
sebelumnya: berapa lama sebuah object ada? Pointer hanya berguna selama
object yang ditunjuknya masih ada. Sebagian besar bug memori di C++
berasal dari kehilangan jejak soal itu.

## Alamat dan nilai

Memori adalah deretan panjang sel bernomor, masing-masing satu byte.
Sebuah `int` memakai empat sel yang bersebelahan. Nomor sel pertamanya
adalah alamat `int` itu. Saat kamu menulis `int score = 50;`, compiler
memilih tempat untuk `score` dan mengingatnya. Kamu memakai namanya,
mesin memakai alamatnya.

Pointer menyimpan alamat seperti itu di dalam variabelnya sendiri:

```cpp
int score = 50;
int* pointer = &score;

std::cout << std::boolalpha;
std::cout << "value: " << *pointer << "\n";
*pointer = 80;
std::cout << "score: " << score << "\n";

int other = 7;
pointer = &other;
std::cout << "value: " << *pointer << "\n";

pointer = nullptr;
std::cout << "points at something: " << (pointer != nullptr) << "\n";
```

    value: 50
    score: 80
    value: 7
    points at something: false

| Kode | Dibaca sebagai |
|---|---|
| `int* pointer` | pointer ke sebuah `int` |
| `&score` | alamat dari `score` |
| `*pointer` | nilai yang ditunjuk pointer itu |
| `nullptr` | tidak menunjuk ke mana-mana |

Baca programnya baris demi baris. `pointer = &score` menyimpan tempat
`score` berada. `*pointer = 80` pergi ke tempat itu dan menulis 80 di
sana. Hanya ada satu `int` yang menyimpan nilai itu, jadi `score`
sekarang 80. Lalu `pointer = &other` membuat pointer yang sama merujuk
ke variabel lain. `score` tidak tersentuh oleh langkah itu. Terakhir,
`nullptr` adalah nilai khusus yang berarti "tidak ada alamat sama sekali".

Simbol `*` dan `&` masing-masing punya dua tugas. Setelah sebuah tipe,
keduanya membentuk pointer atau reference. Di depan sebuah variabel, `&`
mengambil alamatnya dan `*` menuju ke nilainya. Menuju ke nilai itu
disebut **dereference** pointer.

Alamat itu sendiri adalah angka yang bisa kamu cetak. `std::cout`
menampilkannya dalam heksadesimal, dengan `0x` di depannya:

```cpp
int score = 50;
int* pointer = &score;

std::cout << "address of score:   " << &score << "\n";
std::cout << "value of pointer:   " << pointer << "\n";
std::cout << "address of pointer: " << &pointer << "\n";
std::cout << "size of an int:     " << sizeof(score) << " bytes\n";
std::cout << "size of a pointer:  " << sizeof(pointer) << " bytes\n";
```

    address of score:   0x7ffd1bc19a9c
    value of pointer:   0x7ffd1bc19a9c
    address of pointer: 0x7ffd1bc19aa0
    size of an int:     4 bytes
    size of a pointer:  8 bytes

Dua baris pertama sama: pointer itu menyimpan alamat `score`. Pointer
juga sebuah variabel, jadi ia punya alamatnya sendiri, yaitu baris
ketiga. Di sistem 64-bit, sebuah alamat memakai 8 byte, apa pun tipe
yang ditunjuknya.

::: try-this
Jalankan `exercises/21/04-addresses.cpp` dua atau tiga kali.
Alamat-alamatnya berubah. Linux menaruh program di tempat yang berbeda
setiap kali dijalankan, supaya penyerang tidak bisa menebak letak
sesuatu. Jarak antara `score` dan `pointer` tetap sama. Jangan pernah
menyimpan alamat ke dalam file untuk dipakai saat program dijalankan
lagi.
:::

::: warn
Memakai `*pointer` saat isinya `nullptr` adalah undefined behaviour.
Dalam praktiknya, program biasanya berhenti dengan `Segmentation fault`.
Selalu beri pointer sebuah nilai saat kamu membuatnya, walaupun hanya
`nullptr`. Pointer tanpa nilai awal, `int* pointer;`, menyimpan alamat
sembarang, dan tidak ada yang memberi tahu bahwa alamat itu salah.
:::

### Letak bintang

`int* pointer`, `int *pointer`, dan `int * pointer` artinya sama. Buku
ini menulis `int* pointer`, karena tipenya adalah "pointer ke `int`".
Ada satu jebakan. `*` berlaku untuk setiap nama secara terpisah:

```cpp
int* first, second;
first = &score;
second = &score;
```

    exercises/21/06-declare-error.cpp: In function ‘int main()’:
    exercises/21/06-declare-error.cpp:11:14: error: invalid conversion from ‘int*’ to ‘int’ [-fpermissive]
       11 |     second = &score;
          |              ^~~~~~
          |              |
          |              int*
    exercises/21/06-declare-error.cpp:11:14: note: possible fix: dereference with ‘*’
       11 |     second = &score;
          |              ^~~~~~
          |              *

Hanya `first` yang berupa pointer. `second` adalah `int` biasa, jadi ia
tidak bisa menerima alamat. Catatan `possible fix: dereference with ‘*’`
adalah tebakan compiler, dan di sini tebakannya salah. Perbaikan yang
benar adalah satu definisi per baris, yang memang sudah menjadi aturan
di buku ini.

## Pointer sebagai parameter

Fungsi menerima copy dari argumennya. Supaya fungsi bisa mengubah
variabel milik pemanggilnya, Bab 13 memakai reference. Pointer bisa
melakukan tugas yang sama. Kedua versi `swap` di bawah menukar dua
angka:

```cpp
void swap_with_pointers(int* a, int* b) {
    int old_a = *a;
    *a = *b;
    *b = old_a;
}

void swap_with_references(int& a, int& b) {
    int old_a = a;
    a = b;
    b = old_a;
}

int main() {
    int left = 1;
    int right = 2;

    swap_with_pointers(&left, &right);
    std::cout << left << " " << right << "\n";

    swap_with_references(left, right);
```

    2 1
    1 2

Bedanya ada di pemanggilan. Dengan pointer, pemanggil menulis `&left`,
jadi pembaca bisa melihat bahwa `left` mungkin berubah. Di dalamnya,
fungsi harus menulis `*a` setiap kali. Dengan reference, pemanggilan
terlihat seperti pemanggilan biasa, dan isi fungsinya memakai nama-nama
itu secara langsung. Parameter pointer juga bisa `nullptr`, jadi fungsi
yang teliti memeriksanya lebih dulu. Reference tidak bisa kosong, jadi
tidak ada yang perlu diperiksa.

## Pointer atau reference?

Keduanya merujuk ke object lain. Perbedaannya:

| Reference | Pointer |
|---|---|
| selalu merujuk ke sesuatu | boleh `nullptr` |
| selalu merujuk ke object yang sama | bisa diarahkan ke tempat lain |
| dipakai seperti object-nya sendiri | perlu `*` atau `->` |
| harus diisi saat dibuat | bisa diisi belakangan |

Pakai reference kalau bisa. Pakai pointer kalau mungkin tidak ada yang
ditunjuk, atau kalau yang ditunjuk harus bisa berganti.

Pencarian yang bisa gagal adalah contoh yang umum:

```cpp
Player* find_player(std::vector<Player>& players, const std::string& name) {
    for (Player& player : players) {
        if (player.name == name) {
            return &player;
        }
    }
    return nullptr;
}
```

```cpp
std::vector<Player> players = {{"Keiko", 70}, {"Arif", 95}};

for (const std::string name : {"Arif", "Sari"}) {
    if (Player* player = find_player(players, name)) {
        player->score += 5;
        std::cout << player->name << " now has " << player->score << "\n";
    } else {
        std::cout << name << " is not playing\n";
    }
}
```

    Arif now has 100
    Sari is not playing

`player->score` adalah singkatan dari `(*player).score`. Tanda kurung
diperlukan dalam bentuk panjangnya, karena `.` mengikat lebih kuat
daripada `*`. Di dalam kondisi, pointer dianggap `true` kalau isinya
bukan `nullptr`.

`if` itu mendeklarasikan `player` di dalam kondisinya. Ini bentuk yang
lebih pendek dari `if (auto at_sign = email.find('@'); at_sign != std::string::npos)`
di Bab 9: tanpa `;` dan tanpa pengujian terpisah, variabel baru itu
sendiri yang menjadi kondisinya. Seperti di Bab 9, `player` hanya ada di
dalam `if` dan `else`-nya.

`find_player` mengembalikan alamat elemen di dalam vector, bukan alamat
sebuah copy. Itulah sebabnya loop-nya memakai `Player& player`. Mengubah
`player->score` di `main` mengubah elemen di `players`.

Reference tidak bisa melakukan tugas ini. `find_player` harus
mengembalikan sesuatu, bahkan saat pemain itu tidak ada. Jalan keluar
yang biasa adalah pointer yang bisa `nullptr`, seperti di sini, atau
sebuah posisi, seperti `find` di Bab 16 yang mengembalikan iterator yang
bisa bernilai `end()`.

### Apa yang terjadi tanpa pemeriksaan

Hapus `if`-nya dan cari pemain yang tidak ada:

```cpp
int main() {
    std::vector<Player> players = {{"Keiko", 70}, {"Arif", 95}};
    std::cout << "looking for Sari" << std::endl;
    Player* player = find_player(players, "Sari");
    std::cout << player->score << std::endl;  // no check for nullptr
    std::cout << "done" << std::endl;
```

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o null-crash exercises/21/08-null-crash.cpp
./null-crash
```

Output:

    looking for Sari
    Segmentation fault (core dumped)

Tidak ada warning, dan tidak ada baris `done`. Sistem operasi
menghentikan program saat program mencoba membaca di dekat alamat 0,
yang bukan milik siapa pun. `Segmentation fault` memberi tahu bahwa
memori dipakai dengan salah, tetapi tidak memberi tahu di mana. Bab 24
menunjukkan alat yang menyebutkan barisnya. Program ini memakai
`std::endl`, yang langsung mengirim output saat itu juga. Dengan `"\n"`,
baris pertama bisa saja masih menunggu di buffer saat program mati, dan
kamu tidak akan melihat apa pun.

### const dan pointer

Pointer melibatkan dua hal, pointer itu sendiri dan nilai yang
ditunjuknya. Keduanya bisa `const`, dan letak `const` menentukan yang
mana:

| Definisi | Boleh mengubah nilainya? | Boleh menunjuk ke tempat lain? |
|---|---|---|
| `int* p` | ya | ya |
| `const int* p` | tidak | ya |
| `int* const p` | ya | tidak |
| `const int* const p` | tidak | tidak |

Baca dari kanan ke kiri: `int* const p` adalah "p adalah const pointer
ke int". Compiler menegakkan keduanya:

```cpp
const int* view = &score;  // may not change the value
view = &bonus;             // fine: it may point elsewhere
*view = 10;

int* const fixed = &score; // may not point elsewhere
*fixed = 10;               // fine: it may change the value
fixed = &bonus;
```

    exercises/21/07-const-error.cpp: In function ‘int main()’:
    exercises/21/07-const-error.cpp:13:11: error: assignment of read-only location ‘* view’
       13 |     *view = 10;
          |     ~~~~~~^~~~
    exercises/21/07-const-error.cpp:17:11: error: assignment of read-only variable ‘fixed’
       17 |     fixed = &bonus;
          |     ~~~~~~^~~~~~~~

`const int*` adalah yang paling umum. Ia adalah versi pointer dari
`const int&`: fungsi bisa melihat nilainya, tetapi tidak bisa mengubahnya.
`longest` di PR mengembalikan pointer seperti itu.

## Masa hidup

Setiap object dibuat pada satu saat dan dihancurkan pada saat lain.
Waktu di antaranya adalah **masa hidup** (*lifetime*) object itu. Untuk
variabel biasa, masa hidupnya berakhir di kurung kurawal penutup
bloknya.

Class bisa bereaksi terhadap hal itu. **Destructor**, ditulis `~Name()`,
berjalan saat object dihancurkan:

```cpp
class Noisy {
public:
    explicit Noisy(std::string name) : name_(std::move(name)) {
        std::cout << "create " << name_ << "\n";
    }
    ~Noisy() { std::cout << "destroy " << name_ << "\n"; }

private:
    std::string name_;
};
```

```cpp
Noisy a("a");
{
    Noisy b("b");
    Noisy c("c");
    std::cout << "end of the inner block\n";
}
std::cout << "end of main\n";
```

    create a
    create b
    create c
    end of the inner block
    destroy c
    destroy b
    end of main
    destroy a

`b` dan `c` berakhir di kurung kurawal bagian dalam, dan `a` di akhir
`main`. Object dihancurkan dengan urutan terbalik dari urutan
pembuatannya. Kamu tidak pernah memanggil destructor sendiri, dan kamu
tidak mungkin lupa memanggilnya. Bab 23 melanjutkan dari sini.

Mengapa urutannya terbalik? Object yang dibuat belakangan mungkin
bergantung pada object yang dibuat lebih dulu. `c` bisa saja menyimpan
reference ke `b`. Kalau `b` hilang lebih dulu, `c` akan merujuk ke
sesuatu yang sudah tidak ada, di saat-saat terakhir hidupnya. Dengan
menghancurkan dalam urutan terbalik, apa pun yang menjadi dasar sebuah
object masih ada saat object itu hilang.

Aturan yang sama berlaku untuk setiap blok, termasuk isi loop dan isi
fungsi:

```cpp
void visit() {
    Noisy guest("guest");
    std::cout << "in visit\n";
}

int main() {
    for (int round = 1; round <= 2; ++round) {
        Noisy step("step " + std::to_string(round));
        std::cout << "round " << round << "\n";
    }
    visit();
    visit();
    std::cout << "end of main\n";
```

    create step 1
    round 1
    destroy step 1
    create step 2
    round 2
    destroy step 2
    create guest
    in visit
    destroy guest
    create guest
    in visit
    destroy guest
    end of main

Setiap putaran loop membuat `step` baru dan menghancurkannya di akhir
putaran itu. Setiap pemanggilan `visit` membuat `guest` baru. Tidak ada
yang bertahan dari satu putaran atau satu pemanggilan ke berikutnya. Itu
juga sebabnya variabel lokal mulai lagi dari nilai pertamanya di setiap
pemanggilan.

| Jenis object | Masa hidup dimulai | Masa hidup berakhir |
|---|---|---|
| variabel lokal | di definisinya | di kurung kurawal penutup bloknya |
| variabel di isi loop, atau variabel range-based `for` | setiap putaran | akhir putaran itu |
| variabel yang dideklarasikan di dalam kurung `for (int i = 0; ...)` | sebelum putaran pertama | saat loop selesai |
| parameter fungsi | saat fungsi dipanggil | saat fungsi selesai |
| elemen vector | saat ditambahkan | saat dihapus, atau saat vector-nya berakhir |
| object sementara, seperti `std::string("a") + "b"` | di tempat ia dibuat | akhir seluruh statement |

## Dangling pointer

Pointer tidak membuat sebuah object tetap hidup. Kalau object-nya sudah
tidak ada, pointer-nya masih menyimpan alamat yang lama:

```cpp
int* pointer = nullptr;
{
    int number = 5;
    pointer = &number;
}
std::cout << *pointer;   // undefined behaviour: number is gone
```

Itu disebut **dangling pointer** (pointer yang menggantung). Memori
tempat `number` berada masih ada. Hanya saja sekarang memori itu bebas
dipakai untuk keperluan lain. Pemanggilan fungsi berikutnya bisa menaruh
variabelnya sendiri di tempat yang sama. Jadi membaca `*pointer` bisa
menghasilkan 5, atau angka lain, dan menulis lewat pointer itu bisa
merusak variabel yang sama sekali tidak berhubungan. Itulah arti
**undefined behaviour**: bahasa ini tidak menjanjikan apa pun tentang
apa yang terjadi, dan hasilnya bisa berubah tergantung compiler,
opsinya, atau harinya.

Dua penyebab yang umum:

- mengembalikan alamat sebuah variabel lokal
- menyimpan pointer ke elemen sebuah vector, lalu menambah isi vector
  itu. Saat tempatnya habis, vector memindahkan semua elemennya ke
  tempat baru.

Penyebab pertama sering ditangkap oleh compiler:

```cpp
int* make_number() {
    int number = 5;
    return &number;
}
```

    exercises/21/10-return-local.cpp: In function ‘int* make_number()’:
    exercises/21/10-return-local.cpp:11:12: warning: address of local variable ‘number’ returned [-Wreturn-local-addr]
       11 |     return &number;
          |            ^~~~~~~
    exercises/21/10-return-local.cpp:10:9: note: declared here
       10 |     int number = 5;
          |         ^~~~~~

g++ memberi warning ini bahkan tanpa `-Wall`. Perlakukan warning ini
sebagai error. Kalau programnya tetap kamu jalankan, ia mencetak
`null`: g++ membuat fungsi itu mengembalikan `nullptr`, bukan alamat
yang sudah mati. Compiler lain bisa mengembalikan alamat lama itu.
Compiler hanya melihat kasus sederhana seperti ini. Kalau alamatnya
lewat variabel lain atau fungsi lain lebih dulu, tidak ada warning.

Penyebab kedua perlu melihat lebih dekat cara vector menyimpan
elemennya. Elemen-elemen itu terletak berdampingan dalam satu potong
memori yang diminta vector saat program berjalan. Bab 22 menyebut
memori itu heap. Vector meminta tempat lebih banyak daripada yang
dibutuhkannya, yaitu **capacity**-nya. Saat `push_back` mendapati
tempatnya penuh, vector mengambil potongan yang lebih besar, meng-copy
atau me-move elemen-elemennya ke sana, lalu mengembalikan potongan yang
lama. Program ini mengamati alamat elemen pertama, `numbers.data()`:

```cpp
std::vector<int> numbers;
const int* place = numbers.data();

for (int i = 1; i <= 20; ++i) {
    numbers.push_back(i);
    if (numbers.data() != place) {
        std::cout << "size " << numbers.size() << ", capacity "
                  << numbers.capacity() << ": moved to a new place\n";
        place = numbers.data();
    }
}
```

    size 1, capacity 1: moved to a new place
    size 2, capacity 2: moved to a new place
    size 3, capacity 4: moved to a new place
    size 5, capacity 8: moved to a new place
    size 9, capacity 16: moved to a new place
    size 17, capacity 32: moved to a new place

Dalam 20 pemanggilan `push_back`, capacity-nya berubah enam kali, dan
elemen-elemennya berpindah lima kali: baris pertama adalah alokasi
pertama, saat belum ada yang perlu dipindahkan.
Capacity-nya berlipat dua setiap kali, jadi perpindahan makin jarang
saat vector makin besar. Dengan library milik g++, angkanya 1, 2, 4, 8,
dan seterusnya. Library lain memakai langkah yang lain. Setiap pointer,
reference, atau iterator ke sebuah elemen menjadi tidak valid setelah
perpindahan seperti itu, dan dari luar kamu tidak bisa melihat kapan hal
itu akan terjadi.

| Operasi pada `std::vector` | Pointer ke elemen tetap valid? |
|---|---|
| membaca, mengubah nilai sebuah elemen | ya |
| `push_back`, `insert` di dalam capacity | ya, untuk elemen sebelum perubahan |
| `push_back`, `insert` melebihi capacity | tidak, semuanya tidak |
| `erase` | hanya untuk elemen sebelum yang dihapus |
| `clear`, atau vector-nya berakhir | tidak, semuanya tidak |
| `reserve(n)` dengan n yang lebih besar | tidak, semuanya tidak |

Aturannya: siapa pun yang memakai pointer harus yakin bahwa object-nya
hidup cukup lama. Dalam praktiknya, itu berarti tiga kebiasaan:

1. Buat pointer berumur pendek. Ambil pointer-nya, pakai, dan jangan
   menyimpannya untuk nanti.
2. Jangan mengubah vector selagi kamu memegang pointer ke dalamnya.
3. Kalau sebuah object harus ditemukan lagi nanti, ingat posisinya atau
   namanya, bukan alamatnya.

Bab 24 menunjukkan alat yang menemukan kesalahan seperti ini.

::: try-this
Di `exercises/21/11-grow.cpp`, tambahkan `numbers.reserve(20);` di baris
baru antara `const int* place = numbers.data();` dan loop `for`.
Tebak output-nya, lalu jalankan. Berapa baris yang tersisa, dan
mengapa masih ada satu?
:::

::: note
Kode lama memakai array C, `int scores[3];`, dan menelusurinya dengan
aritmetika pointer, `*(scores + 1)`. Kamu mungkin menemuinya di kode
orang lain. Di buku ini, `std::vector` atau `std::array` yang melakukan
tugas itu, dan index atau range menggantikan aritmetika pointer.
:::

## PR

::: homework
### Soal 1 — Telusuri

Baca `exercises/21/homework/01-trace.cpp` dan tulis apa yang dicetaknya.
Buat gambar dengan kotak untuk variabel dan panah untuk pointer. Setelah
itu, jalankan.

### Soal 2 — Kata terpanjang

Buka `exercises/21/homework/02-longest.cpp`. Kembalikan pointer ke kata
terpanjang, atau `nullptr` kalau tidak ada kata sama sekali.

### Soal 3 — Dangling

Buka `exercises/21/homework/03-dangling.cpp`. Program itu mencetak bahwa
elemen pertama sudah berpindah. Jelaskan sebabnya, lalu ubah programnya
supaya `first` valid saat dipakai.

### Tantangan — Timer

Buka `exercises/21/homework/04-timer.cpp`. Program itu mengukur berapa
lama sebuah loop berjalan. Tulis class `Timer` yang menyimpan waktu di
constructor-nya dan mencetak waktu yang sudah lewat di destructor-nya.
Setelah itu, `main` hanya perlu `Timer timer("sum");` di awal. Member
yang menyimpan waktu itu bertipe sama dengan nilai yang dikembalikan
`now()`, yaitu `std::chrono::steady_clock::time_point`.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](21-pointers-solutions.html).
