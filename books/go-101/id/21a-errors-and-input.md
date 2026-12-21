# 21a. Error dan input

Bab 21 menunjukkan cara menulis fungsimu sendiri. Halaman ini menepati janji dari Bagian
3: halaman ini menjelaskan nilai kedua dari `strconv.Atoi` dan `ReadString`, yang selama
ini kamu buang dengan `_`. Isinya tipe `error`, membuat error sendiri, mengetahui bahwa
input sudah habis, dan memasukkan baris pembacaan ke dalam fungsinya sendiri.

## Error: nilai kedua

`strconv.Atoi` mengembalikan dua nilai: angkanya, dan laporan apakah konversinya berhasil.
Laporan itu bertipe **`error`**. Isinya salah satu dari dua hal: **`nil`**, kata Go yang
berarti "tidak ada apa-apa", kalau semuanya baik, atau keterangan tentang masalahnya.
Simpan di variabel, biasanya bernama `err`, dan periksa tepat di baris berikutnya:

```go
number, err := strconv.Atoi(text)
if err != nil {
	fmt.Println("That is not a whole number.")
	return
}
```

Baca `err != nil` sebagai "ada error". Ini adalah `exercises/21/05-check-atoi.go`, di
dalam `main`:

```go
reader := bufio.NewReader(os.Stdin)

fmt.Print("Enter a whole number: ")
text, _ := reader.ReadString('\n')

number, err := strconv.Atoi(strings.TrimSpace(text))
if err != nil {
	fmt.Println("That is not a whole number.")
	fmt.Println("The error says:", err)
	return
}

fmt.Println("You typed the number", number)
```

`return` di dalam `main` mengakhiri program. Berikut tiga kali jalan. Yang pertama
mengetik `0`.

Input:

```text
0
```

Output:

    Enter a whole number: 0
    You typed the number 0

Yang kedua mengetik `abc`.

Input:

```text
abc
```

Output:

    Enter a whole number: abc
    That is not a whole number.
    The error says: strconv.Atoi: parsing "abc": invalid syntax

Yang ketiga hanya menekan Enter, jadi barisnya kosong.

Output:

    Enter a whole number:
    That is not a whole number.
    The error says: strconv.Atoi: parsing "": invalid syntax

Ini menyelesaikan masalah dari Bab 14 dan 17: `0` sungguhan dan teks yang salah tidak lagi
terlihat sama, karena kamu bertanya kepada `err`, bukan kepada angkanya. Kalau `err` bukan
`nil`, angkanya bukan jawaban, jadi jangan dipakai.

`strconv.ParseFloat` bekerja dengan cara yang sama:

```go
x, err := strconv.ParseFloat("abc", 64)
fmt.Println(x)   // 0
fmt.Println(err) // strconv.ParseFloat: parsing "abc": invalid syntax
```

`err` juga menangkap pengecualian yang disebut Bab 15, yaitu bilangan bulat yang terlalu
besar untuk int:

```go
n, err := strconv.Atoi("99999999999999999999")
fmt.Println(n)   // 9223372036854775807
fmt.Println(err) // strconv.Atoi: parsing "99999999999999999999": value out of range
```

Go tidak membiarkan kamu melupakan `err` secara tidak sengaja. Variabel yang tidak pernah
dipakai membuat program gagal dikompilasi, seperti yang ditunjukkan Bab 10, jadi kamu
harus memeriksa `err` atau membuangnya dengan sengaja memakai `_`:

```go
number, err := strconv.Atoi("42")
fmt.Println(number)
```

Output:

    declared and not used: err

## Mengembalikan error buatanmu sendiri

Fungsi buatanmu bisa melaporkan masalah dengan cara yang sama. Tambahkan `error` sebagai
tipe kembalian terakhir. Saat gagal, kembalikan error yang dibuat dengan `errors.New`,
dari package `errors`. Saat berhasil, kembalikan `nil`:

```go
func safeDivide(a int, b int) (int, error) {
	if b == 0 {
		return 0, errors.New("cannot divide by zero")
	}
	return a / b, nil
}
```

Kalau nilai harus ada di depan, `0` mengisi tempatnya saat gagal. Untuk memasukkan nilai
ke dalam pesan, pakai `fmt.Errorf`, yang menerima verb yang sama dengan `fmt.Sprintf`.
Fungsi yang hanya perlu melaporkan masalah cukup mengembalikan `error`:

```go
func checkLevel(level int) error {
	if level < 1 || level > 99 {
		return fmt.Errorf("level %d is not from 1 to 99", level)
	}
	return nil
}
```

Pemanggil langsung memeriksanya, sama seperti pada `strconv.Atoi`.
`exercises/21/06-your-own-errors.go` memanggil keduanya.

