# 20. Pola loop — Solusi PR

File solusi `.go` ada di `exercises/20/homework/solutions/`.

## Soal 1 — Faktorial

**Soal.** Kalikan 1 sampai 5.

**Cara berpikir.** Akumulasi, tetapi dengan `*=`, bukan `+=`. Mulai hasil kali dari `1`.
Kalau mulai dari `0`, jawabannya `0`, karena apa pun dikali nol adalah nol.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

func main() {
	product := 1
	for i := 1; i <= 5; i++ {
		product *= i
	}
	fmt.Println(product)
}
```

Output:

    120

## Soal 2 — Hitung kelipatan

**Soal.** Hitung angka dari 1 sampai 50 yang habis dibagi 7.

**Cara berpikir.** Pola hitung: pemeriksaannya `i%7 == 0`, dan penghitungannya `hits++`.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

func main() {
	hits := 0
	for i := 1; i <= 50; i++ {
		if i%7 == 0 {
			hits++
		}
	}
	fmt.Println(hits)
}
```

Yang dihitung adalah 7, 14, 21, 28, 35, 42, dan 49.

Output:

    7

## Soal 3 — Pangkat tiga besar pertama

**Soal.** Temukan angka pertama dari 1 sampai 20 yang pangkat tiganya di atas `limit`,
atau katakan bahwa tidak ada.

**Cara berpikir.** Pola cari. `first` mulai dari `-1`, nilai yang tidak mungkin menjadi
jawaban, dan loop berhenti di kecocokan pertama. Bagian barunya ada di akhir: loop bisa
selesai tanpa kecocokan. Setelah loop, `first` memberi tahu kasus mana yang terjadi.
Kalau masih `-1`, tidak ada yang cocok; kalau tidak, isinya adalah jawabannya.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

func main() {
	limit := 1000

	first := -1
	for i := 1; i <= 20; i++ {
		if i*i*i > limit {
			first = i
			break
		}
	}

	if first == -1 {
		fmt.Println("No number up to 20 has a cube over", limit)
	} else {
		fmt.Println(first, "cubed is", first*first*first)
	}
}
```

Dengan `limit := 1000`, 10 × 10 × 10 tepat 1000, yang tidak *di atas* 1000, jadi
jawabannya 11.

Output:

    11 cubed is 1331

Dengan `limit := 10000`, 20 × 20 × 20 hanya 8000, jadi loop berakhir tanpa kecocokan.

Output:

    No number up to 20 has a cube over 10000

**Kesalahan umum.**

- Mencetak `first` tanpa memeriksanya. Dengan `limit := 10000` program lalu mencetak
  `-1 cubed is -1`.
- Lupa `break`, sehingga loop terus berjalan dan `first` berakhir di kecocokan terakhir,
  20, bukan yang pertama.
- Menulis `i*i*i >= limit`. Dengan `limit := 1000` itu berhenti di 10, yang pangkat
  tiganya sama dengan limit, bukan di atasnya.

## Tantangan — Bilangan genap terbesar

**Soal.** Baca angka sampai `done`, lalu cetak berapa banyak angkanya dan bilangan genap
terbesarnya.

**Cara berpikir.** Tiga pola dalam satu loop. Loop-nya sendiri adalah pola sentinel: baca,
periksa `done`, lalu konversi. Setiap angka dihitung. Angka genap melewati "mencari nilai
terbesar": simpan yang terbesar sejauh ini dan ganti kalau datang yang lebih besar.
Jebakannya ada di nilai awal. Kalau `largestEven` mulai dari `0` dan semua bilangan genapnya
negatif, program melaporkan `0`, yang tidak pernah diketik siapa pun. Jadi sebuah tanda,
`foundEven`, menyatakan apakah sudah ada nilai terbesar. Bilangan genap pertama selalu
diambil; sesudah itu, hanya yang lebih besar yang menggantikannya.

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

	count := 0
	largestEven := 0
	foundEven := false

	for {
		fmt.Print("Number, or done: ")
		text, _ := reader.ReadString('\n')
		answer := strings.TrimSpace(text)
		if answer == "done" {
			break
		}

		n, _ := strconv.Atoi(answer)
		count++

		if n%2 == 0 {
			if !foundEven || n > largestEven {
				largestEven = n
				foundEven = true
			}
		}
	}

	fmt.Println(count, "numbers entered")
	if foundEven {
		fmt.Println("Largest even:", largestEven)
	} else {
		fmt.Println("No even numbers.")
	}
}
```

Run ini mengetik lima angka, lalu `done`.

Input:

```text
7
12
-4
30
18
done
```

Output:

    Number, or done: 7
    Number, or done: 12
    Number, or done: -4
    Number, or done: 30
    Number, or done: 18
    Number, or done: done
    5 numbers entered
    Largest even: 30

Kalau bilangan genapnya hanya negatif, seperti `-4` dan `-10`, program mencetak
`Largest even: -4`. Kalau tidak ada bilangan genap sama sekali, program mencetak
`No even numbers.`

**Kesalahan umum.**

- Memulai `largestEven` dari `0` tanpa tanda. Bilangan genap negatif lalu tidak pernah
  diambil, dan program melaporkan `Largest even: 0`.
- Menulis `count++` sebelum pemeriksaan `done`. Kata `done` lalu ikut dihitung, dan
  program melaporkan satu angka lebih banyak daripada yang diketik.
- Menulis `n%2 == 0 || n > largestEven` dalam satu kondisi. Angka ganjil yang lebih besar
  lalu menggantikan bilangan genap terbesarnya.

## Selesai?

Bab-bab Bagian 4 sudah selesai. Kamu bisa membuat cabang dengan `if` dan `switch`,
bernalar tentang benar dan salah dengan `&&`, `||`, dan `!`, mengulang dengan setiap
bentuk `for`, menyusun nested loop untuk kisi, dan memilih pola loop yang
tepat. Bagian 4 punya **dua** mini-proyek untuk menyatukannya: [Game Tebak
Angka](project-03-number-guess.html) dan
[Batu-Gunting-Kertas](project-rock-paper-scissors.html).
