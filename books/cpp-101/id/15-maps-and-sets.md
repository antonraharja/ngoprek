# 15. Map dan set

Vector menemukan sesuatu berdasarkan posisi. Sering kali kamu ingin
menemukannya berdasarkan nama: nomor telepon Keiko, harga mi. Untuk itu
ada **map**.

Dengan satu vector berisi nama dan vector kedua berisi nomor, kamu bisa
mencari "Keiko" di vector pertama, lalu membaca posisi yang sama di
vector kedua. Itu bisa, tetapi kamu harus menulis pencariannya setiap
kali dan menjaga kedua vector tetap sejalan. Pencariannya juga makin
lambat seiring daftarnya bertambah panjang. Map mengerjakan semua itu
untukmu.

## std::map

```cpp
std::map<std::string, std::string> phones = {
    {"Keiko", "0812-555-010"},
    {"Arif", "0812-555-020"},
};
phones["Budi"] = "0812-555-030";
phones["Arif"] = "0812-555-099";

for (const auto& [name, number] : phones) {
    std::cout << name << ": " << number << "\n";
}

if (phones.contains("Sari")) {
    std::cout << phones.at("Sari") << "\n";
} else {
    std::cout << "no number for Sari\n";
}

phones.erase("Budi");
std::cout << phones.size() << " entries\n";
```

    Arif: 0812-555-099
    Budi: 0812-555-030
    Keiko: 0812-555-010
    no number for Sari
    2 entries

`std::map<std::string, std::string>` menghubungkan sebuah **key** (kunci)
dengan sebuah **nilai**. Tipe pertama adalah key, tipe kedua nilainya.
Setiap key muncul satu kali.

- `phones["Budi"] = ...` menambahkan entri, atau mengubahnya kalau
  key-nya sudah ada.
- `phones.contains(key)` memberi tahu apakah key itu ada (C++20).
- `phones.at(key)` membaca sebuah nilai dan menghentikan program kalau
  key-nya tidak ada.
- `phones.erase(key)` menghapus sebuah entri.

Loop-nya mengunjungi entri **terurut menurut key**. `[name, number]`
memecah setiap entri menjadi dua nama. Ini disebut **structured
binding**.

Lihat Arif di output-nya. Map-nya dibuat dengan satu nomor untuknya,
lalu `phones["Arif"] = "0812-555-099";` memberinya nomor lain. Sebuah
key tidak bisa muncul dua kali, jadi pengisian kedua menggantikan nilai
pertama. Map-nya berisi tiga entri, bukan empat. Buku telepon sungguhan,
tempat satu orang punya beberapa nomor, membutuhkan vector sebagai
nilainya. Itu dibahas nanti di bab ini.

### Apa yang dilakukan map di dalamnya

Map selalu menjaga entri-entrinya terurut menurut key. Setiap entri
baru langsung ditaruh di tempatnya. Untuk menemukan sebuah key, map
tidak membandingkannya dengan setiap entri. Caranya seperti mencari
kata di kamus kertas: buka di tengah, putuskan apakah katanya ada di
depan atau di belakang, lalu ulangi dengan separuh itu. Dengan seribu
entri, itu butuh sekitar sepuluh langkah. Dengan sejuta, sekitar dua
puluh.

Key-nya harus bisa dibandingkan dengan `<`, supaya map bisa
mengurutkannya. Angka dan string bisa. Angka diurutkan menurut nilainya,
dan string diurutkan karakter demi karakter:

```cpp
std::map<int, std::string> finish = {{3, "Budi"}, {1, "Keiko"}, {10, "Sari"}, {2, "Arif"}};
for (const auto& [place, name] : finish) {
    std::cout << place << ". " << name << "\n";
}

std::map<std::string, int> codes = {{"10", 1}, {"9", 2}, {"apple", 3}, {"Zebra", 4}, {"banana", 5}};
for (const auto& [text, value] : codes) {
    std::cout << text << " ";
}
std::cout << "\n";
```

    1. Keiko
    2. Arif
    3. Budi
    10. Sari
    10 9 Zebra apple banana

Key `int` keluar sebagai 1, 2, 3, 10, sesuai urutan nilainya. Key
string keluar dengan urutan lain: `"10"` sebelum `"9"`, karena karakter
`1` datang sebelum `9`, dan `Zebra` sebelum `apple`, karena semua huruf
besar datang sebelum semua huruf kecil. String dibandingkan menurut
kode karakternya, bukan seperti di kamus. Kalau kamu ingin mengurutkan
angka, simpan sebagai angka.

