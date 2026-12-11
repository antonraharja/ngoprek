# 16. if, else dan switch — Solusi PR

File solusi `.c` ada di `exercises/16/homework/solutions/`.

## Soal 1 — Genap atau ganjil

**Soal.** Baca sebuah bilangan bulat; katakan apakah genap atau ganjil,
atau bahwa itu bukan angka.

**Cara berpikir.** Dua keputusan, berurutan. Pertama: apakah barisnya
berisi angka? `sscanf` menjawabnya lewat nilai kembaliannya, jadi
pemanggilannya langsung masuk ke kondisi. Kedua: apakah angkanya genap?
Sebuah angka genap kalau `n % 2` bernilai `0`. Uji terhadap `0`, bukan
`1`: untuk bilangan ganjil negatif seperti `-3`, `n % 2` bernilai `-1`
(Bab 12), jadi tes `== 1` akan menyebutnya genap.

**Solusi yang dikerjakan.**

```c
// Homework 16, problem 1 -- solution.
//
// sscanf returns how many values it filled. Anything other than 1
// means the line held no number at the start. For a negative odd
// number, n % 2 is -1, not 1, so the test asks whether it is 0.

#include <stdio.h>

int main(void) {
    char line[50] = "";
    int n = 0;

    printf("Whole number: ");
    fgets(line, sizeof line, stdin);

    if (sscanf(line, "%d", &n) != 1) {
        puts("That is not a whole number.");
    } else if (n % 2 == 0) {
        printf("%d is even.\n", n);
    } else {
        printf("%d is odd.\n", n);
    }
    return 0;
}
```

    Whole number: 14
    14 is even.

    Whole number: -3
    -3 is odd.

    Whole number: abc
    That is not a whole number.

**Kesalahan umum.**

- `if (n % 2 == 1)` untuk ganjil, dengan genap di `else`. `-3` lalu
  mencetak `-3 is even.`
- `if (n % 2 = 0)`. GCC berhenti dengan `lvalue required as left operand
  of assignment`: `n % 2` adalah nilai, bukan variabel, jadi tidak bisa
  diberi nilai.
- Memakai `atoi` tanpa pemeriksaan. `abc` lalu mencetak `0 is even.`

## Soal 2 — Gerbang level

**Soal.** Empat kombinasi level dan kunci, empat pesan, hanya dengan
`if` dan `else`.

**Cara berpikir.** Gambarkan sebagai dua pertanyaan. Pertama: apakah
level-nya cukup tinggi? Lalu, di masing-masing sisi jawabannya, tanyakan
soal kunci. Hasilnya sebuah `if` di dalam setiap blok `if` luar, dan
setiap dari keempat jalurnya berakhir di satu `puts`. Sebuah `bool`
sudah berisi benar atau salah, jadi `if (has_key)` tidak butuh
perbandingan. Bab 17 menulis keputusan yang sama dengan `&&`, dalam
baris yang lebih sedikit.

**Solusi yang dikerjakan.**

```c
// Homework 16, problem 2 -- solution.
//
// The outer if splits on the level, the inner ifs split on the key.
// Each of the four combinations ends in exactly one puts.

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    int level = 12;
    bool has_key = false;

    if (level >= 10) {
        if (has_key) {
            puts("You can enter the dungeon.");
        } else {
            puts("Missing the key.");
        }
    } else {
        if (has_key) {
            puts("Level too low.");
        } else {
            puts("Level too low and missing the key.");
        }
    }
    return 0;
}
```

Dengan `level = 12` dan `has_key = false`, output-nya:

    Missing the key.

**Kesalahan umum.**

- Hanya menguji `level >= 10` lalu `has_key` dalam dua `if` terpisah.
  Level rendah tanpa kunci lalu mencetak dua baris, bukan satu.
- Menguji `level > 10`. Level 10 lalu dianggap terlalu rendah, padahal
  soalnya menyebut "paling sedikit 10".
- Menulis `if (has_key == true)`. Ini berjalan, tapi membandingkan
  jawaban ya/tidak dengan ya; `if (has_key)` mengatakan hal yang sama.

## Soal 3 — Nilai dengan switch

**Soal.** Periksa rentangnya, lalu pilih hurufnya dengan `switch` pada
`score / 10`.

**Cara berpikir.** `switch` butuh konstanta, bukan rentang seperti "80
sampai 89". Pembagian bilangan bulat mengubah setiap rentang sepuluh
menjadi satu angka: setiap nilai dari 80 sampai 89 memberikan `8`.
Setelah pemeriksaan rentang, hanya 0 sampai 10 yang mungkin.
`100 / 10` adalah `10`, yang juga A, jadi `case 10:` dan `case 9:`
ditumpuk di atas baris yang sama. Semua di bawah 6 adalah F, yaitu
`default`.

