# 16. Algoritma dan lambda — Solusi PR

File solusinya ada di `exercises/16/homework/solutions/`. File yang
namanya mengandung `wrong`, `digit-codes`, atau `min-element` adalah
kesalahan-kesalahan yang dibahas di halaman ini.
`04-top-words-stable.cpp` adalah jawaban benar kedua untuk
tantangannya.

## Soal 1 — Urutan menurun

**Cara memikirkannya.** Urutkan dengan perbandingan yang dibalik. Library
sudah punya yang siap pakai, yaitu `std::ranges::greater()` dari
`<functional>`, sama seperti di bab.

```cpp
std::vector<int> scores = {72, 95, 58, 88, 61};

std::ranges::sort(scores, std::ranges::greater());
for (int score : scores | std::views::take(3)) {
    std::cout << score << " ";
}
```

    95 88 72

Lambda `[](int a, int b) { return a > b; }` melakukan hal yang sama.
`take(3)` juga aman kalau skornya kurang dari tiga.

Tugasnya punya dua langkah: taruh yang terbaik di depan, lalu berhenti
setelah tiga. Setiap langkah cukup satu baris. `sort` dengan
`std::ranges::greater()` menjawab "apakah `a` harus datang sebelum `b`?"
dengan "ya, kalau `a` lebih besar", jadi skor terbesar berakhir di
posisi 0. `take(3)` lalu hanya menampilkan tiga yang pertama, tanpa
mengubah atau menyalin vector-nya.

**Kesalahan umum.**

- Mengurutkan dengan cara biasa lalu mengambil tiga:

  ```cpp
  std::ranges::sort(scores);
  for (int score : scores | std::views::take(3)) {
      std::cout << score << " ";
  }
  ```

      58 61 72

  Ini tiga skor terendah. Pengurutan biasa menaruh yang terkecil di depan.
  Urutkan dengan `std::ranges::greater()`, atau pertahankan pengurutan
  biasa dan ambil tiga yang terakhir dengan
  `std::views::reverse | std::views::take(3)`.

- `std::ranges::reverse` setelah pengurutan biasa. Itu bekerja, tetapi
  menelusuri vector-nya sekali lagi untuk mengerjakan apa yang sejak
  awal bisa dikerjakan perbandingannya.
- Mencetak `scores[0]`, `scores[1]`, dan `scores[2]`. Itu membaca di
  luar vector kalau skornya kurang dari tiga. `take` berhenti di akhir.

## Soal 2 — Pemeriksaan

**Cara memikirkannya.** Tiga kondisi yang digabung dengan `&&`. Dua yang
menyangkut karakter adalah pertanyaan tentang *ada* dan *tidak ada*.
Lambda yang diberi nama membuat baris terakhirnya mudah dibaca.

```cpp
bool is_strong(const std::string& password) {
    auto is_digit = [](char c) { return c >= '0' && c <= '9'; };
    auto is_space = [](char c) { return c == ' '; };

    return password.size() >= 8 && std::ranges::any_of(password, is_digit) &&
           std::ranges::none_of(password, is_space);
}

int main() {
    std::cout << std::boolalpha;
    std::cout << is_strong("dragon77") << "\n";
    std::cout << is_strong("dragonfly") << "\n";
    std::cout << is_strong("dragon 77") << "\n";
    std::cout << is_strong("d7") << "\n";
    return 0;
}
```

    true
    false
    false
    false

Setiap tes menjawab satu persyaratan, sesuai urutan di soalnya. `&&`
berhenti di `false` yang pertama: untuk `d7`, tes panjangnya gagal, dan
kedua tes karakter bahkan tidak dijalankan.

`c >= '0' && c <= '9'` bekerja karena karakter-karakter angka punya
kode yang berurutan: `'0'` adalah 48, `'1'` adalah 49, sampai `'9'` di
57. Standard library juga punya `std::isdigit` di `<cctype>`, yang
melakukan tes yang sama.

**Kesalahan umum.**

- Membandingkan dengan angka 0 dan 9, bukan dengan karakternya:

  ```cpp
  bool has_digit(const std::string& password) {
      return std::ranges::any_of(password, [](char c) { return c >= 0 && c <= 9; });
  }

  int main() {
      std::cout << std::boolalpha;
      std::cout << has_digit("dragon77") << "\n";
      std::cout << "'7' has the code " << static_cast<int>('7') << "\n";
  ```

      false
      '7' has the code 55

  `'7'` adalah karakter dengan kode 55. `c <= 9` menanyakan apakah
  kodenya paling besar 9, yang hanya benar untuk beberapa karakter
  kontrol yang tidak terlihat. Compiler tidak bisa tahu bahwa yang kamu
  maksud `'9'`, jadi tidak ada warning. Tulis karakter di antara tanda
  kutip tunggal.

- `std::ranges::all_of(password, is_space) == false` untuk "tanpa
  spasi". Itu benar kalau paling sedikit satu karakter bukan spasi, dan
  itu pertanyaan yang lain. `none_of` mengatakan persis apa yang
  dimaksud.

## Soal 3 — Ganti loop-nya

**Cara memikirkannya.** Beri nama pada apa yang dikerjakan setiap loop.
Yang pertama menghitung elemen yang cocok dengan sebuah kondisi:
`count_if`. Yang kedua mencari yang terkecil: `min`. Yang ketiga
menjumlahkannya: `accumulate`. Setiap nama itu adalah sebuah algoritma.

```cpp
std::vector<int> ages = {15, 12, 18, 21, 9};

auto adults = std::ranges::count_if(ages, [](int age) { return age >= 18; });
int youngest = std::ranges::min(ages);
int sum = std::accumulate(ages.begin(), ages.end(), 0);

std::cout << adults << " " << youngest << " " << sum << "\n";
```

    2 9 75