### Membaca key yang tidak ada

::: warn
Membaca key yang tidak ada dengan `phones["Sari"]` tidak gagal. Itu malah
**menambahkan** Sari dengan nilai kosong. Untuk membaca, gunakan
`contains` dan `at`.
:::

```cpp
std::map<std::string, int> stock = {{"rice", 12}, {"tea", 4}};
std::cout << "size " << stock.size() << "\n";

std::cout << "coffee: " << stock["coffee"] << "\n";
std::cout << "size " << stock.size() << "\n";

for (const auto& [item, count] : stock) {
    std::cout << item << " " << count << "\n";
}
```

    size 2
    coffee: 0
    size 3
    coffee 0
    rice 12
    tea 4

Programnya hanya ingin *melihat* stok kopi. Sesudahnya, map-nya punya
entri ketiga dengan nilai 0. `[]` harus memberikan sebuah nilai yang
bisa dikembalikannya, jadi kalau key-nya tidak ada, ia membuat entri
dengan nilai awal tipenya: 0 untuk angka, string kosong untuk string,
vector kosong untuk vector. Kalau pembacaan seperti itu terjadi di
dalam loop atas input pengguna, map-nya pelan-pelan terisi entri yang
tidak pernah sengaja ditambahkan oleh siapa pun.

`at` tidak menambahkan apa-apa. Kalau key-nya tidak ada, ia
menghentikan programnya:

```cpp
std::cout << "tea: " << stock.at("tea") << "\n";
std::cout << "coffee: " << stock.at("coffee") << "\n";
```

    tea: 4
    terminate called after throwing an instance of 'std::out_of_range'
      what():  map::at
    Aborted (core dumped)

Pesannya punya bentuk yang sama seperti untuk vector di Bab 14. Bab 27
menunjukkan cara menangkapnya. Biasanya kamu menghindarinya dengan
`contains` sebelum `at`, seperti yang dilakukan
`exercises/15/01-map.cpp`.

Pada map yang `const`, `[]` sama sekali tidak tersedia, karena ia bisa
mengubah map-nya. Baris-baris pertama dari pesannya (dipendekkan):

    exercises/15/06-const-map.cpp: In function ‘int main()’:
    exercises/15/06-const-map.cpp:13:29: error: passing ‘const std::map<std::__cxx11::basic_string<char>, int>’ as ‘this’ argument discards qualifiers [-fpermissive]
       13 |     std::cout << stock["tea"] << "\n";
          |                             ^

"Discards qualifiers" artinya: kode itu ingin memanggil sesuatu yang
bisa mengubah map pada map yang `const`. Argumen `this` adalah map
tempat `[]` dipakai, di sini `stock`; Bab 18 menunjukkan dari mana nama
itu berasal. Map yang kamu berikan ke sebuah fungsi sebagai
`const std::map<...>&` dilindungi dengan cara yang sama. Itu alasan yang
bagus untuk memberikan map sebagai reference `const` kalau fungsinya
hanya membaca.

## Menghitung dengan map

Di sini perilaku itu berguna. Nilai `int` yang belum ada dimulai dari 0,
jadi satu baris cukup untuk menghitung semuanya:

```cpp
std::map<std::string, int> counts;
std::string word;
while (std::cin >> word) {
    ++counts[word];
}
for (const auto& [text, count] : counts) {
    std::cout << text << " " << count << "\n";
}
```

Ketik barisnya, lalu tekan Ctrl + D di baris kosong.

Input:

```text
the cat and the dog and the bird
```

Output:

    the cat and the dog and the bird
    and 2
    bird 1
    cat 1
    dog 1
    the 3

`++counts[word]` membuat entrinya dengan nilai 0 kalau perlu, lalu
menambahkan 1.

Map-nya berubah seperti ini selagi kata-katanya masuk:

| Kata | Entri baru? | `counts` sesudahnya |
|---|---|---|
| `the` | ya | the 1 |
| `cat` | ya | cat 1, the 1 |
| `and` | ya | and 1, cat 1, the 1 |
| `the` | tidak | and 1, cat 1, the 2 |
| `dog` | ya | and 1, cat 1, dog 1, the 2 |

dan seterusnya. Entri-entrinya selalu terurut, jadi output-nya keluar
dalam urutan abjad tanpa kerja tambahan.

Tanpa map, kamu butuh vector berisi kata dan vector berisi jumlah, dan
untuk setiap kata, pencarian di vector pertama. Map menggantikan
sekitar lima belas baris dengan satu baris.

