# 26. Struct dan method — Solusi PR

File solusi `.go` ada di `exercises/26/homework/solutions/`.

## Soal 1 — Persegi panjang

**Soal.** Struct `rectangle` dengan `area`, `perimeter`, `isSquare`, dan method
`show` yang memakai tiga method lainnya.

**Cara berpikir.** Tiga method pertama masing-masing menjawab satu pertanyaan tentang
field-nya dan mengembalikan jawabannya. Tidak ada yang mengubah persegi panjangnya, jadi
receiver nilai cocok. `show` juga method, jadi di dalamnya `r` adalah persegi panjang
itu, dan `r.area()` memanggil method lain pada nilai yang sama. Dengan begitu setiap
rumus hanya ada di satu tempat.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

type rectangle struct {
	w int
	h int
}

func (r rectangle) area() int {
	return r.w * r.h
}

func (r rectangle) perimeter() int {
	return 2 * (r.w + r.h)
}

func (r rectangle) isSquare() bool {
	return r.w == r.h
}

func (r rectangle) show() {
	fmt.Printf("%dx%d: area %d, perimeter %d, square %v\n", r.w, r.h, r.area(), r.perimeter(), r.isSquare())
}

func main() {
	r1 := rectangle{w: 3, h: 4}
	r2 := rectangle{w: 5, h: 5}

	r1.show() // 3x4: area 12, perimeter 14, square false
	r2.show() // 5x5: area 25, perimeter 20, square true
}
```

Output:

    3x4: area 12, perimeter 14, square false
    5x5: area 25, perimeter 20, square true

**Kesalahan umum.**

- Menulis `area()` tanpa `r.` di dalam `show`. Method bukan fungsi biasa, jadi Go
  berhenti dengan `undefined: area`. Panggil pada receiver-nya: `r.area()`.
- Menulis `r.area` tanpa tanda kurung di argumen `Printf`. Itu method-nya sendiri,
  bukan hasilnya, dan `go vet` memberi peringatan.

## Soal 2 — Anjing yang menggonggong

**Soal.** Dua anjing yang menggonggong dengan namanya sendiri, dan method `greet` yang
menerima anjing lain.

**Cara berpikir.** Receiver adalah anjing di depan titik, dan parameternya anjing yang
lain. Pada `rex.greet(lassie)`, `d` adalah Rex dan `other` adalah Lassie, jadi
method-nya membaca satu nama dari masing-masing.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

type dog struct {
	name string
}

func (d dog) bark() {
	fmt.Printf("%s: Woof!\n", d.name)
}

func (d dog) greet(other dog) {
	fmt.Printf("%s sniffs %s.\n", d.name, other.name)
}

func main() {
	rex := dog{name: "Rex"}
	lassie := dog{name: "Lassie"}

	rex.bark()    // Rex: Woof!
	lassie.bark() // Lassie: Woof!

	rex.greet(lassie) // Rex sniffs Lassie.
	lassie.greet(rex) // Lassie sniffs Rex.
}
```

Output:

    Rex: Woof!
    Lassie: Woof!
    Rex sniffs Lassie.
    Lassie sniffs Rex.

**Kesalahan umum.**

- Menulis `d.name` dua kali di `greet`. Maka `rex.greet(lassie)` mencetak
  `Rex sniffs Rex.` Nama anjing yang lain adalah `other.name`.
- Memakai variabel `name` di luar fungsi, bukan field-nya. Kedua anjing lalu mencetak
  nama yang sama.

## Soal 3 — Label harga

**Soal.** `label` menjelaskan sebuah item, dan `withDiscount` mengembalikan salinan
yang lebih murah sementara aslinya tetap dengan harganya.

