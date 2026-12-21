# 21. Pointer dan masa hidup — Solusi PR

File solusinya ada di `exercises/21/homework/solutions/`.

## Soal 1 — Telusuri

**Cara memikirkannya.** Pisahkan dua jenis kotak: variabel `int`, yang
menyimpan angka, dan pointer, yang menyimpan panah. Untuk setiap baris,
tanyakan apakah baris itu mengubah angka atau mengubah panah. Baris yang
diawali `*` mengubah angka di ujung sebuah panah. Baris dengan nama
pointer di sebelah kiri dan tanpa `*` memindahkan panah.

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

Keadaan setelah setiap baris:

| Baris | `a` | `b` | `p` menunjuk ke | `q` menunjuk ke |
|---|---|---|---|---|
| awal | 1 | 2 | `a` | `b` |
| `*p = *q + 10;` | 12 | 2 | `a` | `b` |
| `q = p;` | 12 | 2 | `a` | `a` |
| `*q = *q + 1;` | 13 | 2 | `a` | `a` |
| `b = 5;` | 13 | 5 | `a` | `a` |

    13 5 13 13

Setelah `q = p`, kedua pointer mengarah ke `a`. `*p` dan `*q` lalu
menjadi dua nama untuk `int` yang sama, jadi keduanya mencetak angka
yang sama. `b` diubah paling akhir, dan tidak ada lagi pointer yang
mengarah ke sana, jadi hanya angka kedua yang memperlihatkannya.

**Kesalahan umum.**

- Tertukar antara `q = p` dan `*q = *p`. Yang pertama mengubah ke mana
  `q` menunjuk. Yang kedua mengubah nilai variabel yang ditunjuknya.
  Kalau baris `q = p;` berbunyi `*q = *p;`, maka `b` akan menjadi 12, dan `q`
  masih menunjuk ke `b`.
- Mengira bahwa `b = 5` mengubah `*q`. Itu benar sebelum `q = p`, tetapi
  tidak lagi sesudahnya.

## Soal 2 — Kata terpanjang

**Cara memikirkannya.** Ini pola "terbesar". Sebelum kata pertama, belum
ada kata terbaik, dan `nullptr` menyatakan persis hal itu. `nullptr`
juga jawaban yang benar untuk daftar kosong.

Setiap putaran mengajukan satu pertanyaan: apakah belum ada kata
terbaik, atau apakah kata ini lebih panjang daripada kata terbaik
sejauh ini? Dalam kedua kasus, kata ini menjadi yang terbaik. Urutan
kedua pemeriksaan itu penting. `best->size()` hanya boleh berjalan saat
`best` bukan `nullptr`, dan `||` berhenti setelah pemeriksaan pertama
kalau hasilnya sudah true.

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

