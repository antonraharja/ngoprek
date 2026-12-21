# 21. Fungsi

Kamu sudah memanggil fungsi sejak Bab 7: `fmt.Println`, `strings.ToUpper`,
`strconv.Atoi`, `rand.IntN`. Sekarang kamu menulis fungsimu sendiri. Fungsi memberi nama
pada sepotong pekerjaan yang bisa dipakai ulang, yaitu langkah bernama dari Bab 5 yang
diubah menjadi kode.

Bab ini membahas cara mendefinisikan dan memanggil fungsi, parameter, `return`, beberapa
nilai kembalian, pemeriksaan penjaga, dan tempat variabel hidup. Bab 21a melanjutkan
dengan error dan membaca input.

## Mendefinisikan dan memanggil

Definisi paling sederhana:

```go
func greet() {
	fmt.Println("Hello!")
}

func main() {
	greet() // Hello!
	greet() // Hello!
}
```

Baca seperti ini: *definisikan fungsi `greet` yang tidak menerima apa-apa dan menjalankan
isinya saat dipanggil*. `func` memulai definisi, `()` menampung apa yang diterimanya, dan
isinya berada di antara `{` dan `}`. Panggil fungsi dengan menulis namanya dan `()`.

Sekarang kamu bisa melihat apa sebenarnya kerangka dari Bab 7. `func main() { ... }`
adalah definisi fungsi biasa, dan `main` adalah fungsi yang dipanggil Go untukmu saat
program mulai. Fungsi lainnya hanya berjalan kalau ada yang memanggilnya.

Mulai sekarang, blok kode yang mendefinisikan fungsi juga menampilkan `main`, tetapi tetap
tidak menampilkan baris `package` dan `import`.

Fungsi ditulis **di luar** `main`, di tingkat paling atas file, dan urutannya tidak
penting: `main` bisa memanggil fungsi yang didefinisikan lebih bawah. Fungsi di dalam
`main` tidak bisa dikompilasi:

```go
func main() {
	func greet() {
		fmt.Println("Hello!")
	}

	greet()
}
```

