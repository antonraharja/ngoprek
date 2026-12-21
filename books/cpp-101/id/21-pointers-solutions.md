# 21. Pointer dan masa hidup — Solusi PR

File solusinya ada di `exercises/21/homework/solutions/`.

## Soal 1 — Telusuri

```cpp
int a = 1;
int b = 2;
int* p = &a;
int* q = &b;

*p = *q + 10;  // a = 12
q = p;         // q now points at a as well
*q = *q + 1;   // a = 13
b = 5;         // nobody points at b any more
```

    13 5 13 13

**Kesalahan umum.**

- Tertukar antara `q = p` dan `*q = *p`. Yang pertama mengubah ke mana
  `q` menunjuk. Yang kedua mengubah nilai variabel yang ditunjuknya.

## Soal 2 — Kata terpanjang

**Cara memikirkannya.** Ini pola "terbesar". Sebelum kata pertama, belum
ada kata terbaik, dan `nullptr` menyatakan persis hal itu. `nullptr`
juga jawaban yang benar untuk daftar kosong.

```cpp
const std::string* longest(const std::vector<std::string>& words) {
    const std::string* best = nullptr;
    for (const std::string& word : words) {
        if (best == nullptr || word.size() > best->size()) {
            best = &word;
        }
    }
    return best;
}
```

**Kesalahan umum.**

- `for (std::string word : words)`, tanpa `&`. Akibatnya `word` adalah
  salinan yang hilang setelah setiap putaran, dan `&word` menjadi
  dangling.

## Soal 3 — Dangling

**Cara memikirkannya.** Vector menyimpan elemennya berdampingan. Saat
penuh, vector meminta bagian memori yang lebih besar, memindahkan
semuanya ke sana, dan melepaskan yang lama. `first` masih menyimpan
alamat lama.

Ambil alamatnya setelah vector berhenti bertambah:

```cpp
std::vector<int> numbers = {1, 2, 3};

for (int i = 0; i < 100; ++i) {
    numbers.push_back(i);
}

int* first = &numbers[0];
std::cout << numbers.size() << (first == &numbers[0] ? " same" : " moved") << "\n";
```

Jawaban lain yang juga baik: simpan posisinya, yaitu 0, sebagai ganti
alamat, atau panggil `numbers.reserve(200)` lebih dulu, yang langsung
meminta tempat yang cukup.

## Tantangan — Timer

**Cara memikirkannya.** Constructor berjalan di baris definisi dan
destructor di kurung kurawal penutup. Persis rentang itulah yang ingin
diukur.

```cpp
class Timer {
public:
    explicit Timer(std::string label) : label_(std::move(label)) {}

    ~Timer() {
        std::chrono::duration<double, std::milli> passed =
            std::chrono::steady_clock::now() - start_;
        std::cout << label_ << ": " << passed.count() << " ms\n";
    }

private:
    std::string label_;
    std::chrono::steady_clock::time_point start_ = std::chrono::steady_clock::now();
};
```

`start_` diisi oleh nilai default-nya saat object dibuat. Taruh sebuah
`Timer` di blok mana pun untuk mengukur blok itu. Angka yang kamu dapat
bergantung pada komputermu.
