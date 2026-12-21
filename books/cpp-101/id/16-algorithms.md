# 16. Algoritma dan lambda

Sekarang kamu bisa menulis loop yang mencari, menghitung, dan menemukan
nilai terbesar. Standard library sudah punya semuanya, juga pengurutan,
teruji dan cepat, di `<algorithm>`.

**Algoritma** di sini berarti fungsi siap pakai yang mengerjakan
pekerjaan umum pada satu range elemen utuh: vector, array, string.
Memakainya punya dua kelebihan dibandingkan menulis loop-nya sendiri.
Kodenya mengatakan apa yang dikerjakannya, `sort` atau `count`, bukan
bagaimana caranya. Dan loop di dalamnya sudah diperiksa banyak orang
selama bertahun-tahun, jadi kesalahan dari PR Bab 14, seperti memulai
dari 0 atau membaca di luar vector, tidak mungkin terjadi.

Bab ini menunjukkan banyak nama, tetapi hanya tiga gagasan yang
diperlukan untuk sisa buku: memanggil algoritma seperti `sort`, `count`
atau `find` alih-alih menulis loop-nya, iterator yang dikembalikan
`find` dan harus dibandingkan dengan `end()` sebelum dipakai, dan
lambda, dengan capture-nya, untuk memberi tahu algoritma cara
membandingkan atau apa yang dicari. Dari view-view yang ada,
`std::views::take` dipakai lagi di proyek Bagian 4 dan di solusi PR
Bab 17.
Tabel-tabelnya untuk dicari lagi nanti, bukan untuk dihafal. Tiga bagian
hanya menambah detail: paragraf tentang mengapa `sort` memerlukan
perbandingan yang konsisten, paragraf tentang capture-default, dan
bagian "View bekerja belakangan". Ketiganya diberi tanda; lewati saja
pada bacaan pertama kalau bab ini terasa berat. PR-nya tidak memerlukan
ketiganya.

## Algoritma yang sering dipakai

```cpp
std::vector<int> scores = {72, 95, 58, 88, 95};

std::ranges::sort(scores);
for (int score : scores) {
    std::cout << score << " ";
}
std::cout << "\n";

std::cout << "highest: " << std::ranges::max(scores) << "\n";
std::cout << "95 appears " << std::ranges::count(scores, 95) << " times\n";
std::cout << "sum: " << std::accumulate(scores.begin(), scores.end(), 0) << "\n";

auto found = std::ranges::find(scores, 88);
if (found != scores.end()) {
    std::cout << "found " << *found << "\n";
}
```

    58 72 88 95 95
    highest: 95
    95 appears 2 times
    sum: 408
    found 88

`find` mengembalikan iterator, bukan angka. `*found` dan `scores.end()`
dijelaskan di "Iterator dalam satu menit" di bawah; untuk sekarang, baca
`if`-nya sebagai "kalau 88 ditemukan, cetak".

| Algoritma | Yang dilakukan |
|---|---|
| `std::ranges::sort(v)` | mengurutkan di tempat |
| `std::ranges::min(v)`, `max(v)` | terkecil, terbesar; `v` tidak boleh kosong |
| `std::ranges::count(v, x)` | berapa kali `x` muncul |
| `std::ranges::find(v, x)` | di mana `x` berada |
| `std::ranges::reverse(v)` | membalik urutan di tempat |
| `std::accumulate(begin, end, 0)` | jumlah totalnya, dari `<numeric>` |

Semuanya bisa dipakai pada vector, array, maupun string.

Kata `ranges` di nama-nama itu menandai versi C++20, yang menerima
container utuh. Kode lama memakai versi tanpa `ranges`, yang meminta
kedua ujungnya: `std::sort(v.begin(), v.end())`. Pekerjaannya sama. Buku
ini memakai versi `ranges` di mana pun versi itu ada. `std::accumulate`
tidak punya versi `ranges` di C++20, jadi ia satu-satunya algoritma di
bab ini yang masih meminta kedua ujungnya.

