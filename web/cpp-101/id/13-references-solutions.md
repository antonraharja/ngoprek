# 13. Reference dan const — Solusi PR

File solusinya ada di `exercises/13/homework/solutions/`. File yang
namanya mengandung `both`, `plain-ref`, `copies`, atau `index` adalah
kesalahan-kesalahan yang dibahas di halaman ini. `04-trim-copy.cpp`
bukan salah satunya: itu jawaban benar kedua untuk Tantangan, yang
mengembalikan salinan.

## Soal 1 — Menambah bonus

**Cara memikirkannya.** Fungsinya mengubah salinan `score` miliknya
sendiri. Yang dibutuhkan adalah variabel milik pemanggil, jadi jadikan
parameternya reference:

```cpp
void add_bonus(int& score, int bonus) {
    score += bonus;
}
```

    150

Hanya `score` yang butuh `&`. Bonusnya hanya dibaca.

Tanyakan untuk setiap parameter secara terpisah: apakah fungsinya
menulis ke parameter ini, dan apakah pemanggil harus melihatnya?
`score` ditulis dan pemanggil harus melihat nilai barunya, jadi ia
reference. `bonus` hanya dibaca. Salinan `int` adalah pilihan yang
tepat.

**Kesalahan umum.**

- Memberi `&` pada kedua parameter, supaya aman. Itu tidak lebih aman:

      exercises/13/homework/solutions/01-add-bonus-both.cpp: In function ‘int main()’:
      exercises/13/homework/solutions/01-add-bonus-both.cpp:15:22: error: cannot bind non-const lvalue reference of type ‘int&’ to an rvalue of type ‘int’
         15 |     add_bonus(score, 50);
            |                      ^~
      exercises/13/homework/solutions/01-add-bonus-both.cpp:9:33: note: initializing argument 2 of ‘void add_bonus(int&, int&)’
          9 | void add_bonus(int& score, int& bonus) {
            |                            ~~~~~^~~~~

  `50` di dalam panggilan adalah angka biasa, sebuah rvalue, dan
  reference biasa membutuhkan variabel. Note-nya menyebut parameter mana
  yang bermasalah: argumen 2, `bonus`.

- Memberi `&` hanya pada `bonus`. Itu bisa di-compile kalau kamu juga
  memberikan variabel, tetapi `score` tetap salinan, dan programnya
  tetap mencetak 100.
- Menulis `add_bonus(&score, 50)` di dalam panggilan. `&` tempatnya di
  tipe parameter, bukan di panggilan. Di dalam panggilan, `&score`
  berarti hal lain, yaitu alamat `score`, yang dijelaskan di Bab 21.

## Soal 2 — Parameter yang tepat

**Cara memikirkannya.** Ajukan dua pertanyaan. Apakah fungsi ini
mengubah variabel milik pemanggil? Kalau tidak, apakah nilainya cukup
besar sehingga menyalinnya menjadi pemborosan?

- `shout` mengubah salinannya untuk menambahkan `!`. Itu tidak perlu.
  Cetak `!` secara terpisah dan terima `const std::string&`.
- `word_length` hanya membaca. Pakai `const std::string&`.
- `doubled` menerima `int`. Salinan sudah tepat.
- `reset` harus mengubah variabel milik pemanggil. `int&` sudah tepat.

```cpp
void shout(const std::string& text) {
    std::cout << text << "!\n";
}

int word_length(const std::string& word) {
    return static_cast<int>(word.size());
}
```

    goal!
    9 42
    0

`std::string_view` adalah jawaban yang sama baiknya untuk dua fungsi
pertama.

Untuk `shout` ada dua jawaban yang benar, dan soalnya membolehkan
keduanya. `shout` yang asli adalah kasus ketika salinan ada gunanya:
fungsinya menginginkan string yang boleh diubahnya. Kalau kamu
mempertahankan isi fungsi dengan `text += "!"`, pertahankan juga
salinannya. Dengan `const std::string&`, baris itu tidak lagi bisa
di-compile, seperti yang ditunjukkan `exercises/13/07-const-promise.cpp`
di bab ini. Karena itulah solusinya mengubah isi fungsi dan mencetak `!`
secara terpisah.

**Kesalahan umum.**

- Memakai `std::string&` tanpa `const` untuk menghindari salinan.
  Akibatnya panggilan dengan teks dalam tanda kutip gagal
  (pesannya dipendekkan):

      exercises/13/homework/solutions/02-shout-plain-ref.cpp: In function ‘int main()’:
      exercises/13/homework/solutions/02-shout-plain-ref.cpp:16:11: error: cannot bind non-const lvalue reference of type ‘std::string&’ {aka ‘std::__cxx11::basic_string<char>&’} to an rvalue of type ‘std::string’ {aka ‘std::__cxx11::basic_string<char>’}
         16 |     shout("goal");
            |           ^~~~~~

  `"goal"` bukan variabel `std::string`. Compiler harus membuat string
  sementara, dan ia tidak menghubungkan reference biasa ke string
  sementara. Tambahkan `const`, dan panggilan yang sama bekerja.

- Mengubah `int doubled(int number)` menjadi `const int& number`. Itu
  bekerja, tetapi tidak lebih baik. Sebuah `int` disalin secepat sebuah
  reference diberikan.

## Soal 3 — Mengurutkan

**Cara memikirkannya.** Fungsinya mengubah kedua variabel, jadi keduanya
reference. Penukarannya sendiri sudah ada di standard library.

```cpp
void order(int& a, int& b) {
    if (a > b) {
        std::swap(a, b);
    }
}
```

    4 9

Kalau nilainya sudah berurutan, `a > b` bernilai salah, dan tidak
terjadi apa-apa. Kalau keduanya sama, juga tidak terjadi apa-apa, dan
itu pun benar.

**Kesalahan umum.**

- Menghilangkan `&`. Akibatnya fungsinya mengurutkan salinannya
  sendiri:

  ```cpp
  void order(int a, int b) {
      if (a > b) {
          std::swap(a, b);
      }
  }
  ```

      9 4

  Kode ini bisa di-compile tanpa warning dan berjalan tanpa error. Di
  dalam fungsi, `a` dan `b` ditukar dengan benar. Lalu salinannya
  dihancurkan, dan `main` tidak pernah melihat hasilnya. Inilah jenis
  kesalahan yang paling sulit ditemukan, karena tidak ada yang mengeluh.
  Selalu jalankan programnya dan periksa output-nya.

- `order(9, 4)`. Angka biasa bukan variabel, jadi tidak ada yang bisa
  ditukar, dan kodenya tidak bisa di-compile. Pesannya sama, `cannot bind
  non-const lvalue reference`, seperti di Soal 1.
- `if (a > b) { a = b; b = a; }`. Setelah baris pertama, keduanya
  berisi nilai yang lebih kecil, dan yang lebih besar hilang. Penukaran
  butuh variabel ketiga, seperti yang ditunjukkan
  `exercises/13/05-swap.cpp` di bab ini, atau `std::swap`.

## Tantangan — Trim

**Cara memikirkannya.** Selama teksnya diawali spasi, perpendek view-nya
satu karakter di depan. Lalu lakukan hal yang sama di belakang.

```cpp
std::string_view trim(std::string_view text) {
    while (text.starts_with(' ')) {
        text.remove_prefix(1);
    }
    while (text.ends_with(' ')) {
        text.remove_suffix(1);
    }
    return text;
}
```

    [hello there]
    [none]
    []

Panggilan ketiga hanya berisi spasi. Loop pertama membuang semuanya, dan
`ends_with` bernilai salah untuk teks kosong, jadi loop kedua tidak
melakukan apa-apa.

Parameternya adalah salinan dari *view*-nya, bukan teksnya.
Memperkecilnya tidak memengaruhi pemanggil.

Untuk `"  hello there "`, view-nya berubah seperti ini:

| Langkah | View | Ukuran |
|---|---|---|
| awal | `"  hello there "` | 14 |
| `remove_prefix(1)` | `" hello there "` | 13 |
| `remove_prefix(1)` | `"hello there "` | 12 |
| `remove_suffix(1)` | `"hello there"` | 11 |

Karakternya tidak pernah berpindah. Hanya dua angka di dalam view,
tempat ia mulai dan berapa panjangnya, yang berubah. Spasi di tengah
tetap ada, karena loop-nya berhenti di karakter pertama yang bukan
spasi.

Mengembalikan view aman di sini, karena view itu menunjuk ke dalam teks
milik pemanggil, yang masih ada sesudah panggilan. Kalau pemanggil
memberikan `std::string` yang segera dihancurkan sesudahnya, pemanggil
tidak boleh menyimpan view itu. Kalau ragu, kembalikan `std::string`
saja. Versi ini, `exercises/13/homework/solutions/04-trim-copy.cpp`,
menghitung posisi dan membuat satu salinan di akhir:

```cpp
std::string trimmed(std::string_view text) {
    std::size_t start = 0;
    while (start < text.size() && text[start] == ' ') {
        ++start;
    }
    std::size_t end = text.size();
    while (end > start && text[end - 1] == ' ') {
        --end;
    }
    return std::string{text.substr(start, end - start)};
}
```

    [hello there]
    [none]
    []

**Kesalahan umum.**

- Menguji dengan `text[0] == ' '` alih-alih `starts_with(' ')`. Itu
  membaca sebuah karakter tanpa menanyakan apakah karakternya ada. Untuk
  teks yang hanya berisi spasi, view-nya menjadi kosong, dan `text[0]`
  membaca di luarnya:

  ```cpp
  std::string_view trim(std::string_view text) {
      while (text[0] == ' ') {
          text.remove_prefix(1);
      }
      while (text[text.size() - 1] == ' ') {
          text.remove_suffix(1);
      }
      return text;
  }
  ```

  ```bash
  ./trim-index
  ```

  Output:

      [hello there]
      /usr/include/c++/15/string_view:260: ... Assertion '__pos < this->_M_len' failed.
      Aborted (core dumped)

  Ini g++ 15, yang memeriksa `[]` pada build yang tidak dioptimasi dan
  menghentikan programnya. g++ 13 dan 14 tidak memeriksa, dan programnya
  membaca apa pun yang ada di memori di sebelah teks itu. `starts_with`
  dan `ends_with` mengembalikan `false` untuk view kosong, jadi solusinya
  tidak butuh tes tambahan.

- Memakai `std::string` dan `erase(0, 1)` di dalam loop. Itu bekerja,
  tetapi setiap `erase` menggeser semua karakter yang tersisa satu
  tempat ke kiri. View hanya mengubah dua angka.
