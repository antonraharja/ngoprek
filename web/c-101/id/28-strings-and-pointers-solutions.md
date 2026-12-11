# 28. String dan pointer — Solusi PR

File solusi `.c` ada di `exercises/28/homework/solutions/`.

## Soal 1 — Panjang dengan pointer

**Soal.** Cari panjang string dan lewati spasi di depannya, hanya
dengan pointer.

**Cara berpikir.** Simpan awalnya di `text` dan geser pointer kedua,
`end`, sampai mencapai `'\0'`. Setiap langkah menggesernya satu `char`,
jadi jumlah langkahnya adalah `end - text`: panjangnya. Untuk
`skip_spaces`, parameternya sudah merupakan salinan pointer milik
pemanggil, jadi fungsinya bisa menggesernya melewati spasi dan
mengembalikannya.

**Solusi yang dikerjakan.**

```c
// Homework 28, problem 1 -- solution.
//
// end starts at text and moves until it points at the '\0'. The number
// of steps it took is end - text. skip_spaces moves its own copy of the
// pointer and returns it; the caller's pointer does not change.

#include <stdio.h>

size_t text_length(const char *text) {
    const char *end = text;
    while (*end != '\0') {
        end++;
    }
    return end - text;
}

const char *skip_spaces(const char *text) {
    while (*text == ' ') {
        text++;
    }
    return text;
}

int main(void) {
    const char *samples[] = {"hello", "   two words", "    "};

    printf("[%s] length %zu\n", samples[0], text_length(samples[0]));
    for (size_t i = 1; i < 3; i++) {
        printf("[%s] length %zu, without leading spaces: [%s]\n",
               samples[i], text_length(samples[i]), skip_spaces(samples[i]));
    }
    return 0;
}
```

    [hello] length 5
    [   two words] length 12, without leading spaces: [two words]
    [    ] length 4, without leading spaces: []

`end - text` bertipe `ptrdiff_t`; mengembalikannya sebagai `size_t`
aman karena `end` tidak pernah berada sebelum `text`. `skip_spaces`
mengembalikan pointer ke dalam string milik pemanggil, bukan salinan:
untuk `"    "` ia menunjuk ke `'\0'`, yang tercetak sebagai string
kosong. Tipe kembaliannya `const char *` karena teks yang ditunjuknya
`const`.

**Kesalahan umum.**

- Menggeser `text` sendiri di `text_length` lalu mengembalikan
  `end - text`. Kedua pointer lalu menunjuk ke `'\0'` dan hasilnya
  selalu 0.
- `return end - text + 1;`. `'\0'` bukan bagian dari panjang.
- `while (text != ' ')`. Itu membandingkan pointer dengan karakter; GCC
  memberi warning `comparison between pointer and integer`. Karakternya
  adalah `*text`.

## Soal 2 — Ekstensi file

**Soal.** Kembalikan teks sesudah `.` terakhir sebuah nama file, atau
string kosong.

**Cara berpikir.** "Terakhir" mengarah ke `strrchr`. Hasilnya punya tiga
kemungkinan: `NULL` (tidak ada titik), awal nama (file tersembunyi
seperti `.bashrc`), atau titik di tempat lain. Dua yang pertama tidak
punya ekstensi. String kosongnya tetap harus pointer yang sah, dan
selalu ada satu: `'\0'` di ujung `filename`.

**Solusi yang dikerjakan.**

```c
// Homework 28, problem 2 -- solution.
//
// strrchr finds the last '.'. Two cases have no extension: no '.' at
// all (NULL), and a '.' at position 0 (dot == filename). In both, the
// function returns filename + strlen(filename), the address of the '\0',
// which is an empty string.

#include <stdio.h>
#include <string.h>

const char *extension(const char *filename) {
    const char *dot = strrchr(filename, '.');
    if (dot == NULL || dot == filename) {
        return filename + strlen(filename);
    }
    return dot + 1;
}

int main(void) {
    const char *files[] = {"notes.txt", "archive.tar.gz", "README", ".bashrc", "photo."};
    size_t count = sizeof(files) / sizeof(files[0]);

    for (size_t i = 0; i < count; i++) {
        printf("%s -> [%s]\n", files[i], extension(files[i]));
    }
    return 0;
}
```

    notes.txt -> [txt]
    archive.tar.gz -> [gz]
    README -> []
    .bashrc -> []
    photo. -> []

`dot == filename` membandingkan dua alamat: titiknya adalah karakter
pertama. Untuk `photo.`, `dot + 1` menunjuk ke `'\0'`, jadi ekstensi
kosong tidak butuh kasus tambahan. Mengembalikan `""` juga benar,
karena literal hidup selama program berjalan; mengembalikan ujung
`filename` membuat setiap hasil tetap di dalam string milik pemanggil.

**Kesalahan umum.**