Output:

    syntax error: unexpected name greet, expected (
    syntax error: non-declaration statement outside function body

Baris kedua hanya akibat dari baris pertama. Pindahkan `greet` keluar dari `main`, dan
keduanya hilang.

## Parameter

Fungsi menerima input lewat **parameter** di dalam tanda kurung. Setiap parameter punya
nama dan tipe:

```go
func greet(name string) {
	fmt.Printf("Hello, %s!\n", name)
}

func main() {
	greet("Keiko") // Hello, Keiko!
	greet("Arif")  // Hello, Arif!
}
```

`name` hidup selama satu panggilan, dan pemanggil memberikan nilainya, yang disebut
**argumen**. Kalau parameternya lebih dari satu, pisahkan dengan koma:

```go
func add(a int, b int) {
	fmt.Printf("%d + %d = %d\n", a, b, a+b)
}

func main() {
	add(3, 4) // 3 + 4 = 7
}
```

Kalau parameter yang berdampingan punya tipe yang sama, Go mengizinkan kamu menulis
tipenya sekali saja. Kamu akan melihat ini di kode orang lain, dan artinya sama:

```go
func add(a, b int) {
```

Tipe diperiksa sebelum program berjalan. Memberikan tipe yang salah berhenti dengan error
seperti di Bab 11:

```go
func add(a int, b int) {
	fmt.Printf("%d + %d = %d\n", a, b, a+b)
}

func main() {
	add(3, "four")
}
```

Output:

    cannot use "four" (untyped string constant) as int value in argument to add

## Setiap argumen wajib ada

Go tidak punya parameter opsional, dan parameter tidak punya nilai bawaan. Panggilan harus
memberikan persis argumen yang diminta fungsi. Terlalu sedikit:

```go
func greet(name string) {
	fmt.Printf("Hello, %s!\n", name)
}

func main() {
	greet()
}
```

Output:

    not enough arguments in call to greet
    	have ()
    	want (string)

Terlalu banyak juga berhenti dengan cara yang sama. Pesannya berbunyi
`too many arguments`, dengan baris `have` dan `want` yang sama untuk dibandingkan.

Output:

    too many arguments in call to greet
    	have (string, string)
    	want (string)

Kalau kamu ingin nilai cadangan, tulis sendiri. Parameter adalah variabel di dalam fungsi,
jadi pemeriksaan dari Bab 17 bisa dipakai padanya. Fungsi kedua dengan nama yang jelas
lalu bisa memberikan nilainya:

```go
func greet(name string) {
	if name == "" {
		name = "World"
	}
	fmt.Printf("Hello, %s!\n", name)
}

func greetEveryone() {
	greet("")
}

func main() {
	greet("Keiko")  // Hello, Keiko!
	greetEveryone() // Hello, World!
}
```

## `return`: mengembalikan nilai

Untuk menghasilkan *nilai* alih-alih mencetak, pakai `return`, dan tulis tipe nilainya
setelah tanda kurung:

```go
func square(n int) int {
	return n * n
}

func main() {
	result := square(5)
	fmt.Println(result)        // 25
	fmt.Println(square(7))     // 49
	fmt.Println(square(3) + 1) // 10
}
```

`return` langsung mengakhiri fungsi dan menyerahkan nilainya kepada pemanggil. Fungsi yang
menjanjikan nilai harus mencapai `return` di setiap jalur. Kalau tidak:

```go
func isPositive(n int) bool {
	if n > 0 {
		return true
	}
}

func main() {
	fmt.Println(isPositive(5))
}
```

Output:

    missing return

Go melaporkannya di `}` penutup, karena di situlah fungsi bisa berakhir tanpa nilai.

Fungsi yang tidak punya tipe setelah tanda kurungnya tidak mengembalikan apa-apa, dan Go
tidak mengizinkan kamu memakai hasilnya sebagai nilai:

```go
func greet(name string) {
	fmt.Printf("Hello, %s!\n", name)
}

func main() {
	result := greet("Keiko")
	fmt.Println(result)
}
```

Output:

    greet("Keiko") (no value) used as value

::: try-this
Buka `exercises/21/01-square.go`. Tambahkan fungsi `cube` yang mengembalikan `n * n * n`,
lalu cetak `cube(3)`.
:::

## Beberapa nilai kembalian

Fungsi Go bisa mengembalikan beberapa nilai sekaligus. Tulis tipenya di dalam tanda
kurung, dan pisahkan nilainya dengan koma di `return`:

```go
func divide(a int, b int) (int, int) {
	return a / b, a % b
}

func main() {
	quotient, remainder := divide(17, 5)
	fmt.Println(quotient, remainder) // 3 2
}
```

Kamu sudah menjadi pihak penerima sejak Bab 14, ketika `strconv.Atoi` memberimu dua nilai.
Ini penugasan dua variabel yang sama dengan yang kamu temui di Bab 11. Kamu harus menerima
semuanya, karena satu variabel tidak bisa menampung dua nilai:

```go
func divide(a int, b int) (int, int) {
	return a / b, a % b
}

func main() {
	result := divide(17, 5)
	fmt.Println(result)
}
```

Output:

    assignment mismatch: 1 variable but divide returns 2 values

Kalau kamu hanya butuh sebagian, tulis `_` di tempat yang lain. Hanya itulah yang selama
ini dilakukan `_` di `text, _ :=`:

```go
func divide(a int, b int) (int, int) {
	return a / b, a % b
}

func main() {
	_, remainder := divide(20, 6)
	fmt.Println(remainder) // 2
}
```

Ini adalah `exercises/21/02-divmod.go`.

## `return` awal untuk pemeriksaan penjaga

Karena `return` langsung mengakhiri fungsi, ini berguna untuk menangani kasus mudah lebih
dulu:

```go
func absolute(n int) int {
	if n >= 0 {
		return n
	}
	return -n
}

func main() {
	fmt.Println(absolute(5))  // 5
	fmt.Println(absolute(-7)) // 7
}
```

`else` tidak diperlukan. Kalau cabang pertama cocok, fungsi selesai di situ, dan baris
setelah `if` tidak pernah berjalan. Ini disebut **penjaga** (*guard*), atau **`return`
awal**.

## Cakupan: tempat variabel hidup

Variabel yang dibuat di dalam fungsi hanya hidup selama satu panggilan. Begitu fungsi
selesai, variabel itu hilang:

```go
func counterStep() int {
	count := 0
	count = count + 1
	return count
}

func main() {
	fmt.Println(counterStep()) // 1
	fmt.Println(counterStep()) // 1
	fmt.Println(counterStep()) // 1
}
```

Setiap panggilan mendapat `count` yang baru. Parameter juga begitu: mengubahnya di dalam
fungsi tidak mengubah variabel milik pemanggil. Fungsi lain juga tidak bisa melihatnya:

```go
func setUp() {
	count := 0
	count = count + 1
}

func main() {
	setUp()
	fmt.Println(count)
}
```

Output:

    undefined: count

Untuk menyimpan nilai antarpanggilan, deklarasikan variabelnya *di luar* semua fungsi.
Semua fungsi dalam file itu lalu bisa memakainya:

```go
var steps = 0

func step() int {
	steps = steps + 1
	return steps
}

func main() {
	fmt.Println(step()) // 1
	fmt.Println(step()) // 2
	fmt.Println(step()) // 3
}
```

Bab 11 mengatakan bahwa `:=` hanya bisa dipakai di dalam fungsi, dan di sinilah hal itu
berpengaruh. Di luar fungsi, kamu harus menulis `var`.
`exercises/21/04-outside-function.go` sengaja memuat kesalahan ini, dan menjalankannya
akan berhenti.

Output:

    # command-line-arguments
    exercises\21\04-outside-function.go:11:1: syntax error: non-declaration statement outside function body

Ini bentuk path di Windows. Di Ubuntu, Go menulisnya dengan `/`, seperti
`exercises/21/04-outside-function.go:11:1:`.

Pakai variabel di luar fungsi kalau memang perlu. Kebanyakan data lebih baik diberikan
lewat parameter dan dikembalikan dengan `return`, karena dari panggilannya kamu bisa
melihat apa yang dibaca dan diubah fungsi. Bab 26 menunjukkan cara yang lebih rapi untuk
menyatukan data yang berkaitan. Contoh-contoh ini ada di
`exercises/21/03-counter-scope.go`.

## PR

Starter PR ada di `exercises/21/homework/`. Setiap starter bisa langsung dijalankan dan
mencetak satu baris pengganti. Tulis fungsimu di luar `main`.

::: homework
### Soal 1 — Sapa

Buka `exercises/21/homework/01-greet.go`. Tulis fungsi `greet` yang menerima `name` dan
mencetak `Hello, <name>!`. Panggil dengan tiga nama yang berbeda.

### Soal 2 — isEven

Buka `exercises/21/homework/02-is-even.go`. Tulis `isEven`, yang menerima int dan
**mengembalikan** (bukan mencetak) `true` atau `false` untuk menyatakan apakah angka itu
genap. Panggil pada beberapa nilai di dalam `fmt.Println` supaya nilai bool-nya terlihat.

### Soal 3 — Clamp

Buka `exercises/21/homework/03-clamp.go`. Tulis `clamp(x int, lo int, hi int) int`, yang
mengembalikan `lo` kalau `x` di bawah `lo`, `hi` kalau di atas `hi`, dan `x` kalau tidak
keduanya. Test dengan tiga panggilan yang mencakup setiap kasus.
:::

Buntu atau sudah selesai? Buka [halaman solusi
PR](21-functions-and-errors-solutions.html).

Bab ini berlanjut di [Bab 21a — Error dan input](21a-errors-and-input.html).
