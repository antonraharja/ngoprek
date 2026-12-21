# 16. Algoritma dan lambda

Sekarang kamu bisa menulis loop yang mengurutkan, mencari, dan
menghitung. Standard library sudah punya semuanya, teruji dan cepat, di
`<algorithm>`.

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

| Algoritma | Yang dilakukan |
|---|---|
| `std::ranges::sort(v)` | mengurutkan di tempat |
| `std::ranges::min(v)`, `max(v)` | terkecil, terbesar; `v` tidak boleh kosong |
| `std::ranges::count(v, x)` | berapa kali `x` muncul |
| `std::ranges::find(v, x)` | di mana `x` berada |
| `std::ranges::reverse(v)` | membalik urutan di tempat |
| `std::accumulate(begin, end, 0)` | jumlah totalnya, dari `<numeric>` |

Semuanya bisa dipakai pada vector, array, maupun string.

## Iterator dalam satu menit

`find` tidak mengembalikan posisi. Yang dikembalikan adalah **iterator**,
yaitu nilai yang menunjuk ke sebuah elemen. `*found` adalah elemen itu
sendiri.

`scores.begin()` menunjuk ke elemen pertama dan `scores.end()` menunjuk
ke **satu posisi setelah yang terakhir**. Kalau `find` tidak menemukan
apa pun, yang dikembalikan adalah `end()`. Jadi bandingkan dulu dengan
`end()`, dan baru setelah itu gunakan `*`.

`std::accumulate` lebih tua dan meminta kedua ujung range-nya. `0` adalah
nilai awalnya dan sekaligus menentukan tipenya: untuk `double`, tulis
`0.0`, kalau tidak, bagian desimalnya hilang.

## Lambda

Bagaimana kalau kamu ingin mengurutkan nama berdasarkan panjangnya? Kamu
harus memberi tahu `sort` cara membandingkannya. Caranya dengan mengirim
sebuah fungsi, dan **lambda** adalah fungsi yang ditulis tepat di tempat
kamu membutuhkannya:

```cpp
std::ranges::sort(names, [](const std::string& a, const std::string& b) {
    return a.size() < b.size();
});
```

Bagian-bagiannya adalah:

```cpp
[captures](parameters) { body }
```

Untuk pengurutan, fungsinya menjawab: apakah `a` harus ada sebelum `b`?
Gunakan `<` atau `>`, jangan pernah `<=`, karena dua nilai yang sama
tidak saling mendahului.

Kurung sikunya berisi daftar variabel dari luar yang boleh dipakai oleh
lambda:

```cpp
std::size_t limit = 4;
auto is_long = [limit](const std::string& name) { return name.size() > limit; };

std::cout << std::ranges::count_if(names, is_long) << " long names\n";
std::erase_if(names, is_long);
std::cout << names.size() << " names left\n";
```

    Al Sari Keiko Budiman
    2 long names
    2 names left

`[limit]` menyalin variabelnya ke dalam lambda. `[&limit]` akan memberinya
reference, sehingga lambda bisa mengubah aslinya. Lambda bisa disimpan
dalam variabel `auto` dan dipakai beberapa kali.

Banyak algoritma punya versi berakhiran `_if` yang menerima kondisi:
`count_if`, `find_if`. `std::ranges::any_of`, `all_of`, dan `none_of`
menjawab ya atau tidak. `std::erase_if` menghapus semua elemen yang
cocok.

## View

Sebuah **view** melihat suatu range dengan cara lain tanpa menyalinnya.
View disambung dengan `|`, seperti perintah dalam pipeline:

```cpp
auto is_even = [](int n) { return n % 2 == 0; };
auto square = [](int n) { return n * n; };

for (int n : numbers | std::views::filter(is_even) | std::views::transform(square)) {
    std::cout << n << " ";
}
std::cout << "\n";

for (int n : numbers | std::views::reverse | std::views::take(3)) {
    std::cout << n << " ";
}
```

    4 16 36
    6 5 4

Baca dari kiri ke kanan: angka-angkanya, hanya yang genap, dikuadratkan.
View berasal dari `<ranges>` dan baru ada di C++20.

## Loop atau algoritma?

Kalau nama sebuah algoritma menggambarkan apa yang kamu inginkan,
gunakan. `sort` dan `count_if` memberi tahu pembaca lebih banyak daripada
sebuah loop. Kalau kamu butuh tiga lambda hanya untuk menghindari loop
sederhana, tulis saja loop-nya.

::: try-this
Di `exercises/16/02-lambdas.cpp`, urutkan namanya menurut abjad dari Z ke
A.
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
