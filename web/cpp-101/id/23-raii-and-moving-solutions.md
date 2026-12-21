# 23. Membersihkan, menyalin, dan memindahkan — Solusi PR

File solusinya ada di `exercises/23/homework/solutions/`. Soal 1 tidak
memerlukan kode baru.

## Soal 1 — Copy atau move?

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

## Soal 2 — Penjaga indentasi

**Cara memikirkannya.** Constructor dan destructor adalah kebalikan satu
sama lain. Blok-blok di `main` jadi menunjukkan struktur output-nya.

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

**Kesalahan umum.**

- `Indent();` tanpa nama. Itu membuat object sementara yang langsung
  dihancurkan, sehingga baris berikutnya tidak menjorok.

## Soal 3 — Rule of zero

**Cara memikirkannya.** Vector sudah mengerjakan apa yang tadinya
dikerjakan destructor. Vector tahu ukurannya sendiri dan menyalin
dirinya dengan benar. Yang tersisa adalah inti dari class itu.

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

Kalau class aslinya mengizinkan penyalinan, kedua object akan menunjuk
ke memori yang sama, dan kedua destructor akan melepaskannya.

## Tantangan — Undo

**Cara memikirkannya.** Cara paling sederhana untuk membatalkan adalah
mengingat keadaan sebelumnya. Sebelum setiap perubahan, simpan salinan
teksnya. Undo mengambil kembali salinan yang terakhir. Yang terakhir
masuk, pertama keluar: itulah **stack**, dan vector dengan `push_back`
dan `pop_back` adalah stack.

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
```

    Hello, world!!!
    [Hello, world]
    [Hello]
    []

Teks lama di `history_` memang akan dihapus, jadi bisa dipindahkan,
tidak perlu disalin.

**Kesalahan umum.**

- Menyimpan teksnya setelah perubahan. Akibatnya undo pertama tidak
  menghasilkan apa-apa.