`adults` memakai `auto` karena `count_if` mengembalikan tipe angka yang
lebih besar daripada `int`.

Aslinya butuh enam belas baris untuk ketiga hasil itu. Solusinya butuh
tiga, dan masing-masing mengatakan di kata pertamanya apa yang
dihitungnya.

`accumulate` dengan `0` benar di sini, karena umurnya bertipe `int`.
Untuk vector berisi `double`, dibutuhkan `0.0`, seperti yang
ditunjukkan `exercises/16/05-accumulate-type.cpp` di bab ini.

**Kesalahan umum.**

- Memanggil `std::ranges::min` pada vector kosong. Itu undefined
  behaviour. Loop aslinya punya masalah yang sama, dengan `ages[0]`.
- Memakai `min_element` dan menyimpan hasilnya di `int`:

      exercises/16/homework/solutions/03-replace-min-element.cpp: In function ‘int main()’:
      exercises/16/homework/solutions/03-replace-min-element.cpp:14:44: error: cannot convert ‘std::ranges::borrowed_iterator_t<std::vector<int>&>’ to ‘int’ in initialization
         14 |     int youngest = std::ranges::min_element(ages);
            |                    ~~~~~~~~~~~~~~~~~~~~~~~~^~~~~~
            |                                            |
            |                                            std::ranges::borrowed_iterator_t<std::vector<int>&>

  `min_element` mengembalikan iterator, bukan nilai. Nama tipe yang
  panjang di pesannya, `borrowed_iterator_t`, adalah jenis iterator yang
  dikembalikan algoritma `ranges`. Pakai `std::ranges::min`, yang
  mengembalikan nilainya, atau tulis `*std::ranges::min_element(ages)`
  untuk membaca elemen yang ditunjuk iterator itu.

## Tantangan — Kata teratas

**Cara memikirkannya.** Tiga langkah yang sudah kamu kenal: hitung dengan
map, salin ke vector, urutkan dengan lambda. Perbandingannya punya dua
tingkat. Pertama menurut jumlah, yang tertinggi dulu. Hanya kalau
jumlahnya sama, menurut kata.

```cpp
std::map<std::string, int> counts;
std::string word;
while (std::cin >> word) {
    ++counts[word];
}

std::vector<std::pair<std::string, int>> entries(counts.begin(), counts.end());
std::ranges::sort(entries, [](const auto& a, const auto& b) {
    if (a.second != b.second) {
        return a.second > b.second;
    }
    return a.first < b.first;
});

for (const auto& [text, count] : entries | std::views::take(3)) {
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
    the 3
    and 2
    bird 1

Parameter lambda ini adalah hal baru: `const auto&` sebagai tipe
parameter membiarkan compiler menentukan sendiri tipenya dari apa yang
diberikan `sort`, di sini `std::pair<std::string, int>`. Menulis
`const std::pair<std::string, int>& a` hasilnya sama, hanya lebih
panjang. Bab 26 menjelaskan cara kerja lambda seperti ini.

Mengapa disalin ke vector? Map selalu terurut menurut key, dan urutan
itu tidak bisa diubah. Vector bisa diurutkan dengan urutan apa pun yang
kamu mau. `std::vector<std::pair<std::string, int>> entries(counts.begin(),
counts.end());` membuat vector dari semua entri map itu, dengan cara
yang sama seperti set dari vector di Bab 15.

Perbandingan untuk dua entri, dengan kata-kata: kalau jumlahnya
berbeda, jumlah yang lebih besar datang lebih dulu. Kalau sama, kata
yang lebih dulu dalam abjad datang lebih dulu. `bird`, `cat`, dan `dog`
semuanya berjumlah 1, jadi di antara ketiganya `bird` menang, dan
itulah baris ketiga.

Ada cara yang lebih pendek. Entri-entrinya keluar dari map sudah
terurut menurut kata. `std::ranges::stable_sort` menjaga elemen-elemen
yang sama dalam urutan semula, jadi mengurutkan hanya menurut jumlah
membiarkan kata-kata dengan jumlah yang sama tetap dalam urutan abjad:

```cpp
std::ranges::stable_sort(entries, [](const auto& a, const auto& b) {
    return a.second > b.second;
});
```

Input:

```text
the cat and the dog and the bird
```

Output:

    the cat and the dog and the bird
    the 3
    and 2
    bird 1

Keduanya benar. Yang pertama menyatakan aturan untuk jumlah yang sama
di dalam kodenya. Yang kedua mengandalkan asal entri-entrinya, yang
harus diketahui pembacanya. Karena itu, yang pertama lebih mudah
diperiksa.

**Kesalahan umum.**

- `a.second >= b.second`. Dua entri yang sama akan saling mendahului.
  `sort` memerlukan perbandingan yang bernilai salah untuk dua nilai
  yang sama; melanggar aturan itu adalah undefined behaviour, jadi
  `sort` bisa menghasilkan urutan yang salah, atau bahkan membaca di
  luar vector.
- Mengurutkan hanya menurut jumlah dengan `sort`, bukan `stable_sort`.
  Akibatnya urutan `bird`, `cat`, dan `dog` tidak pasti. Bisa saja
  kebetulan sesuai abjad dengan satu input dan tidak dengan input lain.
- Memakai `take(3)` dan mengharapkan tiga baris. Kalau input-nya hanya
  berisi dua kata yang berbeda, hanya ada dua baris. Itu benar, dan
  `take` menanganinya.
