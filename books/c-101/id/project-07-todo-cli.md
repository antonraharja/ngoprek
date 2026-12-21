# Proyek akhir: Alat To-do

Proyek terakhir buku ini adalah alat command-line sungguhan: `todo`,
daftar tugas yang disimpan di file teks. Proyek ini memakai seluruh
Bagian 8: file yang dibaca baris demi baris lalu ditulis kembali
(Bab 36), perintah dan opsi dari `argv` (Bab 37), `parse_int`, pesan di
`stderr` dan exit status (Bab 38), unit test dan test end-to-end
(Bab 39), serta `Makefile` yang mem-build dan men-test semuanya dengan
satu perintah (Bab 40). Di dalamnya, ia dibangun dari alat-alat
bagian-bagian sebelumnya: modul opaque di sekitar array struct yang bisa
membesar (Bagian 6 dan 7), dipecah menjadi header dan file sumber
(Bagian 5).

## Apa yang kamu buat

Program `todo` dengan lima perintah dan satu opsi bantuan:

| Perintah | Yang dilakukan |
|---|---|
| `add TEXT` | menambah tugas di akhir daftar |
| `list` | menampilkan setiap tugas dengan nomornya, dan `[x]` untuk tugas yang sudah selesai |
| `done N` | menandai tugas N sebagai selesai |
| `remove N` | menghapus tugas N; tugas-tugas sesudahnya naik satu nomor |
| `clear-done` | menghapus setiap tugas yang sudah selesai |
| `--help` | menampilkan bantuan |

Aturannya:

- Tugas diberi nomor mulai dari 1, sesuai urutan ditambahkannya. Nomor
  itu adalah posisi di daftar, bukan sesuatu yang disimpan bersama
  tugasnya: sesudah `remove 1`, tugas 2 menjadi tugas 1.
- Tugas-tugas disimpan di `todo.txt` di folder saat ini, yaitu folder
  tempat kamu menjalankan `todo`. Opsi `-f FILE`, sebelum perintahnya,
  memakai file lain. File yang belum ada dianggap daftar kosong.
- Teks sebuah tugas tidak boleh kosong dan tidak boleh berisi ganti
  baris. Teks itu satu argumen, jadi teks yang berisi spasi ditulis di
  dalam tanda kutip.
- Seperti alat-alat di Bab 38, `todo` tidak mencetak apa pun kalau
  berhasil, kecuali untuk `list` dan `--help`. `list` dari daftar
  kosong juga tidak mencetak apa pun.
- Setiap masalah mencetak satu baris ke `stderr` dengan bentuk
  `todo: what failed: reason`, dan berakhir dengan `EXIT_FAILURE`.
  Kesalahan dalam cara menjalankan alatnya juga mencetak baris usage.

Sebuah sesi dengan alat yang sudah jadi, di folder-nya:

```bash
make
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o main.o main.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o task_list.o task_list.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o storage.o storage.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o read_line.o read_line.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o parse.o parse.c
    gcc -g -fsanitize=address -o todo main.o task_list.o storage.o read_line.o parse.o 

```bash
./todo add "buy milk"
./todo add "call Arif"
./todo add "water the plants"
./todo list
```

Output:

      1 [ ] buy milk
      2 [ ] call Arif
      3 [ ] water the plants

```bash
./todo done 2
./todo list
```

Output:

      1 [ ] buy milk
      2 [x] call Arif
      3 [ ] water the plants

```bash
cat todo.txt
```

Output:

    todo|buy milk
    done|call Arif
    todo|water the plants

```bash
./todo remove 1
./todo list
```

Output:

      1 [x] call Arif
      2 [ ] water the plants

```bash
./todo add "pay the electricity bill"
./todo done 2
./todo clear-done
./todo list
```

Output:

      1 [ ] pay the electricity bill

Setiap kali dijalankan, ia adalah program yang terpisah: ia memuat
`todo.txt`, mengerjakan satu perintah, menyimpan file-nya kalau
perintah itu mengubah daftar, lalu selesai. Daftarnya bertahan dari
satu jalannya program ke berikutnya hanya karena ada di file.

Dan kesalahan-kesalahannya:

```bash
./todo done 5
```

Output:

    todo: task 5: no such task

```bash
echo $?
```

Output:

    1

```bash
./todo done two
```

Output:

    todo: two: not a task number

```bash
./todo add buy bread
```

Output:

    todo: add: needs one argument, the text in quotes
    usage: ./todo [-f FILE] COMMAND [ARGUMENT]

```bash
./todo fly
```

Output:

    todo: fly: unknown command
    usage: ./todo [-f FILE] COMMAND [ARGUMENT]

```bash
./todo
```

Output:

    usage: ./todo [-f FILE] COMMAND [ARGUMENT]

`add buy bread` tanpa tanda kutip sampai ke program sebagai dua
argumen, `buy` dan `bread` (Bab 37). Alatnya menolak, daripada menebak
apakah maksudmu satu tugas atau dua.

Bantuannya, dan daftar kedua di file lain:

```bash
./todo --help
```

Output:

    usage: ./todo [-f FILE] COMMAND [ARGUMENT]
    Keeps a to-do list in a text file.
    Commands:
      add TEXT     add a task; put TEXT in quotes
      list         show every task with its number
      done N       mark task N as done
      remove N     remove task N; the tasks after it move up
      clear-done   remove every done task
    Options:
      -f FILE      the task file (default: todo.txt in the current folder)
      --help       show this help

```bash
./todo -f work.txt add "send the report"
./todo -f work.txt list
```

Output:

      1 [ ] send the report

```bash
./todo list
```

Output:

      1 [ ] pay the electricity bill

## File tugas

File-nya berisi satu tugas per baris: status, `todo` atau `done`,
sebuah `|`, lalu teksnya. Ini format record dari Bab 36:

    todo|buy milk
    done|call Arif

Teksnya adalah semua yang ada sesudah `|` yang **pertama**, jadi tugas
seperti `compare prices | Toko A` disimpan dan dibaca kembali dengan
benar. Ganti baris tidak bisa menjadi bagian teks, karena ia mengakhiri
record; itulah sebabnya `add` menolaknya. Baris yang berakhir dengan
`"\r\n"`, dari editor Windows, dibaca dengan cara yang sama, dan baris
kosong dilewati.

Kamu bisa membuka file-nya di VS Code dan mengubahnya. Kalau kamu
merusak sebuah baris, `todo` menolak bekerja dengan file itu dan
menyebutkan letak masalahnya, sebagai `path:line:` dari Bab 36:

```bash
./todo -f bad.txt list
```

Output:

    todo: bad.txt:2: state is not todo or done

## Susunan file

Kedua versinya ada di `projects/07-todo-cli/`, dengan file yang sama:

    starter/  dan  finished/
        Makefile
        main.c
        task_list.h     task_list.c     test_task_list.c
        storage.h       storage.c       test_storage.c
        read_line.h     read_line.c
        parse.h         parse.c
        check.h         check.c
        run-tests.sh
        tests/

- **`task_list`**: daftar tugas, modul opaque dengan gaya Bab 35. Ia
  tidak tahu apa-apa tentang file atau command line.
- **`storage`**: memuat daftar dari file dan menyimpannya ke file.
- **`read_line`**: `read_line` dari Bab 36, yang membaca baris sepanjang
  apa pun, dengan enum hasil dari Bab 38, supaya pemanggilnya bisa
  membedakan akhir file dari kegagalan memori.
- **`parse`**: `parse_int` dari Bab 38, untuk nomor tugas.
- **`main.c`**: membaca opsi dan perintah, mencetak daftar dan
  pesan-pesannya, dan menentukan exit status.
- **`check`**: modul test dari Bab 39, tidak diubah.
- **`test_task_list.c`**, **`test_storage.c`**: unit test untuk kedua
  modul. **`run-tests.sh`** dan **`tests/`**: test end-to-end untuk
  seluruh alat.

`Makefile`-nya adalah yang dari Bab 40, dengan file objek proyek ini.
Di folder `~/c-work`-mu, masuk ke starter dan build:

    cd projects/07-todo-cli/starter
    make
    ./todo list

`make` mem-build `todo`, `make test` mem-build dan menjalankan semua
test, dan `make clean` menghapus apa yang dibuat `make`. Semuanya
di-build dengan `-g -fsanitize=address`, seperti di Bab 40. `todo.txt`
dibuat di folder tempat kamu menjalankan `./todo`, di sini folder
`starter/`.

### Apa yang sudah selesai di starter

Starter-nya bisa di-compile tanpa warning dan bisa dijalankan. Semua
header, `main.c`, `read_line.c`, `parse.c`, modul check, test-test dan
`Makefile` sudah selesai. Pekerjaannya ada di dua file:

- **[`task_list.c`](../projects/07-todo-cli/starter/task_list.c)**:
  `task_text_is_valid`, `task_list_add` (dengan dua fungsi pembantu
  yang kamu tulis di atasnya, `grow` dan `copy_string`),
  `task_list_mark_done`, `task_list_remove_at` dan
  `task_list_clear_done`. Struct-nya, `task_list_new`,
  `task_list_free`, `task_list_count` dan `task_list_get` sudah ditulis.
- **[`storage.c`](../projects/07-todo-cli/starter/storage.c)**:
  `storage_load` (dengan fungsi pembantu `parse_record`) dan
  `storage_save`.

Setiap fungsi yang belum selesai mengembalikan nilai gagal: `false`,
`0`, atau `NULL` dengan pesan `TODO`. Jadi alatnya langsung berhenti:

```bash
./todo list
```

Output:

    todo: todo.txt: TODO: storage_load is not written yet

Dan `make test` menunjukkan sejauh mana kamu sudah sampai. Di starter,
program test pertama gagal di 48 dari 66 pemeriksaannya, dan `make`
berhenti di situ, karena sebuah perintah di recipe-nya gagal (Bab 40):

```bash
make test
```

Output:

    ...
    ./test-task-list
    test_task_list.c:24: check failed: task_text_is_valid("buy milk")
    test_task_list.c:25: check failed: task_text_is_valid(" ")
    test_task_list.c:26: check failed: task_text_is_valid("a|b")
    test_task_list.c:52: check failed: task_list_add(list, text, false)
    ...
    test_task_list.c:151: check failed: task_is(list, 99, "task 99", false)
    48 of 66 checks failed.
    make: *** [Makefile:30: test] Error 1

Kalau `task_list.c` sudah selesai, `make test` maju satu langkah dan
menjalankan `./test-storage`, yang lalu gagal di 12 dari 30
pemeriksaannya, sampai `storage.c` juga selesai. Tugasmu adalah membuat
`make test` berakhir dengan `All tests passed.`

## Rencananya

Sebelum menulis kode, keputusan-keputusan desainnya, dan alasannya.

**Siapa mengerjakan apa.** `main.c` adalah satu-satunya file yang tahu
tentang `argv` dan satu-satunya yang mencetak. `task_list` dan `storage`
menerima dan mengembalikan nilai. Pembagian itulah yang membuat keduanya
bisa di-test (Bab 39): sebuah test memanggil `task_list_remove_at`
langsung dan memeriksa hasilnya, tanpa command line dan tanpa output
yang harus dibandingkan. Alur satu kali jalan, di `main`:

```c
    char error[ERROR_SIZE] = "";
    struct task_list *list = storage_load(path, error, sizeof error);
    if (list == NULL) {
        fprintf(stderr, "todo: %s\n", error);
        return EXIT_FAILURE;
    }

    bool changed = false;
    bool ok = run_command(list, argv[0], argv[i], &argv[i + 1], argc - i - 1, &changed);
    if (ok && changed && !storage_save(path, list, error, sizeof error)) {
        fprintf(stderr, "todo: %s\n", error);
        ok = false;
    }

    task_list_free(list);
