# 40. Build dengan make — Solusi PR

File solusi ada di `exercises/40/homework/solutions/`, satu folder per
soal, masing-masing dengan `Makefile` yang sudah jadi dan salinan file
C-nya. Jalankan setiap perintah di bawah di dalam folder-nya.

## Soal 1 — Tulis sebuah Makefile

**Soal.** Tulis `Makefile` lengkap untuk program dari dua file `.c` dan
satu header, di mana satu file memakai `<math.h>`.

**Cara berpikir.** Mulai dari file-nya. `main.c` dan `geometry.c`
masing-masing menjadi object file, dan kedua object file di-link
menjadi `distance`. Lalu lihat baris `#include`: kedua file `.c`
meng-include `geometry.h`, jadi kedua object file bergantung padanya.
`geometry.c` memanggil `sqrt`, jadi langkah link butuh `-lm`, di
`LDLIBS`, di akhir perintah. Lalu bagian yang dimiliki setiap
`Makefile` di bab: `all` paling dulu, `clean`, dan `.PHONY` untuk
keduanya.

**Solusi yang dikerjakan.** `exercises/40/homework/solutions/01-write-makefile/Makefile`:

```makefile
# Homework 40, problem 1 -- solution.
# geometry.c uses sqrt, so LDLIBS is -lm. It goes at the end of the
# link command, after the object files that need it. Both object files
# include geometry.h, so both depend on it.
# Run make in this folder: cd exercises/40/homework/solutions/01-write-makefile && make

CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -pedantic
LDLIBS = -lm

.PHONY: all clean

all: distance

distance: main.o geometry.o
	$(CC) -o $@ $^ $(LDLIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

main.o: geometry.h
geometry.o: geometry.h

clean:
	rm -f distance *.o
```

```bash
make
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -c -o main.o main.c
    gcc -std=c17 -Wall -Wextra -pedantic -c -o geometry.o geometry.c
    gcc -o distance main.o geometry.o -lm

```bash
make
```

Output:

    make: Nothing to be done for 'all'.

```bash
printf '0 0 3 4\n1 2 7 10\n' | ./distance
```

Output:

    distance 5.00, middle (1.50, 2.00)
    distance 10.00, middle (4.00, 6.00)

Tanpa `-lm` (jalankan `make clean`, lalu `make LDLIBS=`), semuanya
ter-compile, dan langkah link gagal:

```bash
make LDLIBS=
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -c -o main.o main.c
    gcc -std=c17 -Wall -Wextra -pedantic -c -o geometry.o geometry.c
    gcc -o distance main.o geometry.o
    /usr/bin/x86_64-linux-gnu-ld.bfd: geometry.o: in function `point_distance':
    geometry.c:(.text+0x97): undefined reference to `sqrt'
    collect2: error: ld returned 1 exit status
    make: *** [Makefile:16: distance] Error 1

Pesannya datang dari linker (Bab 25), dan menyebut `geometry.o`, object
file yang memanggil `sqrt`.

**Kesalahan umum.**

- `-lm` di `CFLAGS`. Langkah compile tidak me-link, jadi di sana ia
  tidak berbuat apa-apa, dan langkah link tidak memakai `CFLAGS`.
- `-lm` sebelum object file: `$(CC) $(LDLIBS) -o $@ $^`. Linker mencari
  di sebuah library hanya nama yang dibutuhkan file sebelumnya, jadi
  urutannya penting.
- Hanya `geometry.o: geometry.h`. `main.c` memakai `struct point` dari
  header itu, jadi perubahan pada struct-nya harus mem-build ulang
  `main.o` juga.
- Spasi sebagai ganti tab sebelum baris recipe.

## Soal 2 — Perbaiki Makefile-nya

**Soal.** `Makefile` dengan dua bug: satu yang menghentikan `make`, dan
satu yang baru terlihat setelah header berubah.

**Cara berpikir.** Bug pertama dilaporkan dengan nomor baris:

```bash
make
```

Output:

    Makefile:20: *** missing separator.  Stop.

Baris 20 adalah recipe dari pattern rule, dan diawali empat spasi.
Ganti dengan tab. Lalu build-nya berhasil:

```bash
make
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -c -o main.o main.c
    gcc -std=c17 -Wall -Wextra -pedantic -c -o bar.o bar.c
    gcc -o chart main.o bar.o

```bash
./chart
```

Output:

            +--------------------+
    Ani     |#################   | 85
    Budi    |########            | 40
    Citra   |####################| 100
    Dewi    |#############       | 65
            +--------------------+

Setelah `BAR_WIDTH` diubah menjadi 30:

```bash
make
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -c -o bar.o bar.c
    gcc -o chart main.o bar.o

```bash
./chart
```

Output:

            +--------------------+
    Ani     |#########################     | 85
    Budi    |############                  | 40
    Citra   |##############################| 100
    Dewi    |###################           | 65
            +--------------------+

Batangnya selebar 30, penggarisnya masih 20. Baca apa yang dilakukan
`make`: ia meng-compile `bar.c` dan tidak `main.c`. Penggaris dicetak
oleh `print_ruler` di `main.c`, yang juga memakai `BAR_WIDTH`, tapi
`main.o` di-compile saat nilainya masih 20. Kenapa `make` tidak
meng-compile-nya? Karena tidak ada rule yang mengatakan bahwa `main.o`
bergantung pada `bar.h`. Yang ada hanya `bar.o: bar.h`.

**Solusi yang dikerjakan.** Kedua bug diperbaiki, dengan baris yang
hilang ditambahkan:

```makefile
# Homework 40, problem 2 -- solution.
# Bug 1: the recipe of the pattern rule started with four spaces, so
# make stopped with "missing separator". A recipe line starts with a
# tab.
# Bug 2: main.c includes bar.h and uses BAR_WIDTH, but only bar.o was
# listed as depending on bar.h. After a change to bar.h, make compiled
# bar.c again and linked the old main.o, so the rulers kept the old
# width. main.o: bar.h fixes it.
# Run make in this folder: cd exercises/40/homework/solutions/02-fix-makefile && make

CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -pedantic

.PHONY: all clean

all: chart

chart: main.o bar.o
	$(CC) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

main.o: bar.h
bar.o: bar.h

clean:
	rm -f chart *.o
```

Dengan `BAR_WIDTH` diubah dari 20 menjadi 30 setelah sebuah build,
kedua object file di-compile:

```bash
make
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -c -o main.o main.c
    gcc -std=c17 -Wall -Wextra -pedantic -c -o bar.o bar.c
    gcc -o chart main.o bar.o

```bash
./chart
```

Output:

            +------------------------------+
    Ani     |#########################     | 85
    Budi    |############                  | 40
    Citra   |##############################| 100
    Dewi    |###################           | 65
            +------------------------------+

**Kesalahan umum.**

- Memperbaiki build basi dengan `make clean` lalu `make`. Grafiknya
  benar sesudahnya, dan bug-nya tetap ada di `Makefile`, menunggu
  perubahan berikutnya di `bar.h`.
- Hanya memperbaiki baris yang dilaporkan `make`. `Makefile` yang
  berjalan belum tentu `Makefile` yang benar.
- Mencari baris header yang hilang dengan tangan di program yang lebih
  besar. `-MMD -MP` (Tantangan) membuat bug jenis ini tidak mungkin
  terjadi.

## Soal 3 — Tambahkan target test

**Soal.** Tambahkan program test dan target `test` ke `Makefile` yang
hanya mem-build programnya.

**Cara berpikir.** Dibutuhkan dua rule. Satu me-link `test-text`, dari
object file test, modul dan test runner check; pattern rule sudah tahu
cara membuat masing-masing. Yang lain adalah `test`, yang bergantung
pada `test-text` dan menjalankannya. Lalu bagian kecilnya: `test`
adalah pekerjaan, jadi masuk ke `.PHONY`; `clean` menghapus program
yang baru; file `.d` yang baru masuk ke baris `-include`.

**Solusi yang dikerjakan.** `exercises/40/homework/solutions/03-add-test/Makefile`:

```makefile
# Homework 40, problem 3 -- solution.
# test-text gets a link rule like trim, from its own object files. test
# depends on test-text, so make builds it first, and runs it as the
# recipe. When a check fails, test-text exits with status 1, and make
# stops with "Error 1". test is a name, not a file, so it is .PHONY.
# Run make in this folder: cd exercises/40/homework/solutions/03-add-test && make test

CC = gcc
SANITIZE = -g -fsanitize=address
CFLAGS = -std=c17 -Wall -Wextra -pedantic -MMD -MP $(SANITIZE)

.PHONY: all test clean

all: trim

trim: main.o text.o
	$(CC) $(SANITIZE) -o $@ $^