- Memakai `strchr`. `archive.tar.gz` lalu memberi `tar.gz`.
- Mengembalikan `NULL` untuk "tidak ada ekstensi". `printf("%s", NULL)`
  tidak diperbolehkan; glibc kebetulan mencetak `(null)`, library lain
  crash.
- Mengembalikan `dot` dan bukan `dot + 1`. Setiap ekstensi dimulai
  dengan `.`.

## Soal 3 — Menghitung kata

**Soal.** Hitung tempat-tempat yang tidak tumpang tindih di mana sebuah
kata muncul di teks.

**Cara berpikir.** `strstr` menemukan kecocokan pertama dari titik awal
tertentu. Simpan titik awal itu di pointer, `from`. Sesudah setiap
temuan, pencarian berikutnya mulai sesudah temuan itu:
`found + strlen(word)`. Kalau `strstr` mengembalikan `NULL`, tidak ada
lagi.

**Solusi yang dikerjakan.**

```c
// Homework 28, problem 3 -- solution.
//
// from is where the next search starts. After a match at found, the
// search continues at found + strlen(word), so matches do not overlap.
// strstr finds an empty word at once, without moving, so an empty word
// would loop forever: the function returns 0 before the loop.

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

size_t count_occurrences(const char *text, const char *word) {
    size_t word_length = strlen(word);
    if (word_length == 0) {
        return 0;
    }

    size_t count = 0;
    const char *from = text;
    while (true) {
        const char *found = strstr(from, word);
        if (found == NULL) {
            break;
        }
        count++;
        from = found + word_length;
    }
    return count;
}

int main(void) {
    const char *text = "the cat and the hat sat on the mat";
    const char *words[] = {"the", "at", "dog", ""};

    for (size_t i = 0; i < 4; i++) {
        printf("\"%s\": %zu\n", words[i], count_occurrences(text, words[i]));
    }
    printf("\"aa\" in \"aaaaa\": %zu\n", count_occurrences("aaaaa", "aa"));
    return 0;
}
```

    "the": 3
    "at": 4
    "dog": 0
    "": 0
    "aa" in "aaaaa": 2

Hitungan `"at"` termasuk `at` di dalam `cat`, `hat`, `sat` dan `mat`:
`strstr` mencari teks, bukan kata utuh. Di `aaaaa`, temuannya ada di
posisi 0 dan 2; di posisi 4 hanya tersisa satu `a`.

**Kesalahan umum.**

- Tidak memeriksa kata kosong. `strstr(from, "")` mengembalikan `from`,
  dan `from + 0` adalah `from` lagi: loop-nya tidak pernah berhenti.
- Melanjutkan di `found + 1`. Temuannya lalu bisa tumpang tindih, dan
  `aa` di `aaaaa` terhitung 4.
- Mencari dari `text` setiap putaran dan bukan dari `from`. Temuan
  pertama ditemukan lagi dan lagi.

## Soal 4 — Baris pengaturan

**Soal.** Pecah baris di `;` dan setiap field di `=`, tanpa `strtok`
dan tanpa mengubah barisnya.

**Cara berpikir.** Loop luarnya adalah pemecahan dari
`exercises/28/05-split.c` dengan `;`. Setiap field adalah awal dan
panjang. Field bukan string tersendiri: ujungnya hanya ditandai oleh
panjangnya. Jadi pencarian `=` harus tetap di dalamnya. `strchr` hanya
berhenti di `'\0'`, dan pada field `color` ia akan menemukan `=` milik
`home=Bandung`. `memchr(start, '=', length)` dari `<string.h>` melihat
tepat `length` karakter dan mengembalikan pointer atau `NULL`, seperti
`strchr`.

**Solusi yang dikerjakan.**

```c
// Homework 28, problem 4 -- solution.
//
// The outer split is the one from exercises/28/05-split.c. A field is
// not a string on its own (it does not end with '\0'), so print_setting
// cannot use strchr on it: strchr would run past the field into the
// next ones. It looks for '=' with memchr, which searches only the
// given number of characters.

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

void print_setting(const char *start, size_t length) {
    if (length == 0) {
        return;
    }
    const char *equals = memchr(start, '=', length);
    if (equals == NULL) {
        printf("no value: %.*s\n", (int) length, start);
        return;
    }
    size_t key_length = equals - start;
    size_t value_length = length - key_length - 1;
    printf("%.*s -> %.*s\n", (int) key_length, start, (int) value_length, equals + 1);
}

int main(void) {
    const char *line = "name=Budi;level=3;class=mage;;color;home=Bandung";
    const char *start = line;

    while (true) {
        const char *semicolon = strchr(start, ';');
        if (semicolon == NULL) {
            print_setting(start, strlen(start));
            break;
        }
        print_setting(start, semicolon - start);
        start = semicolon + 1;
    }
    return 0;
}
```

    name -> Budi
    level -> 3
    class -> mage
    no value: color
    home -> Bandung