```

`&argv[i + 1]` adalah array argumen sesudah perintahnya, dan
`argc - i - 1` banyaknya (Bab 27: parameter array adalah pointer ke
elemen pertamanya). `list` dan `done` yang gagal tidak mengubah daftar,
jadi tidak menulis file.

**Nomor tugas adalah posisi.** Sebuah tugas bisa membawa `id` yang
tidak pernah berubah, tapi lalu `remove` meninggalkan celah (1, 2, 4),
file-nya harus menyimpan id itu, dan `add` harus mencari yang paling
besar. Dengan posisi, tugas N adalah `tasks[N - 1]`, file-nya hanya
menyimpan status dan teks, dan nomor di layar selalu 1, 2, 3. Harganya:
sebuah nomor hanya berlaku sampai `remove` atau `clear-done` berikutnya,
jadi jalankan `list` lagi sebelum memakai nomor-nomornya. Untuk daftar
yang diubah satu orang dengan tangan, itu pertukaran yang lebih baik.

**`struct task_list` opaque, `struct task` tidak.** Seperti di proyek
Inventaris: daftarnya memiliki memori dan punya aturan, jadi hanya
`task_list.c` yang boleh mengubahnya; `main.c` butuh kedua member
sebuah tugas untuk mencetaknya, jadi `struct task` ada di header, dan
fungsi-fungsinya memberikan `const struct task *`.

```c
struct task {
    bool done;
    char *text;
};

