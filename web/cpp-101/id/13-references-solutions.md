# 13. Reference dan const — Solusi PR

File solusinya ada di `exercises/13/homework/solutions/`.

## Soal 1 — Menambah bonus

**Cara memikirkannya.** Fungsinya mengubah salinan `score` miliknya
sendiri. Yang dibutuhkan adalah variabel milik pemanggil, jadi jadikan
parameternya reference:

```cpp
void add_bonus(int& score, int bonus) {
    score += bonus;
}
```

Hanya `score` yang butuh `&`. Bonusnya hanya dibaca.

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

`std::string_view` adalah jawaban yang sama baiknya untuk dua fungsi
pertama.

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

**Kesalahan umum.**

- `order(9, 4)`. Angka biasa bukan variabel, jadi tidak ada yang bisa
  ditukar, dan kodenya tidak bisa di-compile.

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
