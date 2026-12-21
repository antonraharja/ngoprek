# 29. Komposisi dan interface

Anjing dan kucing punya banyak kesamaan: masing-masing punya nama, dan masing-masing bisa
dideskripsikan. Hanya beberapa hal yang berbeda. Menulis bagian yang sama dua kali itu
pemborosan, dan keduanya bisa menjadi tidak selaras, seperti dua map di Bab 23.

Go memberimu dua alat untuk ini. **Embedding** menaruh satu struct di dalam struct lain,
sehingga yang di luar bisa memakai field dan method yang di dalam. **Interface**
memungkinkan tipe yang berbeda diperlakukan sama, karena punya method yang sama. Bab ini
membahas keduanya. Bab 29a melanjutkan dengan `error`, interface yang sudah kamu pakai
sejak Bab 21a.

## Bagian yang sama

Mulai dengan struct yang menyimpan kesamaan seluruh keluarga:

```go
type animal struct {
	name string
}

func (a animal) describe() {
	fmt.Printf("%s is an animal.\n", a.name)
}
```

## Embedding

Untuk menaruh `animal` di dalam `dog`, tulis tipenya di dalam struct tanpa nama field:

```go
type dog struct {
	animal
}

func main() {
	rex := dog{animal: animal{name: "Rex"}}
	rex.describe()               // Rex is an animal.
	fmt.Println(rex.name)        // Rex
	fmt.Println(rex.animal.name) // Rex
}
```

Inilah **embedding**. Sebuah `dog` sekarang berisi sebuah `animal`, dalam field yang
memakai nama tipenya. Di literal, kamu mengisi field itu dengan `animal: animal{...}`.

Field dan method dari tipe di dalam **dipromosikan**: kamu bisa memakainya langsung pada
anjing itu. `rex.name` adalah kependekan dari `rex.animal.name`, dan `rex.describe()`
adalah kependekan dari `rex.animal.describe()`. `dog` tidak punya `describe` sendiri. Go
mencarinya di `dog`, tidak menemukannya, lalu menemukannya di `animal` yang di-embed.
Method dengan receiver pointer dipromosikan dengan cara yang sama.

## Menambah perilaku yang hanya dimiliki satu tipe

Beri tipe di luar method-nya sendiri. Method itu milik `dog`, dan `animal` tidak tahu
apa-apa tentangnya:

```go
func (d dog) fetch() {
	fmt.Printf("%s fetches the ball.\n", d.name)
}

func main() {
	rex := dog{animal: animal{name: "Rex"}}
	rex.fetch() // Rex fetches the ball.
}
```

## Mengganti method

Kalau tipe di luar punya method dengan **nama yang sama** dengan method yang dipromosikan,
method milik tipe di luar yang menang:

```go
func (d dog) describe() {
	fmt.Printf("%s is a dog.\n", d.name)
}

func main() {
	rex := dog{animal: animal{name: "Rex"}}
	rex.describe()        // Rex is a dog.
	rex.animal.describe() // Rex is an animal.
}
```

`animal` masih ada di dalam, dan method-nya juga masih ada, seperti yang ditunjukkan baris
terakhir.

::: warn
Mengganti method hanya berpengaruh pada pemanggilan lewat tipe di luar. Method `animal`
yang memanggil `a.describe()` selalu memanggil milik `animal`, walaupun `animal` itu
berada di dalam `dog`. Tipe di dalam tidak tahu dia di-embed di mana.
:::

## Memanggil versi yang di-embed juga

Kadang kamu ingin *menambah* method di dalam, bukan menggantinya: lakukan apa yang dia
lakukan, lalu sedikit lagi. Panggil lewat field-nya:

```go
// Chapter 29 example: a dog that embeds an animal, and adds to its describe.
// Run with: go run exercises/29/01-animals.go

package main

import "fmt"

type animal struct {
	name string
}

func (a animal) describe() {
	fmt.Printf("%s is an animal.\n", a.name)
}

type dog struct {
	animal
}

func (d dog) describe() {
	d.animal.describe()
	fmt.Println("  ...specifically, a dog.")
}

func (d dog) fetch() {
	fmt.Printf("%s fetches the ball.\n", d.name)
}

func main() {
	rex := dog{animal: animal{name: "Rex"}}
	rex.describe()
	rex.fetch()

	// Try this: add a cat struct that embeds animal, give it its own describe
	// that says it is a cat, and add a meow method. Make one cat and call both.
}
```

Output:

    Rex is an animal.
      ...specifically, a dog.
    Rex fetches the ball.

::: try-this
Buka `exercises/29/01-animals.go`. Tambahkan struct `cat` yang meng-embed `animal`, beri
dia `describe` sendiri yang mengatakan bahwa dia kucing, dan tambahkan method `meow`. Buat
satu kucing dan panggil keduanya.
:::

