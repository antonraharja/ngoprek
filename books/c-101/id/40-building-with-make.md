# 40. Build dengan make

Program test di Bab 39 di-compile dengan perintah ini:

    gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o test-parse exercises/39/03-test-parse/test_parse.c exercises/39/03-test-parse/parse.c exercises/39/03-test-parse/check.c

dan program yang di-test-nya dengan perintah lain, lalu `run-tests.sh`
setelah itu. Mengetik baris-baris itu, atau mencarinya lagi di history
shell, mulai menjemukan setelah kali ketiga, dan satu huruf yang salah
mem-build hal yang salah. Perintah itu juga meng-compile setiap file
`.c` setiap kali, walaupun hanya satu yang berubah. Bab 25 menunjukkan
cara meng-compile file secara terpisah dengan `-c` lalu me-link object
file-nya sesudahnya, supaya hanya file yang berubah yang di-compile
ulang, dan membiarkan terbuka siapa yang mencatat file mana yang
berubah.

**make** mengerjakan kedua tugas itu. Ia membaca file bernama
`Makefile` yang mengatakan apa yang di-build, dari file apa, dengan
perintah apa. Lalu `make` membandingkan waktu perubahan file-file itu
dan hanya menjalankan perintah yang hasilnya sudah usang. `make` sudah
terpasang bersama `build-essential` di Bab 06; `make --version`
menunjukkan bahwa ia ada.

Bab ini membahas:

1. `Makefile` pertama: rule, prerequisite dan recipe, dan tab.
2. Variabel: `CC`, `CFLAGS`, `LDLIBS`.
3. Object file dan compile terpisah, dengan variabel otomatis dan
   pattern rule.
4. `all`, `clean`, `.PHONY`, dan `make -n` untuk melihat sebelum
   menjalankan.
5. Timestamp: apa yang di-build ulang setelah perubahan, dan
   dependensi header, ditulis dengan tangan dan dicari oleh `gcc`
   dengan `-MMD -MP`.
6. Target `test` yang mem-build test lalu menjalankannya, dan berhenti
   kalau ada yang gagal.
7. Build dengan AddressSanitizer, dan `make -j`.

Contoh-contohnya ada di `exercises/40/`. Setiap contoh adalah folder
dengan `Makefile`-nya sendiri.

## Menjalankan make di sebuah folder

`make` mencari file bernama `Makefile` di folder tempat ia dijalankan.
Sampai sekarang setiap perintah di buku ini dijalankan dari
`~/c-work`. Di bab ini, masuk dulu ke folder contohnya:

```bash
cd exercises/40/01-first-makefile
ls
```

Output:

    Makefile  main.c  parse.c  parse.h

Program dan object file yang di-build `make` muncul di folder itu, di
sebelah source-nya. `cd ~/c-work` membawamu kembali.

File `.c` tetap punya komentar header-nya. Di folder yang punya
`Makefile`, baris Compile di `main.c` adalah perintah yang mem-build-nya,
dijalankan dari `~/c-work` seperti setiap baris Compile, dan baris Run
dijalankan dari folder itu:

```c
// Compile: cd exercises/40/01-first-makefile && make
// Run:     printf '5\n7\n' | ./sum
```

`&&` menjalankan perintah kedua hanya kalau yang pertama berhasil (Bab
38). Sesudahnya, terminal berada di folder itu.

## Makefile pertama

`exercises/40/01-first-makefile/` berisi `sum` dari Bab 39, yang
menjumlahkan satu bilangan bulat per baris: `main.c`, dan modul parse,
`parse.c` dan `parse.h`. Ketiganya tidak diubah. Ini `Makefile`-nya:

```makefile
# Chapter 40 example: builds sum from main.c and parse.c with one rule.
# Run make in this folder: cd exercises/40/01-first-makefile && make

sum: main.c parse.c parse.h
	gcc -std=c17 -Wall -Wextra -pedantic -o sum main.c parse.c
```

Baris yang diawali `#` adalah komentar. Setiap `Makefile` di buku ini
diawali satu komentar yang menyebut bab dan apa yang di-build. Sisanya
adalah satu **rule** (aturan):