"Di tempat" berarti `sort` mengubah vector yang kamu berikan. Tidak ada
salinan yang terurut; urutan aslinya hilang. Kalau kamu masih
membutuhkannya, salin dulu vector-nya dan urutkan salinannya.

### Bagaimana teks diurutkan

`sort` memakai `<` untuk membandingkan. Untuk angka, itulah urutan yang
kamu harapkan. Untuk string, ia membandingkan karakter demi karakter,
menurut kodenya, seperti key sebuah map di Bab 15:

```cpp
std::vector<std::string> words = {"banana", "Zebra", "apple", "10", "9"};
std::ranges::sort(words);
for (const std::string& word : words) {
    std::cout << word << " ";
}
std::cout << "\n";

std::ranges::sort(words, std::ranges::greater());
for (const std::string& word : words) {
    std::cout << word << " ";
}
std::cout << "\n";
```

    10 9 Zebra apple banana
    banana apple Zebra 9 10

Angka datang sebelum huruf besar, dan huruf besar sebelum huruf kecil.
Jadi `"10"` datang sebelum `"9"`, dan `Zebra` sebelum `apple`.
Pengurutan kedua memberikan `std::ranges::greater()` dari
`<functional>`, perbandingan siap pakai yang berarti "yang lebih besar
dulu", dan urutannya terbalik.

### Nilai awal accumulate

`std::accumulate` lebih tua dan meminta kedua ujung range-nya. `0` adalah
nilai awalnya dan sekaligus menentukan tipenya: untuk `double`, tulis
`0.0`, kalau tidak, bagian desimalnya hilang.

```cpp
std::vector<double> prices = {1.5, 2.25, 0.75};
std::cout << std::accumulate(prices.begin(), prices.end(), 0) << "\n";
std::cout << std::accumulate(prices.begin(), prices.end(), 0.0) << "\n";
```

    3
    4.5

Dengan `0`, jumlahnya disimpan di sebuah `int`. Setiap langkah
menambahkan satu harga dan menyimpan hasilnya di `int` itu, jadi bagian
desimalnya terpotong setiap kali: 0 + 1.5 menjadi 1, 1 + 2.25 menjadi
3, 3 + 0.75 menjadi 3. Dengan `0.0`, jumlahnya `double`, dan hasilnya
4.5 yang benar. Compiler tidak memberi warning, karena setiap konversi
itu diizinkan.

## Iterator dalam satu menit

`find` tidak mengembalikan posisi. Yang dikembalikan adalah **iterator**,
yaitu nilai yang menunjuk ke sebuah elemen. `*found` adalah elemen itu
sendiri.

`scores.begin()` menunjuk ke elemen pertama dan `scores.end()` menunjuk
ke **satu posisi setelah yang terakhir**. Kalau `find` tidak menemukan
apa pun, yang dikembalikan adalah `end()`. Jadi bandingkan dulu dengan
`end()`, dan baru setelah itu gunakan `*`.

```cpp
std::vector<int> scores = {72, 95, 58, 88};

auto first = scores.begin();
std::cout << "first: " << *first << "\n";
++first;
std::cout << "next: " << *first << "\n";

auto found = std::ranges::find(scores, 58);
if (found != scores.end()) {
    std::cout << "58 is at position " << found - scores.begin() << "\n";
}

auto missing = std::ranges::find(scores, 100);
std::cout << "100 found: " << std::boolalpha << (missing != scores.end()) << "\n";

auto best = std::ranges::max_element(scores);
std::cout << "best " << *best << " at position " << best - scores.begin() << "\n";
```

    first: 72
    next: 95
    58 is at position 2
    100 found: false
    best 95 at position 1