Output:

    Result: 3
    Error: cannot divide by zero
    <nil>
    level 150 is not from 1 to 99

Dua baris terakhir menunjukkan dua hal yang bisa ditampung `error`. `nil` tercetak sebagai
`<nil>`.

::: try-this
Buka `exercises/21/06-your-own-errors.go`. Tambahkan fungsi `checkAge` yang mengembalikan
error kalau argumennya di bawah 0, dan `nil` kalau tidak. Panggil dari `main` dengan kedua
jenis nilai.
:::

## Mengetahui bahwa input sudah habis

Bab 20 memperingatkan bahwa loop validasi mencetak pesannya selamanya kalau input
habis. Ini terjadi kalau input berasal dari file, bukan dari keyboard. Di keyboard,
menekan **Ctrl + Z** lalu **Enter** di Windows, atau **Ctrl + D** di Ubuntu, mengakhiri
input dengan cara yang sama.

Nilai kedua dari `ReadString` melaporkan hal ini. Nilainya adalah `error` yang bukan `nil`
kalau tidak ada lagi yang bisa dibaca:

```go
text, err := reader.ReadString('\n')
line := strings.TrimSpace(text)
if err != nil && line == "" {
	fmt.Println("No more input.")
	break
}
```

Pemeriksaannya punya dua bagian karena baris terakhir sebuah file mungkin tidak punya
akhiran baris. `ReadString` lalu memberimu teks itu *dan* error sekaligus, dan teksnya
masih bagus. Hanya error tanpa teks yang berarti input sudah habis.

Ini adalah `exercises/21/07-read-until-end.go`, di dalam `main`:

```go
reader := bufio.NewReader(os.Stdin)

total := 0
for {
	fmt.Print("Number: ")
	text, err := reader.ReadString('\n')
	line := strings.TrimSpace(text)
	if err != nil && line == "" {
		fmt.Println("No more input.")
		break
	}

	number, err := strconv.Atoi(line)
	if err != nil {
		fmt.Println("Skipped:", line)
		continue
	}
	total += number
}

fmt.Println("Total:", total)
```

Contoh sesi, dengan input yang habis setelah `7`.

Input:

```text
5
abc
7
```

Output:

    Number: 5
    Number: abc
    Skipped: abc
    Number: 7
    Number: No more input.
    Total: 12

Perhatikan `number, err := strconv.Atoi(line)`. `err` sudah ada di putaran ini, tetapi
`number` baru, jadi `:=` boleh dipakai, dan `err` dipakai ulang. Aturannya sama dengan di
Bab 15.

Sekarang loop validasi bisa diselesaikan. Bab 20 mengatakan bahwa pemeriksaan
rentangnya tidak bisa menerima `0` sebagai jawaban yang baik. Dengan `err`, bisa, dan
loop berhenti kalau input habis. Ini adalah `exercises/21/09-validate-volume.go`, di
dalam `main`:

```go
reader := bufio.NewReader(os.Stdin)

var volume int
for {
	fmt.Print("Volume (0 to 10): ")
	text, err := reader.ReadString('\n')
	line := strings.TrimSpace(text)
	if err != nil && line == "" {
		fmt.Println("No more input.")
		return
	}

	volume, err = strconv.Atoi(line)
	if err == nil && volume >= 0 && volume <= 10 {
		break
	}
	fmt.Println("That is not a volume from 0 to 10.")
}

fmt.Println("Volume set to", volume)
```

Contoh sesi.

Input:

```text
abc
150
0
```

Output:

    Volume (0 to 10): abc
    That is not a volume from 0 to 10.
    Volume (0 to 10): 150
    That is not a volume from 0 to 10.
    Volume (0 to 10): 0
    Volume set to 0

## Memasukkan baris pembacaan ke dalam fungsi

Bab 15 mengulang baris pembacaan untuk setiap nilai, dan menjanjikan cara yang lebih baik.
Inilah caranya, di `exercises/21/08-read-functions.go`:

```go
// Chapter 21a example: the input-reading lines, in functions of their own.
// Run with: go run exercises/21/08-read-functions.go

package main

import (
	"bufio"
	"fmt"
	"os"
	"strconv"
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

// readInt asks until it gets a whole number. The error is not nil when
// there is no more input.
func readInt(prompt string) (int, error) {
	for {
		line, err := readLine(prompt)
		if err != nil {
			return 0, err
		}

		number, err := strconv.Atoi(line)
		if err == nil {
			return number, nil
		}
		fmt.Println("That is not a whole number.")
	}
}

func main() {
	a, err := readInt("First number:  ")
	if err != nil {
		fmt.Println("No more input.")
		return
	}

	b, err := readInt("Second number: ")
	if err != nil {
		fmt.Println("No more input.")
		return
	}

	fmt.Printf("Sum: %d\n", a+b)
}
```