```makefile
sum: main.c parse.c parse.h
	gcc -std=c17 -Wall -Wextra -pedantic -o sum main.c parse.c
```

- **`sum`**, sebelum titik dua, adalah **target**: file yang dibuat
  rule ini.
- **`main.c parse.c parse.h`**, sesudah titik dua, adalah
  **prerequisite**: file-file asal target itu dibuat. `parse.h` ada di
  antaranya, karena kedua file `.c` meng-include-nya, jadi perubahan
  padanya bisa mengubah programnya.
- **Baris di bawahnya**, yang diindentasi dengan satu karakter tab,
  adalah **recipe**: perintah shell yang membuat target. Sebuah rule
  bisa punya beberapa baris recipe; masing-masing diawali tab.

Jalankan:

```bash
make
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -o sum main.c parse.c

```bash
printf '5\n7\n' | ./sum
```

Output:

    12

`make` tanpa nama mem-build target dari rule pertama di file, dan
mencetak setiap baris recipe sebelum menjalankannya. Jalankan sekali
lagi:

```bash
make
```

Output:

    make: 'sum' is up to date.

Tidak ada yang di-compile. Inilah inti `make`: setiap file punya waktu
perubahan, saat ia terakhir ditulis, dan `ls -l` menampilkannya. Sebuah
target **usang** (out of date) kalau ia belum ada, atau kalau salah satu
prerequisite-nya lebih baru darinya. `sum` ditulis setelah ketiga file
source, jadi ia up to date. Simpan `main.c` di editor, atau ubah
waktunya dengan `touch`, yang mengatur waktu perubahan file menjadi
sekarang tanpa mengubah isinya:

```bash
touch main.c
make
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -o sum main.c parse.c

`main.c` sekarang lebih baru daripada `sum`, jadi `make` menjalankan
recipe-nya lagi.

### Kalau sebuah perintah gagal

`make` memeriksa exit status setiap perintah yang dijalankannya (Bab
38). Hapus `;` sesudah `sum += number` di `main.c` lalu jalankan
`make`:

```bash
make
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -o sum main.c parse.c
    main.c: In function 'main':
    main.c:30:22: error: expected ';' before '}' token
       30 |         sum += number
          |                      ^
          |                      ;
       31 |     }
          |     ~
    make: *** [Makefile:5: sum] Error 1

```bash
echo $?
```

Output:

    2

Error-nya dari GCC, seperti di Bab 10. Path-nya sekarang `main.c`,
bukan `exercises/40/01-first-makefile/main.c`, karena `gcc` berjalan di
folder itu. Baris terakhir dari `make`: recipe di baris 5 `Makefile`,
untuk target `sum`, gagal dengan exit status 1 ("Error 1"), dan `make`
berhenti. `make` sendiri lalu keluar dengan status 2. Kembalikan `;`
itu.

### Tab

Baris recipe harus diawali karakter tab, bukan spasi. Ini aturan `make`
yang pernah menjebak semua orang. Ganti tab sebelum `gcc` dengan empat
spasi lalu jalankan `make`:

```bash
make
```

Output:

    Makefile:5: *** missing separator.  Stop.

`make` membaca baris yang diawali spasi sebagai rule atau variabel
baru, tidak menemukan `:` atau `=` di dalamnya, dan berhenti di baris 5.
Kalau kamu melihat `missing separator`, periksa indentasi baris itu.

VS Code tahu aturan ini: di file bernama `Makefile`, tombol Tab
memasukkan tab sungguhan. Kode yang di-copy dari halaman web
bisa datang dengan spasi sebagai ganti tab; halaman ini menampilkan
`Makefile` seperti yang ada di `exercises/40/`, jadi pakai file-file
itu, atau ketik tab-nya sendiri.

::: try-this
Tambahkan baris recipe kedua di bawah baris `gcc`, juga diawali tab:
`ls -l sum`. Jalankan `make` (tidak terjadi apa-apa: `sum` up to date),
lalu `touch parse.h` dan jalankan lagi. Kedua baris berjalan, berurutan.
:::

## Variabel

Compiler dan opsinya muncul di setiap recipe. Sebuah **variabel**
menyimpannya di satu tempat:

```makefile
CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -pedantic