int main() {
    std::vector<std::string> words = {"tea", "pineapple", "rice"};
    if (const std::string* word = longest(words)) {
        std::cout << *word << "\n";
    }
    if (longest({}) == nullptr) {
        std::cout << "no words\n";
    }
```

    pineapple
    no words

Fungsi ini mengembalikan `const std::string*`, pointer yang bisa dipakai
pemanggil untuk membaca kata itu, tetapi tidak untuk mengubahnya. Ia
harus `const`: vector-nya masuk sebagai `const std::vector<std::string>&`,
jadi elemen-elemennya juga `const`, dan compiler tidak mengizinkan kamu
membuat pointer yang bisa mengubah elemen itu.

Pointer itu menunjuk ke dalam vector milik pemanggil. Pointer-nya valid
selama vector itu ada dan tidak berubah. Di `main`, pemanggilan
`longest({})` mengirim vector kosong sementara. Di sini itu tidak
masalah, karena fungsinya mengembalikan `nullptr`, yang tidak menunjuk
ke apa pun. Pointer ke dalam vector sementara akan menjadi dangling di
akhir statement.

### Percobaan yang salah

Versi ini menghilangkan `&` di loop:

```cpp
const std::string* longest(const std::vector<std::string>& words) {
    const std::string* best = nullptr;
    for (std::string word : words) {  // a copy of each word
        if (best == nullptr || word.size() > best->size()) {
            best = &word;
        }
    }
    return best;
}
```

    rice

Kode ini ter-compile tanpa warning, dan dengan g++ 15 ia mencetak kata
yang salah. Dengan g++ 13 hasilnya berubah setiap kali program
dijalankan: kadang `rice`, kadang baris yang tampak kosong berisi byte sisa. `word` adalah copy
yang hidup selama satu putaran loop. Ketiga copy dibuat di tempat yang
sama, jadi `best` menyimpan alamat yang sama di setiap putaran. Mulai
putaran kedua, `best->size()` adalah ukuran copy yang sedang berjalan,
dan sebuah kata tidak pernah lebih panjang daripada dirinya sendiri. Di
akhir, `best` menunjuk ke tempat copy terakhir, `rice`, dulu berada.
Copy itu sudah dihancurkan, jadi ini undefined behaviour. Byte apa yang
tersisa di tempat itu bergantung pada compiler, library-nya dan
saat program dijalankan, itulah sebabnya output-nya tidak sama di semua tempat.
Program ini juga bisa saja crash.

**Kesalahan umum.**

- `for (std::string word : words)`, tanpa `&`, seperti di atas.
- `word.size() > best->size()` tanpa memeriksa `nullptr` lebih dulu.
  Putaran pertama akan men-dereference `nullptr`.
- `>=` sebagai ganti `>`. Akibatnya, dari dua kata yang sama panjang,
  yang terakhir yang menang. Itu tidak salah, tetapi jawabannya berbeda:
  solusinya mempertahankan yang pertama, seperti pola "terbesar".

## Soal 3 — Dangling

**Cara memikirkannya.** Vector menyimpan elemennya berdampingan. Saat
penuh, vector meminta bagian memori yang lebih besar, memindahkan
semuanya ke sana, dan melepaskan yang lama. `first` masih menyimpan
alamat lama.

File awalnya mencetak:

    103 moved

Tiga elemen di awal, ditambah 100 lagi, jadi 103. File
`exercises/21/11-grow.cpp` di bab ini sudah menunjukkan bahwa
elemen-elemennya berpindah beberapa kali di sepanjang jalan. `first`
diambil sebelum perpindahan pertama, jadi ia menunjuk ke memori yang
sudah dikembalikan oleh vector. Program ini hanya membandingkan
alamatnya, tidak membaca lewat `first`. Membaca `*first` di sana adalah
undefined behaviour.

Ambil alamatnya setelah vector berhenti bertambah:

```cpp
std::vector<int> numbers = {1, 2, 3};

for (int i = 0; i < 100; ++i) {
    numbers.push_back(i);
}

int* first = &numbers[0];
std::cout << numbers.size() << (first == &numbers[0] ? " same" : " moved") << "\n";
```

    103 same

Jawaban lain yang juga baik:

| Perbaikan | Cara kerjanya | Titik lemah |
|---|---|---|
| ambil alamatnya setelah loop | tidak ada pertambahan lagi setelah itu | tidak ada di sini |
| simpan posisinya, 0 | `numbers[0]` selalu elemen pertama | tidak ada |
| `numbers.reserve(200)` lebih dulu | vector langsung mendapat tempat untuk 200 dan tidak berpindah | gagal kalau nanti ada yang menambah lebih dari 200 |

**Kesalahan umum.**

- Memanggil `numbers.reserve(103)` setelah mengambil alamatnya. Meminta
  tempat lebih banyak itu sendiri sudah berupa perpindahan.
- Memakai `numbers.capacity()` untuk menebak kapan perpindahan terjadi.
  Langkah-langkahnya dipilih oleh library dan berbeda antar-compiler.

## Tantangan — Timer

**Cara memikirkannya.** Constructor berjalan di baris definisi dan
destructor di kurung kurawal penutup. Persis rentang itulah yang ingin
diukur.

Class ini butuh dua member: label yang akan dicetak, dan saat object
dibuat. `std::chrono::steady_clock::now()` mengembalikan saat itu.
Destructor menanyakan waktu sekali lagi lalu mengurangkannya. Selisihnya
adalah sebuah durasi. Menyimpannya di
`std::chrono::duration<double, std::milli>` mengubahnya menjadi
milidetik dengan desimal, dan `count()` mengembalikan angkanya.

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

int main() {
    Timer timer("sum");
    long long sum = 0;
    for (int i = 0; i < 100'000'000; ++i) {
        sum += i % 7;
    }
    std::cout << sum << "\n";
```

    299999995
    sum: 196.978 ms

`start_` diisi oleh nilai default-nya saat object dibuat. Taruh sebuah
`Timer` di blok mana pun untuk mengukur blok itu. Angka yang kamu dapat
bergantung pada komputermu.

Jumlahnya muncul lebih dulu di output, karena destructor `timer`
berjalan di kurung kurawal penutup `main`, setelah baris `std::cout`
terakhir di dalamnya. Untuk mengukur, pakai `steady_clock`, bukan
`system_clock`: `system_clock` mengikuti jam dinding, yang bisa dimajukan
atau dimundurkan oleh sistem selagi programmu berjalan.

### Percobaan yang salah

```cpp
int main() {
    Timer("sum");  // no name: the timer ends at the semicolon
    long long sum = 0;
    for (int i = 0; i < 100'000'000; ++i) {
        sum += i % 7;
    }
    std::cout << sum << "\n";
```

    sum: 7.1e-05 ms
    299999995

`Timer("sum");` tidak punya nama variabel. Ia membuat object sementara,
yang dihancurkan di akhir statement, sebelum loop dimulai. Waktu yang
dicetak adalah waktu di antara constructor dan destructor object
sementara itu, tanpa apa pun di antaranya.
PR Bab 23 punya jebakan yang sama.

**Kesalahan umum.**

- Timer tanpa nama, seperti di atas.
- Menyimpan `start_` sebagai `int` atau `double`. `now()` mengembalikan
  sebuah `time_point`, dan hanya selisih dua `time_point` yang berupa
  durasi.
- Meng-compile dengan `-O2` dan mendapat waktu mendekati 0. Compiler
  bisa saja menghitung seluruh loop lebih awal. Ukur dengan opsi yang
  memang akan kamu pakai, dan cetak hasilnya, supaya pekerjaannya tidak
  bisa dibuang.