Iterator untuk vector bekerja seperti jari yang menunjuk satu elemen.
`*first` membaca elemen di bawah jari itu. `++first` menggeser jarinya
ke elemen berikutnya. Mengurangkan `scores.begin()` memberi jarak dari
awal, yaitu posisinya: `found - scores.begin()` adalah 2, karena 58
adalah elemen ketiga.

`end()` sama sekali tidak menunjuk ke elemen. Ia menandai tempat range
itu berhenti. Loop dari `begin()` sampai `end()` mengunjungi setiap
elemen, dan pencarian yang sampai ke `end()` tidak menemukan apa-apa.
Karena itulah setiap hasil pencarian harus dibandingkan dengan `end()`
sebelum `*`: `*end()` adalah undefined behaviour, seperti `scores[3]`
di Bab 14.

`std::ranges::max` mengembalikan nilai terbesar.
`std::ranges::max_element` mengembalikan iterator ke nilai itu, jadi
kamu juga tahu di mana letaknya. Pasangan yang sama ada untuk yang
terkecil: `min` dan `min_element`.

Bab 14 memakai `queue.begin() + 2` untuk `insert` dan `erase`. Itu ide
yang sama: iterator dua elemen sesudah yang pertama.


## Lambda

Bagaimana kalau kamu ingin mengurutkan nama berdasarkan panjangnya? Kamu
harus memberi tahu `sort` cara membandingkannya. Caranya dengan mengirim
sebuah fungsi, dan **lambda** adalah fungsi yang ditulis tepat di tempat
kamu membutuhkannya:

```cpp
std::vector<std::string> names = {"Keiko", "Al", "Sari", "Budiman"};

std::ranges::sort(names, [](const std::string& a, const std::string& b) {
    return a.size() < b.size();
});
for (const std::string& name : names) {
    std::cout << name << " ";
}
std::cout << "\n";
```

    Al Sari Keiko Budiman

Bagian-bagiannya adalah:

```cpp
[captures](parameters) { body }
```

Lambda adalah sebuah nilai, jadi bisa disimpan di variabel dan
dipanggil seperti fungsi lain:

```cpp
auto square = [](int n) { return n * n; };
auto greet = [](std::string_view name) { std::cout << "Hello, " << name << "\n"; };

std::cout << square(7) << "\n";
greet("Keiko");
greet("Arif");
```

    49
    Hello, Keiko
    Hello, Arif

Variabelnya butuh `auto`, karena setiap lambda punya tipenya sendiri,
yang tidak punya nama yang bisa kamu tulis. Tipe kembaliannya
ditentukan dari `return` di isinya: `n * n` adalah `int`, jadi `square`
mengembalikan `int`. `greet` tidak punya `return` dan tidak
mengembalikan apa-apa. Parameternya adalah `std::string_view` dari Bab
13, yang membaca teks dalam tanda kutip tanpa menyalinnya.

Untuk pengurutan, fungsinya menjawab: apakah `a` harus ada sebelum `b`?
Gunakan `<` atau `>`, jangan pernah `<=`, karena dua nilai yang sama
tidak saling mendahului.

*Detail; paragraf ini boleh kamu lewati pada bacaan pertama.* `sort`
memanggil lambda itu berkali-kali, setiap kali dengan dua elemen,
dan memindahkan keduanya sesuai jawabannya. `sort` mengandalkan
jawaban-jawaban itu konsisten. Kalau `a` datang sebelum `b`, maka `b`
tidak boleh datang sebelum `a`. Dengan `<=`, dua nama yang sama
masing-masing akan datang sebelum yang lain. Itu undefined behaviour:
`sort` bisa menghasilkan urutan yang salah, atau bahkan membaca di luar
vector. Aturannya sederhana: perbandingannya harus bernilai salah untuk
dua nilai yang sama.