sum: main.c parse.c parse.h
	$(CC) $(CFLAGS) -o sum main.c parse.c
```

`NAMA = teks` mendefinisikan variabel, dan `$(NAMA)` diganti dengan
teksnya sebelum perintah dijalankan. `make` mencetak perintah setelah
penggantian, jadi output-nya sama seperti sebelumnya:

```bash
make
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -o sum main.c parse.c

Nama-nama ini adalah konvensi yang diikuti hampir setiap `Makefile` C,
dan rule bawaan `make` sendiri juga memakainya:

| Variabel | Berisi |
|---|---|
| `CC` | compiler C |
| `CFLAGS` | opsi untuk meng-compile C: standar, warning, `-g` |
| `LDLIBS` | library untuk langkah link, seperti `-lm` |

Variabel bisa diatur di command line, yang menang atas `Makefile`:

```bash
make -B CFLAGS=-O2
```

Output:

    gcc -O2 -o sum main.c parse.c

`-B` mem-build semuanya, juga yang sudah up to date. Tanpanya, `make`
akan bilang `sum` up to date: `make` membandingkan waktu, dan tidak
menyadari bahwa opsinya berubah. Bagian tentang AddressSanitizer
kembali ke hal ini.

## Object file

Bab 25 meng-compile setiap file `.c` menjadi object file dengan `-c`,
lalu me-link object file-object file itu menjadi program. Setelah
perubahan di `main.c`, hanya `main.c` yang perlu di-compile ulang. Di
`Makefile`, setiap object file menjadi target tersendiri:

```makefile
CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -pedantic

sum: main.o parse.o
	$(CC) -o sum main.o parse.o

main.o: main.c parse.h
	$(CC) $(CFLAGS) -c -o main.o main.c

parse.o: parse.c parse.h
	$(CC) $(CFLAGS) -c -o parse.o parse.c
```

Rule-rule itu membentuk rantai. Untuk mem-build `sum`, `make` butuh
`main.o` dan `parse.o`; masing-masing punya rule sendiri, jadi `make`
memeriksa keduanya lebih dulu, beserta prerequisite-nya, lalu bekerja
naik kembali:

```bash
make
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -c -o main.o main.c
    gcc -std=c17 -Wall -Wextra -pedantic -c -o parse.o parse.c
    gcc -o sum main.o parse.o

```bash
touch main.c
make
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -c -o main.o main.c
    gcc -o sum main.o parse.o

Setelah perubahan di `main.c`, `main.o` usang dan di-compile ulang.
`parse.o` lebih baru daripada `parse.c` dan `parse.h`, jadi ia tetap.
`sum` sekarang lebih tua daripada `main.o` yang baru, jadi ia di-link
ulang. Langkah link menerima object file, bukan C, jadi ia tidak butuh
`CFLAGS`. `-o` menamai file output, yang untuk `-c` memang nama `.o`;
menuliskannya membuat rule-nya menyebut apa yang dibuatnya.

Setiap object file bergantung pada file `.c`-nya sendiri **dan pada
setiap header yang di-include file itu**. `main.c` meng-include
`parse.h`, jadi perubahan pada prototype `parse_int` juga harus membuat
`main.o` usang.

### Variabel otomatis

Rule object file mengulang nama file-nya: target di `-o`, source
sesudahnya. Di dalam recipe, `make` mengisi tiga **variabel otomatis**
dengan nama-nama dari rule yang sedang berjalan:

| Variabel | Diganti dengan | Di `main.o: main.c parse.h` |
|---|---|---|
| `$@` | target | `main.o` |
| `$<` | prerequisite pertama | `main.c` |
| `$^` | semua prerequisite, tanpa pengulangan | `main.c parse.h` |

Jadi rule link-nya adalah `$(CC) -o $@ $^`: target, dibuat dari semua
object file, berapa pun jumlahnya. Rule compile-nya adalah
`$(CC) $(CFLAGS) -c -o $@ $<`: hanya prerequisite pertama, file `.c`,
yang di-compile. Header didaftar sebagai prerequisite tapi tidak
diberikan ke `gcc`; ia membacanya lewat `#include`.

### Pattern rule

Dengan variabel otomatis, kedua rule compile punya recipe yang sama.
Sebuah **pattern rule** menuliskannya sekali:

