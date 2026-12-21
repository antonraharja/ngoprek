# 15. Map dan set

Vector menemukan sesuatu berdasarkan posisi. Sering kali kamu ingin
menemukannya berdasarkan nama: nomor telepon Keiko, harga mi. Untuk itu
ada **map**.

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

::: warn
Membaca key yang tidak ada dengan `phones["Sari"]` tidak gagal. Itu malah
**menambahkan** Sari dengan nilai kosong. Untuk membaca, gunakan
`contains` dan `at`.
:::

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

    the cat and the dog and the bird
    and 2
    bird 1
    cat 1
    dog 1
    the 3

`++counts[word]` membuat entrinya dengan nilai 0 kalau perlu, lalu
menambahkan 1.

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

## Container yang mana?

| Kamu ingin | Gunakan |
|---|---|
| menyimpan sesuai urutan penambahan, atau berdasarkan posisi | `std::vector` |
| mencari nilai berdasarkan key | `std::map` |
| tahu apakah sesuatu ada, tanpa duplikat | `std::set` |

Ada juga `std::unordered_map` dan `std::unordered_set`. Cara memakainya
sama dan biasanya lebih cepat untuk entri yang banyak, tetapi urutan
loop-nya tidak bisa ditebak. Mulailah dengan `std::map`.

Kalau kamu ragu, mulailah dengan vector.

::: try-this
Di `exercises/15/01-map.cpp`, cetak `phones["Sari"]`, lalu cetak
ukurannya. Ada berapa entri sekarang?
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
masing-masing:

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
`<algorithm>` mengurutkan huruf-huruf sebuah string.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](15-maps-and-sets-solutions.html).
