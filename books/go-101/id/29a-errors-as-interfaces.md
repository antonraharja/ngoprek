# 29a. Error sebagai interface

Bab 29 menunjukkan interface, dan `fmt.Stringer` dari standard library. Tipe yang paling
sering kamu pakai sejak Bab 21a juga sebuah interface: `error`. Halaman ini menunjukkan apa
itu `error`, cara membuat tipe error sendiri yang membawa lebih dari sekadar pesan, sebuah
jebakan dengan pointer nil, dan cara meminta nilai di dalam sebuah interface.

## `error` adalah interface

Bab 21a mengatakan bahwa `error` menyimpan `nil` atau deskripsi masalahnya. Sekarang kamu
bisa melihat apa itu sebenarnya. Dia dideklarasikan seperti ini:

```go
type error interface {
	Error() string
}
```

Jadi tipe apa pun yang punya method `Error() string` adalah error, dan `nil` berarti
interface itu tidak menyimpan apa-apa. Itulah sebabnya `fmt.Println(err)` mencetak
pesannya: `fmt` juga memeriksa method ini. Tipemu sendiri bisa menyimpan lebih dari
sekadar pesan. Ini `checkLevel` dari Bab 21a dengan tipe seperti itu, di
`exercises/29/06-custom-error.go`:

```go
type levelError struct {
	level int
}

func (e levelError) Error() string {
	return fmt.Sprintf("level %d is not from 1 to 99", e.level)
}

func checkLevel(level int) error {
	if level < 1 || level > 99 {
		return levelError{level: level}
	}
	return nil
}

func main() {
	err := checkLevel(7)
	fmt.Println(err) // <nil>

	err = checkLevel(150)
	if err != nil {
		fmt.Println("Error:", err) // Error: level 150 is not from 1 to 99
	}
}
```

Pemanggil memeriksa `err != nil` seperti biasa. Untuk sebagian besar program, `errors.New`
dan `fmt.Errorf` sudah cukup.

::: warn
Interface yang berisi pointer nil tidak sama dengan `nil`. Interface itu tetap berisi
sesuatu: pointer bertipe `*levelError` yang kebetulan tidak mengarah ke mana pun. Di sini
`Error` punya receiver pointer, dan fungsinya mengembalikan pointer itu meskipun tidak ada
yang salah:

```go
type levelError struct {
	level int
}

func (e *levelError) Error() string {
	return fmt.Sprintf("level %d is not from 1 to 99", e.level)
}

func checkLevelWrong(level int) error {
	var problem *levelError
	if level < 1 || level > 99 {
		problem = &levelError{level: level}
	}
	return problem
}

func main() {
	err := checkLevelWrong(7)
	fmt.Println(err != nil) // true, although level 7 is fine
}
```

Pemanggil melihat error padahal tidak ada. Untuk "tidak ada error", selalu tulis
`return nil`, jangan pernah pointer nil dari tipe error buatanmu sendiri.
`exercises/29/07-nil-error-trap.go` menunjukkan kedua versinya.
:::

## Meminta tipe yang sebenarnya

Kadang kamu butuh nilai di dalam sebuah interface. **Type assertion** memintanya, dengan
bentuk `v, ok` yang sama seperti mencari di map:

```go
bad, ok := err.(levelError)
if ok {
	fmt.Println("The level was", bad.level) // The level was 150
}
```

`ok` bernilai `false` kalau interface itu menyimpan tipe lain.

**Type switch** melakukan hal yang sama untuk beberapa tipe sekaligus. Bentuknya seperti
`switch` dari Bab 16, dengan `.(type)` sebagai pengganti nilai, dan setiap `case` menyebut
sebuah tipe. Ini `exercises/29/08-type-switch.go`, dengan `levelError` dan `checkLevel` dari
atas:

```go
func explain(err error) {
	switch e := err.(type) {
	case nil:
		fmt.Println("No error.")
	case levelError:
		fmt.Println("Bad level:", e.level)
	default:
		fmt.Println("Other error:", e)
	}
}

func main() {
	explain(checkLevel(7))                  // No error.
	explain(checkLevel(150))                // Bad level: 150
	explain(errors.New("the disk is full")) // Other error: the disk is full
}
```

Output:

    No error.
    Bad level: 150
    Other error: the disk is full

Di setiap `case`, `e` punya tipe dari case itu, jadi `e.level` bisa dipakai di case
`levelError`. `case nil` menangkap interface yang tidak menyimpan apa-apa, dan `default`
menangkap semua tipe lainnya.

::: try-this
Buka `exercises/29/08-type-switch.go`. Tambahkan tipe error kedua, `nameError`, dengan field
`name` dan method `Error()` miliknya sendiri. Tambahkan `case nameError:` ke `explain` yang
mencetak namanya, lalu panggil `explain` dengan sebuah `nameError` di `main`.
:::

Jarang-jarang saja memakai keduanya. Kalau kamu sampai bertanya tipe apa yang kamu pegang,
method pada interface biasanya jawaban yang lebih baik. Type switch lebih sering kamu lihat
di kode orang lain.

## PR

Starter PR ada di `exercises/29/homework/`. Setiap starter bisa langsung dijalankan dan
mencetak satu baris pengganti.

::: homework
### Soal 1 — Error umur

Buka `exercises/29/homework/05-age-error.go`. Buat struct `ageError` dengan field `age`,
dan beri method `Error()` yang mengembalikan `age <age> is below 0` untuk umur di bawah 0,
dan `age <age> is above 150` kalau tidak. Tulis `checkAge(age int) error`, yang
mengembalikan `ageError` kalau umurnya di bawah 0 atau di atas 150, dan `nil` kalau tidak.
Periksa 30, -3, dan 200, lalu cetak `<age>: OK` atau `<age>: <error-nya>` untuk
masing-masing.

### Soal 2 — Gold tidak cukup

Buka `exercises/29/homework/06-not-enough-gold.go`. Tipe `goldError` sudah disediakan.
Field `need`-nya menyatakan berapa gold yang kurang, dan pesannya hanya `not enough gold`.
Tulis `buy(gold int, price int) (int, error)`, yang mengembalikan sisa gold setelah
membayar, atau gold yang tidak berubah dan sebuah `goldError` kalau gold-nya tidak cukup.

Coba beli pedang seharga 50 gold dengan 30 gold, lalu dengan 80 gold. Kalau berhasil,
cetak `Bought. <gold> gold left.` Kalau ada error, tanyakan tipe sebenarnya dari error itu
dengan type assertion, lalu cetak `You need <need> more gold.`
:::

Buntu atau sudah selesai? Buka [halaman solusi PR](29a-errors-as-interfaces-solutions.html).

Itulah akhir Bab 29. Bab berikutnya adalah [Bab 30 — Merancang tipe kecil](30-designing-a-type.html).