```makefile
%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<
```

`%` cocok dengan nama apa saja. Rule ini berkata: file `NAMA.o` dibuat
dari `NAMA.c` dengan recipe ini. `make` memakainya untuk `main.o` dan
`parse.o`, dan untuk object file apa pun yang ditambahkan nanti.

Header tetap harus didaftar. Rule tanpa recipe hanya menambahkan
prerequisite ke sebuah target, dan `make` mengumpulkan semua
prerequisite sebuah target dari setiap rule yang menyebutnya:

```makefile
main.o: parse.h
parse.o: parse.h
```

Bersama pattern rule, `main.o` bergantung pada `main.c` dan `parse.h`,
dan dibuat oleh recipe dari pattern rule.

## all, clean dan .PHONY

Ini seluruh `Makefile` dari `exercises/40/02-objects/`:

```makefile
# Chapter 40 example: builds sum from main.c and parse.c. Each .c file
# is compiled to an object file of its own, so make compiles again only
# what changed. make clean removes everything make made.
# Run make in this folder: cd exercises/40/02-objects && make

CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -pedantic
# Libraries for the link step: -lm when the program uses <math.h>.
# sum uses none.
LDLIBS =

.PHONY: all clean

all: sum

sum: main.o parse.o
	$(CC) -o $@ $^ $(LDLIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

# Which headers each object file depends on, written by hand.
main.o: parse.h
parse.o: parse.h

clean:
	rm -f sum *.o
```

Selain pattern rule dan baris header, ada tiga bagian baru.

**`all`** adalah rule pertama, jadi `make` biasa mem-build-nya. Ia
tidak punya recipe; ia hanya bergantung pada `sum`. Tidak ada file
bernama `all`, jadi `all` selalu usang, dan `make` memastikan semua
yang menjadi tumpuannya up to date. Folder dengan dua program
mendaftar keduanya: `all: sum other`.

**`clean`** punya recipe dan tidak punya prerequisite. Ia menghapus
semua yang di-build `make`, supaya `make` berikutnya mulai dari nol.
`rm -f` tidak protes soal file yang tidak ada.

```bash
make
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -c -o main.o main.c
    gcc -std=c17 -Wall -Wextra -pedantic -c -o parse.o parse.c
    gcc -o sum main.o parse.o

```bash
make
```

Output:

    make: Nothing to be done for 'all'.

```bash
make clean
```

Output:

    rm -f sum *.o

```bash
ls
```

Output:

    Makefile  main.c  parse.c  parse.h

`make clean` menyebut sebuah target. `make sum` atau `make parse.o`
mem-build target itu saja, beserta yang dibutuhkannya.

**`.PHONY: all clean`** memberi tahu `make` bahwa `all` dan `clean`
adalah nama pekerjaan, bukan file. Tanpanya, file bernama `clean` di
folder itu akan up to date (ia tidak punya prerequisite yang bisa lebih
baru), dan `make clean` tidak akan melakukan apa-apa. Soal PR 4
menunjukkannya.

**`LDLIBS`** kosong di sini: `sum` tidak butuh library. Program yang
memakai `<math.h>` mengatur `LDLIBS = -lm`. Ia ada di akhir perintah
link, sesudah object file yang memakai library itu, yang memang tempat
`-lm` seharusnya (Bab 12).

::: note
`make` punya rule bawaan, termasuk satu untuk `%.o: %.c` yang memakai
`CC` dan `CFLAGS`. `Makefile` di buku ini tetap menulis pattern
rule-nya sendiri, supaya setiap perintah yang berjalan terlihat di
file-nya.
:::

## Lihat sebelum menjalankan: make -n

`make -n` mencetak perintah yang akan dijalankan `make`, dan tidak
menjalankan satu pun. Ia menunjukkan biaya sebuah perubahan sebelum
kamu membayarnya:

```bash
touch main.c
make -n
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -c -o main.o main.c
    gcc -o sum main.o parse.o

Pakai ia setelah mengedit `Makefile`, dan di folder baru sebelum
menjalankan `clean` yang ditulis orang lain: `make -n clean`
menunjukkan apa yang dihapusnya.