Pemeriksaan rentangnya punya dua kondisi yang mencetak pesan yang sama.
Di sini keduanya jadi dua cabang rantai; Bab 17 menggabungkannya menjadi
satu dengan `||`.

**Solusi yang dikerjakan.**

```c
// Homework 16, problem 3 -- solution.
//
// Integer division drops the last digit: 73 / 10 is 7. That leaves
// eleven possible values, 0 to 10, which a switch can list. 100 / 10
// is 10, so case 10 shares the A with case 9. The range check comes
// first, so -5 or 250 never reach the switch.

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";

    printf("Score: ");
    fgets(line, sizeof line, stdin);
    int score = atoi(line);

    if (score < 0) {
        puts("Score must be from 0 to 100.");
    } else if (score > 100) {
        puts("Score must be from 0 to 100.");
    } else {
        switch (score / 10) {
        case 10:
        case 9:
            puts("Grade: A");
            break;
        case 8:
            puts("Grade: B");
            break;
        case 7:
            puts("Grade: C");
            break;
        case 6:
            puts("Grade: D");
            break;
        default:
            puts("Grade: F");
            break;
        }
    }
    return 0;
}
```

    Score: 73
    Grade: C

    Score: 100
    Grade: A

    Score: 101
    Score must be from 0 to 100.

**Kesalahan umum.**

- Lupa `case 10:`. Nilai 100 lalu jatuh ke `default` dan mendapat F.
- Menghilangkan sebuah `break`. GCC memberi warning `this statement may
  fall through`, dan nilai A juga mencetak `Grade: B`.
- Menulis `case score >= 90:`. Sebuah case butuh konstanta; GCC berhenti
  dengan `case label does not reduce to an integer constant`.
- Melewatkan pemeriksaan rentang. Nilai `250` memberikan `25`, yang
  masuk ke `default` dan mencetak F.

## Soal 4 — Perbaiki toko

**Soal.** Empat warning, tiga jenis kesalahan; perbaiki supaya tokonya
bisa menjual.

**Cara berpikir.** Compile dulu, lalu tangani warning-nya satu per satu,
dari atas ke bawah:

    exercises/16/homework/04-fix-the-shop.c:33:14: warning: comparison with string literal results in unspecified behavior [-Waddress]
    exercises/16/homework/04-fix-the-shop.c:35:21: warning: comparison with string literal results in unspecified behavior [-Waddress]
    exercises/16/homework/04-fix-the-shop.c:39:9: warning: suggest parentheses around assignment used as truth value [-Wparentheses]
    exercises/16/homework/04-fix-the-shop.c:45:13: warning: this statement may fall through [-Wimplicit-fallthrough=]

1. Baris 33 dan 35 membandingkan `item` dengan `==`. Itu membandingkan
   tempat di memori, tidak pernah teksnya, jadi `price` tetap 0. Pakai
   `strcmp(...) == 0`.
2. Baris 39 mengisi `price` dengan 0, bukan membandingkan. Nilai
   assignment-nya 0, jadi kondisinya selalu salah: toko tidak pernah
   bilang "Not for sale", dan mencetak `Price: 0` untuk setiap barang.
3. Baris 45 adalah kasus koin, yang tidak punya `break`. Membayar dengan
   koin juga akan mencetak `Paid with gems.`

Sebelum diperbaiki, `sword` dan `g` mencetak:

    Price: 0
    Paid with gems.

**Solusi yang dikerjakan.**

```c
// Homework 16, problem 4 -- solution.
//
// Three fixes: strcmp(...) == 0 compares the text of two strings,
// == compares instead of = assigning, and a break ends case 'c'
// so it does not run on into case 'g'.

#include <stdio.h>
#include <string.h>

int main(void) {
    char item[50] = "";
    char line[50] = "";
    int price = 0;

    printf("Item (potion, sword): ");
    fgets(item, sizeof item, stdin);
    item[strcspn(item, "\n")] = '\0';

    printf("Pay with (c)oins or (g)ems: ");
    fgets(line, sizeof line, stdin);
    char method = line[0];

    if (strcmp(item, "potion") == 0) {
        price = 5;
    } else if (strcmp(item, "sword") == 0) {
        price = 15;
    }

    if (price == 0) {
        puts("Not for sale.");
    } else {
        printf("Price: %d\n", price);
        switch (method) {
        case 'c':
            puts("Paid with coins.");
            break;
        case 'g':
            puts("Paid with gems.");
            break;
        default:
            puts("Unknown payment.");
            break;
        }
    }
    return 0;
}
```

    Item (potion, sword): potion
    Pay with (c)oins or (g)ems: c
    Price: 5
    Paid with coins.

