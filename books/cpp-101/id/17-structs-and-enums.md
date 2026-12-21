# 17. Struct dan enum

Benda nyata punya beberapa sifat. Sebuah buku punya judul, jumlah
halaman, dan sudah selesai kamu baca atau belum. Dengan vector terpisah
untuk judul dan halaman, isinya mudah tertukar. Sebuah **struct**
menyatukan semuanya dalam satu tipe baru.

## Masalah dengan vector terpisah

Berikut satu rak buku yang disimpan dalam dua vector. Elemen 0 dari
`titles` milik elemen 0 dari `pages`, elemen 1 milik elemen 1, dan
seterusnya. Program ini mengurutkan judulnya.

Dari `exercises/17/04-parallel-vectors.cpp`:

```cpp
std::vector<std::string> titles = {"Laskar Pelangi", "Dune", "Emma"};
std::vector<int> pages = {529, 688, 474};

// Sort the titles alphabetically. The pages stay where they were.
std::ranges::sort(titles);

for (std::size_t i = 0; i < titles.size(); ++i) {
    std::cout << titles[i] << ": " << pages[i] << " pages\n";
}
```

    Dune: 529 pages
    Emma: 688 pages
    Laskar Pelangi: 474 pages

Setiap barisnya salah. "Dune" punya 688 halaman, bukan 529. `sort`
memindahkan judulnya, tetapi tidak tahu apa-apa tentang vector kedua,
jadi jumlah halamannya tetap di tempatnya. Hubungan antara judul dan
jumlah halamannya hanya ada di kepalamu, sebagai "indeks yang sama".
Compiler tidak bisa memeriksanya.

Vector yang harus tetap sejajar seperti ini disebut **parallel
vectors**. Cara ini berjalan sampai seseorang mengurutkan, menghapus,
atau menyisipkan di salah satunya dan lupa yang lain. Obatnya adalah
menaruh nilai-nilai yang saling terkait ke dalam satu nilai, lalu
menyimpan satu vector saja yang berisi nilai-nilai itu.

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

Definisi struct adalah sebuah resep, seperti denah rumah. Definisi itu
memberi tahu compiler dua hal: member apa saja yang dimiliki `Book`, dan
berapa banyak memori yang dibutuhkan satu `Book`. Di memori, sebuah
`Book` adalah tiga member-nya yang disimpan berdampingan. Menyalin
sebuah `Book` berarti menyalin ketiganya. Menghancurkannya berarti
menghancurkan ketiganya.

Titik koma itu mudah terlupa, karena badan fungsi diakhiri `}` saja.
Dari `exercises/17/05-missing-semicolon.cpp`:

    exercises/17/05-missing-semicolon.cpp:9:2: error: expected ‘;’ after struct definition
        9 | }
          |  ^
          |  ;

Compiler bahkan menunjukkan di mana `;` harus ditaruh. Aturan ini ada
karena definisi struct boleh diikuti nama variabel, dengan gaya
`struct { int x; } point;`, dan compiler harus tahu di mana seluruh
pernyataan itu berakhir. Sekarang tidak ada yang menulis seperti itu,
tetapi aturannya tetap berlaku.

::: warn
Beri setiap member nilai default, misalnya `int pages = 0;`. Member
tanpa nilai default, di dalam variabel yang dibuat tanpa nilai
(`Book book;`), berisi apa pun yang sebelumnya ada di bagian memori itu.
Membacanya adalah undefined behaviour, dan g++ tidak selalu memberi
warning. Member `std::string` adalah pengecualian: ia mulai kosong
dengan sendirinya.
:::

## Memakainya

Dari `exercises/17/01-struct.cpp`:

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
- `{"Emma", 474}` di dalam vector juga membuat sebuah `Book`. Compiler
  tahu bahwa vector itu berisi buku, jadi nama tipenya tidak perlu
  ditulis.

