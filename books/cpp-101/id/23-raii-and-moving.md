# 23. Membersihkan, menyalin, dan memindahkan

Kamu sudah melihat bahwa destructor berjalan sendiri di kurung kurawal
penutup. Bab ini memanfaatkannya untuk segala macam pembersihan, dan
menjelaskan apa yang terjadi saat object disalin atau dipindahkan.

## RAII

Banyak hal harus dikembalikan setelah dipakai: memori, file, koneksi
jaringan. Cara C++ adalah mengikatnya ke sebuah object:

- **constructor** mengambil sumber dayanya
- **destructor** mengembalikannya

Ini disebut **RAII**, singkatan dari "resource acquisition is
initialization". Namanya rumit, tetapi gagasannya sederhana: pembersihan
tidak mungkin terlupa.

```cpp
class Section {
public:
    explicit Section(std::string title) : title_(std::move(title)) {
        std::cout << "<" << title_ << ">\n";
    }
    ~Section() { std::cout << "</" << title_ << ">\n"; }

    Section(const Section&) = delete;
    Section& operator=(const Section&) = delete;

private:
    std::string title_;
};

void report(int score) {
    Section section("report");
    if (score < 0) {
        std::cout << "no score\n";
        return;
    }
    std::cout << "score " << score << "\n";
}
```

Memanggil `report(10)` dan `report(-1)` menghasilkan:

    <report>
    score 10
    </report>
    <report>
    no score
    </report>

Panggilan kedua keluar lebih awal dengan `return`, dan baris penutupnya
tetap dicetak. Hal yang sama berlaku saat sebuah error membuat program
keluar dari fungsi, seperti di Bab 27.

Selama ini kamu sudah memakai RAII. `std::vector` dan `std::string`
melepaskan memorinya dengan cara ini, `std::unique_ptr` melepaskan
object-nya, dan di Bab 28 sebuah file menutup dirinya sendiri.

`= delete` melarang penyalinan. Dua salinan dari satu `Section` akan
mencetak baris penutupnya dua kali.

## Menyalin

Untuk tipe biasa, salinan adalah object kedua yang berdiri sendiri.
Mengubah yang satu tidak mengubah yang lain. Compiler menuliskan proses
penyalinan untuk struct dan class buatanmu dengan menyalin setiap
member.

Fungsi yang melakukannya adalah **copy constructor**,
`Section(const Section&)`, dan untuk object yang sudah ada, **copy
assignment**, `operator=`.

## Memindahkan

Menyalin vector dengan sejuta elemen berarti menyalin sejuta elemen.
Sering kali yang asli tidak diperlukan lagi sesudahnya. Kalau begitu,
cukup serahkan memorinya. Itulah **move**:

```cpp
std::vector<std::string> names = {"Keiko", "Arif", "Sari"};

std::vector<std::string> copy = names;
std::cout << "after copy: " << names.size() << " and " << copy.size() << "\n";

std::vector<std::string> moved = std::move(names);
std::cout << "after move: moved has " << moved.size() << "\n";

names = {"Budi"};
std::cout << "names was filled again: " << names.size() << "\n";
```

    after copy: 3 and 3
    after move: moved has 3
    names was filled again: 1

`std::move(names)` sendiri tidak memindahkan apa pun. Artinya: "kamu
boleh mengambil isinya, aku sudah selesai memakainya". Yang boleh kamu
lakukan dengan `names` sesudahnya: memberinya nilai baru, atau
membiarkannya dihancurkan. Jangan mengandalkan isinya.

Perbedaan waktunya, untuk 50 juta angka di satu komputer:

    copy: 58793.1 microseconds
    move: 0.046 microseconds

## Kapan menulis std::move

- Untuk menyerahkan `unique_ptr` ke pemilik baru.
- Untuk menyimpan parameter yang kamu terima sebagai nilai:
  `name_(std::move(name))` di dalam constructor.
- Untuk memasukkan object besar yang tidak kamu perlukan lagi ke dalam
  sebuah container.

**Jangan** menulisnya di `return result;`. Compiler sudah menghindari
penyalinan di situ, dan `std::move` justru bisa membuatnya lebih lambat.

Nilai sementara dipindahkan secara otomatis. Kalau `make_names()`
mengembalikan vector, `names = make_names();` tidak menyalin apa pun.

## Rule of zero

Kalau class-mu memakai member seperti `std::string`, `std::vector`, dan
`std::unique_ptr`, penyalinan, pemindahan, dan penghancuran semuanya
bekerja tanpa satu baris pun darimu. Jadi jangan tulis **satu pun** dari
fungsi-fungsi itu. Ini disebut **rule of zero** (aturan nol), dan
berlaku untuk hampir semua class.

Kalau kamu memang perlu menulis destructor, pikirkan juga soal
penyalinan. Larang, seperti yang dilakukan `Section`, atau tulis dengan
benar. Dalam kasus itu, penyalinan buatan compiler kemungkinan besar
salah.

::: try-this
Di `exercises/23/01-raii.cpp`, tambahkan `Section inner("details");`
sebagai baris kedua `report`. Tebak urutan baris yang dicetak, lalu
jalankan.
:::

## PR

::: homework
### Soal 1 — Copy atau move?

Baca `exercises/23/homework/01-copy-or-move.cpp`. `Tracker` mencetak
sebuah kata saat disalin atau dipindahkan. Tulis apa yang dicetak oleh
masing-masing dari keenam langkahnya. Setelah itu, jalankan.

### Soal 2 — Penjaga indentasi

Buka `exercises/23/homework/02-guard.cpp`. Tulis class `Indent` yang
menaikkan `depth` saat dibuat dan menurunkannya saat dihancurkan. Pakai
class itu untuk mencetak:

    shopping
      fruit
        apples
      bread

### Soal 3 — Rule of zero

Buka `exercises/23/homework/03-rule-of-zero.cpp`. Class di dalamnya
mengelola memorinya secara manual dan tidak bisa disalin. Tulis ulang
dengan `std::vector`, supaya penyalinan bisa dilakukan dan setiap
salinan berdiri sendiri.

### Tantangan — Undo

Buka `exercises/23/homework/04-undo.cpp`. Tulis class `Editor` dengan
`type(text)`, yang menambahkan teks di akhir, `undo()`, yang membatalkan
perubahan terakhir, dan `text()`. Undo harus bisa dilakukan berapa kali
pun.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](23-raii-and-moving-solutions.html).
