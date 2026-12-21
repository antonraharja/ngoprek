# 23. Membersihkan, menyalin, dan memindahkan — Solusi PR

File solusinya ada di `exercises/23/homework/solutions/`. Soal 1 tidak
memerlukan kode baru.

## Soal 1 — Copy atau move?

**Cara memikirkannya.** Untuk setiap langkah, ajukan dua pertanyaan.
Apakah ada `Tracker` baru yang sedang dibuat? Kalau tidak, tidak ada
yang dicetak. Kalau ya, dari mana nilainya berasal? Dari object
bernama: copy. Dari `std::move` atau nilai sementara: move, atau tidak
ada sama sekali kalau compiler bisa membangun object-nya langsung di
tempatnya.

```cpp
void by_value(Tracker) {}
void by_reference(const Tracker&) {}

int main() {
    Tracker a;
    std::cout << "1\n";
    Tracker b = a;
    std::cout << "2\n";
    Tracker c = std::move(a);
    std::cout << "3\n";
    by_value(b);
    std::cout << "4\n";
    by_value(std::move(b));
    std::cout << "5\n";
    by_reference(c);
    std::cout << "6\n";
    by_value(Tracker{});
```

Setiap angka dicetak sebelum langkahnya, jadi kata setelah sebuah angka
milik langkah itu:

    1
    copy
    2
    move
    3
    copy
    4
    move
    5
    6

1. Object baru dari object yang sudah ada: copy.
2. Sama, tetapi dengan `std::move`: move.
3. Parameternya adalah object baru: copy.
4. Dengan `std::move`: move.
5. Reference tidak membuat object baru: tidak mencetak apa-apa.
6. Object sementaranya langsung dibuat sebagai parameter: tidak mencetak
   apa-apa.

Langkah 5 adalah alasan mengapa nilai yang besar diteruskan sebagai
reference `const`.

| Langkah | Object baru? | Dibuat dari | Mencetak |
|---|---|---|---|
| `Tracker b = a;` | `b` | `a` yang bernama | copy |
| `Tracker c = std::move(a);` | `c` | `std::move(a)` | move |
| `by_value(b);` | parameternya | `b` yang bernama | copy |
| `by_value(std::move(b));` | parameternya | `std::move(b)` | move |
| `by_reference(c);` | tidak ada | | tidak ada |
| `by_value(Tracker{});` | parameternya | nilai sementara | tidak ada |

Langkah 6 perlu dilihat lebih dekat. `Tracker{}` seharusnya menjadi
nilai sementara, dan parameternya object kedua yang dibuat dari nilai
itu. Sejak C++17, bahasa ini mewajibkan compiler melewati nilai
sementara itu dan langsung membangun parameternya. Jadi hanya ada satu
object, dibuat oleh default constructor, yang tidak mencetak apa pun.

**Kesalahan umum.**

- Mengharapkan `move` di langkah 6. Tidak ada object kedua yang bisa
  menjadi tujuan move.
- Mengharapkan `copy` di langkah 5. Reference adalah nama lain, bukan
  object lain.
- Mengira `a` kosong setelah langkah 1. Penyalinan membiarkan sumbernya
  seperti semula. Hanya langkah 2 yang membongkar `a`.

## Soal 2 — Penjaga indentasi

**Cara memikirkannya.** Constructor dan destructor adalah kebalikan satu
sama lain. Blok-blok di `main` jadi menunjukkan struktur output-nya.

`depth` adalah variabel global, jadi setiap `Indent` mengubah variabel
yang sama. Bab 12 menyarankan untuk tidak memakai variabel global yang
bisa diubah; file awalnya memakai satu agar soal ini tetap pendek. Setiap `Indent` menambah 1 saat dimulai dan mengurangi 1 saat
berakhir. Jadi kedalaman di baris mana pun sama dengan jumlah object
`Indent` yang hidup pada saat itu.