**Cara berpikir.** Receiver nilai adalah salinan, dan di sini itulah yang kamu mau.
`withDiscount` menurunkan harga salinannya lalu mengembalikannya. Pemanggil menyimpan
hasilnya di variabel baru, `sale`, jadi sekarang ada dua item. Potongannya adalah
`price * percent / 100`. Kalikan dulu: `percent / 100` saja hasilnya `0` pada bilangan
bulat, seperti yang ditunjukkan Bab 13.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

type item struct {
	name  string
	price int
}

func (it item) label() string {
	return fmt.Sprintf("%s: %d gold", it.name, it.price)
}

func (it item) withDiscount(percent int) item {
	it.price = it.price - it.price*percent/100
	return it
}

func main() {
	sword := item{name: "sword", price: 50}
	sale := sword.withDiscount(20)

	fmt.Println(sword.label()) // sword: 50 gold
	fmt.Println(sale.label())  // sword: 40 gold
}
```

Output:

    sword: 50 gold
    sword: 40 gold

**Kesalahan umum.**

- Menulis `it.price * (percent / 100)`. `20 / 100` adalah `0`, jadi tidak ada yang
  dipotong.
- Memanggil `sword.withDiscount(20)` di barisnya sendiri lalu mencetak `sword.label()`.
  Hasilnya dibuang, dan pedangnya tetap seharga 50.

## Tantangan — Ruangan

**Soal.** Ruangan yang bisa mendaftar pintu keluarnya secara terurut dan menjelaskan
dirinya sendiri.

**Cara berpikir.** `exitNames` adalah pola kumpulkan, urutkan, dan kembalikan dari Bab
23, dengan `r.exits` sebagai map-nya. `describe` mencetak baris demi baris, dan hanya
mencetak item kalau `len(r.items)` lebih dari 0. Method ini memanggil `r.exitNames()` dan
menggabungkan hasilnya. Receiver nilai sudah cukup, karena tidak ada yang berubah. Method
bisa dipanggil pada struct yang dibaca langsung dari map, seperti `rooms[1].describe()`.

**Solusi yang dikerjakan.**

```go
package main

import (
	"fmt"
	"slices"
	"strings"
)

type room struct {
	name        string
	description string
	exits       map[string]int
	items       []string
}

func (r room) exitNames() []string {
	names := []string{}
	for direction := range r.exits {
		names = append(names, direction)
	}
	slices.Sort(names)
	return names
}

func (r room) describe() {
	fmt.Printf("-- %s --\n", r.name)
	fmt.Println(r.description)
	if len(r.items) > 0 {
		fmt.Println("Items here: " + strings.Join(r.items, ", "))
	}
	fmt.Println("Exits: " + strings.Join(r.exitNames(), ", "))
}

func main() {
	rooms := map[int]room{
		1: {
			name:        "Forest Path",
			description: "You are on a moss covered forest path. Birdsong drifts on the air.",
			exits:       map[string]int{"north": 2},
		},
		2: {
			name:        "Clearing",
			description: "A small clearing of wildflowers.",
			exits:       map[string]int{"south": 1, "east": 3},
			items:       []string{"torch"},
		},
	}

	rooms[1].describe()
	rooms[2].describe()
}
```

Output:

    -- Forest Path --
    You are on a moss covered forest path. Birdsong drifts on the air.
    Exits: north
    -- Clearing --
    A small clearing of wildflowers.
    Items here: torch
    Exits: east, south

**Kesalahan umum.**

- Melakukan range atas `r.exits` dan langsung mencetak, tanpa mengurutkan. Urutan
  `east` dan `south` lalu berubah dari satu run ke run berikutnya.
- Mencetak `Items here:` tanpa apa pun di belakangnya untuk Forest Path. Periksa
  `len(r.items) > 0` lebih dulu.

## Selesai?

Kamu bisa mengelompokkan data dalam struct dan memberinya method yang membacanya. Method
yang mengubah aslinya butuh lebih dari itu: dengan receiver nilai, perubahannya jatuh ke
salinan. Bab berikutnya, **Pointer**, memungkinkan method mengubah aslinya.