## Pair dan structured binding

Setiap entri map adalah sebuah `std::pair`: dua nilai yang tipenya bisa
berbeda, bernama `first` dan `second`. Untuk map, `first` adalah key
dan `second` nilainya. Pair juga berguna sendiri, misalnya untuk
mengembalikan dua nilai dari sebuah fungsi:

```cpp
std::pair<int, int> min_and_max(int a, int b, int c) {
    int low = a;
    int high = a;
    for (int n : {b, c}) {
        if (n < low) {
            low = n;
        }
        if (n > high) {
            high = n;
        }
    }
    return {low, high};
}

int main() {
    std::pair<std::string, int> entry = {"Keiko", 88};
    std::cout << entry.first << " scored " << entry.second << "\n";

    auto [low, high] = min_and_max(7, 2, 9);
    std::cout << "low " << low << ", high " << high << "\n";
    return 0;
}
```

    Keiko scored 88
    low 2, high 9

`for (int n : {b, c})` berjalan sekali untuk setiap nilai di dalam
kurung kurawal, seperti di Bab 12. `return {low, high};` membangun pair
dari kedua nilai itu.
`auto [low, high] = ...` sekali lagi adalah structured binding: ia
membuat dua variabel dari kedua bagian pair. Sintaksnya sama dengan di
loop atas map, tempat `const auto& [name, number]` memecah setiap
entri.

Di dalam loop, `const auto&` penting karena alasan yang sama seperti di
Bab 14: tanpa `&`, setiap entri akan disalin. `auto` di sini wajib;
structured binding selalu memakai `auto`.

## Map dengan vector sebagai nilai

Nilai sebuah map boleh bertipe apa saja, termasuk vector. Maka setiap
key memiliki satu daftar utuh:

```cpp
std::map<std::string, std::vector<std::string>> by_class;
by_class["10A"].push_back("Keiko");
by_class["10B"].push_back("Arif");
by_class["10A"].push_back("Budi");

for (const auto& [name, students] : by_class) {
    std::cout << name << ":";
    for (const std::string& student : students) {
        std::cout << " " << student;
    }
    std::cout << "\n";
}
```

    10A: Keiko Budi
    10B: Arif

`by_class["10A"]` membuat vector kosong untuk `10A` pada kali pertama,
dan `push_back` menambahkan ke vector itu. Pada kali kedua, vector-nya
sudah ada, dan Budi ditambahkan sesudah Keiko. Ini aturan yang sama
seperti untuk menghitung, dengan vector kosong sebagai nilai awal,
bukan 0.

## std::set

Set adalah map yang hanya punya key. Set menjawab satu pertanyaan: apakah
nilai ini ada di dalamnya?

```cpp
std::set<std::string> seen;
for (const std::string name : {"Keiko", "Arif", "Keiko", "Budi"}) {
    bool is_new = seen.insert(name).second;
    std::cout << name << (is_new ? " joined" : " is already here") << "\n";
}
std::cout << seen.size() << " people\n";
```

    Keiko joined
    Arif joined
    Keiko is already here
    Budi joined
    3 people

`insert` mengembalikan dua nilai dalam sebuah `std::pair`, dengan member
`first` dan `second`. `second` bernilai `true` kalau nilainya baru.

Kurung kurawal di loop itu berisi teks berkutip, bukan `std::string`.
Di setiap putaran, sebuah `std::string` baru dibuat dari teks itu untuk
`name`, jadi tidak ada yang dihemat dengan `&` di sini. Untuk vector
berisi string, pakai `const std::string&` seperti di Bab 14.

Set juga terurut, dan tidak pernah menyimpan satu nilai dua kali.
Membuat set dari sebuah vector membuang duplikatnya dan mengurutkan
dalam satu langkah:

```cpp
std::vector<int> rolls = {4, 2, 6, 2, 4, 4, 1};
std::set<int> faces(rolls.begin(), rolls.end());

for (int face : faces) {
    std::cout << face << " ";
}
std::cout << "\n";

std::cout << std::boolalpha;
std::cout << "rolled a 6: " << faces.contains(6) << "\n";
std::cout << "rolled a 3: " << faces.contains(3) << "\n";
faces.erase(6);
std::cout << faces.size() << " different faces left\n";
```

    1 2 4 6
    rolled a 6: true
    rolled a 3: false
    3 different faces left