```cpp
class Indent {
public:
    Indent() { ++depth; }
    ~Indent() { --depth; }
    Indent(const Indent&) = delete;
    Indent& operator=(const Indent&) = delete;
};

int main() {
    line("shopping");
    Indent list;
    line("fruit");
    {
        Indent fruit;
        line("apples");
    }
    line("bread");
```

    shopping
      fruit
        apples
      bread

| Baris yang dicetak | Object `Indent` yang hidup | `depth` |
|---|---|---|
| `shopping` | tidak ada | 0 |
| `fruit` | `list` | 1 |
| `apples` | `list`, `fruit` | 2 |
| `bread` | `list` | 1 |

`fruit` berakhir di kurung kurawal penutup bagian dalam, jadi `bread`
kembali ke satu tingkat. `list` berakhir di akhir `main`. Fungsi-fungsi
penyalinan di-delete karena sebuah salinan akan mengurangi 1 untuk kedua
kalinya.

### Percobaan yang salah

```cpp
line("shopping");
Indent();  // no name: ends at the semicolon
line("fruit");
{
    Indent();
    line("apples");
}
line("bread");
```

    shopping
    fruit
    apples
    bread

Tidak ada yang menjorok, dan tidak ada warning. `Indent();` tidak punya
nama. Ia membuat object sementara, yang dihancurkan di akhir statement,
jadi `depth` naik ke 1 lalu kembali ke 0 sebelum `line("fruit")`
berjalan.

**Kesalahan umum.**

- `Indent();` tanpa nama, seperti di atas.
- `Indent list();` dengan tanda kurung kosong. Itu mendeklarasikan
  fungsi bernama `list` yang mengembalikan `Indent`, dan sama sekali
  tidak membuat object. Tulis `Indent list;` atau `Indent list{};`.
- Mengubah `depth` di dalam `line`. Penjaganyalah yang harus
  melakukannya, kalau tidak kedalamannya tidak dipulihkan saat ada
  `return` lebih awal.

## Soal 3 — Rule of zero

**Cara memikirkannya.** Vector sudah mengerjakan apa yang tadinya
dikerjakan destructor. Vector tahu ukurannya sendiri dan menyalin
dirinya dengan benar. Yang tersisa adalah inti dari class itu.

Telusuri member class lama satu per satu. `data_`, pointer dari
`new[]`, menjadi `std::vector<int>`. `count_` tidak diperlukan lagi,
karena vector tahu ukurannya. `delete[]` di destructor dikerjakan oleh
destructor vector. Baris-baris `= delete` dibuang, karena vector bisa
menyalin dirinya sendiri.

```cpp
class Scores {
public:
    explicit Scores(std::size_t count) : data_(count) {}

    void set(std::size_t index, int value) { data_.at(index) = value; }
    int best() const { return std::ranges::max(data_); }

private:
    std::vector<int> data_;
};
```

```cpp
Scores today(3);
today.set(1, 42);

Scores copy = today;
copy.set(2, 99);
std::cout << today.best() << " " << copy.best() << "\n";
```

    42 99

`today` berisi 0, 42, 0, dan salinannya 0, 42, 99. Memasang 99 di
salinan tidak menyentuh `today`, jadi kedua salinan itu berdiri sendiri.

`data_(count)` membuat `count` elemen bernilai 0, seperti yang dilakukan
`new int[count]{}`. `set` memakai `at`, yang berhenti dengan error untuk
posisi yang salah, sedangkan `data_[index]` dengan pointer akan menulis
ke memori milik sesuatu yang lain. `std::ranges::max` menggantikan
pasangan pointer milik `std::max_element`.

Kalau class aslinya mengizinkan penyalinan, kedua object akan menunjuk
ke memori yang sama, dan kedua destructor akan melepaskannya. File
`exercises/23/07-shallow-copy.cpp` di bab ini menunjukkan persis hal
itu.

**Kesalahan umum.**