Mengisi secara berurutan memang singkat, tetapi kamu harus ingat urutan
member-nya. `Book{"Dune", 612}` jelas. `Rectangle{1080, 1920}` tidak:
itu lebar atau tinggi? Designated initialiser menjawabnya di dalam kode
itu sendiri. Pakai designated initialiser kalau arti angkanya tidak
langsung terlihat.

Aturan urutan untuk designated initialiser ada karena member selalu
dibuat dari atas ke bawah. Menulisnya dengan urutan lain akan memberi
kesan urutan pembuatan yang lain. Dari
`exercises/17/06-designated-order.cpp`:

    exercises/17/06-designated-order.cpp: In function ‘int main()’:
    exercises/17/06-designated-order.cpp:16:44: warning: missing initializer for member ‘Book::title’ [-Wmissing-field-initializers]
       16 |     Book book{.pages = 612, .title = "Dune"};
          |                                            ^
    exercises/17/06-designated-order.cpp:16:44: error: designator order for field ‘Book::title’ does not match declaration order in ‘Book’

Baca baris `error:`-nya. `warning:` sebelumnya hanyalah efek samping:
setelah `.title` gagal, compiler menganggap `title` belum diisi.

Struct adalah tipe seperti tipe lainnya. Kamu bisa menyalinnya,
mengirimnya ke fungsi, mengembalikannya, dan menaruhnya di dalam vector.
Kirim sebagai reference `const` kalau fungsinya hanya membaca.

## Salinan dan reference

Variabel struct menyimpan member-nya secara langsung. Meng-assign-nya ke
variabel lain menyalin setiap member, persis seperti pada `int`.

Dari `exercises/17/08-copies.cpp`:

```cpp
struct Player {
    std::string name;
    int health = 100;
};

void hit_copy(Player player) {
    player.health -= 30;
}

void hit(Player& player) {
    player.health -= 30;
}

int main() {
    Player keiko{"Keiko"};
    Player backup = keiko;  // a complete, separate copy

    hit_copy(keiko);
    std::cout << "after hit_copy: " << keiko.health << "\n";

    hit(keiko);
    std::cout << "after hit:      " << keiko.health << "\n";
    std::cout << "backup:         " << backup.health << "\n";
```

    after hit_copy: 100
    after hit:      70
    backup:         100

Aturan dari Bab 13 berlaku tanpa perubahan:

- `hit_copy` mendapat `Player` miliknya sendiri. Fungsi itu mengubah
  salinannya, yang lenyap di akhir fungsi.
- `hit` mendapat reference, jadi fungsi itu mengubah `keiko` sendiri.
- `Player keiko{"Keiko"}` hanya mengisi namanya, jadi `health` dimulai
  dari nilai default-nya, 100.
- `backup` disalin sebelum serangan-serangan itu. Ia pemain yang
  terpisah, dan nilainya masih 100.

Menyalin struct yang berisi `std::string` dan `std::vector` berarti
menyalin seluruh teks dan seluruh elemennya. Itulah sebabnya fungsi yang
hanya membaca struct menerima `const Player&`. Aturannya sama seperti
untuk string: nilai kecil dikirim sebagai nilai, yang lebih besar
sebagai reference `const`.

## Mengembalikan beberapa nilai

Sebuah fungsi mengembalikan satu nilai. Kalau fungsi itu harus
memberikan beberapa nilai, kembalikan struct yang memuat semuanya:

```cpp
struct Stats {
    int lowest = 0;
    int highest = 0;
    double average = 0;
};

// The vector must not be empty.
Stats summarise(const std::vector<int>& values) {
    Stats result{values[0], values[0], 0};
    int sum = 0;
    for (int value : values) {
        result.lowest = std::min(result.lowest, value);
        result.highest = std::max(result.highest, value);
        sum += value;
    }
    result.average = static_cast<double>(sum) / values.size();
    return result;
}
```

