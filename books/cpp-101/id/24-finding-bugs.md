# 24. Menemukan bug

Undefined behaviour berbahaya karena tidak ada yang tampak salah. Bab ini
memperkenalkan alat-alat yang membuat bug seperti itu terlihat.

## Bug yang bersembunyi

`exercises/24/01-use-after-free.cpp` menyimpan reference ke sebuah
elemen sementara vector-nya bertambah, yaitu masalah dari Bab 21:

```cpp
std::vector<int> numbers = {1, 2, 3};
int& first = numbers[0];
numbers.push_back(4);
std::cout << first << "\n";
```

Kode ini di-compile tanpa warning. Program bisa saja mencetak 1, jawaban
yang benar, atau angka lain. Itu bergantung pada isi bagian memori yang
lama pada saat itu. Program ini bisa berjalan baik selama
berminggu-minggu, lalu gagal pada hari demonstrasi.

### Mengapa C++ tidak memeriksa

Bahasa lain memeriksa setiap akses ke sebuah list dan berhenti dengan
pesan yang jelas. C++ tidak, dan itu disengaja. Pemeriksaan memakan
satu perbandingan di setiap akses, dan C++ dipakai di tempat hal itu
penting: game, browser, sistem operasi. Jadi bahasa ini berkata: kalau
program membaca di luar vector, memakai dangling pointer, atau
membiarkan `int` mengalami overflow, hasilnya **tidak terdefinisi**
(*undefined*). Compiler boleh menganggap hal itu tidak pernah terjadi,
dan ia menghasilkan kode yang cepat untuk program yang benar dan
melakukan apa saja untuk program yang salah.

"Apa saja" termasuk jawaban yang benar. Itulah kasus terburuk, karena
bug-nya tetap tersembunyi. Bug itu mungkin baru muncul dengan input
lain, di komputer lain, atau setelah ada perubahan di bagian lain
program.

| Jenis bug | Compiler memberi warning? | Terlihat saat dijalankan? |
|---|---|---|
| error sintaks atau tipe | selalu, compiler berhenti | |
| sebagian dangling pointer, sebagian nilai yang tidak dipakai | dengan `-Wall -Wextra` | |
| membaca melewati akhir, pemakaian setelah dilepaskan | jarang | kadang-kadang, karena untung |
| overflow sebuah `int` | jarang | angka yang salah, mungkin |
| logika yang salah | tidak | output yang salah |

Alat-alat di bab ini mengisi tempat-tempat kosong di tabel itu.

## Biarkan compiler membantu lebih dulu

Alat yang paling murah adalah yang sudah kamu pakai: `-Wall -Wextra`.
g++ mengenali beberapa pola undefined behaviour dan memberi warning
tentangnya. Dangling pointer dari Bab 21, ditulis lengkap:

```cpp
int* pointer = nullptr;
{
    int number = 5;
    pointer = &number;
}
std::cout << *pointer << "\n";  // number is gone
```

    exercises/24/06-dangling-scope.cpp: In function ‘int main()’:
    exercises/24/06-dangling-scope.cpp:15:30: warning: using dangling pointer ‘pointer’ to ‘number’ [-Wdangling-pointer=]
       15 |     std::cout << *pointer << "\n";  // number is gone
          |                              ^~~~
    exercises/24/06-dangling-scope.cpp:12:13: note: ‘number’ declared here
       12 |         int number = 5;
          |             ^~~~~~

`-Wdangling-pointer` termasuk dalam `-Wall`. Ia hanya melihat kasus
sederhana, ketika semuanya terjadi di dalam satu fungsi. Kalau
pointer-nya lewat fungsi lain, atau object-nya hidup di dalam vector,
seperti di `exercises/24/01-use-after-free.cpp`, compiler diam saja.
Warning adalah hadiah. Perbaiki semuanya sebelum kamu mencari hal lain.

## Sanitizer

g++ bisa memasang pemeriksaan ke dalam program. Tambahkan opsi ini:

    -g -fsanitize=address,undefined

- **AddressSanitizer** mengawasi setiap akses ke memori: di luar batas,
  setelah masa hidup berakhir, dan memory leak.
- **UndefinedBehaviorSanitizer** menemukan overflow dan pelanggaran
  aturan lainnya.
- `-g` menambahkan nomor baris ke pesannya.

