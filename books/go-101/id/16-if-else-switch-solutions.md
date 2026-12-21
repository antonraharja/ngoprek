# 16. if, else, dan switch — Solusi PR

File solusi `.go` ada di `exercises/16/homework/solutions/`.

## Soal 1 — Genap atau ganjil

**Soal.** Baca sebuah angka; cetak `even` atau `odd`.

**Cara berpikir.** `n % 2` bernilai `0` untuk bilangan genap. Selain itu ganjil. Satu `if`
dan satu `else`.

**Solusi yang dikerjakan.**

```go
package main

import (
	"bufio"
	"fmt"
	"os"
	"strconv"
	"strings"
)

func main() {
	reader := bufio.NewReader(os.Stdin)

	fmt.Print("Enter a whole number: ")
	text, _ := reader.ReadString('\n')
	n, _ := strconv.Atoi(strings.TrimSpace(text))

	if n%2 == 0 {
		fmt.Println("even")
	} else {
		fmt.Println("odd")
	}
}
```

Run ini mengetik `7`.

Input:

```text
7
```

Output:

    Enter a whole number: 7
    odd

**Kesalahan umum.**

- Menulis `if n%2 = 0 {`. Satu `=` adalah penugasan, dan Go berhenti dengan `syntax error:
  cannot use assignment (n % 2) = 0 as value`.
- Mengetes `n%2 == 1` untuk ganjil. Ini hanya benar untuk bilangan positif, karena `-3 % 2`
  memberikan `-1`. Mengetes terhadap `0` benar untuk semua bilangan bulat.
- Lupa mengonversi. `%` butuh int, jadi teks dari `ReadString` harus melewati
  `strconv.Atoi` dulu. Mengetik `abc` memberikan `0`, seperti peringatan Bab 15, dan
  program mencetak `even`.

## Soal 2 — Gerbang level

**Soal.** Pesan yang berbeda tergantung syarat mana yang gagal dipenuhi pemain.

**Cara berpikir.** Dua bool memberikan empat kombinasi, dan hanya satu yang baik. Tulis
masing-masing dengan `else if`:

- keduanya oke → masuk
- keduanya salah → "Level too low and missing the key."
- level rendah, kunci oke → "Level too low."
- level oke, kunci tidak ada → "Missing the key."

Urutan cabang itu penting: tangani kegagalan yang *paling spesifik* lebih dulu.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

func main() {
	level := 12
	hasKey := true

	if level >= 10 && hasKey {
		fmt.Println("You can enter the dungeon.")
	} else if level < 10 && !hasKey {
		fmt.Println("Level too low and missing the key.")
	} else if level < 10 {
		fmt.Println("Level too low.")
	} else {
		fmt.Println("Missing the key.")
	}
}
```

Output:

    You can enter the dungeon.

Kegagalan gabungan diperiksa *sebelum* kegagalan tunggal. Kalau `else if level < 10` lebih
dulu, kasus gabungan akan tertelan, dan pesannya tidak akan pernah muncul.

**Kesalahan umum.**

- Menulis kata `and` atau `or`. Go memakai `&&` dan `||`, dan
  `if level >= 10 and hasKey {` berhenti dengan
  `syntax error: unexpected name and, expected {`.
- Lupa bahwa `!hasKey` berarti *kuncinya tidak ada*. Ucapkan dengan suara keras: "tidak
  punya kunci".

## Soal 3 — Huruf nilai

**Soal.** A/B/C/D/F standar berdasarkan batas nilai.

**Cara berpikir.** Setiap case memeriksa batas tertinggi yang belum tertangkap. Di dalam
`switch`, begitu satu case cocok, sisanya dilewati.

**Solusi yang dikerjakan.**

```go
package main

import (
	"bufio"
	"fmt"
	"os"
	"strconv"
	"strings"
)

func main() {
	reader := bufio.NewReader(os.Stdin)

	fmt.Print("Score (0-100): ")
	text, _ := reader.ReadString('\n')
	score, _ := strconv.Atoi(strings.TrimSpace(text))

	switch {
	case score >= 90:
		fmt.Println("Grade: A")
	case score >= 80:
		fmt.Println("Grade: B")
	case score >= 70:
		fmt.Println("Grade: C")
	case score >= 60:
		fmt.Println("Grade: D")
	default:
		fmt.Println("Grade: F")
	}
}
```

Run ini mengetik `85`.

Input:

```text
85
```

Output:

    Score (0-100): 85
    Grade: B

**Kesalahan umum.**

- Menulis kondisi dari rendah ke tinggi. Menaruh `score >= 60` lebih dulu menangkap setiap
  nilai lulus, termasuk 95, dan memberi semuanya D.
- Memakai `>`, bukan `>=`. Nilai tepat 90 seharusnya A, bukan B.
- Menulis `switch score {` dengan kondisi di dalam case. Kondisi butuh `switch` tanpa
  nilai.

## Tantangan — Terbesar dari tiga

**Soal.** Tiga angka, hanya dengan `if`, perbandingan, dan `&&`. Cetak yang terbesar.

**Cara berpikir.** Bandingkan berpasangan. `a >= b` dan `a >= c` berarti `a` terbesar,
atau seri untuk yang terbesar. `>=` (bukan `>`) menangani nilai seri: kalau `a` sama
dengan `b` dan keduanya mengalahkan `c`, cabang pertama menang dan mencetak `a`.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

func main() {
	a := 7
	b := 12
	c := 12

	if a >= b && a >= c {
		fmt.Println(a)
	} else if b >= c {
		fmt.Println(b)
	} else {
		fmt.Println(c)
	}
}
```

Output:

    12

Telusuri dengan `a := 7`, `b := 12`, `c := 12`:

- `a >= b`? `7 >= 12` salah. Cabang pertama dilewati.
- `b >= c`? `12 >= 12` benar. Mencetak `12`.

Untuk `a := 12`, `b := 12`, `c := 5`:

- `a >= b`? `12 >= 12` benar.
- `a >= c`? `12 >= 5` benar.
- Keduanya benar, jadi cetak `a`, `12`. Selesai.

**Kesalahan umum.**

- Memakai `>`, bukan `>=`. Dengan `a := 12`, `b := 12`, `c := 5`, cabang pertama kini
  salah. Nilai yang benar tetap tercetak, tetapi hanya karena cabang berikutnya kebetulan
  menangkapnya, sehingga logikanya lebih sulit diikuti.

## Selesai?

Bab berikutnya, **Logika boolean secara mendalam**, membahas `&&`, `||`, dan `!` secara
lengkap, serta aturan bahwa hanya bool yang boleh masuk ke `if`. Sesudah itu
ada **loop**, cara lain untuk membuat program melakukan hal yang berbeda setiap kali
dijalankan.