```cpp
std::vector<int> scores = {72, 95, 64, 88};

Stats stats = summarise(scores);
std::cout << std::format("lowest {}, highest {}, average {:.1f}\n", stats.lowest,
                         stats.highest, stats.average);

auto [low, high, average] = summarise({5, 3, 9});
std::cout << std::format("lowest {}, highest {}, average {:.1f}\n", low, high, average);
```

    lowest 64, highest 95, average 79.8
    lowest 3, highest 9, average 5.7

Pemanggilan pertama menyimpan hasilnya di sebuah variabel dan membaca
member-nya dengan titik. Pemanggilan kedua memakai **structured
binding**, yang sudah kamu temui bersama map di Bab 15:
`auto [low, high, average]` membongkar struct itu menjadi tiga variabel
baru, sesuai urutan member-nya. Nama di dalam kurung siku bebas kamu
pilih. Yang penting hanya urutannya.

Pemanggilan kedua juga memberikan `{5, 3, 9}` di tempat yang
seharusnya diisi vector. Compiler membuat vector sementara dari kurung
kurawal itu, sama seperti pada
`std::vector<int> scores = {72, 95, 64, 88};`. Vector sementara itu ada
sampai akhir statement, dan itu cukup, karena hasilnya sudah disalin keluar
sebelumnya.

Tanpa struct, kamu butuh tiga fungsi yang masing-masing menjalankan loop
atas nilai-nilainya, atau parameter reference yang diisi oleh fungsi
itu. Struct lebih singkat, dan pemanggilannya jelas menunjukkan apa yang
keluar.

::: try-this
Di `exercises/17/07-stats.cpp`, tambahkan member `count` ke `Stats` lalu
isi di `summarise`. Compile. Structured binding-nya sekarang gagal,
karena ia butuh tepat satu nama untuk setiap member. Tambahkan nama
keempat untuk memperbaikinya.
:::

## Struct di dalam struct

Sebuah member boleh bertipe apa saja: string, vector, atau struct lain.

Dari `exercises/17/09-team.cpp`:

```cpp
struct Player {
    std::string name;
    int score = 0;
};

struct Team {
    std::string name;
    std::vector<Player> players;
};

int total_score(const Team& team) {
    int total = 0;
    for (const Player& player : team.players) {
        total += player.score;
    }
    return total;
}
```

```cpp
Team team{"Garuda", {{"Keiko", 70}, {"Arif", 95}}};
team.players.push_back({"Sari", 82});
team.players[0].score += 10;

for (const Player& player : team.players) {
    std::cout << std::format("{:<6}{:>4}\n", player.name, player.score);
}
std::cout << std::format("{} scored {} in total\n", team.name, total_score(team));
```

    Keiko   80
    Arif    95
    Sari    82
    Garuda scored 257 in total

Initialiser untuk `team` punya kurung kurawal di dalam kurung kurawal.
Pasangan terluar adalah `Team`: sebuah nama dan sebuah vector. Kurung
kurawal milik vector berisi dua pasangan, dan setiap pasangan adalah
sebuah `Player`. Baca dari luar ke dalam.

`team.players[0].score` juga dibaca dari kiri ke kanan: timnya, vector
pemainnya, elemen 0 dari vector itu, skor pemain tersebut. Setiap titik
atau `[]` masuk satu tingkat lebih dalam.

## Mengurutkan berdasarkan member

Algoritma dari `std::ranges` menerima **projection**: bagian mana dari
elemen yang dilihat.

Dari `exercises/17/03-sort-structs.cpp`:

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

`&Player::score` berarti "member `score` dari sebuah `Player`". Ini
kegunaan baru dari tanda `&`. Tidak ada hubungannya dengan reference di
Bab 13: kalau ditulis di depan nama tipe, `::` dan nama member, tanda
itu menyebut member tersebut dari tipenya, tanpa menyebut satu pemain
tertentu. Lalu `sort` membaca member itu dari setiap elemen. Kamu hanya
membutuhkannya untuk projection. Argumen
kedua adalah perbandingannya. `{}` memakai perbandingan biasa, dari yang
terkecil. `std::ranges::greater()` membaliknya, jadi skor tertinggi
muncul lebih dulu.