Di contoh ini, semua nama punya panjang yang berbeda. Kalau dua nama
sama panjangnya, lambda-nya mengatakan tidak ada yang datang lebih
dulu, dan `sort` boleh menaruh keduanya dalam urutan mana pun.
`std::ranges::stable_sort` menjaga elemen-elemen yang sama tetap dalam
urutan aslinya, kalau kamu membutuhkan itu.

### Capture

Kurung sikunya berisi daftar variabel dari luar yang boleh dipakai oleh
lambda. `names` adalah vector yang sudah diurutkan di atas:

```cpp
std::size_t limit = 4;
auto is_long = [limit](const std::string& name) { return name.size() > limit; };

std::cout << std::ranges::count_if(names, is_long) << " long names\n";
std::erase_if(names, is_long);
std::cout << names.size() << " names left\n";
```

    2 long names
    2 names left

`[limit]` menyalin variabelnya ke dalam lambda. `[&limit]` akan
memberinya reference, sehingga lambda bisa mengubah aslinya.

Lambda hanya melihat variabel yang di-capture-nya. Kalau capture-nya
lupa ditulis, compiler akan mengatakannya. Dari
`exercises/16/09-not-captured.cpp`:

```cpp
int limit = 5;
auto above = [](int n) { return n > limit; };
```

Baris-baris pertama dari pesannya (dipendekkan):

    exercises/16/09-not-captured.cpp: In lambda function:
    exercises/16/09-not-captured.cpp:14:41: error: ‘limit’ is not captured
       14 |     auto above = [](int n) { return n > limit; };
          |                                         ^~~~~
    exercises/16/09-not-captured.cpp:14:19: note: the lambda has no capture-default
       14 |     auto above = [](int n) { return n > limit; };
          |                   ^
    exercises/16/09-not-captured.cpp:13:9: note: ‘int limit’ declared here
       13 |     int limit = 5;
          |         ^~~~~

*Detail; paragraf ini boleh kamu lewati pada bacaan pertama.* Note-nya
mengatakan lambda itu tidak punya "capture-default". Itu
adalah `[=]`, yang menyalin setiap variabel yang dipakai isinya, atau
`[&]`, yang mengambil reference ke setiap variabel itu. Keduanya
pendek, tetapi menyembunyikan variabel mana saja yang diandalkan
lambda-nya. Buku ini menyebut setiap capture satu per satu.

Salinan dibuat ketika lambda-nya dibuat, bukan ketika dipanggil.
Reference mengikuti variabelnya:

```cpp
std::vector<int> numbers = {3, 8, 1, 9, 4};

int limit = 5;
auto above = [limit](int n) { return n > limit; };
limit = 0;
std::cout << "above: " << std::ranges::count_if(numbers, above) << "\n";

int calls = 0;
std::ranges::sort(numbers, [&calls](int a, int b) {
    ++calls;
    return a < b;
});
std::cout << "sorted with " << calls << " comparisons\n";
```

    above: 2
    sorted with 9 comparisons

`limit` diisi 0 setelah lambda-nya dibuat, tetapi `above` tetap memakai
salinannya sendiri, 5, jadi ia menghitung 8 dan 9. `calls` di-capture
sebagai reference, jadi setiap `++calls` di dalam lambda mengubah
variabel di `main`, dan sesudahnya variabel itu berisi jumlah
perbandingan yang dibuat `sort`. Jumlah itu bergantung pada library dan
pada urutan elemen-elemennya.

| Capture | Yang didapat lambda | Pakai kalau |
|---|---|---|
| `[]` | tidak ada dari luar | parameternya sudah cukup |
| `[limit]` | salinan, dibuat saat lambda dibuat | ia hanya membaca nilainya |
| `[&calls]` | reference | ia harus mengubah variabelnya |

### Algoritma yang menerima kondisi

Banyak algoritma punya versi berakhiran `_if` yang menerima kondisi:
`count_if`, `find_if`. `std::ranges::any_of`, `all_of`, dan `none_of`
menjawab ya atau tidak. `std::erase_if` menghapus semua elemen yang
cocok.

