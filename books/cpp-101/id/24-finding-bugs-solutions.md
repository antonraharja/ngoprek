# 24. Menemukan bug — Solusi PR

File solusinya ada di `exercises/24/homework/solutions/`.

## Soal 1 — Grid

**Cara memikirkannya.** Program hanya mencetak sebagian grid lalu
berhenti. Apa pun bentuk pesannya, pertanyaannya sama: baris mana di
`main` yang sedang berjalan? gdb menjawabnya dengan `bt`. Di daftar yang
dicetaknya, lewati frame dari library C dan dari `stl_vector.h`, lalu
cari yang pertama menyebut file-mu.

Dengan g++ 13 dan 14, AddressSanitizer menyebut baris yang berisi
`widths[i]`. Dengan g++ 15 dan yang lebih baru, library-nya menghentikan
program lebih dulu, dan pesannya hanya menyebut `stl_vector.h`. Dalam
kasus itu, `bt` di gdb menampilkan daftar fungsi yang sedang berjalan,
dan baris untuk `main` adalah baris yang berisi `widths[i]`. Dengan
g++ 15:

```bash
g++ -std=c++20 -g -fsanitize=address,undefined -o grid exercises/24/homework/01-grid.cpp
gdb -q -batch -ex run -ex bt ./grid 2>&1 | grep '^#'
```

Output:

    #0  __pthread_kill_implementation (threadid=<optimized out>, signo=6, no_tid=0) at ./nptl/pthread_kill.c:44
    #1  __pthread_kill_internal (threadid=<optimized out>, signo=6) at ./nptl/pthread_kill.c:89
    #2  __GI___pthread_kill (threadid=<optimized out>, signo=signo@entry=6) at ./nptl/pthread_kill.c:100
    #3  0x00007ffff6845b7e in __GI_raise (sig=sig@entry=6) at ../sysdeps/posix/raise.c:26
    #4  0x00007ffff68288ec in __GI_abort () at ./stdlib/abort.c:77
    #5  0x00007ffff74ae716 in std::__glibcxx_assert_fail(char const*, int, char const*, char const*) () from /usr/lib/x86_64-linux-gnu/libstdc++.so.6
    #6  0x000055555555fec8 in std::vector<int, std::allocator<int> >::operator[] (this=0x7bfff48f0040, __n=3) at /usr/include/c++/15/bits/stl_vector.h:1263
    #7  0x000055555555d697 in main () at exercises/24/homework/01-grid.cpp:14

`#6` adalah `operator[]` dengan `__n=3`: ada yang meminta posisi 3.
`#7` adalah baris 14 di file PR, `widths[i]`, dan vector-nya punya tiga
elemen, di posisi 0, 1, dan 2.

Loop-nya berjalan dari 1 sampai 3, padahal posisinya 0 sampai 2. Loop itu
melewatkan baris pertama dan membaca baris yang tidak ada.

| `i` | `widths[i]` | Baris yang dicetak |
|---|---|---|
| 1 | 4 | `....` |
| 2 | 4 | `....` |
| 3 | tidak ada | berhenti di sini, atau mencetak sampah |

Mulai dari 0 dengan `<` adalah perbaikan yang benar. Lebih baik lagi,
loop yang tidak memakai posisi sama sekali:

```cpp
std::vector<int> widths = {4, 4, 4};
for (int width : widths) {
    std::cout << std::string(width, '.') << "\n";
}
```

    ....
    ....
    ....

Range-based `for` mengunjungi setiap elemen satu kali, dan tidak ada
angka yang bisa kelebihan satu.

::: note
PR ini sengaja memakai vector berisi `int` untuk lebar-lebarnya. Kalau
loop-nya membaca melewati akhir sebuah `std::string` dengan `[]`,
pembacaan itu bisa terjadi di dalam kode library yang sudah di-compile,
yang tidak di-build dengan `-fsanitize=address`, sehingga
AddressSanitizer bisa melewatkannya. Dengan vector berisi `int`,
pembacaannya terjadi di kode yang di-compile dari file-mu, tempat
sanitizer bisa melihatnya.
:::

**Kesalahan umum.**

- Mengganti `<=` dengan `<` tetapi tetap mulai dari 1. Program lalu
  berjalan mulus dan mencetak dua baris. Tidak ada alat yang protes,
  karena tidak ada lagi yang di luar batas. Hanya output-nya yang
  menunjukkan bug-nya.
- Hanya membaca baris pertama pesannya, yang menyebut `stl_vector.h`,
  lalu mencari bug-nya di sana. Bug-nya tidak pernah ada di library.
  Cari file-mu sendiri di daftar itu.

## Soal 2 — Buang bilangan genap

Program itu mencetak:

    1 3 4 5