Tanpa projection, `sort` harus membandingkan dua nilai `Player` utuh,
dan ia tidak tahu caranya. Bab 19 menunjukkan cara mengajari sebuah tipe
untuk membandingkan dirinya sendiri. Dengan projection, `sort` hanya
membandingkan skornya, tetapi tetap memindahkan pemainnya secara utuh.
Nama ikut berpindah bersama skornya, dan itulah yang tidak bisa
dilakukan parallel vectors.

Kamu juga bisa mengirim lambda, seperti di Bab 16:

```cpp
std::ranges::sort(players, [](const Player& a, const Player& b) {
    return a.score > b.score;
});
```

Projection menyatakan hal yang sama dalam satu baris pendek. Pakai
lambda kalau urutannya bergantung pada lebih dari satu member.

Projection yang sama juga bisa dipakai dengan algoritma lain:

| Pemanggilan | Hasil |
|---|---|
| `std::ranges::sort(v, {}, &Player::score)` | terurut berdasarkan skor, terendah lebih dulu |
| `std::ranges::max(v, {}, &Player::score)` | pemain dengan skor tertinggi |
| `std::ranges::find(v, "Arif", &Player::name)` | iterator ke pemain bernama Arif |
| `std::ranges::count(v, 0, &Player::score)` | berapa pemain yang skornya 0 |

`max` mengembalikan pemainnya secara utuh, bukan hanya skornya. Biasanya
itulah yang kamu mau: nama pemenangnya, bukan hanya angkanya.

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

