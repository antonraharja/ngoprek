# 15. Mendapatkan input — Solusi PR

File solusi `.go` ada di `exercises/15/homework/solutions/`.

## Soal 1 — Sapa dengan nama

**Soal.** Beri prompt, baca nama, sapa dengan tanda seru.

**Cara berpikir.** Buat reader, cetak prompt, baca barisnya, rapikan, lalu cetak sapaan.
Tanda seru ada di dalam string, setelah variabel.

**Solusi yang dikerjakan.**

```go
package main

import (
	"bufio"
	"fmt"
	"os"
	"strings"
)

func main() {
	reader := bufio.NewReader(os.Stdin)

	fmt.Print("First name: ")
	text, _ := reader.ReadString('\n')
	name := strings.TrimSpace(text)

	fmt.Println("Hello, " + name + "!")
}
```

**Kesalahan umum.**

- Lupa `strings.TrimSpace`. Akhiran baris tetap ada di dalam nama, sehingga `!` jatuh ke
  baris di bawahnya.
- Lupa spasi di akhir prompt. `"First name:"` membuat kursor menempel pada titik dua;
  `"First name: "` memberi ruang.
- Menulis `"\n"`, bukan `'\n'`. `ReadString` meminta satu karakter, dengan tanda kutip
  tunggal, dan Go berhenti dengan error `cannot use` pada bentuk bertanda kutip ganda.

## Soal 2 — Jumlah dan rata-rata dua angka

**Soal.** Baca dua angka; cetak `a + b = c`, lalu rata-ratanya dengan satu angka di
belakang koma.

**Cara berpikir.** Dua prompt, dua pembacaan, masing-masing dirapikan dan dikonversi dengan
`strconv.Atoi`. Pembacaan pertama mendeklarasikan `text` dengan `:=` dan pembacaan kedua
memakainya lagi dengan `=`. Jumlahnya berupa int. Rata-ratanya adalah jumlah dibagi 2,
tapi `7 / 2` di antara dua int hasilnya `3`, seperti yang ditunjukkan Bab 13. Jadi
konversi jumlahnya ke float64 sebelum membagi, lalu cetak dengan `%.1f`.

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

	fmt.Print("First number:  ")
	text, _ := reader.ReadString('\n')
	a, _ := strconv.Atoi(strings.TrimSpace(text))

	fmt.Print("Second number: ")
	text, _ = reader.ReadString('\n')
	b, _ := strconv.Atoi(strings.TrimSpace(text))

	c := a + b
	fmt.Printf("%d + %d = %d\n", a, b, c)

	average := float64(c) / 2
	fmt.Printf("Average: %.1f\n", average)
}
```

Run ini mengetik `3` dan `4`.

Input:

```text
3
4
```

Output:

    First number:  3
    Second number: 4
    3 + 4 = 7
    Average: 3.5

**Kesalahan umum.**

- Menulis `average := c / 2`. Keduanya int, jadi bagian desimalnya dibuang dan `3` dan
  `4` memberikan `3`. Dengan `%.1f`, Go lalu mencetak `%!f(int=3)`, karena `%.1f`
  butuh float64.
- Menulis `float64(c / 2)`. Pembagiannya tetap berjalan lebih dulu, di antara int, jadi
  hasilnya `3.0`. Konversi sebelum membagi: `float64(c) / 2`.
- Melewati `strings.TrimSpace`. Setiap `strconv.Atoi` lalu melihat akhiran baris dan
  memberikan `0`, sehingga output-nya `0 + 0 = 0`.
- Menulis `text, _ := reader.ReadString('\n')` untuk pembacaan kedua. Go berhenti dengan
  `no new variables on left side of :=`.

## Soal 3 — Tahun menuju pensiun

**Soal.** Hitung `65 - age` dan cetak kalimat berlabel.

**Cara berpikir.** Prompt, baca, rapikan, konversi, kurangi, cetak. Perhatikan urutannya:
`65 - age`, bukan `age - 65`.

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

	fmt.Print("Your current age: ")
	text, _ := reader.ReadString('\n')
	age, _ := strconv.Atoi(strings.TrimSpace(text))

	yearsLeft := 65 - age
	fmt.Printf("You have %d years until retirement.\n", yearsLeft)
}
```

**Kesalahan umum.**

- Menulis `age - 65`, yang mencetak angka negatif untuk semua orang di bawah 65.
  Pengurangan tidak komutatif — urutan berpengaruh.
- Menganggap hasil dari input yang salah sebagai umur. Mengetik `abc` membuat `age`
  bernilai `0`, jadi program mencetak `You have 65 years until retirement.` tanpa tanda
  bahwa ada yang salah.

## Tantangan — BMI

**Soal.** Minta tinggi dan berat (desimal), hitung BMI, cetak dengan satu angka desimal.

**Cara berpikir.** Dua prompt, dua pembacaan, keduanya melalui `strconv.ParseFloat` karena
nilainya punya titik desimal. `weight / (height * height)` menghasilkan float64; `%.1f`
menampilkan satu angka setelah titik desimal.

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

	fmt.Print("Height in metres (e.g. 1.78): ")
	text, _ := reader.ReadString('\n')
	height, _ := strconv.ParseFloat(strings.TrimSpace(text), 64)

	fmt.Print("Weight in kg (e.g. 72.5):     ")
	text, _ = reader.ReadString('\n')
	weight, _ := strconv.ParseFloat(strings.TrimSpace(text), 64)

	bmi := weight / (height * height)
	fmt.Printf("BMI: %.1f\n", bmi)
}
```

Run ini mengetik `1.78` dan `72.5`.

Input:

```text
1.78
72.5
```

Output:

    Height in metres (e.g. 1.78): 1.78
    Weight in kg (e.g. 72.5):     72.5
    BMI: 22.9

**Kesalahan umum.**

- Memakai `strconv.Atoi`, bukan `strconv.ParseFloat`. Tinggi seperti `1.78` bukan bilangan
  bulat, jadi `strconv.Atoi` memberikan `0`. Membagi int dengan int nol menghentikan
  program dengan `panic: runtime error: integer divide by zero`.
- Mengetik huruf untuk tinggi. `strconv.ParseFloat` memberikan `0`, dan BMI tercetak
  sebagai `+Inf`, cara Go menampilkan float64 yang dibagi nol.
- Lupa tanda kurung pada `height * height`. Tanpa tanda kurung,
  `weight / height * height` berjalan dari kiri ke kanan: bagi dengan tinggi, lalu kalikan
  lagi dengan tinggi — tingginya saling menghapus dan kamu mendapatkan berat lagi.
- Memasukkan tinggi dalam sentimeter (seperti `178`), bukan meter (`1.78`). BMI memakai
  meter, seperti yang disebut prompt.

## Selesai?

Semua bab Bagian 3 sudah selesai. Mini-proyeknya — [Lembar Karakter](project-02-character-sheet.html)
— memakai semua yang ada di Bab 11 sampai 15.