Sanitizer menulis laporannya ke **standard error**, output kedua di
samping output biasa yang ditulis oleh `std::cout`. Keduanya muncul di
terminal, tetapi `|` hanya meneruskan output biasa. `2>&1` mengirim
standard error (output nomor 2) ke output biasa (nomor 1), supaya
`head -5` bisa memotong laporannya menjadi lima baris pertama:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -g -fsanitize=address,undefined -o use-after-free exercises/24/01-use-after-free.cpp
./use-after-free 2>&1 | head -5
```

Output:

    =================================================================
    ==4711==ERROR: AddressSanitizer: heap-use-after-free on address 0x779e541e0010 at pc 0x5f2922c847d0 bp 0x7fffd7b908c0 sp 0x7fffd7b908b0
    READ of size 4 at 0x779e541e0010 thread T0
        #0 0x5f2922c847cf in main exercises/24/01-use-after-free.cpp:13
        #1 0x7b7e54e2a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59

Laporannya panjang. Baca seperti membaca error compiler, dari atas:

1. Jenis error-nya: `heap-use-after-free`, yaitu akses ke memori heap
   yang sudah dikembalikan.
2. `READ of size 4`: program membaca satu `int`.
3. Baris-baris yang dimulai dengan `#0`, `#1`: tempat kejadiannya. Cari
   baris pertama yang menyebut file **milikmu**. Di sini, itu baris yang
   mencetak `first`.

Lebih ke bawah, laporannya juga menyebutkan di mana memorinya dilepaskan:
di dalam `push_back`. Laporan itu punya tiga daftar fungsi, dan setiap
daftar punya satu baris di file-mu. `grep` hanya mencetak baris yang
cocok dengan sebuah pola. Dengan `-E`, `|` di dalam pola berarti "atau",
dan `^` berarti "di awal baris". Jadi pola ini menyisakan baris yang
diawali `freed` atau `previously`, dan baris yang memuat `in main `:

```bash
./use-after-free 2>&1 | grep -E "^freed|^previously|in main "
```

Output:

        #0 0x5ccd3120e7cf in main exercises/24/01-use-after-free.cpp:13
    freed by thread T0 here:
        #9 0x5ccd3120e67d in main exercises/24/01-use-after-free.cpp:12
    previously allocated by thread T0 here:
        #7 0x5ccd3120e5ac in main exercises/24/01-use-after-free.cpp:10

Itulah seluruh cerita bug-nya dalam tiga baris. Baris 10 membuat vector
dan memorinya. Baris 12, `push_back`, mengembalikan memori itu saat
memindahkan elemen-elemennya. Baris 13 membaca dari memori itu
sesudahnya. Angka seperti `#9` menghitung fungsi-fungsi library di
antaranya, yang bisa kamu lewati.

### Cara kerjanya

AddressSanitizer menyimpan peta memori kedua yang lebih kecil, yaitu
memori **shadow** (bayangan), dengan satu entri untuk setiap 8 byte.
Setiap entri menyatakan apakah byte-byte itu boleh dipakai saat ini.
`-fsanitize=address` membuat compiler menambahkan pemeriksaan ke shadow
sebelum setiap baca dan tulis. Memori yang sudah dilepaskan ditandai
terlarang dan tidak dipakai lagi untuk sementara waktu, jadi akses yang
terlambat jatuh di tempat terlarang dan dilaporkan. Di sekitar setiap
object, ia menyisakan celah kecil yang terlarang, jadi pembacaan satu
langkah melewati akhir juga tertangkap.

Pencatatan itu ada biayanya. Program dengan sanitizer berjalan lebih
lambat, sering kali sekitar dua kali lebih lambat, dan memakai memori
lebih banyak. Pakai sanitizer selama kamu mengembangkan program, dan
jangan sertakan di versi yang kamu berikan ke orang lain.

Sanitizer juga menangkap dangling pointer dari bagian sebelumnya, saat
program berjalan, tanpa bergantung pada warning:

```bash
g++ -std=c++20 -g -fsanitize=address,undefined -o dangling-scope exercises/24/06-dangling-scope.cpp
./dangling-scope 2>&1 | grep -E "ERROR|'number'"
```

Output:

    ==4711==ERROR: AddressSanitizer: stack-use-after-scope on address 0x75c99cef0020 at pc 0x5b42fc6484ec bp 0x7fff9f93cc40 sp 0x7fff9f93cc30
        [32, 36) 'number' (line 12) <== Memory access at offset 32 is inside this variable