int main() {
    Light light = Light::red;
    for (int i = 0; i < 4; ++i) {
        std::cout << to_string(light) << "\n";
        light = next(light);
    }
```

    red
    green
    yellow
    red

`main` mulai dari merah lalu pindah ke lampu berikutnya empat kali. Enum
tidak bisa mencetak dirinya sendiri, jadi
`exercises/17/02-enum-class.cpp` juga punya fungsi `to_string`: sebuah
`switch` yang mengembalikan `"red"` untuk `Light::red`, dan seterusnya.

Kamu menulis tipenya di depan nilainya: `Light::red`. Nilai yang salah
ketik adalah error compile.

Bandingkan tiga cara menyimpan status lampu lalu lintas:

| Disimpan sebagai | Nilai salah seperti | Ketahuan |
|---|---|---|
| `int` (0, 1, 2) | `7` | tidak pernah; program berjalan dengan nilai ngawur |
| `std::string` | `"gren"` | tidak pernah; setiap perbandingan dengannya bernilai false |
| `enum class Light` | `Light::gren` | oleh compiler |

`enum class` juga menjelaskan dirinya sendiri. Fungsi `Light next(Light)`
menyatakan apa yang diterima dan dikembalikannya. `int next(int)` tidak
menyatakan apa-apa.

`enum class` dan `switch` cocok dipakai bersama. Kalau kamu melupakan
satu nilai dan tidak punya `default`, g++ memberi warning bahwa nilai itu
tidak ditangani. Itulah sebabnya di sini tidak ada `default`. `return`
terakhir ada untuk memenuhi tuntutan compiler, yang memperhitungkan bahwa
sebuah enum bisa berisi nilai di luar daftar.

Seperti inilah warning-nya. Enum di
`exercises/17/10-missing-case.cpp` punya nilai keempat, `flashing`,
yang tidak ditangani oleh `switch`:

    exercises/17/10-missing-case.cpp: In function ‘std::string to_string(Light)’:
    exercises/17/10-missing-case.cpp:13:12: warning: enumeration value ‘flashing’ not handled in switch [-Wswitch]
       13 |     switch (light) {
          |            ^

    unknown

Programnya tetap ter-compile dan berjalan, dan sampai ke `return`
terakhir. Dengan `default:` di dalam `switch`, compiler akan menganggap
kamu sudah memikirkan semua nilai lain, dan tidak akan ada warning.
Warning itu lebih berharga daripada `default`.

Warning-nya menyebut `to_string`, fungsi yang mengubah `Light` menjadi
teks, karena `switch`-nya ada di sana.

::: try-this
Tambahkan nilai `flashing` ke `Light` di
`exercises/17/02-enum-class.cpp` lalu compile. Baca warning-nya.
Warning itu menyebutkan setiap `switch` yang harus diubah.
:::

## Angka di balik enum

Di dalamnya, setiap nilai enum adalah bilangan bulat. Yang pertama 0,
berikutnya 1, dan seterusnya. Kamu bisa memilih angkanya sendiri.

Dari `exercises/17/11-enum-values.cpp`:

```cpp
enum class Level { easy = 1, normal = 2, hard = 5 };

int bonus(Level level) {
    using enum Level;
    switch (level) {
    case easy:
        return 0;
    case normal:
        return 10;
    case hard:
        return 50;
    }
    return 0;
}

int main() {
    Level level = Level::hard;
    std::cout << "hard is " << static_cast<int>(level) << "\n";
    std::cout << "bonus " << bonus(level) << "\n";

    Level from_number = static_cast<Level>(2);
    std::cout << std::boolalpha;
    std::cout << "2 is normal: " << (from_number == Level::normal) << "\n";
    std::cout << "easy < hard: " << (Level::easy < Level::hard) << "\n";
```

    hard is 5
    bonus 50
    2 is normal: true
    easy < hard: true

- `static_cast<int>(level)` memberikan angkanya. `enum class` tidak
  pernah berubah menjadi angka dengan sendirinya, jadi `level + 1` tidak
  bisa di-compile. Error-nya ditunjukkan di bawah daftar ini, untuk
  kesalahan yang sama dengan `Day` (`day + 1`).
- `static_cast<Level>(2)` bekerja ke arah sebaliknya. Di sini compiler
  memercayaimu: `static_cast<Level>(3)` juga bisa di-compile, dan
  menghasilkan `Level` yang bukan salah satu nilai di daftar. Untuk
  kasus inilah `return` terakhir setelah `switch` itu ada.
- Nilai dari enum yang sama bisa dibandingkan dengan `<` dan `>`.
  Perbandingannya memakai angkanya, jadi susun nilainya dengan urutan
  yang masuk akal.
- `using enum Level;` di dalam fungsi membuatmu bisa menulis `easy`
  sebagai ganti `Level::easy`. Ini baru ada di C++20. Taruh di dalam
  fungsi atau `switch`, supaya nama-nama pendek itu tidak menyebar ke
  seluruh file.

Ini error untuk operasi aritmetika pada enum, dari
`exercises/17/14-enum-arithmetic.cpp`:

    exercises/17/14-enum-arithmetic.cpp: In function ‘Day next_day(Day)’:
    exercises/17/14-enum-arithmetic.cpp:10:16: error: no match for ‘operator+’ (operand types are ‘Day’ and ‘int’)
       10 |     return day + 1;
          |            ~~~ ^ ~
          |            |     |
          |            Day   int

"No match for `operator+`" artinya tidak ada `+` untuk kedua tipe ini.
Tanda di bawah baris itu menunjukkan tipe setiap sisi: sebuah `Day` dan
sebuah `int`. Aturan ini disengaja. Menambahkan 1 ke sebuah hari mungkin
berarti "hari berikutnya", tetapi menjumlahkan dua hari, atau sebuah
hari dan sebuah harga, tidak ada artinya, dan compiler tidak bisa
membedakan kasus-kasus itu. Jadi kamu mengonversinya secara eksplisit,
dan konversi itu menunjukkan kepada pembaca apa maksudmu.

Kamu jarang membutuhkan angkanya. Pakai kalau nilainya memang punya
urutan, atau kalau kamu harus menyimpan enum sebagai angka di dalam
file.

## Struct dengan enum

Struct dan enum bisa bekerja sama. Sebuah tugas punya judul, prioritas
dari daftar yang tetap, dan penanda selesai:

```cpp
enum class Priority { low, medium, high };

struct Task {
    std::string title;
    Priority priority = Priority::medium;
    bool done = false;
};
```

```cpp
std::vector<Task> tasks = {
    {"Water the plants", Priority::low},
    {"Finish homework", Priority::high},
    {"Buy bread"},
    {"Fix bike", Priority::high, true},
};

std::ranges::stable_sort(tasks, std::ranges::greater(), &Task::priority);
for (const Task& task : tasks) {
    std::cout << (task.done ? "[x] " : "[ ] ") << task.title << " (" << to_string(task.priority)
              << ")\n";
}

auto open = std::ranges::count(tasks, false, &Task::done);
std::cout << open << " tasks open\n";
```

    [ ] Finish homework (high)
    [x] Fix bike (high)
    [ ] Buy bread (medium)
    [ ] Water the plants (low)
    3 tasks open

- `to_string(task.priority)` adalah `switch` seperti milik `Light`;
  fungsinya ada di `exercises/17/12-tasks.cpp`.
- `{"Buy bread"}` hanya mengisi judulnya. Prioritas dan penanda
  selesainya mendapat nilai default, `medium` dan `false`.
- Karena nilai `Priority` dibandingkan berdasarkan angkanya, `high`
  adalah yang terbesar, dan `greater()` menaruh tugas berprioritas
  tinggi di depan.
- `std::ranges::stable_sort` mempertahankan urutan lama elemen-elemen
  yang dianggap sama. Kedua tugas high tetap dalam urutan yang mereka
  punya di vector. `sort` biasa bisa saja menukarnya, jadi pakai
  `stable_sort` kalau hal itu penting.
- `std::ranges::count` dengan projection menghitung tugas yang member
  `done`-nya bernilai `false`.

## Enum versi lama

C++ juga punya `enum` versi lama, tanpa `class`. Kamu akan melihatnya di
kode lama dan di library C.

Dari `exercises/17/13-plain-enum.cpp`:

```cpp
enum Color { red, green, blue };

int main() {
    Color color = green;
    int number = color + 10;  // converts to int by itself
    std::cout << number << "\n";

    int red_apples = red;  // the name red is visible everywhere
    std::cout << red_apples << "\n";
```

    11
    0

Enum ini punya dua masalah yang diperbaiki oleh `enum class`:

| | `enum Color` | `enum class Color` |
|---|---|---|
| Nama sebuah nilai | `red` | `Color::red` |
| Berubah menjadi `int` dengan sendirinya | ya, `color + 10` bisa di-compile | tidak, perlu `static_cast` |
| Dua enum yang sama-sama punya nilai `red` | bentrok | tidak masalah |

Karena nama-namanya terlihat di mana-mana, enum kedua dengan nilai
`red`, atau variabel bernama `red`, bentrok dengan enum ini. Dan karena
sebuah `Color` berubah menjadi `int` tanpa bertanya, kesalahan seperti
menjumlahkan warna dengan skor bisa di-compile tanpa sepatah kata pun.
Pakai `enum class` di kodemu sendiri.

::: try-this
Di `exercises/17/12-tasks.cpp`, tambahkan nilai `urgent` setelah `high`
di `Priority` lalu compile. Baca warning-nya dan tangani nilai baru itu
di `to_string`. Lalu beri satu tugas `Priority::urgent`. Di mana tugas
itu muncul di daftar yang sudah terurut, dan mengapa?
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