## Tipe yang di-embed bukan induk

Go tidak punya pewarisan. Seekor anjing *berisi* seekor hewan, dan hanya itu: `dog` adalah
tipe yang berbeda dari `animal`, dan Go tidak menerima yang satu sebagai pengganti yang
lain. Ini `exercises/29/02-not-a-parent.go`:

```go
type animal struct {
	name string
}

type dog struct {
	animal
}

func show(a animal) {
	fmt.Println("Animal:", a.name)
}

func main() {
	rex := dog{animal: animal{name: "Rex"}}
	show(rex)
}
```

Menjalankannya akan berhenti.

Output:

    # command-line-arguments
    exercises\29\02-not-a-parent.go:25:7: cannot use rex (variable of struct type dog) as animal value in argument to show

Ini bentuk path di Windows. Di Ubuntu, Go menulisnya dengan `/`, seperti
`exercises/29/02-not-a-parent.go:25:7:`.

Kamu bisa memberikan hewan yang ada di dalam: `show(rex.animal)`. Tetapi `show` lalu hanya
melihat hewan, dan anjingnya hilang. Dengan alasan yang sama, satu `[]animal` tidak bisa
menyimpan anjing dan kucing. Untuk memperlakukan tipe yang berbeda dengan cara yang sama,
kamu butuh interface.

## Interface

**Interface** adalah tipe yang didefinisikan oleh sekumpulan method. Interface mengatakan
apa yang harus bisa dilakukan sebuah nilai, dan tidak mengatakan apa-apa tentang nilai itu
sendiri:

```go
type describer interface {
	describe()
}
```

Baca sebagai: *`describer` adalah apa saja yang punya method `describe()`*. Tipe apa pun
yang punya method itu **memenuhi** interface tersebut. Tidak ada baris tempat sebuah tipe
menyatakan hal itu. Punya method-nya sudah cukup.

Variabel atau parameter bertipe interface bisa menyimpan nilai apa pun yang memenuhinya.
Memanggil method lewat interface menjalankan method milik nilai di dalamnya. Ini
`exercises/29/03-interface.go`, tempat `dog` dan `cat` masing-masing punya `describe`
sendiri, dan `parrot` mendapat method yang dipromosikan dari `animal`:

```go
func introduce(d describer) {
	fmt.Print("Meet this one: ")
	d.describe()
}

func main() {
	rex := dog{animal: animal{name: "Rex"}}
	tom := cat{animal: animal{name: "Tom"}}
	polly := parrot{animal: animal{name: "Polly"}}

	introduce(rex)

	creatures := []describer{rex, tom, polly, animal{name: "Bug"}}
	for _, c := range creatures {
		c.describe()
	}
}
```

Output:

    Meet this one: Rex is a dog.
    Rex is a dog.
    Tom is a cat.
    Polly is an animal.
    Bug is an animal.

Satu fungsi, dan satu slice, untuk empat tipe yang berbeda. Setiap nilai menjawab dengan
method-nya sendiri. Loop-nya tidak perlu tahu tipe masing-masing, dan tipe baru yang
punya method `describe` langsung berjalan tanpa perubahan di sini.

Nama interface sering berupa kata kerja ditambah `er`, seperti `describer`. Buat interface
tetap kecil. Banyak yang hanya punya satu method.

Kalau suatu tipe kekurangan method, Go berhenti sebelum program berjalan, dan menyebutkan
apa yang kurang. `exercises/29/04-missing-method.go` memberikan `rock`, yang tidak bisa
mendeskripsikan dirinya.

Output:

    # command-line-arguments
    exercises\29\04-missing-method.go:33:12: cannot use rock{…} (value of struct type rock) as describer value in argument to introduce: rock does not implement describer (missing method describe)

::: warn
Method dengan receiver pointer adalah milik pointernya. Kalau `describe` punya receiver
`(c *cat)`, maka `*cat` memenuhi `describer`, sedangkan `cat` tidak:

```go
type describer interface {
	describe()
}

type cat struct {
	name string
}

func (c *cat) describe() {
	fmt.Printf("%s is a cat.\n", c.name)
}

func main() {
	tom := cat{name: "Tom"}
	creatures := []describer{tom}
	fmt.Println(len(creatures))
}
```

Output:

    cannot use tom (variable of struct type cat) as describer value in array or slice literal: cat does not implement describer (method describe has pointer receiver)

Perbaikannya adalah memberikan pointernya: `[]describer{&tom}`.
:::

## Contoh nyata: `fmt.Stringer`

Standard library penuh dengan interface kecil. Package `fmt` mendeklarasikan yang satu ini:

```go
type Stringer interface {
	String() string
}
```

Ketika kamu mencetak nilai dengan `fmt.Println` atau `%v`, `fmt` memeriksa apakah nilai
itu punya method ini, dan kalau punya, memakai teksnya. Ini `exercises/29/05-stringer.go`:

```go
// Chapter 29 example: fmt.Stringer, an interface from the standard library.
// Run with: go run exercises/29/05-stringer.go

package main

import "fmt"

type point struct {
	x int
	y int
}

func (p point) String() string {
	return fmt.Sprintf("(%d, %d)", p.x, p.y)
}

type size struct {
	w int
	h int
}

func main() {
	p := point{x: 3, y: 4}
	fmt.Println(p)                                   // (3, 4)
	fmt.Printf("Position: %v\n", p)                  // Position: (3, 4)
	fmt.Println([]point{{x: 1, y: 2}, {x: 5, y: 6}}) // [(1, 2) (5, 6)]

	// size has no String method, so it prints in the usual struct form.
	fmt.Println(size{w: 3, h: 4}) // {3 4}

	var s fmt.Stringer = p
	fmt.Println(s.String()) // (3, 4)
}
```

`point` tidak pernah menyebut `fmt.Stringer`. Dia punya method-nya, dan itu cukup. Namanya
harus persis `String`, dengan huruf kapital, karena `fmt` adalah package lain, dan Bab 25
menjelaskan bahwa package lain hanya bisa melihat nama yang diekspor. Method bernama
`string` diabaikan.

## PR

Starter PR ada di `exercises/29/homework/`. Setiap starter bisa langsung dijalankan dan
mencetak satu baris pengganti.

::: homework
### Soal 1 — Kendaraan dan mobil

Buka `exercises/29/homework/01-vehicle.go`. File ini punya struct `vehicle` dengan field
`name` dan `km` serta method `describe()` yang mencetak `<name> has driven <km> km.`, dan
`car` yang meng-embed-nya. Beri `vehicle` method `drive(km)` yang menambah field `km`-nya.
Method ini mengubah kendaraannya, jadi butuh receiver pointer, seperti `describe`.

Buat mobil bernama Beetle dan panggil `describe()`. Kendarai sejauh 120 km lalu 30 km,
dengan memanggil `drive` pada mobilnya, panggil `describe()` lagi, dan cetak `beetle.km`.

### Soal 2 — Mengganti method

Buka `exercises/29/homework/02-override.go`. `vehicle` di file ini punya `describe()`, dan
juga `intro()`, yang mencetak `Here comes <name>.` lalu memanggil `v.describe()`. `car`
meng-embed `vehicle` dan menambah field `doors`. Beri `car` method `describe()` sendiri
yang mencetak `<name> is a car with <doors> doors.`

Buat vehicle bernama Cart dan mobil bernama Beetle dengan 2 pintu. Panggil `describe()`
pada keduanya, lalu `intro()` pada keduanya. Sebelum menjalankannya, tulis apa yang kamu
perkirakan dicetak `beetle.intro()`. Jalankan, lalu tambahkan komentar di `main` yang
menjelaskan kenapa baris terakhir berbunyi seperti itu.

### Soal 3 — Memperluas String

Buka `exercises/29/homework/03-extend.go`. Isinya `vehicle` dengan `name`, dan `car` yang
meng-embed `vehicle` dan menambah field `seats`.

1. Beri `vehicle` method `String()` yang mengembalikan `<name>, a vehicle`, sehingga
   memenuhi `fmt.Stringer`. Cetak bike dan beetle dengan `fmt.Println`. Mobilnya tercetak
   dengan teks milik vehicle, karena `String` dipromosikan.
2. Beri `car` method `String()` sendiri. Method ini mengembalikan teks dari `String()`
   milik vehicle yang di-embed, diikuti ` with <seats> seats`.

Cetak keduanya lagi. Baris mobilnya sekarang harus berbunyi
`Beetle, a vehicle with 4 seats`.

### Tantangan — Dua jenis

Buka `exercises/29/homework/04-two-kinds.go`. Buat struct `animal` dengan `name`, dan dua
struct yang meng-embed-nya, `bird` dan `fish`.

- Beri `animal` method `label()` yang mengembalikan namanya. Tulis sekali saja, hanya pada
  `animal`.
- Beri `bird` dan `fish` masing-masing method `move()` sendiri, yang mengembalikan `flies`
  atau `swims` sebagai string.
- Deklarasikan interface `mover` dengan kedua method itu.
- Tulis fungsi `parade(creatures []mover)` yang mencetak `<label> <move>.` untuk setiap
  makhluk.

Taruh satu burung dan dua ikan dalam `[]mover`, lalu panggil `parade`. Burung memenuhi
`mover` dengan satu method miliknya sendiri dan satu yang dipromosikan dari `animal`.
:::

Buntu atau sudah selesai? Buka [halaman solusi
PR](29-composition-and-interfaces-solutions.html).

Bab ini berlanjut di [Bab 29a — Error sebagai interface](29a-errors-as-interfaces.html).