struct task_list;
```

**Modul-modulnya tidak mencetak, dan storage bisa gagal dengan banyak
cara.** Pemuatan yang gagal bisa karena izin yang tidak ada, baris 3
yang rusak, atau memori yang habis, dan pengguna perlu tahu yang mana.
`storage_load` dan `storage_save` menerima buffer
`char *error, size_t error_size` dan menulis pesannya ke situ dengan
`snprintf`, misalnya `todo.txt:3: empty task text`. `main.c`
mencetaknya sesudah `todo: `. Sebuah test bisa membandingkan pesan itu
dengan `strcmp`, yang tidak bisa dilakukannya dengan pesan yang dicetak
ke `stderr`.

**Baris yang rusak menghentikan pemuatan.** `load_items` di Bab 36
melaporkan baris yang rusak lalu melewatinya. Itu tidak masalah untuk
program yang hanya membaca. `todo` menulis kembali daftarnya sesudah
setiap perubahan, dan baris yang dilewati tidak ada di daftar, jadi
`add` berikutnya akan menghapusnya dari file tanpa sepatah kata pun.
Berhenti, dengan nomor barisnya, membiarkan file-nya seperti apa adanya
sampai kamu memperbaikinya.

**Penyimpanan lewat file sementara.** `fopen(path, "w")` langsung
mengosongkan file. Kalau ada yang salah sesudah itu, disk penuh,
program crash, komputer mati listrik, daftar lama hilang dan yang baru
baru setengah tertulis. Jadi `storage_save` menulis seluruh daftar ke
file kedua, `path` ditambah `.tmp` (`todo.txt.tmp`), memeriksa setiap
`fprintf` dan `fclose` (Bab 36: baris-baris terakhir di buffer ditulis
oleh `fclose`), dan baru sesudah itu menaruh file baru di tempat file
lama dengan `rename` dari `<stdio.h>`:

```c
    if (rename(temp_path, path) != 0) {
        snprintf(error, error_size, "%s: %s", path, strerror(errno));
        goto cleanup;
    }