**Cara memikirkannya.** Telusuri di kedua angka 4. Saat `i` bernilai 2,
isi vector-nya 1 3 4 4 5. Angka 4 yang pertama dihapus, semua yang ada
setelahnya maju satu tempat, dan angka 4 yang kedua sekarang ada di
posisi 2. Lalu `i` menjadi 3 dan melewatinya.

Penelusuran lengkapnya:

| `i` | Vector sebelumnya | `numbers[i]` | Tindakan |
|---|---|---|---|
| 0 | 1 2 3 4 4 5 | 1 | simpan |
| 1 | 1 2 3 4 4 5 | 2 | hapus |
| 2 | 1 3 4 4 5 | 4 | hapus |
| 3 | 1 3 4 5 | 5 | simpan |
| 4 | 1 3 4 5 | | `i` tidak lebih kecil dari 4, loop berakhir |

Setiap penghapusan melewatkan elemen tepat sesudahnya. Angka 2 diikuti
3, yang ganjil, jadi melewatkannya tidak merugikan. Angka 4 yang pertama
diikuti angka 4 lagi, yang terlewat dan tetap tinggal. Programnya salah
untuk input apa pun yang punya dua bilangan genap berturut-turut. Tidak
ada sanitizer yang protes, karena setiap akses ada di dalam vector.

Kamu bisa menaikkan `i` hanya kalau tidak ada yang dihapus:

```cpp
std::size_t i = 0;
while (i < numbers.size()) {
    if (numbers[i] % 2 == 0) {
        numbers.erase(numbers.begin() + static_cast<std::ptrdiff_t>(i));
    } else {
        ++i;  // only move on when nothing was erased
    }
}
```

    1 3 5

Library sudah bisa melakukannya untukmu:

```cpp
std::erase_if(numbers, [](int number) { return number % 2 == 0; });
```

    1 3 5

`std::erase_if`, yang baru ada di C++20, membuang setiap elemen yang
membuat lambda-nya mengembalikan `true`. Cara ini juga lebih cepat.
Setiap `erase` di loop memindahkan semua elemen sesudahnya satu tempat,
jadi vector panjang dengan banyak bilangan genap memindahkan elemen yang
sama berulang-ulang. `std::erase_if` memindahkan setiap elemen yang
disimpan hanya satu kali.

**Kesalahan umum.**

- Berjalan mundur dengan
  `for (std::size_t i = numbers.size() - 1; i >= 0; --i)`. Berjalan
  mundur itu ide yang bagus, karena penghapusan hanya menggeser elemen
  yang sudah diperiksa. Tetapi `std::size_t` tidak bisa negatif, jadi
  `i >= 0` selalu benar, dan `-Wextra` mengatakannya: `comparison of
  unsigned expression in ‘>= 0’ is always true`. Setelah 0, `--i`
  berputar menjadi angka yang sangat besar, dan `numbers[i]` membaca
  jauh di luar vector.
- Range-based `for` yang menghapus. Penghapusan membuat iterator yang
  dipakai loop menjadi tidak valid, dan itu undefined behaviour.

## Soal 3 — Leak

Akhir laporannya menyebutkan berapa banyak yang hilang. `tail -1` adalah
kebalikan `head -1`: hanya baris terakhir yang ditampilkan.

```bash
g++ -std=c++20 -g -fsanitize=address,undefined -o leak exercises/24/homework/03-leak.cpp
./leak 2>&1 | tail -1
```

Output:

    SUMMARY: AddressSanitizer: 189 byte(s) leaked in 6 allocation(s).

Lebih ke atas, laporannya menyebutkan dari mana memori yang hilang itu
berasal:

```bash
./leak 2>&1 | grep -E "leak of|in main"
```

Output:

    Direct leak of 96 byte(s) in 3 object(s) allocated from:
        #2 0x5581c0de in main exercises/24/homework/03-leak.cpp:17
    Indirect leak of 93 byte(s) in 3 object(s) allocated from:
        #12 0x5581c0de in main exercises/24/homework/03-leak.cpp:17

Leak ditemukan saat program berakhir. Pada saat itu LeakSanitizer
mencari memori heap yang masih terpakai dan tidak lagi dituju oleh
pointer mana pun. Leak **direct** (langsung) adalah ketiga object
`std::string` yang dibuat dengan `new`, masing-masing 32 byte. Leak
**indirect** (tidak langsung) adalah memori yang hanya ditunjuk oleh
object yang bocor: karakter-karakter setiap string, yang terlalu panjang
untuk muat di dalam object string itu sendiri. Kedua daftar menunjuk ke
baris 17, pemanggilan `make_name` di `main`. Perbaiki leak yang direct,
dan yang indirect ikut hilang.

**Cara memikirkannya.** `make_name` membuat sebuah string dengan `new`
dan tidak ada yang pernah menghapusnya. Siapa yang seharusnya
memilikinya? Jawaban paling sederhana adalah pemanggilnya, sebagai nilai
biasa:

```cpp
std::string make_name(int number) {
    return "a fairly long name, number " + std::to_string(number);
}

int main() {
    std::size_t total = 0;
    for (int i = 0; i < 3; ++i) {
        total += make_name(i).size();
    }
    std::cout << total << "\n";
```

    84

Mengembalikan `std::string` sebagai nilai tidak menyalinnya. Hasilnya
adalah nilai sementara, dan `.size()` membacanya sebelum nilai itu
berakhir di titik koma.

**Kesalahan umum.**

- Mengembalikan `std::unique_ptr<std::string>`. Itu benar, tetapi string
  sudah mengelola memorinya sendiri.
- Tetap memakai `new` dan menambahkan `delete` setelah loop. Loop-nya
  tidak menyimpan pointer-pointer itu, jadi pada saat itu tidak ada lagi
  yang bisa di-delete.

## Tantangan — Binary search

**Cara memikirkannya.** Lihat rentangnya di gdb, atau cetak `low` dan
`high` di setiap putaran. Saat mencari 4, rentangnya menjadi `low` = 0,
`high` = 2, lalu `low` = 1, `high` = 2. Tengahnya adalah 1, `sorted[1]`
bernilai 3, terlalu kecil, jadi `low = middle`, yaitu 1 lagi. Tidak ada
lagi yang berubah.

| Putaran | `low` | `high` | `middle` | `sorted[middle]` | Lalu |
|---|---|---|---|---|---|
| 1 | 0 | 4 | 2 | 5 | terlalu besar, `high = 2` |
| 2 | 0 | 2 | 1 | 3 | terlalu kecil, `low = 1` |
| 3 | 1 | 2 | 1 | 3 | terlalu kecil, `low = 1`, sama seperti sebelumnya |

Mulai putaran 3, setiap putaran sama saja. Loop-nya tidak pernah
berakhir.

- **Kemajuan.** Posisi tengah sudah diperiksa, jadi jangan ikutkan lagi:
  `low = middle + 1` dan `high = middle - 1`.
- **Elemen terakhir.** Dengan `low < high`, rentang yang isinya satu
  elemen tidak pernah diperiksa. Pakai `low <= high`.

### Setengah perbaikan

Dengan perubahan pertama saja, program tidak macet lagi, tetapi satu
pencarian masih salah:

```cpp
while (low < high) {  // still the old condition
    int middle = (low + high) / 2;
    if (sorted[middle] == wanted) {
        return middle;
    }
    if (sorted[middle] < wanted) {
        low = middle + 1;
    } else {
        high = middle - 1;
    }
}
```

    5: 2
    1: 0
    4: -1
    9: -1

`9: -1` salah. Saat mencari 9, rentangnya menyusut menjadi `low` = 4 dan
`high` = 4: satu elemen, yaitu 9 itu sendiri. `low < high` bernilai
false, jadi loop berakhir sebelum sempat melihatnya. Inilah sebabnya
soalnya mengatakan bahwa kesalahannya lebih dari satu. Setelah setiap
perubahan, uji elemen pertama, elemen terakhir, dan nilai yang tidak
ada.

Perbaikan lengkapnya:

```cpp
int position_of(const std::vector<int>& sorted, int wanted) {
    int low = 0;
    int high = static_cast<int>(sorted.size()) - 1;
    while (low <= high) {
        int middle = low + (high - low) / 2;
        if (sorted[middle] == wanted) {
            return middle;
        }
        if (sorted[middle] < wanted) {
            low = middle + 1;
        } else {
            high = middle - 1;
        }
    }
    return -1;
}

int main() {
    std::vector<int> numbers = {1, 3, 5, 7, 9};
    for (int wanted : {5, 1, 4, 9}) {
        std::cout << wanted << ": " << position_of(numbers, wanted) << "\n";
    }
```

    5: 2
    1: 0
    4: -1
    9: 4

`low + (high - low) / 2` menghasilkan posisi tengah yang sama, tetapi
tidak bisa overflow untuk posisi yang sangat besar.

Dengan kedua perbaikan, setiap putaran membuat rentangnya paling sedikit
satu lebih kecil, jadi loop-nya pasti berakhir. Loop berakhir saat `low`
melewati `high`, artinya rentangnya kosong dan angkanya tidak ada. Setiap
putaran juga membagi dua rentangnya, jadi vector terurut berisi sejuta
angka butuh sekitar 20 putaran.

**Kesalahan umum.**

- Hanya menguji nilai yang ditemukan di tengah. Bug-nya ada di
  tepi-tepinya: elemen pertama, elemen terakhir, dan nilai yang tidak
  ada.
- Mengatasi macetnya dengan membatasi jumlah putaran. Itu menyembunyikan
  bug-nya.

Library punya `std::ranges::binary_search` dan
`std::ranges::lower_bound`.