Key-nya berjalan dari `start` sampai `equals`, dan value-nya dari
`equals + 1` sampai ujung field. Panjangnya adalah sisa sesudah key dan
`=`: `length - key_length - 1`. Keduanya dicetak dengan `%.*s`, yang
butuh `int`, karena itu ada cast-nya. Field kosong di antara `;;`
panjangnya 0 dan langsung kembali.

**Kesalahan umum.**

- `strchr(start, '=')` di `print_setting`. `color` tercetak sebagai key
  dengan value `Bandung`, dan bagian key-nya berlanjut ke field
  berikutnya.
- Menyalin barisnya ke array dan memakai `strtok`. Output-nya sama di
  sini, tapi soalnya meminta baris yang tidak diubah, dan field kosong
  di tengah tidak akan terlihat.
- Melupakan field sesudah `;` terakhir. `home -> Bandung` tidak ada.

## Tantangan — Mengurutkan kata

**Soal.** Pecah baris menjadi kata di tempat, simpan pointer ke
kata-katanya, dan urutkan pointer-nya.

**Cara berpikir.** Telusuri barisnya dengan pointer dan ingat apakah
karakter sebelumnya bagian dari kata, seperti `count_words` di PR Bab
25. Di spasi, tulis `'\0'`: itu mengakhiri kata sebelumnya. Di
karakter bukan spasi pertama sesudah spasi, sebuah kata dimulai: simpan
alamatnya. Setiap pointer yang disimpan lalu menunjuk ke string yang
utuh di dalam `line`. Urutkan seperti di
`exercises/28/08-sort-strings.c`.

**Solusi yang dikerjakan.**

```c
// Homework 28, challenge -- solution.
//
// in_word says whether the previous character belonged to a word. A
// word starts at a character that is not a space after a space (or at
// the start); its address goes into words. Every space becomes '\0',
// which ends the word before it. The pointers point into line, so line
// must stay alive while words is used. qsort moves only the pointers.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int compare_words(const void *a, const void *b) {
    char *const *left = a;
    char *const *right = b;
    return strcmp(*left, *right);
}

int main(void) {
    char line[100] = "";
    char *words[20] = {NULL};
    const size_t CAPACITY = sizeof(words) / sizeof(words[0]);
    size_t count = 0;

    printf("Line: ");
    if (fgets(line, sizeof line, stdin) == NULL) {
        printf("\n");
        return 1;
    }
    line[strcspn(line, "\n")] = '\0';

    bool in_word = false;
    for (char *p = line; *p != '\0'; p++) {
        if (*p == ' ') {
            *p = '\0';
            in_word = false;
        } else if (!in_word) {
            if (count == CAPACITY) {
                puts("Too many words.");
                break;
            }
            words[count] = p;
            count++;
            in_word = true;
        }
    }

    qsort(words, count, sizeof(words[0]), compare_words);

    printf("%zu words:", count);
    for (size_t i = 0; i < count; i++) {
        printf(" %s", words[i]);
    }
    printf("\n");
    return 0;
}
```

    Line: the quick brown fox jumps over the lazy dog
    9 words: brown dog fox jumps lazy over quick the the

Elemennya di sini `char *`, bukan `const char *`, karena menunjuk ke
dalam `line`, yang diubah program. Fungsi pembanding menerima pointer
ke elemen itu, `char *const *`. Hanya pointer-nya yang berpindah;
`line` menyimpan kata-katanya di tempat lama, masing-masing diakhiri
`'\0'` sendiri.

Inilah yang dikerjakan `strtok` di dalamnya, bedanya state-nya ada di
variabel lokal yang bisa kamu lihat.

**Kesalahan umum.**

- Menyimpan pointer di setiap karakter bukan spasi. Setiap huruf memulai
  "kata": `uick`, `ick`, `ck` dan seterusnya.
- `strcmp(a, b)` di fungsi pembanding. Yang dibandingkan adalah byte
  pointer-nya, dan kata-katanya keluar dengan urutan tanpa arti.
- Memeriksa kapasitas sesudah menyimpan. Pointer ke-21 ditulis ke
  `words[20]`, yang tidak ada.
- Memecah sebelum membuang `'\n'`. Kata terakhir lalu diakhiri baris
  baru dan diurutkan di tempat yang salah.

## Selesai?

Sekarang kamu bisa membedakan array `char` dari pointer ke teks,
melindungi literal dengan `const`, mencari dengan `strchr`, `strrchr`
dan `strstr`, memecah teks tanpa `strtok`, menyimpan dan mengurutkan
daftar string, dan menyusun teks di sebuah offset. Bab berikutnya,
**Memori dinamis**, mengambil memori saat program berjalan, untuk data
yang ukurannya tidak diketahui sebelumnya: daftar yang bertambah,
salinan setiap nama, baris sepanjang apa pun.