## Timestamp: apa yang di-build ulang

Setiap perubahan membuat kumpulan file yang berbeda menjadi usang. Di
`exercises/40/02-objects/`, setelah `make` pertama:

| Kamu mengubah | `make` meng-compile | lalu me-link |
|---|---|---|
| `main.c` | `main.o` | `sum` |
| `parse.c` | `parse.o` | `sum` |
| `parse.h` | `main.o` dan `parse.o` | `sum` |
| tidak ada | tidak ada | tidak ada |

```bash
touch parse.h
make
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -c -o main.o main.c
    gcc -std=c17 -Wall -Wextra -pedantic -c -o parse.o parse.c
    gcc -o sum main.o parse.o

Header ditempelkan ke setiap file yang meng-include-nya (Bab 25), jadi
perubahan padanya mengubah semua file itu. Kalau baris `main.o: parse.h`
tidak ada, `make` akan meng-compile `parse.c` setelah perubahan di
`parse.h`, tapi me-link-nya dengan `main.o` yang lama, yang di-compile
dengan header yang lama. Sebuah konstanta di header bisa punya satu
nilai di `main.o` dan nilai lain di `parse.o`. **Build basi** (stale
build) seperti ini ter-compile tanpa warning dan berjalan salah, dan
`make clean` lalu `make` menghilangkannya, yang menyembunyikan
penyebabnya. Soal PR 2 punya satu.

::: try-this
Di `exercises/40/02-objects/`, tebak apa yang di-compile `make` setelah
`touch parse.c`, lalu periksa dengan `make -n`. Lalu `touch main.o` dan
jalankan `make -n` lagi. Kenapa hanya `sum` yang di-link?
:::

## Membiarkan gcc mencari dependensi header

Baris header ditulis dengan tangan, dan harus diubah dengan tangan
setiap kali sebuah `#include` ditambah atau dihapus. Di program yang
lebih besar, satu akan terlupa. `gcc` memang sudah membaca setiap header
yang di-include sebuah file, jadi ia bisa menulis daftarnya sendiri.
Dua opsi melakukannya:

- **`-MMD`**: sambil meng-compile `main.c` menjadi `main.o`, juga
  menulis `main.d`, file kecil berbentuk `Makefile` yang mendaftar
  header yang di-include `main.c`. Header sistem seperti `<stdio.h>`
  tidak dimasukkan; mereka tidak berubah.
- **`-MP`**: menambahkan rule kosong untuk setiap header ke file `.d`.
  Kalau sebuah header nanti dihapus, beserta `#include`-nya, `make`
  kalau tidak begitu akan berhenti dengan "No rule to make target"
  untuk file yang sudah tidak penting.

`exercises/40/03-tests/` memakainya. Opsinya masuk ke `CFLAGS`, dan
satu baris di akhir membaca file `.d`:

```makefile
CFLAGS = -std=c17 -Wall -Wextra -pedantic -MMD -MP $(SANITIZE)

-include main.d parse.d check.d test_parse.d
```

`include` membaca file lain sebagai bagian dari `Makefile`. Tanda `-`
di depannya membuatnya diam kalau file-nya tidak ada, yang terjadi
sebelum build pertama. Setelah `make`, folder itu punya `main.d` dan
`parse.d`:

```bash
cat main.d
```

Output:

    main.o: main.c parse.h
    parse.h:

```bash
cat parse.d
```

Output:

    parse.o: parse.c parse.h
    parse.h:

Baris pertama persis dependensi yang sebelumnya ditulis dengan tangan;
baris kedua adalah rule kosong dari `-MP`. Sekarang `#include` yang
ditambahkan ikut tercatat saat file itu di-compile berikutnya, dan
`Makefile` tidak punya baris header sama sekali. `make clean` menghapus
file `.d` bersama yang lain.

Kenapa benar kalau build pertama tidak punya file `.d`? Saat itu belum
ada object file juga, jadi semuanya di-compile. Daftar header baru
dibutuhkan mulai build kedua, dan saat itu ia sudah ada.

## Target test