- Tetap mempertahankan destructor. Dengan member vector, `~Scores() {}`
  tidak melakukan apa pun yang berguna, dan destructor yang ditulis
  sendiri mencegah compiler menuliskan fungsi-fungsi move.
- Tetap menyimpan `count_` di samping vector. Dua tempat yang menyimpan
  ukuran bisa saja tidak sepakat.
- `std::vector<int> data_(count);` di dalam badan class. Di sana member
  tidak bisa diinisialisasi dengan tanda kurung biasa. Pakai initialiser
  list milik constructor, seperti di atas.

## Tantangan — Undo

**Cara memikirkannya.** Cara paling sederhana untuk membatalkan adalah
mengingat keadaan sebelumnya. Sebelum setiap perubahan, simpan salinan
teksnya. Undo mengambil kembali salinan yang terakhir. Yang terakhir
masuk, pertama keluar: itulah **stack**, tumpukan yang selalu diambil
dari bagian paling atas, dan vector dengan `push_back` dan `pop_back`
adalah stack. Namanya sama dengan stack memori di Bab 22, yang bekerja
dengan cara yang sama, tetapi di sini stack itu daftar yang kamu buat
sendiri.

```cpp
class Editor {
public:
    void type(const std::string& text) {
        history_.push_back(text_);
        text_ += text;
    }

    bool undo() {
        if (history_.empty()) {
            return false;
        }
        text_ = std::move(history_.back());
        history_.pop_back();
        return true;
    }

    const std::string& text() const { return text_; }

private:
    std::string text_;
    std::vector<std::string> history_;
};

int main() {
    Editor editor;
    editor.type("Hello");
    editor.type(", world");
    editor.type("!!!");
    std::cout << editor.text() << "\n";
    while (editor.undo()) {
        std::cout << "[" << editor.text() << "]\n";
    }
```

    Hello, world!!!
    [Hello, world]
    [Hello]
    []

Teks lama di `history_` memang akan dihapus, jadi bisa dipindahkan,
tidak perlu disalin.

Keadaan setelah setiap pemanggilan di `main`:

| Pemanggilan | `text_` | `history_` |
|---|---|---|
| awal | `""` | kosong |
| `type("Hello")` | `"Hello"` | `""` |
| `type(", world")` | `"Hello, world"` | `""`, `"Hello"` |
| `type("!!!")` | `"Hello, world!!!"` | `""`, `"Hello"`, `"Hello, world"` |
| `undo()` | `"Hello, world"` | `""`, `"Hello"` |
| `undo()` | `"Hello"` | `""` |
| `undo()` | `""` | kosong |
| `undo()` | mengembalikan `false` | kosong |

`undo` mengembalikan `bool`, supaya `main` bisa melakukan loop dengan
`while (editor.undo())` sampai tidak ada yang tersisa. `[]` terakhir di
output adalah teks kosong dari sebelum `type` yang pertama.

Menyimpan seluruh teks untuk setiap perubahan itu sederhana dan selalu
benar, tetapi memakan memori: teks panjang dengan banyak perubahan
menyimpan banyak salinan. Karena `type` hanya menambah di akhir, cukup
menyimpan panjang yang lama lalu memotong teksnya kembali ke panjang itu
dengan `resize`. Cara itu lebih hemat, tetapi langsung tidak berlaku
lagi begitu kamu menambahkan operasi yang menghapus atau mengganti teks.
Mulailah dengan yang sederhana, dan ubah kalau pemakaian memorinya
benar-benar menjadi masalah.

**Kesalahan umum.**

- Menyimpan teksnya setelah perubahan. Akibatnya undo pertama tidak
  menghasilkan apa-apa.
- `history_.back()` tanpa memeriksa `empty()` lebih dulu. Pada vector
  kosong, itu undefined behaviour.
- `text_ = history_.back();` lalu `pop_back()`. Ini bekerja, tetapi
  menyalin string yang sebentar lagi akan dihancurkan. `std::move`
  menghindari penyalinan itu.
