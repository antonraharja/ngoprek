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

## Sanitizer

g++ bisa memasang pemeriksaan ke dalam program. Tambahkan opsi ini:

    -g -fsanitize=address,undefined

- **AddressSanitizer** mengawasi setiap akses ke memori: di luar batas,
  setelah masa hidup berakhir, dan memory leak.
- **UndefinedBehaviorSanitizer** menemukan overflow dan pelanggaran
  aturan lainnya.
- `-g` menambahkan nomor baris ke pesannya.

```
$ g++ -std=c++20 -Wall -Wextra -pedantic -g -fsanitize=address,undefined -o moved exercises/24/01-use-after-free.cpp
$ ./moved 2>&1 | head -5
=================================================================
==4711==ERROR: AddressSanitizer: heap-use-after-free on address 0x759041be0010 at pc 0x5
READ of size 4 at 0x759041be0010 thread T0
    #0 0x5581c0de in main exercises/24/01-use-after-free.cpp:13
    #1 0x5581c0de in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
```

Laporannya panjang. Baca seperti membaca error compiler, dari atas:

1. Jenis error-nya: `heap-use-after-free`, yaitu akses ke memori heap
   yang sudah dikembalikan.
2. `READ of size 4`: program membaca satu `int`.
3. Baris-baris yang dimulai dengan `#0`, `#1`: tempat kejadiannya. Cari
   baris pertama yang menyebut file **milikmu**. Di sini, itu baris yang
   mencetak `first`.

Lebih ke bawah, laporannya juga menyebutkan di mana memorinya dilepaskan:
di dalam `push_back`.

Program dengan sanitizer berjalan lebih lambat. Pakai sanitizer selama
kamu mengembangkan program, dan jangan sertakan di versi yang kamu
berikan ke orang lain.

## Contoh lain

`exercises/24/02-overflow.cpp` mengalikan 1 sampai 13:

    $ g++ -std=c++20 -g -fsanitize=address,undefined -o overflow exercises/24/02-overflow.cpp
    $ ./overflow
    exercises/24/02-overflow.cpp:11:17: runtime error: signed integer overflow: 479001600 * 13 cannot be represented in type 'int'
    1932053504

Tanpa sanitizer, kamu hanya akan melihat baris terakhir, dan mungkin
memercayainya.

`exercises/24/03-out-of-bounds.cpp` menjumlahkan tiga skor, tetapi
loop-nya memakai `<=` dan membaca skor keempat. Apa yang kamu lihat
bergantung pada compiler-nya:

- **g++ 15 dan yang lebih baru** memeriksa `[]` di dalam library kalau
  kamu meng-compile tanpa optimisasi. Program berhenti dengan
  `Assertion '__n < this->size()' failed`. Pesannya menyebut sebuah file
  library, bukan barismu.
- **g++ 13 dan 14** tidak memeriksa, jadi program mencetak sesuatu.
  Dengan sanitizer, program berhenti dengan `heap-buffer-overflow`.

Jangan mengandalkan yang pertama. Program profesional di-compile dengan
optimisasi, dan pemeriksaan itu tidak ada lagi.

## Melihat ke dalam dengan gdb

Sanitizer menemukan aturan yang dilanggar. Sanitizer tidak menemukan
logika yang salah. `exercises/24/04-debug-me.cpp` seharusnya mencetak
suhu tertinggi dari -5, -2, dan -9. Yang dicetak malah 0.

**Debugger** menjalankan program langkah demi langkah dan menampilkan
variabel-variabelnya. Compile dengan `-g`, lalu jalankan gdb:

    Reading symbols from ./debug-me...
    (gdb) break highest
    Breakpoint 1 at 0x1299: file exercises/24/04-debug-me.cpp, line 9.
    (gdb) run
    Starting program: /home/budi/cpp-work/debug-me
    [Thread debugging using libthread_db enabled]
    Using host libthread_db library "/usr/lib/x86_64-linux-gnu/libthread_db.so.1".

    Breakpoint 1, highest (values=std::vector of length 3, capacity 3 = {...})
        at exercises/24/04-debug-me.cpp:9
    9	int highest(const std::vector<int>& values) {
    (gdb) next
    10	    int best = 0;
    (gdb) print best
    $1 = 1431655638
    (gdb) next
    11	    for (int value : values) {
    (gdb) next
    12	        if (value > best) {
    (gdb) print value
    $2 = -5
    (gdb) print best
    $3 = 0
    (gdb) quit
    A debugging session is active.

    	Inferior 1 [process 36195] will be killed.

    Quit anyway? (y or n) y

gdb menampilkan baris yang akan dijalankan **berikutnya**. Pada
`print best` yang pertama, baris `int best = 0;` belum dijalankan, jadi
`best` berisi angka sembarang. Kemudian isinya 0. Nilai pertama, -5,
tidak lebih besar dari 0, begitu juga yang lain. Itulah bug-nya: nilai
awalnya seharusnya elemen pertama, seperti yang dikatakan Bab 11.

| Perintah | Singkatan | Fungsinya |
|---|---|---|
| `break name` | `b` | berhenti saat fungsi itu mulai, atau `break 12` untuk sebuah baris |
| `run` | `r` | memulai program |
| `next` | `n` | menjalankan satu baris |
| `step` | `s` | sama, tetapi masuk ke dalam fungsi |
| `print x` | `p` | menampilkan sebuah nilai |
| `backtrace` | `bt` | fungsi mana memanggil fungsi mana |
| `continue` | `c` | jalan terus sampai perhentian berikutnya |
| `quit` | `q` | keluar |

Kalau sebuah program crash, jalankan di gdb dan ketik `bt`. Kamu langsung
melihat baris tempat crash itu terjadi. VS Code bisa melakukan hal yang
sama dengan tombol-tombolnya sendiri, lewat ekstensi C/C++.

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
```

    5
    assert: exercises/24/05-assert.cpp:11: double average(const std::vector<int>&): Assertion `!values.empty()' failed.
    Aborted (core dumped)

Kalau pernyataannya salah, program berhenti dan menyebutkan file dan
barisnya. Pakai `assert`, dari `<cassert>`, untuk kesalahan programmer.
Untuk kesalahan pengguna, misalnya input yang salah, tampilkan pesan.

## Sebuah metode

1. **Ulangi.** Temukan input yang selalu memunculkan bug-nya.
2. **Perkecil.** Buang semua yang tidak diperlukan.
3. **Lihat, jangan menebak.** Pakai sanitizer, debugger, atau cetak
   nilai-nilainya.
4. **Jelaskan** sebelum kamu mengubah apa pun.
5. **Perbaiki, lalu uji input yang sama sekali lagi.**

::: try-this
Perbaiki `exercises/24/04-debug-me.cpp`, lalu jalankan lagi di gdb untuk
melihat `best` berubah.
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