```cpp
std::vector<int> temperatures = {29, 31, 34, 30, 36, 28};
auto is_hot = [](int t) { return t >= 33; };

std::cout << std::boolalpha;
std::cout << "any hot day: " << std::ranges::any_of(temperatures, is_hot) << "\n";
std::cout << "all hot: " << std::ranges::all_of(temperatures, is_hot) << "\n";
std::cout << "none below 20: "
          << std::ranges::none_of(temperatures, [](int t) { return t < 20; }) << "\n";
std::cout << "hot days: " << std::ranges::count_if(temperatures, is_hot) << "\n";

auto first_hot = std::ranges::find_if(temperatures, is_hot);
if (first_hot != temperatures.end()) {
    std::cout << "first hot day: day " << first_hot - temperatures.begin() + 1 << "\n";
}

std::erase_if(temperatures, is_hot);
for (int t : temperatures) {
    std::cout << t << " ";
}
std::cout << "\n";
```

    any hot day: true
    all hot: false
    none below 20: true
    hot days: 2
    first hot day: day 3
    29 31 30 28

Kondisi adalah lambda yang menerima satu elemen dan mengembalikan
`bool`. `is_hot` disimpan sekali dan dipakai oleh empat algoritma.
`find_if` mengembalikan iterator, seperti `find`, jadi posisinya
didapat dengan mengurangkan `begin()`. Hari ke-3 adalah posisi 2,
ditambah satu untuk orang yang menghitung dari 1.

`std::erase_if` mengubah vector-nya, seperti `sort`. Itulah cara yang
aman untuk menghapus elemen yang cocok dengan sebuah kondisi. Bab 14
memperingatkan agar tidak menghapus elemen di dalam range-based `for`;
`erase_if` mengerjakannya dengan benar dalam satu panggilan.

## View

Sebuah **view** melihat suatu range dengan cara lain tanpa menyalinnya.
View disambung dengan `|`, seperti perintah dalam pipeline:

```cpp
std::vector<int> numbers = {1, 2, 3, 4, 5, 6};

auto is_even = [](int n) { return n % 2 == 0; };
auto square = [](int n) { return n * n; };

for (int n : numbers | std::views::filter(is_even) | std::views::transform(square)) {
    std::cout << n << " ";
}
std::cout << "\n";

for (int n : numbers | std::views::reverse | std::views::take(3)) {
    std::cout << n << " ";
}
std::cout << "\n";
```

    4 16 36
    6 5 4

Baca dari kiri ke kanan: angka-angkanya, hanya yang genap, dikuadratkan.
View berasal dari `<ranges>` dan baru ada di C++20.

| View | Hasilnya |
|---|---|
| `std::views::filter(f)` | hanya elemen yang membuat `f` bernilai benar |
| `std::views::transform(f)` | `f` diterapkan pada setiap elemen |
| `std::views::reverse` | elemen-elemennya dari yang terakhir ke yang pertama |
| `std::views::take(n)` | `n` elemen pertama, atau kurang |

View tidak memiliki elemen-elemennya. Ia melihat vector-nya, seperti
`std::string_view` melihat sebuah string. Vector-nya harus tetap ada
selama view dipakai. Di `for` atas view dari vector lokal, seperti di
sini, itu selalu terpenuhi.

`std::views::reverse` juga jawaban mudah untuk masalah menghitung
mundur di Bab 14: `for (int n : numbers | std::views::reverse)`
berjalan dari elemen terakhir ke elemen pertama, tanpa indeks yang bisa
salah.

### View bekerja belakangan

*Detail; bagian ini boleh kamu lewati pada bacaan pertama.*

View tidak mengerjakan tugasnya saat dibuat. Ia menunggu sampai sebuah
loop meminta elemen berikutnya, lalu mengerjakan secukupnya untuk
memberikannya. Program ini mencetak satu baris setiap kali filter
menguji sebuah angka:

```cpp
std::vector<int> numbers = {1, 2, 3, 4, 5, 6};

auto is_even = [](int n) {
    std::cout << "  test " << n << "\n";
    return n % 2 == 0;
};

auto evens = numbers | std::views::filter(is_even);
std::cout << "view created\n";
for (int n : evens | std::views::take(2)) {
    std::cout << "got " << n << "\n";
}
```

    view created
      test 1
      test 2
    got 2
      test 3
      test 4
    got 4
      test 5
      test 6

`view created` muncul pertama: membuat `evens` tidak menguji apa-apa.
Lalu setiap putaran loop meminta satu elemen, dan filter menguji
angka-angka sampai menemukan yang genap. Setelah angka genap kedua,
loop-nya maju sekali lagi, yang membuat filter menguji 5 dan 6, lalu
`take` melaporkan bahwa ia sudah memberikan dua. Tidak pernah ada
vector baru berisi angka genap yang dibangun.

## Loop atau algoritma?

Kalau nama sebuah algoritma menggambarkan apa yang kamu inginkan,
gunakan. `sort` dan `count_if` memberi tahu pembaca lebih banyak daripada
sebuah loop. Kalau kamu butuh tiga lambda hanya untuk menghindari loop
sederhana, tulis saja loop-nya.

| Tugas | Loop | Algoritma |
|---|---|---|
| jumlah elemen-elemennya | empat baris | `std::accumulate` |
| apakah ada elemen yang negatif | loop dengan `break` | `std::ranges::any_of` |
| mengurutkan | banyak baris, mudah salah | `std::ranges::sort` |
| mencetak dengan koma di antaranya | pendek dan jelas | tidak ada yang cocok |
| beberapa hasil dalam satu kali jalan | satu loop | satu algoritma per hasil |

Baris terakhir itu penting. Tertinggi, terendah, dan jumlah dengan tiga
algoritma menelusuri vector-nya tiga kali. Untuk beberapa ribu elemen
itu tidak ada bedanya, dan tiga baris itu lebih mudah dibaca. Kalau
suatu saat itu penting, satu loop bisa mengerjakan ketiganya.

::: try-this
Di `exercises/16/02-lambdas.cpp`, urutkan namanya menurut abjad dari Z ke
A.
:::

::: try-this
Di `exercises/16/08-captures.cpp`, ubah `[limit]` menjadi `[&limit]`
dan jalankan lagi. Mengapa hitungannya berbeda? Lalu urutkan 50 angka,
bukan lima: mulai dengan `numbers` yang kosong, isi dengan loop yang
memanggil `numbers.push_back(50 - i)` untuk `i` dari 0 sampai 49, dan
lihat berapa perbandingan yang dibuat.
:::

## PR

::: homework
### Soal 1 — Urutan menurun

Buka `exercises/16/homework/01-descending.cpp`. Urutkan skornya dari
tinggi ke rendah dan cetak tiga yang terbaik.

### Soal 2 — Pemeriksaan

Buka `exercises/16/homework/02-checks.cpp`. Password yang kuat punya
minimal 8 karakter, minimal satu angka, dan tanpa spasi. Gunakan `any_of`
dan `none_of`.

### Soal 3 — Ganti loop-nya

Buka `exercises/16/homework/03-replace-loops.cpp`. Ganti masing-masing
dari ketiga loop dengan satu algoritma. Output-nya harus tetap sama.

### Tantangan — Kata teratas

Buka `exercises/16/homework/04-top-words.cpp`. Baca kata sampai input
habis. Cetak tiga kata yang paling sering muncul beserta jumlahnya. Kata
dengan jumlah yang sama diurutkan menurut abjad. Map tidak bisa diurutkan
berdasarkan nilai, jadi salin dulu entrinya ke sebuah
`std::vector<std::pair<std::string, int>>`.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](16-algorithms-solutions.html).