Bab 39 berakhir dengan tiga perintah yang dijalankan setelah setiap
perubahan: build programnya, build dan jalankan `test-parse`, dan
jalankan `run-tests.sh`. `exercises/40/03-tests/` berisi `sum`, modul
parse, modul check, `test_parse.c`, dan `run-tests.sh` dengan folder
`tests/`-nya, semuanya dari Bab 39. (Kasus `crlf` tidak di-copy.) Ini
`Makefile`-nya:

```makefile
# Chapter 40 example: builds sum and its tests. make builds sum, make
# test builds test-parse and runs it and run-tests.sh, make clean
# removes everything make made. gcc finds the header dependencies
# (-MMD -MP). Everything is built with AddressSanitizer; after make
# clean, make SANITIZE= builds without it.
# Run make in this folder: cd exercises/40/03-tests && make

CC = gcc
SANITIZE = -g -fsanitize=address
CFLAGS = -std=c17 -Wall -Wextra -pedantic -MMD -MP $(SANITIZE)
LDLIBS =

.PHONY: all test clean

all: sum

sum: main.o parse.o
	$(CC) $(SANITIZE) -o $@ $^ $(LDLIBS)

test-parse: test_parse.o parse.o check.o
	$(CC) $(SANITIZE) -o $@ $^ $(LDLIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

test: sum test-parse
	./test-parse
	bash run-tests.sh

clean:
	rm -f sum test-parse *.o *.d

# The .d files that gcc writes with -MMD. The - in front tells make to
# go on when they do not exist yet.
-include main.d parse.d check.d test_parse.d
```

Ada dua program, masing-masing dengan rule link yang mendaftar object
file-nya sendiri. `parse.o` ada di kedua daftar, dan di-compile sekali.
Target `test` bergantung pada kedua program, jadi keduanya di-build
lebih dulu, dan recipe-nya menjalankan test:

```bash
make test
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o main.o main.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o parse.o parse.c
    gcc -g -fsanitize=address -o sum main.o parse.o
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o test_parse.o test_parse.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o check.o check.c
    gcc -g -fsanitize=address -o test-parse test_parse.o parse.o check.o
    ./test-parse
    All 25 checks passed.
    bash run-tests.sh
    pass: bad-line
    pass: blank-lines
    pass: empty
    pass: large
    pass: simple
    All tests passed.

Satu perintah mem-build yang usang, dan menjalankan setiap test.
`test` adalah `.PHONY`: ia pekerjaan, bukan file, jadi ia berjalan
setiap kali. Jalankan `make test` lagi: tidak ada yang di-compile, dan
kedua jalannya test diulang.

### make berhenti kalau test gagal

`make` berhenti di baris recipe yang gagal, dan program test gagal
lewat exit status-nya: `check_summary` mengembalikan `EXIT_FAILURE`,
dan `run-tests.sh` berakhir dengan `exit 1`. Untuk itulah Bab 39
membuat exit status. Hapus pemeriksaan `if (*end != '\0')` dari
`parse.c`, seperti di Bab 39, lalu jalankan test-nya:

```bash
make test
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o parse.o parse.c
    gcc -g -fsanitize=address -o sum main.o parse.o
    gcc -g -fsanitize=address -o test-parse test_parse.o parse.o check.o
    ./test-parse
    test_parse.c:24: check failed: !parse_int("8 ", &n)
    test_parse.c:33: check failed: !parse_int("12abc", &n)
    test_parse.c:34: check failed: !parse_int("4.5", &n)
    test_parse.c:35: check failed: !parse_int("0x1F", &n)
    test_parse.c:36: check failed: !parse_int("1 2", &n)
    test_parse.c:37: check failed: !parse_int("12\n", &n)
    6 of 25 checks failed.
    make: *** [Makefile:27: test] Error 1

`make` hanya meng-compile ulang `parse.c`, me-link kedua program,
menjalankan `test-parse`, melihat exit status 1, dan berhenti.
`run-tests.sh` tidak dijalankan: begitu modulnya diketahui rusak,
sisanya tidak layak dijalankan. Kembalikan pemeriksaan itu. Lalu,
seperti di Bab 39, jadikan `sum` sebuah `int` di `main.c` dan cetak
dengan `%d`:

```bash
make test
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o main.o main.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o parse.o parse.c
    gcc -g -fsanitize=address -o sum main.o parse.o
    gcc -g -fsanitize=address -o test-parse test_parse.o parse.o check.o
    ./test-parse
    All 25 checks passed.
    bash run-tests.sh
    pass: bad-line
    pass: blank-lines
    pass: empty
    1c1
    < 4294967294
    ---
    > -2
    FAIL: large
    pass: simple
    1 test(s) failed.
    make: *** [Makefile:28: test] Error 1

`parse.c` di-compile ulang karena mengembalikan pemeriksaan tadi
mengubahnya. Test modulnya lolos, test end-to-end menemukan overflow,
dan `make` melaporkan baris 28, baris `run-tests.sh`. Batalkan
perubahan itu.

Hal yang sama berlaku untuk AddressSanitizer: laporan leak membuat exit
status 1 (Bab 30), jadi jalannya test dengan leak menghentikan `make`
walaupun setiap pemeriksaan lolos.

## Build dengan AddressSanitizer

Aturan Bab 39 adalah setiap jalannya test berada di bawah
AddressSanitizer. `exercises/40/03-tests/` mem-build semuanya dengannya,
lewat satu variabel:

```makefile
SANITIZE = -g -fsanitize=address
CFLAGS = -std=c17 -Wall -Wextra -pedantic -MMD -MP $(SANITIZE)
```

`$(SANITIZE)` ada di `CFLAGS`, untuk compile, dan di kedua rule link:
`-fsanitize=address` juga harus diberikan saat link, supaya library
AddressSanitizer ikut di-link. Satu variabel bisa memakai variabel
lain: `$(SANITIZE)` di dalam `CFLAGS` diganti saat sebuah perintah
memakai `CFLAGS`.

Untuk build tanpa AddressSanitizer, untuk program yang berjalan dengan
kecepatan penuh, atur variabel itu menjadi kosong di command line. Tapi
`make clean` dulu, dan lihat alasannya:

```bash
make SANITIZE=
```

Output:

    make: Nothing to be done for 'all'.

```bash
make clean
```

Output:

    rm -f sum test-parse *.o *.d

```bash
make SANITIZE=
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP  -c -o main.o main.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP  -c -o parse.o parse.c
    gcc  -o sum main.o parse.o

`make SANITIZE=` yang pertama tidak melakukan apa-apa: `make`
membandingkan waktu, bukan opsi, dan setiap file up to date. Hal yang
sama terjadi sebaliknya: setelah build tanpanya, `make` biasa berkata
"Nothing to be done", dan programnya tetap tanpa AddressSanitizer.
**Setelah mengubah opsi, `make clean` dulu.** (Spasi ganda di
perintahnya adalah tempat `$(SANITIZE)` diganti dengan kosong.)

Build dengan AddressSanitizer sebagai default berarti setiap jalannya
program selama pengembangan diperiksa, bukan hanya jalannya test.
`make SANITIZE=` untuk versi yang kamu berikan ke orang lain.

## make -j

Kedua object file `sum` tidak saling bergantung, jadi keduanya bisa
di-compile bersamaan. `make -j4` menjalankan sampai empat recipe
sekaligus, di beberapa core prosesor:

```bash
make clean
```

Output:

    rm -f sum test-parse *.o *.d