`std::set<int> faces(rolls.begin(), rolls.end());` membuat set dari
semua elemen vector itu. `rolls.begin()` menandai elemen pertama dan
`rolls.end()` tempat sesudah elemen terakhir; Bab 16 menjelaskan
penanda-penanda ini, yang disebut iterator. Tujuh lemparan dadu menghasilkan empat sisi
yang berbeda. `contains`, `erase`, dan `size` bekerja seperti pada map,
dengan nilai sebagai pengganti key.

Urutan vector aslinya hilang. Kalau kamu perlu menyimpan nilai-nilainya
sesuai urutan kemunculan pertamanya, seperti pada soal "Tanpa duplikat"
di Bab 14, pakai set hanya untuk mengingat apa yang sudah terlihat, dan
vector untuk hasilnya.

## Container yang mana?

| Kamu ingin | Gunakan |
|---|---|
| menyimpan sesuai urutan penambahan, atau berdasarkan posisi | `std::vector` |
| mencari nilai berdasarkan key | `std::map` |
| tahu apakah sesuatu ada, tanpa duplikat | `std::set` |

Ada juga `std::unordered_map` dan `std::unordered_set`. Cara memakainya
sama dan biasanya lebih cepat untuk entri yang banyak, tetapi urutan
loop-nya tidak bisa ditebak. Dari kedua jenis map itu, mulailah dengan
`std::map`.

```cpp
std::map<std::string, int> sorted;
std::unordered_map<std::string, int> unsorted;
for (const std::string fruit : {"pear", "apple", "mango", "kiwi", "banana"}) {
    sorted[fruit] = static_cast<int>(fruit.size());
    unsorted[fruit] = static_cast<int>(fruit.size());
}

for (const auto& [fruit, length] : sorted) {
    std::cout << fruit << " ";
}
std::cout << "\n";
for (const auto& [fruit, length] : unsorted) {
    std::cout << fruit << " ";
}
std::cout << "\n";
```

    apple banana kiwi mango pear
    banana kiwi mango apple pear

Baris pertama terurut. Baris kedua punya urutan yang bergantung pada
cara library menyimpan entri-entrinya di dalam. Urutan itu bisa berbeda
antar-compiler, dan bisa berubah kalau kamu menambahkan satu buah lagi.
Program tidak boleh bergantung padanya.

Kalau kamu ragu container mana yang kamu perlukan, mulailah dengan
vector.

| | `std::vector` | `std::map` | `std::set` |
|---|---|---|---|
| Mencari menurut | posisi | key | nilai |
| Urutan | sesuai penambahan | terurut menurut key | terurut |
| Duplikat | boleh | satu per key | tidak ada |
| `[]` dengan entri yang tidak ada | undefined behaviour | menambahkannya | tidak tersedia |

::: try-this
Di `exercises/15/01-map.cpp`, cetak `phones["Sari"]`, lalu cetak
ukurannya. Ada berapa entri sekarang?
:::

::: try-this
Di `exercises/15/02-count-words.cpp`, ketik `The the THE` sebagai input.
Berapa entri yang didapat map-nya, dan mengapa? Lalu ubah programnya
supaya hanya mencetak kata yang muncul lebih dari sekali.
:::

## PR

::: homework
### Soal 1 — Kamus

Buka `exercises/15/homework/01-dictionary.cpp`. Baca kata sampai input
habis dan cetak terjemahan masing-masing, atau beri tahu bahwa kata itu
tidak ada di kamus.

### Soal 2 — Jumlah huruf

Buka `exercises/15/homework/02-letter-count.cpp`. Hitung setiap huruf
dalam satu baris, tanpa spasi, dan cetak satu bintang untuk
masing-masing.

Input:

```text
banana bread
```

Output:

    banana bread
    a: ****
    b: **
    d: *
    e: *
    n: **
    r: *

### Soal 3 — Teman yang sama

Buka `exercises/15/homework/03-common-friends.cpp`. Cetak nama-nama yang
ada di kedua set.

### Tantangan — Anagram

Buka `exercises/15/homework/04-anagrams.cpp`. Anagram adalah kata-kata
yang tersusun dari huruf yang sama, seperti `listen` dan `silent`. Cetak
setiap kelompok di barisnya sendiri. Petunjuk: huruf-huruf dari dua
anagram menjadi sama setelah diurutkan. `std::ranges::sort(text)` dari
`<algorithm>` mengurutkan huruf-huruf string `text`; file awalnya sudah
meng-include `<algorithm>`. Bab 16 menjelaskan pengurutan, tetapi satu
panggilan ini saja yang kamu perlukan di sini.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](15-maps-and-sets-solutions.html).