`stack-use-after-scope` adalah versi stack dari masalah ini: variabel
lokal yang bloknya sudah berakhir. Baris kedua menyebutkan variabelnya
dan baris tempat variabel itu didefinisikan.

## Contoh lain

`exercises/24/02-overflow.cpp` mengalikan 1 sampai 13:

```bash
g++ -std=c++20 -g -fsanitize=address,undefined -o overflow exercises/24/02-overflow.cpp
./overflow
```

Output:

    exercises/24/02-overflow.cpp:11:17: runtime error: signed integer overflow: 479001600 * 13 cannot be represented in type 'int'
    1932053504

Tanpa sanitizer, kamu hanya akan melihat baris terakhir, dan mungkin
memercayainya.

13! adalah 6.227.020.800. Sebuah `int` paling banyak menampung
2.147.483.647, jadi hasilnya tidak muat. Mesin hanya menyimpan 32 bit
terendah dari hasil kalinya, yang kebetulan menjadi 1932053504. Untuk
tipe bertanda seperti `int`, overflow adalah undefined behaviour.
Perbaikannya adalah tipe yang lebih besar: `long long` menampung sampai
sekitar 9,2 × 10^18, cukup untuk 20!.

`exercises/24/03-out-of-bounds.cpp` menjumlahkan tiga skor, 10, 20,
dan 30, tetapi loop-nya memakai `<=` dan membaca skor keempat. Apa
yang kamu lihat bergantung pada compiler-nya:

- **g++ 15 dan yang lebih baru** memeriksa `[]` di dalam library kalau
  kamu meng-compile tanpa optimisasi. Program berhenti dengan
  `Assertion '__n < this->size()' failed`. Pesannya menyebut sebuah file
  library, bukan barismu. Ini juga terjadi dengan sanitizer: pemeriksaan
  library menghentikan program sebelum AddressSanitizer melihat
  pembacaan itu.
- **g++ 13 dan 14** tidak memeriksa, jadi program mencetak sesuatu.
  Dengan sanitizer, program berhenti dengan `heap-buffer-overflow`.

Jangan mengandalkan yang pertama. Program profesional di-compile dengan
optimisasi, dan pemeriksaan itu tidak ada lagi. Dengan `-O2`, tingkat
optimisasi yang dipakai untuk rilis, program mencetak sebuah jumlah:

```bash
g++ -std=c++20 -O2 -o fast exercises/24/03-out-of-bounds.cpp
./fast
```

Output:

    60

Output-nya terlihat benar, padahal programnya tetap salah. Program itu
membaca memori setelah skor ketiga, yang bukan bagian dari vector, dan
menjumlahkan apa pun yang ditemukannya di sana. Program lain, compiler
lain, atau program yang sama saat dijalankan lagi bisa menemukan sesuatu
yang berbeda.

Kamu bisa menyalakan sendiri pemeriksaan library itu, di setiap versi
g++ yang dipakai buku ini dan di setiap tingkat optimisasi, dengan
`-D_GLIBCXX_ASSERTIONS`. Itulah pemeriksaan yang dinyalakan sendiri oleh
g++ 15 untuk build tanpa optimisasi.

Ada juga cara yang memeriksa di setiap build, di setiap compiler: `at`
sebagai ganti `[]`.

```cpp
for (std::size_t i = 0; i <= scores.size(); ++i) {
    sum += scores.at(i);
}
```

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o at exercises/24/07-at.cpp
./at
```

Output:

    terminate called after throwing an instance of 'std::out_of_range'
      what():  vector::_M_range_check: __n (which is 3) >= this->size() (which is 3)
    Aborted (core dumped)

`at` melempar exception, yang dijelaskan di Bab 27. Di sini tidak ada
yang menangkapnya, jadi program berhenti. Pesannya lebih jelas daripada
crash: posisi 3 yang diminta, dan ukurannya 3. Pakai `at` di tempat
posisi yang salah mungkin terjadi dan biaya pemeriksaan tidak penting,
dan `[]` di loop yang tidak mungkin salah, seperti range-based `for`.

## Melihat ke dalam dengan gdb

Sanitizer menemukan aturan yang dilanggar. Sanitizer tidak menemukan
logika yang salah. `exercises/24/04-debug-me.cpp` seharusnya mencetak
suhu tertinggi dari -5, -2, dan -9. Yang dicetak malah 0.

**Debugger** menjalankan program langkah demi langkah dan menampilkan
variabel-variabelnya. Compile dengan `-g`, lalu jalankan gdb. `-q` menghilangkan teks pembuka gdb:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -g -o debug-me exercises/24/04-debug-me.cpp
gdb -q ./debug-me
```