Beberapa hal dari Bab 21 dan halaman ini bertemu di sini:

- `reader` pindah ke luar `main`, memakai `var`, karena `readLine` juga membutuhkannya.
  Sebuah program tetap hanya perlu membuat satu, karena reader membaca lebih dulu dan
  menyimpan teks yang belum diserahkannya, yang tidak akan pernah terlihat oleh reader
  kedua.
- `readLine` mengerjakan prompt, pembacaan, pemangkasan, dan pemeriksaan. Fungsi ini
  mengembalikan baris dan error.
- `readInt` memanggil `readLine`, dan bertanya lagi sampai mendapat bilangan bulat. Kalau
  `err` bukan `nil`, error itu diteruskan kepada pemanggilnya.
- `main` sekarang hanya menyebutkan apa yang diinginkannya, dan memeriksa apakah input
  sudah habis.

Contoh sesi.

Input:

```text
3
abc
4
```

Output:

    First number:  3
    Second number: abc
    That is not a whole number.
    Second number: 4
    Sum: 7

Satu kali jalan tanpa input sama sekali.

Output:

    First number:  No more input.

Mini-proyek Bagian 1 menunjukkan fungsi yang bukan bagian dari Go:

```go
guess := readGuess()
```

Sekarang kamu bisa menulisnya. Isinya satu baris, karena `return` bisa meneruskan semua
nilai dari panggilan lain:

```go
func readGuess() (int, error) {
	return readInt("Guess: ")
}
```

Karena pembacaan bisa gagal, panggilan yang sebenarnya menerima dua nilai, dan memeriksa
error-nya:

```go
guess, err := readGuess()
if err != nil {
	fmt.Println("No more input. The number was", target)
	return
}
```

`exercises/21/10-read-guess.go` adalah seluruh Game Tebak Angka yang ditulis dengan cara
ini. Berbeda dari versi di Bagian 4, `abc` tidak lagi dihitung sebagai tebakan.

::: try-this
Buka `exercises/21/08-read-functions.go`. Tambahkan fungsi `readFloat` yang bekerja
seperti `readInt` tetapi memakai `strconv.ParseFloat`, dan pakai untuk menanyakan harga.
:::

## PR

Starter PR ada di `exercises/21/homework/`. Setiap starter bisa langsung dijalankan dan
mencetak satu baris pengganti. Tulis fungsimu di luar `main`.

::: homework
### Soal 1 — Ya atau tidak

Buka `exercises/21/homework/05-yes-no.go`. `reader` dan `readLine` sudah disediakan. Tulis
`readYesNo(prompt string) (bool, error)`, yang terus bertanya sampai jawabannya `y` atau
`n`, dan mengembalikan `true` untuk `y` dan `false` untuk `n`. Jawaban lain mencetak
`Please type y or n.` lalu bertanya lagi. Kalau input habis, teruskan error dari
`readLine`. Di `main`, tanyakan `Save the game? (y/n)`, lalu cetak `Saved.`, `Not saved.`,
atau `No more input.`

### Soal 2 — Pemeriksaan PIN

Buka `exercises/21/homework/06-pin.go`. Tulis `checkPIN(pin string) error`, yang punya dua
cara gagal:

- Kalau PIN-nya tidak tepat 4 karakter, fungsi ini mengembalikan error dari `fmt.Errorf`
  yang memuat panjangnya: `PIN must have 4 digits, not 2`.
- Kalau `strconv.Atoi` tidak bisa mengubahnya, fungsi ini mengembalikan
  `PIN must be a number`, dari `errors.New`.

Selain itu, fungsi ini mengembalikan `nil`. Periksa `"1234"`, `"12"`, dan `"12ab"`, lalu
cetak `<pin>: OK` atau `<pin>: <error-nya>` untuk masing-masing.

### Tantangan — Persen

Buka `exercises/21/homework/04-percent.go`. Tulis
`parsePercent(text string) (int, error)`. Fungsi ini mengubah `text` menjadi int
dan mengembalikan angka itu dengan error `nil`. Kalau teksnya bukan angka, fungsi
ini mengembalikan error dari `strconv.Atoi`. Kalau angkanya di bawah `0` atau di
atas `100`, fungsi ini mengembalikan error buatanmu sendiri dari `errors.New`.
Tulis fungsi kedua, `report`, yang memanggilnya, langsung memeriksa error-nya, dan
mencetak hasilnya. Panggil `report` dengan `"85"`, `"abc"`, dan `"150"`.
:::

Buntu atau sudah selesai? Buka [halaman solusi PR](21a-errors-and-input-solutions.html).

Itulah akhir Bab 21. Bab berikutnya adalah [Bab 22 — Slice](22-slices.html).