```bash
make -j4 test
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o main.o main.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o parse.o parse.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o test_parse.o test_parse.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o check.o check.c
    gcc -g -fsanitize=address -o sum main.o parse.o
    gcc -g -fsanitize=address -o test-parse test_parse.o parse.o check.o
    ./test-parse
    All 25 checks passed.
    bash run-tests.sh
    pass: bad-line
    pass: blank-lines
    pass: empty
    pass: large
    pass: simple
    All tests passed.

Keempat object file di-compile sebelum link pertama; urutan baris-baris
itu bisa berbeda dari satu jalan ke jalan berikutnya. `make` tetap
menunggu prerequisite sebuah target sebelum menjalankan recipe-nya, dan
baris-baris satu recipe tetap berjalan satu demi satu, jadi test
berjalan setelah kedua program ada. Untuk program tiga file bedanya
tidak terasa; untuk lima puluh file bedanya besar. `-j` hanya bekerja
kalau prerequisite-nya lengkap: dependensi yang hilang, yang tidak
pernah bermasalah selama urutannya tetap, bisa membuat build paralel
memakai file sebelum file itu selesai ditulis.

## Makefile untuk programmu sendiri

`Makefile` dari `exercises/40/03-tests/` adalah template untuk program
apa pun di buku ini:

1. Atur `CC`, `CFLAGS` (dengan `-MMD -MP` dan `$(SANITIZE)`), dan
   `LDLIBS` kalau butuh library.
2. `all` paling dulu, bergantung pada programnya.
3. Satu rule link per program, mendaftar object file-nya.
4. Pattern rule `%.o: %.c`.
5. Target `test` yang bergantung pada program test, dengan satu baris
   recipe per test.
6. `clean`, menghapus program, `*.o` dan `*.d`.
7. `.PHONY` untuk `all`, `test` dan `clean`, dan `-include` untuk file
   `.d`.

Proyek akhir, To-do Tool, di-build dengan cara ini.

## Yang tidak dibahas bab ini

`make` bisa jauh lebih banyak: fungsi seperti `$(wildcard *.c)` yang
mencari file source, kondisi, rule yang berjalan di folder lain
(`make -C folder` menjalankan `make` di sana tanpa `cd`), dan target
instalasi. Proyek yang lebih besar sering memakai alat yang menulis
`Makefile`-nya, seperti CMake atau Meson. Untuk program seukuran di
buku ini, `Makefile` seperti di atas sudah cukup, dan setiap barisnya
bisa dibaca.

## PR

File PR ada di `exercises/40/homework/`, satu folder per soal.
Jalankan `make` di dalam folder-nya. Kode C di setiap soal sudah jadi;
tugasnya ada di `Makefile`, yang komentar di atasnya menjelaskannya.

::: homework
### Soal 1 — Tulis sebuah Makefile

Folder: `exercises/40/homework/01-write-makefile/`. `distance` membaca
baris berisi empat angka dan mencetak jarak antara kedua titik.
`geometry.c` memakai `sqrt`. Tulis `Makefile`-nya: variabel, `all`,
rule link dengan `LDLIBS`, pattern rule, dependensi header yang ditulis
dengan tangan, `clean`, dan `.PHONY`. Menjalankan `make` dua kali harus
berakhir dengan:

    make: Nothing to be done for 'all'.

### Soal 2 — Perbaiki Makefile-nya

Folder: `exercises/40/homework/02-fix-makefile/`. `make` langsung
berhenti. Perbaiki itu, lalu jalankan `./chart`, ubah `BAR_WIDTH` di
`bar.h` dari 20 menjadi 30, jalankan `make` dan `./chart` lagi, dan
lihat penggarisnya. Temukan bug kedua dan perbaiki, supaya perubahan di
`bar.h` mem-build ulang semua yang memakainya.

### Soal 3 — Tambahkan target test

Folder: `exercises/40/homework/03-add-test/`. `Makefile`-nya mem-build
`trim`. Tambahkan rule untuk `test-text`, dan target `test` yang
mem-build lalu menjalankannya. Lalu rusak `text_trim` dengan sengaja
dan periksa bahwa `make test` gagal dengan `Error 1`.

### Soal 4 — Tambahkan clean

Folder: `exercises/40/homework/04-add-clean/`. `Makefile`-nya mem-build
`stack` dari Bab 35, tapi tidak bisa menghapus yang di-build-nya.
Tambahkan `clean`. Lalu `touch clean`, jalankan `make clean` lagi,
jelaskan apa yang dikatakan `make`, dan perbaiki.

### Tantangan — Dependensi otomatis

Folder: `exercises/40/homework/05-auto-deps/`. `rpn` adalah kalkulator
untuk ekspresi seperti `3 4 + 2 *`, terdiri dari `main.c` dan tiga
modul: `rpn`, `stack` dan `parse`. Tulis `Makefile` yang tidak
mendaftar satu header pun dengan tangan, memakai `-MMD -MP`. Lalu
periksa: setelah `touch stack.h`, `make -n` harus menunjukkan `stack.o`
dan `rpn.o` di-compile, `main.o` dan `parse.o` tidak.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](40-building-with-make-solutions.html).