```

`rename(old, new)` memberi file `old` nama `new` dan mengembalikan 0
kalau berhasil. Di Linux, kalau `new` sudah ada, ia diganti dalam satu
langkah: program mana pun yang membuka `todo.txt` melihat file lama
atau file baru, tidak pernah yang setengah tertulis. (Standar C
menyerahkan kasus `new` yang sudah ada kepada sistemnya; Linux dan
sistem POSIX lain menggantinya.) Kalau sebuah langkah gagal,
`storage_save` menghapus file sementara dengan `remove(temp_path)`,
juga dari `<stdio.h>`, dan `todo.txt` tidak tersentuh. Kedua file ada
di folder yang sama, dan itu penting: `rename` tidak bisa memindahkan
file ke disk lain.

Salah satu cara membuat penyimpanan gagal adalah folder yang tidak ada:

```bash
./todo -f no-such-folder/todo.txt add "x"
```

Output:

    todo: no-such-folder/todo.txt.tmp: No such file or directory

## Langkah demi langkah

Baca dulu [`task_list.h`](../projects/07-todo-cli/starter/task_list.h)
dan [`storage.h`](../projects/07-todo-cli/starter/storage.h): keduanya
menjelaskan setiap fungsi dengan tepat, dan test-test memeriksa apa
yang dijanjikan komentarnya. Lalu kerjakan dengan urutan ini, dan
jalankan `make test` sesudah setiap fungsi.

### 1. `task_list.c`

- **`task_text_is_valid`**: tidak kosong (`text[0] != '\0'`), dan
  `strchr` (Bab 28) tidak menemukan `'\n'` maupun `'\r'`.
- **`copy_string`** adalah yang dari Bab 29, dan **`grow`** adalah
  `grow` dari proyek Inventaris dengan `struct task`: 4 di awal, lalu
  dua kali lipat, `realloc` ke `bigger`.
- **`task_list_add`**: perbesar kalau `count == capacity`, lalu salin
  teksnya, lalu isi `tasks[count]` dan hitung. Kalau salah satu langkah
  gagal, kembalikan `false` tanpa mengubah apa pun.
- **`task_list_mark_done`** dan **`task_list_remove_at`** memeriksa
  `index >= list->count` lebih dulu dan mengembalikan `false` dalam
  kasus itu. Remove membebaskan teksnya, lalu memindahkan setiap tugas
  sesudahnya satu tempat ke bawah dengan assignment struct, loop dari
  Bab 23, seperti di `inventory_remove`.
- **`task_list_clear_done`** menghapus beberapa tugas dalam satu kali
  jalan, tanpa memanggil `task_list_remove_at` untuk masing-masing.
  Ia menelusuri tugas-tugas dengan `i` dan menyimpan indeks kedua,
  `kept`, tempat tugas berikutnya yang tetap tinggal diletakkan:

  ```c
  size_t kept = 0;
  for (size_t i = 0; i < list->count; i++) {
      if (list->tasks[i].done) {
          free(list->tasks[i].text);
      } else {
          list->tasks[kept] = list->tasks[i];
          kept++;
      }
  }
  ```

  Di akhir, `count - kept` tugas sudah dihapus, dan `kept` adalah jumlah
  yang baru. Telusuri dengan tangan (Bab 4) pada `x a x b` (x = selesai)
  sebelum kamu memercayainya.

Kalau `./test-task-list` berkata `All 66 checks passed.` tanpa laporan
dari AddressSanitizer, lanjutkan.

### 2. `storage_load`

- **`parse_record(char *line, bool *done, char **text)`** mengembalikan
  `NULL` untuk baris yang baik, atau deskripsi singkat tentang apa yang
  salah. Cari `|` dengan `strchr`; tidak ada `|` adalah masalah
  `"no '|' between state and text"`. Tulis `'\0'` di atas `|`: sekarang
  `line` hanya berisi status, dan `bar + 1` adalah teksnya. Bandingkan
  status dengan `"todo"` dan `"done"` (selain itu
  `"state is not todo or done"`), dan tolak teks kosong
  (`"empty task text"`). Teks persisnya ada di `test_storage.c`.
- **`storage_load`** memegang tiga sumber daya: daftarnya, file yang
  terbuka, dan baris saat ini. Itulah kasus untuk satu jalan keluar
  dengan `goto cleanup` (Bab 38). Isi ketiganya dengan `NULL` lebih
  dulu. Lalu:
  - buat daftarnya dengan `task_list_new`;
  - `fopen(path, "r")`; kalau gagal dan `errno == ENOENT`, file-nya
    belum ada, dan itu berhasil dengan daftar kosong (halaman solusi
    Bab 36 melakukan pemeriksaan yang sama); error lain menjadi
    `"%s: %s"` dengan `path` dan `strerror(errno)`;
  - baca dengan `read_line(in, &line)` sampai ia mengembalikan
    `READ_END`; hitung setiap baris, termasuk yang kosong, supaya nomor
    barisnya cocok dengan yang dilihat pengguna di editor; lewati baris
    kosong; berikan yang lain ke `parse_record` dan `task_list_add`;
    bebaskan setiap baris sesudah dipakai dan kembalikan `line` ke
    `NULL`, supaya `cleanup` tidak membebaskannya dua kali;
  - sesudah loop, `ferror(in)` membedakan error baca dari akhir file;
  - di `cleanup:`, bebaskan barisnya, tutup file-nya, dan kalau gagal
    bebaskan daftarnya lalu kembalikan `NULL`.

### 3. `storage_save`

- Buat nama sementaranya di blok dari `malloc`:
  `strlen(path) + sizeof ".tmp"` byte. `sizeof ".tmp"` adalah 5, empat
  huruf dan `'\0'`, jadi ukurannya pas. Lalu
  `snprintf(temp_path, size, "%s.tmp", path)`.
- Buka dengan `"w"`, tulis setiap tugas sebagai `"%s|%s\n"` dengan
  `"todo"` atau `"done"`, dan periksa bahwa `fprintf` tidak
  mengembalikan bilangan negatif.
- Periksa `fclose`. Isi `out` dengan `NULL` tepat sesudah pemanggilan
  itu, berhasil atau tidak, supaya `cleanup` tidak menutupnya lagi.
- `rename`, seperti di atas.
- Di `cleanup:`, tutup `out` kalau masih terbuka, hapus file sementara
  dengan `remove` kalau gagal, dan bebaskan namanya.

### 4. `main.c`

[`main.c`](../projects/07-todo-cli/finished/main.c) sudah selesai;
bacalah begitu modul-modulnya bekerja. Loop opsinya adalah loop
`repeat` dari Bab 37. `run_command` memeriksa jumlah argumen setiap
perintah dengan `check_arguments`, dan mengubah nomor tugas menjadi
indeks dengan `task_index`, yang memakai `parse_int` lalu memeriksa
rentangnya. `parse_int` menerima `" 1"`, dengan spasi di depan
(Bab 38), dan menolak `1x`, `1.5` dan bilangan yang terlalu besar untuk
`int`. Bilangan di bawah 1 atau di atas jumlah tugas menjadi
`no such task`.

## Men-test

`make test` menjalankan tiga hal, berurutan, dan berhenti di yang
pertama gagal:

```bash
make test
```

Output:

    ...
    ./test-task-list
    All 66 checks passed.
    ./test-storage
    All 40 checks passed.
    bash run-tests.sh
    pass: add-list
    pass: bad-file
    pass: bad-numbers
    pass: clear-done
    pass: crlf
    pass: done
    pass: no-file
    pass: remove
    pass: text
    pass: usage
    All tests passed.

- **`test_task_list.c`** memeriksa modul daftar: teks yang valid dan
  tidak valid, daftar kosong, urutan sesudah `add`, `done` dua kali,
  menghapus tugas pertama, tengah, terakhir dan satu-satunya,
  `clear-done` dengan sebagian, tidak ada, dan semua tugas selesai, dan
  100 tugas supaya array-nya membesar beberapa kali.
- **`test_storage.c`** menulis file-file kecil lalu memuatnya: file
  yang tidak ada, akhir baris `"\r\n"`, baris kosong, `|` di dalam
  teks, baris terakhir tanpa `"\n"`, setiap jenis baris rusak dengan
  pesan persisnya, penyimpanan yang diikuti pemuatan, byte-byte yang
  tersimpan, bahwa tidak ada file `.tmp` yang tertinggal, dan
  penyimpanan yang gagal. Ia menulis `test-storage.txt` di folder saat
  ini dan menghapusnya di akhir.
- **`run-tests.sh`** men-test seluruh alat dari luar, dengan gaya
  Bab 39. Karena `todo` mengambil input-nya dari argumen dan file, bukan
  dari `stdin`, setiap `tests/NAME-input.txt` berisi perintah, satu per
  baris, tanpa nama programnya:

      add "buy milk"
      add "call Arif"
      done 2
      list
      done 2
      done 3
      list

  Script-nya menjalankan setiap baris sebagai
  `./todo -f test-todo.txt LINE` dan mengumpulkan perintahnya, output
  dan pesannya, serta exit status-nya; di akhir ia menambahkan file
  tugas seperti keadaannya saat itu. Hasilnya dibandingkan dengan
  `tests/NAME-expected.txt`:

      $ todo add "buy milk"
      exit status 0
      $ todo add "call Arif"
      exit status 0
      $ todo done 2
      exit status 0
      $ todo list
        1 [ ] buy milk
        2 [x] call Arif
      exit status 0
      $ todo done 2
      exit status 0
      $ todo done 3
      todo: task 3: no such task
      exit status 1
      $ todo list
        1 [ ] buy milk
        2 [x] call Arif
      exit status 0
      --- test-todo.txt
      todo|buy milk
      done|call Arif

  Kalau ada `tests/NAME-data.txt`, file tugasnya dimulai sebagai
  salinannya; begitulah `crlf` dan `bad-file` dimulai dari file dengan
  akhir baris Windows, atau dengan baris yang rusak. Bagian baru dari
  script-nya adalah loop ini:

  ```bash
  while IFS= read -r command; do
      echo "\$ todo $command"
      eval "./todo -f $data $command" 2>&1
      echo "exit status $?"
  done < "$input" > actual.txt
  ```

  `read -r command` membaca satu baris file input ke `command` (`IFS=`
  dan `-r` membiarkan spasi dan backslash apa adanya). `eval`
  menjalankan sebuah baris seolah-olah diketik di shell, jadi tanda
  kutip di `add "buy milk"` mengelompokkan kata-katanya persis seperti
  di command line.

Karena semuanya di-build dengan AddressSanitizer, setiap test juga
memeriksa memori. Hilangkan `free` untuk teks di `task_list_remove_at`,
dan setiap pemeriksaan tetap lulus, tapi jalannya tidak:

```bash
make test
```

Output:

    ...
    ./test-task-list
    All 66 checks passed.

    =================================================================
    ==322559==ERROR: LeakSanitizer: detected memory leaks
    ...
    SUMMARY: AddressSanitizer: 8 byte(s) leaked in 4 allocation(s).
    make: *** [Makefile:30: test] Error 1

Kebocoran itu mengubah exit status `test-task-list` menjadi 1 (Bab 30),
dan `make` berhenti. Di `run-tests.sh`, kebocoran yang sama akan
terlihat sebagai `exit status 1` di tempat file expected berkata 0.

Lalu pakai alatnya sungguhan, seperti di sesi di atas. Coba kasus-kasus
yang tidak bisa dilihat test: buka `todo.txt` di VS Code, rusak sebuah
baris, lalu jalankan `./todo list`; buat folder-nya read-only dengan
`chmod a-w .` dan coba `add` (kembalikan dengan `chmod u+w .`).

::: note
Untuk `todo` yang akan kamu simpan dan pakai setiap hari, build tanpa
AddressSanitizer, seperti yang ditunjukkan Bab 40: `make clean`, lalu
`make SANITIZE=`. Programnya lebih kecil dan mulai lebih cepat. Dari
mana pun kamu menjalankannya, ia memakai `todo.txt` di folder saat ini,
atau file yang kamu sebut dengan `-f`.
:::

## Tantangan tambahan (opsional)

- **Undo.** Tambahkan `undone N`, yang menandai tugas yang sudah
  selesai sebagai belum selesai. Ini butuh fungsi baru di modulnya:
  tulis komentar dan prototype-nya di `task_list.h` serta test-nya
  lebih dulu.
- **Edit.** Tambahkan `edit N TEXT`, yang mengubah teks sebuah tugas,
  dengan pemeriksaan yang sama seperti `add`. Teks baru harus disalin
  sebelum teks lama dibebaskan (Bab 32).
- **Filter.** Tambahkan `list --todo`, yang hanya menampilkan tugas
  yang belum selesai, dengan nomor aslinya.
- **Prioritas.** Beri setiap tugas prioritas, `high` atau `normal`,
  sebagai field ketiga di file: `todo|high|buy milk`. File lama dengan
  dua field harus tetap bisa dimuat. Tulis kasus test untuk kedua
  format sebelum kamu mengubah `parse_record`.

Tidak satu pun dari ini wajib untuk menyelesaikan proyeknya.

## Apa yang dibahas buku ini

Ini halaman terakhir C 101. Melihat kembali kedelapan bagiannya:

- **Bagian 1, sebelum menulis kode**: apa itu program, memecahkan
  masalah di kertas dan menggambarkannya sebagai flowchart, tiga balok
  penyusun (urutan, keputusan, pengulangan), menelusuri program dengan
  tangan, memberi nama dan memecah masalah menjadi langkah-langkah.
- **Bagian 2, memulai**: WSL2 dengan Ubuntu, GCC dan VS Code; program
  pertama; komentar; `printf` dan format-formatnya; membaca error dan
  warning compiler alih-alih takut padanya.
- **Bagian 3, dasar-dasar**: variabel dan tipe, matematika bilangan
  bulat dan floating point, karakter dan string sebagai array `char`
  yang diakhiri `'\0'`, bekerja dengan teks, dan membaca input dengan
  `fgets`.
- **Bagian 4, keputusan dan pengulangan**: `if`, `else` dan `switch`,
  logika boolean, `while`, `for` dan `do ... while`, nested loop, dan
  pola-pola loop yang umum: menghitung, menjumlah, mencari, yang
  terbesar, memvalidasi.
- **Bagian 5, fungsi dan array**: fungsi dengan parameter dan nilai
  kembalian, array dan ukuran yang harus ikut dibawa, scope dan masa
  hidup, serta memecah program menjadi header dan file sumber.
- **Bagian 6, pointer dan memori**: alamat dan pointer, bagaimana array
  dan string sebenarnya adalah pointer, `malloc`, `realloc` dan `free`,
  serta mencari bug memori dengan AddressSanitizer.
- **Bagian 7, struct**: struct dan pointer ke struct, `enum`, `typedef`
  dan `union`, linked list, dan merancang modul dengan tipe opaque dan
  interface yang menyatakan siapa memiliki apa.
- **Bagian 8, alat command-line**: file, argumen command-line,
  menangani setiap error dan melaporkannya seperti alat-alat lain,
  testing dengan unit test dan test end-to-end, dan build dengan
  `make`.

Alat To-do memakai sesuatu dari setiap bagian: ia direncanakan sebelum
ditulis (Bagian 1), dan setiap fungsinya tersusun dari urutan,
keputusan dan loop, atas string, struct dan memori yang dikelolanya
sendiri.

## Ke mana sesudah ini

Sekarang kamu bisa menulis alat command-line kecil dalam C sendiri.
Beberapa arah dari sini:

- **Baca lebih banyak tentang C.** *The C Programming Language* karya
  Brian Kernighan dan Dennis Ritchie, dikenal sebagai K&R, adalah buku
  klasik dari para pembuat C. Edisi keduanya dari tahun 1988 dan
  menjelaskan C pada masa itu, tanpa `bool`, komentar `//` atau
  deklarasi di tengah blok, tapi contoh dan latihannya tetap latihan
  yang sangat baik. *Modern C* karya Jens Gustedt membahas
  standar-standar yang sekarang dan masuk lebih dalam ke bahasanya
  daripada buku ini.