**Kesalahan umum.**

- Menulis `if (strcmp(item, "potion"))` tanpa `== 0`. `strcmp`
  memberikan 0 untuk string yang sama, dan 0 berarti salah, jadi
  kondisi ini benar untuk setiap barang *kecuali* `potion`.
- Membungkam warning kedua dengan `if ((price = 0))`. Warning-nya hilang,
  bug-nya tetap.
- Menghapus baris `strcspn`. `item` lalu berisi `"sword\n"` dan tidak
  ada yang dijual.

## Tantangan — Kalkulator

**Soal.** Baca `a op b` dari satu baris, periksa, hitung dengan
`switch`, tolak pembagian dengan nol.

**Cara berpikir.** Tiga langkah, masing-masing bergantung pada langkah
sebelumnya:

1. Apakah `sscanf` mengisi ketiganya? Kalau tidak, sisanya tidak ada
   artinya.
2. Operator yang mana? `char` adalah bilangan bulat, jadi `switch` bisa
   dipakai. Setiap operator mendapat satu case, dan sisanya masuk ke
   `default`.
3. Hanya di dalam case `/` dan `%`: apakah `b` nol? `if` di dalam `case`
   tidak masalah; `break` datang setelah seluruh `if`/`else`.

Di format `"%d %c %d"`, spasi sebelum `%c` itu penting. `%d` melewati
spasi dengan sendirinya, `%c` tidak: ia akan mengambil spasi sebagai
operator. Spasi di format melewati spasi apa pun lebih dulu, jadi
`12 / 4` dan `12/4` sama-sama berjalan. Untuk mencetak tanda `%`, format
string butuh `%%`.

**Solusi yang dikerjakan.**

```c
// Homework 16, challenge -- solution.
//
// One sscanf takes all three parts. The space before %c in the
// format skips any spaces before the operator. The switch picks the
// operation; inside the / and % cases an if checks the divisor first,
// because dividing an int by zero stops the program.

#include <stdio.h>

int main(void) {
    char line[50] = "";
    int a = 0;
    int b = 0;
    char op = ' ';

    printf("Calculation: ");
    fgets(line, sizeof line, stdin);

    if (sscanf(line, "%d %c %d", &a, &op, &b) != 3) {
        puts("Type a number, an operator and a number, such as 12 / 4.");
    } else {
        switch (op) {
        case '+':
            printf("%d + %d = %d\n", a, b, a + b);
            break;
        case '-':
            printf("%d - %d = %d\n", a, b, a - b);
            break;
        case '*':
            printf("%d * %d = %d\n", a, b, a * b);
            break;
        case '/':
            if (b == 0) {
                puts("Cannot divide by zero.");
            } else {
                printf("%d / %d = %d\n", a, b, a / b);
            }
            break;
        case '%':
            if (b == 0) {
                puts("Cannot divide by zero.");
            } else {
                printf("%d %% %d = %d\n", a, b, a % b);
            }
            break;
        default:
            printf("Unknown operator '%c'.\n", op);
            break;
        }
    }
    return 0;
}
```

    Calculation: 12 / 4
    12 / 4 = 3

    Calculation: 5 * -2
    5 * -2 = -10

    Calculation: 7 % 0
    Cannot divide by zero.

    Calculation: 3 ^ 2
    Unknown operator '^'.

    Calculation: abc
    Type a number, an operator and a number, such as 12 / 4.

**Kesalahan umum.**

- `"%d%c%d"` tanpa spasi. `12 / 4` lalu membaca spasi sebagai operator,
  dan `/` menghentikan `%d` kedua: `sscanf` mengembalikan 2.
- Memeriksa `b == 0` sebelum `switch`, untuk semua operator. `5 + 0`
  lalu ditolak, padahal itu penjumlahan yang wajar.
- `case "+":` dengan tanda kutip ganda. Itu string, bukan `char`; GCC
  berhenti dengan `pointers are not permitted as case values`.
- `printf("%d % %d = %d\n", ...)` dengan satu `%`. GCC memberi warning
  `conversion lacks type at end of format`, dan output-nya salah.

## Selesai?

Lanjut ke [Bab 17 — Logika boolean lebih dalam](17-boolean-logic.html),
yang menggabungkan kondisi dengan `&&`, `||`, dan `!`.