Output:

    Reading symbols from ./debug-me...

Input:

```text
break highest
```

Output:

    Breakpoint 1 at 0x1299: file exercises/24/04-debug-me.cpp, line 9.

Input:

```text
run
n
```

Output:

    Starting program: /home/budi/Workspace/cpp/debug-me

    This GDB supports auto-downloading debuginfo from the following URLs:
      <https://debuginfod.ubuntu.com>
    Enable debuginfod for this session? (y or [n]) n
    Debuginfod has been disabled.
    To make this setting permanent, add 'set debuginfod enabled off' to .gdbinit.
    [Thread debugging using libthread_db enabled]
    Using host libthread_db library "/usr/lib/x86_64-linux-gnu/libthread_db.so.1".

    Breakpoint 1, highest (values=std::vector of length 3, capacity 3 = {...})
        at exercises/24/04-debug-me.cpp:9
    9	int highest(const std::vector<int>& values) {

Input:

```text
next
```

Output:

    10	    int best = 0;

Input:

```text
print best
```

Output:

    $1 = 1431655638

Input:

```text
next
```

Output:

    11	    for (int value : values) {

Input:

```text
next
```

Output:

    12	        if (value > best) {

Input:

```text
print value
```

Output:

    $2 = -5

Input:

```text
print best
```

Output:

    $3 = 0

Input:

```text
quit
y
```

Output:

    A debugging session is active.

    	Inferior 1 [process 108816] will be killed.

    Quit anyway? (y or n) y

gdb menampilkan baris yang akan dijalankan **berikutnya**. Pada
`print best` yang pertama, baris `int best = 0;` belum dijalankan, jadi
`best` berisi angka sembarang. Kemudian isinya 0. Nilai pertama, -5,
tidak lebih besar dari 0, begitu juga yang lain. Itulah bug-nya: nilai
awalnya seharusnya elemen pertama, seperti yang dikatakan Bab 11.

gdb mengajukan dua pertanyaan di sesi ini, dan blok `Input:` berisi
jawabannya. Setelah `run`, gdb di Ubuntu menawarkan untuk mengunduh
informasi debugging bagi library sistem dari internet. Kamu tidak
membutuhkannya: jawab `n`, atau tekan Enter, yang memilih jawaban di
dalam kurung siku. Setelah `quit`, gdb bertanya apakah program yang
masih berjalan boleh dihentikan: jawab `y`. Supaya pertanyaan
debuginfod tidak muncul lagi, tambahkan baris yang disebutkan gdb ke
file `.gdbinit` di folder home-mu:

```bash
echo 'set debuginfod enabled off' >> ~/.gdbinit
```

| Perintah | Singkatan | Fungsinya |
|---|---|---|
| `break name` | `b` | berhenti saat fungsi itu mulai, atau `break 12` untuk sebuah baris |
| `run` | `r` | memulai program |
| `next` | `n` | menjalankan satu baris |
| `step` | `s` | sama, tetapi masuk ke dalam fungsi |
| `print x` | `p` | menampilkan sebuah nilai |
| `backtrace` | `bt` | fungsi mana memanggil fungsi mana |
| `continue` | `c` | jalan terus sampai perhentian berikutnya |
| `finish` | `fin` | jalan sampai akhir fungsi saat ini, lalu tampilkan nilai yang dikembalikannya |
| `quit` | `q` | keluar |

Menekan Enter di baris kosong mengulang perintah terakhir, sehingga kamu
tidak perlu mengetik `next` berulang-ulang. `-g`-lah yang membuat semua
ini bekerja: opsi itu menyimpan nama-nama variabel dan nomor baris di
dalam program. Program yang di-compile tanpa `-g` tetap bisa dijalankan
di gdb, tetapi kamu hanya melihat alamat.

### Saat program crash

Kalau sebuah program crash, jalankan di gdb dan ketik `bt`. Kamu langsung
melihat baris tempat crash itu terjadi. `exercises/24/08-crash.cpp`
mencetak skor dua pemain, dan pemain kedua tidak ada di daftar:

```cpp
void print_score(const Player* player) {
    std::cout << player->score << " points for " << player->name << std::endl;
}

int main() {
    std::vector<Player> players = {{"Keiko", 70}, {"Arif", 95}};
    print_score(find_player(players, "Arif"));
    print_score(find_player(players, "Sari"));
```

Compile dengan `-g` dan jalankan di gdb. Sesi ini menganggap kamu
sudah menambahkan baris `.gdbinit` tadi. Tanpa baris itu, gdb bertanya
lagi soal debuginfod setelah `run`; jawab `n`.

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -g -o crash exercises/24/08-crash.cpp
gdb -q ./crash
```

Output:

    Reading symbols from ./crash...

Input:

```text
run
```

Output:

    Starting program: /home/budi/Workspace/cpp/crash
    [Thread debugging using libthread_db enabled]
    Using host libthread_db library "/usr/lib/x86_64-linux-gnu/libthread_db.so.1".
    95 points for Arif

    Program received signal SIGSEGV, Segmentation fault.
    0x0000555555556402 in print_score (player=0x0) at exercises/24/08-crash.cpp:25
    25	    std::cout << player->score << " points for " << player->name << std::endl;

Input:

```text
bt
```

Output:

    #0  0x0000555555556402 in print_score (player=0x0)
        at exercises/24/08-crash.cpp:25
    #1  0x0000555555556679 in main () at exercises/24/08-crash.cpp:31

Input:

```text
quit
y
```

Output:

    A debugging session is active.

    	Inferior 1 [process 108875] will be killed.

    Quit anyway? (y or n) y

`run` memulai programnya. Program mencetak baris pertama, lalu gdb
menghentikannya di `SIGSEGV`, sinyal yang dikirim sistem untuk akses
memori yang salah. gdb menampilkan baris dan fungsinya, beserta
parameternya: `player=0x0` adalah `nullptr`. `bt` lalu menampilkan
daftar pemanggilan yang mengarah ke sana, mulai dari yang paling dalam.
`#1` mengatakan bahwa `main` memanggil `print_score` di baris 31, yaitu
pemanggilan untuk Sari. Bug-nya ada di `main`, yang tidak memeriksa
hasil `find_player`.

VS Code bisa melakukan hal yang sama dengan tombol-tombolnya sendiri,
lewat ekstensi C/C++. Ekstensi itu menjalankan gdb di belakang layar dan
menampilkan variabel-variabelnya di sebuah panel.

## Mencetak nilai

Metode yang paling tua masih bekerja. Cetak nilai-nilai yang ingin kamu
lihat, dan bandingkan dengan yang kamu harapkan. Tulis baris-baris
seperti itu ke `std::cerr`, aliran error. Aliran itu tidak di-buffer,
jadi sebuah baris tetap muncul walaupun program crash tepat sesudahnya,
dan kamu bisa memisahkannya dari output biasa:

```cpp
int highest(const std::vector<int>& values) {
    int best = 0;
    for (int value : values) {
        std::cerr << "value " << value << ", best " << best << "\n";
        if (value > best) {
            best = value;
        }
    }
    return best;
}
```

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o print-debug exercises/24/09-print-debug.cpp
./print-debug
```

Output:

    value -5, best 0
    value -2, best 0
    value -9, best 0
    0

```bash
./print-debug 2>/dev/null
```

Output:

    0

Tiga baris debug itu langsung menunjukkan bahwa `best` tidak pernah
berubah. Dengan `2>/dev/null`, shell membuang aliran error dan hanya
output biasa yang tersisa. Hapus baris-baris debug itu setelah bug-nya
diperbaiki.

| Metode | Cocok untuk | Titik lemah |
|---|---|---|
| warning, `-Wall -Wextra` | pola sederhana, sebelum dijalankan | hanya melihat satu fungsi setiap kali |
| sanitizer | kesalahan memori, overflow, leak | hanya di jalur yang dijalankan |
| `at`, `-D_GLIBCXX_ASSERTIONS` | posisi di luar container | hanya container library |
| gdb | crash, mengikuti logika langkah demi langkah | perlu `-g`, butuh latihan |
| mencetak ke `std::cerr` | melihat sekilas beberapa nilai | harus dihapus sesudahnya |
| `assert` | menyatakan apa yang harus benar | dibuang di build rilis |

## assert

**Assertion** menyatakan apa yang harus benar di titik ini:

```cpp
double average(const std::vector<int>& values) {
    assert(!values.empty());
    double sum = 0;
    for (int value : values) {
        sum += value;
    }
    return sum / static_cast<double>(values.size());
}

int main() {
    std::cout << average({4, 6}) << "\n";
    std::cout << average({}) << "\n";
```

    5
    assert: exercises/24/05-assert.cpp:11: double average(const std::vector<int>&): Assertion `!values.empty()' failed.
    Aborted (core dumped)

Kalau pernyataannya salah, program berhenti dan menyebutkan file dan
barisnya. Pakai `assert`, dari `<cassert>`, untuk kesalahan programmer.
Untuk kesalahan pengguna, misalnya input yang salah, tampilkan pesan.

Assertion juga merupakan dokumentasi. `assert(!values.empty())` memberi
tahu pembaca berikutnya bahwa `average` tidak boleh dipanggil dengan
vector kosong. Itu tugas siapa pun yang memanggilnya.

Build rilis biasanya mendefinisikan `NDEBUG`, dan dengan begitu setiap
`assert` dibuang dari program:

```bash
g++ -std=c++20 -DNDEBUG -o assert-off exercises/24/05-assert.cpp
./assert-off
```

Output:

    5
    -nan

Tanpa pemeriksaan itu, rata-rata dari vector kosong adalah 0.0 / 0.0,
yaitu "bukan angka", yang dicetak sebagai `-nan`. Jadi jangan pernah
menaruh pekerjaan yang harus terjadi di dalam `assert`.
`assert(load(file))` tidak memuat apa pun di build rilis.

## Sebuah metode

1. **Ulangi.** Temukan input yang selalu memunculkan bug-nya. Bug yang
   bisa kamu munculkan kapan saja sudah setengah terpecahkan.
2. **Perkecil.** Buang semua yang tidak diperlukan. Setiap bagian yang
   kamu buang tanpa mengubah bug-nya berarti satu tempat lebih sedikit
   untuk dicari.
3. **Lihat, jangan menebak.** Pakai sanitizer, debugger, atau cetak
   nilai-nilainya. Mengubah kode secara acak sampai berhasil biasanya
   menyembunyikan bug-nya, bukan memperbaikinya.
4. **Jelaskan** sebelum kamu mengubah apa pun. Kalau kamu tidak bisa
   mengatakan mengapa program melakukan apa yang dilakukannya, kamu
   belum tahu apakah perubahanmu memperbaikinya.
5. **Perbaiki, lalu uji input yang sama sekali lagi.** Lalu uji
   input-input yang sebelumnya berhasil, untuk melihat bahwa
   perbaikannya tidak merusak apa pun.

::: try-this
Perbaiki `exercises/24/04-debug-me.cpp`, lalu jalankan lagi di gdb untuk
melihat `best` berubah.
:::

::: try-this
Compile `exercises/24/02-overflow.cpp` dengan `long long product` dan
sanitizer. Lalu ubah loop-nya supaya sampai 21 dan jalankan lagi.
Sampai sejauh mana `long long` bisa menampung?
:::

## PR

::: homework
### Soal 1 — Grid

`exercises/24/homework/01-grid.cpp` seharusnya mencetak tiga baris
titik. Compile dengan sanitizer, temukan barisnya, dan perbaiki. Kalau
pesannya tidak menyebut file-mu, jalankan programnya di gdb dan ketik
`bt`.

### Soal 2 — Buang bilangan genap

`exercises/24/homework/02-remove-even.cpp` seharusnya mencetak `1 3 5`.
Tidak ada sanitizer yang protes. Telusuri dengan tangan, atau pakai gdb,
lalu perbaiki.

### Soal 3 — Leak

`exercises/24/homework/03-leak.cpp` mencetak angka yang benar, tetapi
tetap punya bug. Biarkan AddressSanitizer menunjukkannya, lalu perbaiki
tanpa menulis `delete`.

### Tantangan — Binary search

`exercises/24/homework/04-binary-search.cpp` mencari sebuah angka di
dalam vector yang sudah terurut dengan membagi dua rentangnya. Program
itu menemukan 5 dan 1, lalu macet di 4. Hentikan dengan Ctrl + C. Cari
tahu sebabnya dan perbaiki. Kesalahannya lebih dari satu.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](24-finding-bugs-solutions.html).
