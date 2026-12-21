# 21a. Error dan input — Solusi PR

File solusi `.go` ada di `exercises/21/homework/solutions/`.

## Soal 1 — Ya atau tidak

**Soal.** Fungsi pembaca yang hanya menerima `y` atau `n`, mengembalikan `bool`, dan
memberi tahu kalau input sudah habis.

**Cara berpikir.** Bentuknya sama dengan `readInt`: loop `for` yang memanggil `readLine`,
langsung meneruskan error-nya, dan kembali begitu mendapat jawaban yang baik. Bedanya
hanya pemeriksaannya. Dua baris `if` menangkap `y` dan `n` lalu kembali. Jawaban lain jatuh
ke pesan, dan loop-nya bertanya lagi. Di jalur error, nilai `bool`-nya tidak penting, jadi
kembalikan `false`.

**Solusi yang dikerjakan.**

```go
package main

import (
	"bufio"
	"fmt"
	"os"
	"strings"
)

var reader = bufio.NewReader(os.Stdin)

// readLine prints the prompt and gives back one trimmed line. The error is
// not nil when there is no more input.
func readLine(prompt string) (string, error) {
	fmt.Print(prompt)
	text, err := reader.ReadString('\n')
	line := strings.TrimSpace(text)
	if err != nil && line == "" {
		return "", err
	}
	return line, nil
}

// readYesNo asks until the answer is y or n. The error is not nil when there
// is no more input.
func readYesNo(prompt string) (bool, error) {
	for {
		line, err := readLine(prompt)
		if err != nil {
			return false, err
		}
		if line == "y" {
			return true, nil
		}
		if line == "n" {
			return false, nil
		}
		fmt.Println("Please type y or n.")
	}
}

func main() {
	save, err := readYesNo("Save the game? (y/n) ")
	if err != nil {
		fmt.Println("No more input.")
		return
	}

	if save {
		fmt.Println("Saved.")
	} else {
		fmt.Println("Not saved.")
	}
}
```

Sebuah sesi.

Input:

```text
maybe
y
```

Output:

    Save the game? (y/n) maybe
    Please type y or n.
    Save the game? (y/n) y
    Saved.

Run tanpa input sama sekali.

Output:

    Save the game? (y/n) No more input.

**Kesalahan umum.**

- Tidak menulis `for`, sehingga fungsinya hanya bertanya sekali. Setelah
  `Please type y or n.` fungsi ini sampai di ujungnya tanpa apa pun untuk dikembalikan,
  dan Go berhenti dengan `missing return`.
- Mengembalikan `false, nil` saat input habis. Maka `main` mencetak `Not saved.`, seolah
  pemain mengetik `n`.

## Soal 2 — Pemeriksaan PIN

**Soal.** Fungsi yang hanya mengembalikan `error`, dengan dua cara gagal yang berbeda.

**Cara berpikir.** Periksa satu aturan setiap kali, dan kembali begitu ada yang gagal,
seperti pemeriksaan penjaga di Bab 21. Panjangnya diperiksa lebih dulu, karena PIN yang
panjangnya salah tetap salah apa pun isinya. `fmt.Errorf` memasukkan panjangnya ke dalam
pesan. Nilai dari `strconv.Atoi` tidak dibutuhkan, hanya apakah berhasil, jadi `_` yang
menampungnya. Kalau kedua pemeriksaan lolos, kembalikan `nil`. Solusinya mencetak lewat
fungsi pembantu kecil, `report`, supaya `main` tetap tiga baris.

**Solusi yang dikerjakan.**

```go
package main

import (
	"errors"
	"fmt"
	"strconv"
)

func checkPIN(pin string) error {
	if len(pin) != 4 {
		return fmt.Errorf("PIN must have 4 digits, not %d", len(pin))
	}
	_, err := strconv.Atoi(pin)
	if err != nil {
		return errors.New("PIN must be a number")
	}
	return nil
}

func report(pin string) {
	err := checkPIN(pin)
	if err != nil {
		fmt.Printf("%s: %v\n", pin, err)
		return
	}
	fmt.Printf("%s: OK\n", pin)
}

func main() {
	report("1234") // 1234: OK
	report("12")   // 12: PIN must have 4 digits, not 2
	report("12ab") // 12ab: PIN must be a number
}
```

Output:

    1234: OK
    12: PIN must have 4 digits, not 2
    12ab: PIN must be a number

**Kesalahan umum.**

- Memeriksa dengan `strconv.Atoi` lebih dulu dan lupa panjangnya. `"12"` lalu lolos sebagai
  PIN yang baik.
- Menulis `errors.New("PIN must have 4 digits, not %d", len(pin))`. `errors.New` hanya
  menerima pesan, jadi Go berhenti dengan `too many arguments in call to errors.New`. Pakai
  `fmt.Errorf` untuk memasukkan nilai ke dalam pesan.
- Mengira `strconv.Atoi` menolak semua yang bukan digit. Fungsi ini menerima `+` atau `-`
  di depan, jadi `"+123"` lolos sebagai PIN yang baik. Itulah sebabnya pesannya mengatakan
  bahwa PIN harus berupa angka, bukan bahwa PIN hanya berisi digit.

## Tantangan — Persen

**Soal.** Fungsi yang mengembalikan angka dan error, dengan dua cara untuk gagal,
dan pemanggil yang memeriksa error-nya.

**Cara berpikir.** Ada tiga hasil, jadi ada tiga baris `return`. Periksa teks yang
salah lebih dulu, karena pemeriksaan rentang membutuhkan angka yang sungguhan.
Kalau berhasil, error-nya `nil`. Kalau gagal, angkanya tidak penting, jadi
kembalikan `0`.

**Solusi yang dikerjakan.**

```go
package main

import (
	"errors"
	"fmt"
	"strconv"
)

func parsePercent(text string) (int, error) {
	number, err := strconv.Atoi(text)
	if err != nil {
		return 0, err
	}
	if number < 0 || number > 100 {
		return 0, errors.New("percent must be 0 to 100")
	}
	return number, nil
}

func report(text string) {
	percent, err := parsePercent(text)
	if err != nil {
		fmt.Println("Error:", err)
		return
	}
	fmt.Println("Percent:", percent)
}

func main() {
	report("85")
	report("abc")
	report("150")
}
```

Output:

    Percent: 85
    Error: strconv.Atoi: parsing "abc": invalid syntax
    Error: percent must be 0 to 100

Error pertama berasal dari `strconv.Atoi`, dan `parsePercent` hanya meneruskannya.
Error kedua buatanmu sendiri. `report` menangani keduanya dengan cara yang sama,
karena bagi pemanggil keduanya hanyalah sebuah `error`.

**Kesalahan umum.**

- Memakai `number` sebelum memeriksa `err`. Kalau `err` bukan `nil`, `number` bernilai
  `0`, yang terlihat seperti persen yang sah.
- Menulis `percent := parsePercent(text)`. Fungsinya memberikan dua nilai, jadi Go
  berhenti dengan
  `assignment mismatch: 1 variable but parsePercent returns 2 values`.
- Mencetak error di dalam `parsePercent`. Kembalikan error-nya, dan biarkan pemanggil
  yang memutuskan apa yang harus dilakukan.

## Selesai?

Dua bab berikutnya membahas **slice** dan **map**, cara bawaan Go untuk menampung banyak
nilai. Lalu **bekerja dengan slice** dengan alat-alat siap pakai, **package**
untuk memecah kode ke beberapa file, dan mini-proyek Bagian 5: petualangan teks.