test-text: test_text.o text.o check.o
	$(CC) $(SANITIZE) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

test: test-text
	./test-text

clean:
	rm -f trim test-text *.o *.d

-include main.d text.d test_text.d check.d
```

```bash
make test
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o test_text.o test_text.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o text.o text.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o check.o check.c
    gcc -g -fsanitize=address -o test-text test_text.o text.o check.o
    ./test-text
    All 7 checks passed.

Untuk merusak `text_trim`, hapus loop yang memundurkan `end` melewati
spasi di akhir:

```bash
make test
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o text.o text.c
    gcc -g -fsanitize=address -o test-text test_text.o text.o check.o
    ./test-text
    test_text.c:13: check failed: strcmp(both, "hi") == 0
    test_text.c:33: check failed: strcmp(one_padded, "x") == 0
    test_text.c:37: check failed: strcmp(inside, "a  b") == 0
    3 of 7 checks failed.
    make: *** [Makefile:26: test] Error 1

Hanya `text.c` yang di-compile ulang, dan ketiga pemeriksaan dengan
spasi di akhir gagal. `test-text` mengembalikan `EXIT_FAILURE`, jadi
`make` melaporkan `Error 1` untuk baris 26, baris `./test-text`.

**Kesalahan umum.**

- `test: test_text.c text.c check.c` dengan satu baris `gcc` yang
  meng-compile ketiganya. Itu berjalan, tapi meng-compile semuanya
  setiap kali, dan object file program dan test tidak dipakai bersama.
- Lupa `.PHONY: test`. Itu berjalan sampai muncul file bernama `test`,
  dan sejak itu `make test` tidak melakukan apa-apa.
- Baris recipe `test-text` tanpa `./`. Program yang disebut tanpa
  folder hanya dicari di folder sistem, bukan di folder saat ini, jadi
  `make` melaporkan `make: test-text: No such file or directory` dan
  `Error 127`.

## Soal 4 — Tambahkan clean

**Soal.** Tambahkan `clean`, lalu lihat apa yang terjadi kalau ada file
dengan nama yang sama.

**Cara berpikir.** `clean` menghapus yang dibuat `make`: program dan
object file-nya. Tidak lebih: jangan pernah `*.c`, dan tidak ada yang
di luar folder itu. Dengan `rm -f`, file yang tidak ada bukan error,
jadi `make clean` bisa dijalankan dua kali berturut-turut.

Lalu file bernama `clean`. Tanpa `.PHONY`:

```bash
touch clean
make clean
```

Output:

    make: 'clean' is up to date.

`make` menanyakan setiap target apakah ia usang. Target `clean`
sekarang adalah file yang ada, dan ia tidak punya prerequisite yang
bisa lebih baru, jadi ia up to date, dan recipe-nya tidak dijalankan.
Tidak ada yang dihapus.

**Solusi yang dikerjakan.** `exercises/40/homework/solutions/04-add-clean/Makefile`:

```makefile
# Homework 40, problem 4 -- solution.
# clean has no prerequisites, so as long as no file named clean exists,
# make always runs its recipe. Once one exists, make sees a target that
# is up to date and does nothing: "make: 'clean' is up to date.".
# .PHONY tells make that all and clean are names of jobs, not files, so
# it runs them whatever files exist.
# Run make in this folder: cd exercises/40/homework/solutions/04-add-clean && make

CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -pedantic

.PHONY: all clean

all: stack

stack: main.o stack.o
	$(CC) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

main.o: stack.h
stack.o: stack.h

clean:
	rm -f stack *.o
```

```bash
make clean
```

Output:

    rm -f stack *.o

```bash
touch clean
make
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -c -o main.o main.c
    gcc -std=c17 -Wall -Wextra -pedantic -c -o stack.o stack.c
    gcc -o stack main.o stack.o

```bash
make clean
```

Output:

    rm -f stack *.o

```bash
rm clean
```

Dengan `.PHONY`, `make` menjalankan recipe-nya apa pun file yang ada.
`all` mendapat perlakuan yang sama: file bernama `all` akan membuat
`make` biasa tidak mem-build apa pun.

**Kesalahan umum.**

- `rm *.o stack` tanpa `-f`. Kalau file-nya sudah tidak ada, `rm`
  gagal, dan `make` melaporkan error untuk pekerjaan yang tidak punya
  sisa apa-apa.