- **Pakai referensinya.** Halaman C di cppreference.com
  (`https://en.cppreference.com/w/c`) menjelaskan setiap fungsi library
  standar: parameternya, nilai kembaliannya, dan apa yang dilakukannya
  kalau gagal. Di Ubuntu, `sudo apt install manpages-dev` memasang
  halaman manual fungsi-fungsi library, dan `man 3 fopen` menampilkan
  halaman untuk `fopen` langsung di terminal.
- **Buat alat-alat kecil.** Pilih sesuatu yang akan kamu pakai sendiri,
  buat tetap kecil, dan beri test dan `Makefile` sejak awal. Beberapa
  ide:
  - `wc`, `head`, `tail` atau `uniq`: tiruan alat-alat standar, yang
    versi aslinya bisa kamu jadikan pembanding output-mu;
  - `grep` untuk teks tetap, dengan `-i` untuk mengabaikan huruf besar
    kecil dan `-n` untuk nomor baris;
  - hex dump yang mencetak byte-byte file apa pun dalam heksadesimal;
  - alat yang menjumlah atau merata-rata satu kolom file CSV;
  - kuis flashcard yang membaca pertanyaan dan jawaban dari file dan
    mengingat mana yang kamu jawab salah;
  - kalkulator untuk ekspresi seperti `2 * (3 + 4)`.
- **Baca C milik orang lain.** Program-program kecil yang terkenal
  adalah awal yang baik: kode sumber alat-alat yang kamu pakai di
  terminal terbuka untuk umum. Kamu akan melihat pola-pola buku ini di
  mana-mana: pemanggilan yang diperiksa, `goto cleanup`, tipe opaque,
  dan `Makefile` di samping kodenya.

## Selesai?

Kalau `make test` berakhir dengan `All tests passed.`, dan `todo`-mu
menyimpan tugas-tugasmu dari satu jalannya program ke berikutnya,
proyek ini selesai, dan begitu juga C 101.