- `rm -f *`. Itu menghapus file source juga.
- `.PHONY` untuk `stack` atau `main.o`. Itu file sungguhan; menandainya
  membuat `make` mem-build-nya ulang setiap kali.

## Tantangan — Dependensi otomatis

**Soal.** `Makefile` untuk `main.c` dan tiga modul yang tidak mendaftar
satu header pun dengan tangan.

**Cara berpikir.** Gambar dulu include-nya:

    main.c   includes  rpn.h
    rpn.c    includes  parse.h  rpn.h  stack.h
    stack.c  includes  stack.h
    parse.c  includes  parse.h

`rpn.o` bergantung pada tiga header, `main.o` hanya pada `rpn.h`. Itu
empat baris yang ditulis dengan tangan, dan satu lagi setiap kali
`rpn.c` mulai memakai modul lain. Dengan `-MMD -MP`, `gcc` yang
menulisnya. `Makefile`-nya butuh `-MMD -MP` di `CFLAGS`, `-include`
untuk keempat file `.d`, dan `*.d` di `clean`.

**Solusi yang dikerjakan.** `exercises/40/homework/solutions/05-auto-deps/Makefile`:

```makefile
# Homework 40, problem 5 -- solution.
# -MMD makes gcc write a .d file next to each object file, listing the
# headers it included; -MP adds an empty rule for each header, so that a
# deleted header does not stop make. -include reads the .d files, and
# the - lets the first make run before they exist. No header is listed
# by hand.
# Run make in this folder: cd exercises/40/homework/solutions/05-auto-deps && make

CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -pedantic -MMD -MP

.PHONY: all clean

all: rpn

rpn: main.o rpn.o stack.o parse.o
	$(CC) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f rpn *.o *.d

-include main.d rpn.d stack.d parse.d
```

```bash
make
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -c -o main.o main.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -c -o rpn.o rpn.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -c -o stack.o stack.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -c -o parse.o parse.c
    gcc -o rpn main.o rpn.o stack.o parse.o

```bash
cat rpn.d
```

Output:

    rpn.o: rpn.c parse.h rpn.h stack.h
    parse.h:
    rpn.h:
    stack.h:

```bash
printf '3 4 + 2 *\n10 3 /\n1 0 /\n2 +\n' | ./rpn
```

Output:

    14
    3
    rpn: line 3: cannot evaluate: [1 0 /]
    rpn: line 4: cannot evaluate: [2 +]

`rpn.d` adalah baris yang tadinya ditulis dengan tangan, plus rule
kosong dari `-MP`. Sekarang pemeriksaan dari soal:

```bash
touch stack.h
make -n
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -c -o rpn.o rpn.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -c -o stack.o stack.c
    gcc -o rpn main.o rpn.o stack.o parse.o

dan setelah `make`, perubahan di `rpn.h`:

```bash
touch rpn.h
make -n
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -c -o main.o main.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -c -o rpn.o rpn.c
    gcc -o rpn main.o rpn.o stack.o parse.o

Masing-masing cocok dengan gambarnya: tepat file-file yang
meng-include header yang berubah.

**Kesalahan umum.**

- `include` tanpa `-`. `make` pertama, sebelum ada file `.d`, berhenti
  dengan error.
- Tidak memakai `-MP`. Semuanya berjalan sampai sebuah header dihapus;
  lalu file `.d` yang lama masih menyebutnya, dan `make` berhenti
  dengan `No rule to make target`.
- `*.d` tidak ada di `clean`. File `.d` lama tetap ada, dan bisa
  menyebut header yang sudah tidak ada.
- Tetap menyimpan baris header yang ditulis dengan tangan. Itu tidak
  merugikan, tapi justru itulah yang dihapus soal ini, dan baris itu
  bisa basi.

## Selesai?

Sekarang kamu bisa menulis `Makefile` dengan rule, variabel dan pattern
rule; meng-compile setiap file secara terpisah dan membiarkan `make`
memutuskan apa yang usang; mendaftar dependensi header, dengan tangan
atau dengan `-MMD -MP`; menambahkan `all`, `clean` dan `test` sebagai
target `.PHONY`; menjalankan test dari `make` dan membiarkan test yang
gagal menghentikannya; build dengan atau tanpa AddressSanitizer; dan
melihat sebelum menjalankan dengan `make -n`.
[Proyek akhir, To-do Tool](project-07-todo-cli.html), menyatukan seluruh
Bagian 8: file, argumen, penanganan error, test dan `Makefile`.
