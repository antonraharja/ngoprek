# 27. Pointer — Solusi PR

File solusi `.go` ada di `exercises/27/homework/solutions/`.

## Soal 1 — Titik dengan move

**Soal.** Jalankan sebuah titik menuju titik lain selangkah demi selangkah, sambil
mencetak posisinya, sampai tiba.

**Cara berpikir.** `move` mengubah field, jadi butuh receiver pointer, dan `distance` juga
diberi receiver pointer supaya sama. Perjalanannya adalah `for` dengan kondisi, dari Bab
18, dan kondisinya memanggil method: `a.distance(b) > 0`. Setiap `a.move(1, 1)` mengubah
`a`, jadi pemeriksaan berikutnya melihat posisi baru, dan loop berhenti saat `a` tepat di
`b`. Penghitung `steps` bertambah satu setiap ronde. `%.3f` mencetak jarak dengan tiga
desimal.

**Solusi yang dikerjakan.**

```go
package main

import (
	"fmt"
	"math"
)

type point struct {
	x float64
	y float64
}

func (p *point) distance(other point) float64 {
	dx := p.x - other.x
	dy := p.y - other.y
	return math.Sqrt(dx*dx + dy*dy)
}

func (p *point) move(dx float64, dy float64) {
	p.x = p.x + dx
	p.y = p.y + dy
}

func main() {
	a := point{x: 0, y: 0}
	b := point{x: 5, y: 5}

	steps := 0
	for a.distance(b) > 0 {
		a.move(1, 1)
		steps++
		fmt.Printf("step %d: (%v, %v), distance %.3f\n", steps, a.x, a.y, a.distance(b))
	}
	fmt.Printf("Reached b in %d steps.\n", steps)
}
```

Output:

    step 1: (1, 1), distance 5.657
    step 2: (2, 2), distance 4.243
    step 3: (3, 3), distance 2.828
    step 4: (4, 4), distance 1.414
    step 5: (5, 5), distance 0.000
    Reached b in 5 steps.

**Kesalahan umum.**

- Menulis `func (p point) move(...)` tanpa `*`. Kode ini bisa dikompilasi, tetapi
  perpindahannya mengubah salinan, `a` tidak pernah mendekat, dan loop-nya tidak pernah
  berhenti. Hentikan dengan Ctrl + C.
- Melangkah dengan jarak yang tidak pernah tepat mendarat di `b`, misalnya `(1, 2)`.
  Jaraknya turun, lalu naik lagi, tetapi tidak pernah tepat 0, jadi loop-nya berjalan
  terus. Perjalanan ke target lain butuh aturan berhenti lain, misalnya `distance < 1`.
- Lupa menambahkan `"math"` ke import. Go berhenti dengan `undefined: math`.

## Soal 2 — Karakter

**Soal.** Dua karakter, method yang membuat satu melukai yang lain, dan pertarungan yang
berjalan sampai salah satunya tumbang.

**Cara berpikir.** `attack` mengubah target, bukan penyerangnya, jadi target masuk sebagai
`*character`. `keiko` dan `ogre` sudah berupa pointer, karena `newCharacter` mengembalikan
pointer, jadi `keiko.attack(ogre, 25)` memberikan ogre itu sendiri. Di dalamnya,
`target.takeDamage(amount)` memakai lagi aturan yang menjaga `hp` tetap 0 atau lebih.
Pertarungannya adalah `for` dengan kondisi `keiko.isAlive() && ogre.isAlive()`, dan `if`
mencegah ogre yang sudah kalah membalas di ronde yang sama.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

type character struct {
	name  string
	hp    int
	maxHP int
}

func newCharacter(name string, hp int) *character {
	return &character{name: name, hp: hp, maxHP: hp}
}

func (c *character) takeDamage(amount int) {
	c.hp = c.hp - amount
	if c.hp < 0 {
		c.hp = 0
	}
}

func (c *character) heal(amount int) {
	c.hp = c.hp + amount
	if c.hp > c.maxHP {
		c.hp = c.maxHP
	}
}

func (c *character) isAlive() bool {
	return c.hp > 0
}

func (c *character) report() {
	fmt.Printf("%s: %d / %d HP (alive: %v)\n", c.name, c.hp, c.maxHP, c.isAlive())
}

func (c *character) attack(target *character, amount int) {
	fmt.Printf("%s hits %s for %d.\n", c.name, target.name, amount)
	target.takeDamage(amount)
}

func main() {
	keiko := newCharacter("Keiko", 100)
	ogre := newCharacter("Ogre", 60)

	for keiko.isAlive() && ogre.isAlive() {
		keiko.attack(ogre, 25)
		if ogre.isAlive() {
			ogre.attack(keiko, 15)
		}
	}

	keiko.report() // Keiko: 70 / 100 HP (alive: true)
	ogre.report()  // Ogre: 0 / 60 HP (alive: false)
}
```

Output:

    Keiko hits Ogre for 25.
    Ogre hits Keiko for 15.
    Keiko hits Ogre for 25.
    Ogre hits Keiko for 15.
    Keiko hits Ogre for 25.
    Keiko: 70 / 100 HP (alive: true)
    Ogre: 0 / 60 HP (alive: false)

**Kesalahan umum.**

- Menulis `attack(target character, amount int)`, tanpa `*`. `ogre` dan `keiko` adalah
  pointer, jadi Go berhenti di pemanggilan dengan
  `cannot use keiko (variable of type *character) as character value in argument to ogre.attack`.
  Menulis `*ogre` dan `*keiko` di pemanggilan memang bisa dikompilasi, tetapi method-nya
  lalu melukai salinan, dan pertarungannya tidak pernah selesai. Pertahankan `*` di
  parameternya.
- Tidak menulis `if ogre.isAlive()`. Ogre dengan 0 HP tetap membalas sekali, dan Keiko
  berakhir dengan 55 HP.

## Soal 3 — Stack

**Soal.** Stack berisi string dengan `push`, `pop`, `peek`, dan `size`, di mana
`pop` dan `peek` memberi tahu kalau stack kosong, bukan crash.

**Cara berpikir.** `push` dan `pop` mengubah `items`, jadi menurut aturan 1
keduanya butuh receiver pointer, dan menurut aturan 2 `peek` dan `size` juga. Puncaknya
adalah item terakhir, di indeks `len(s.items) - 1`. Untuk pop, simpan item itu, lalu
potong dengan `s.items[:last]`, yaitu semua yang sebelum indeks terakhir. Periksa
panjangnya lebih dulu: tanpa item, `last` bernilai `-1`, dan `s.items[-1]` menghentikan
program. `bool`-nya memberi tahu pemanggil apakah memang ada item.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

type stack struct {
	items []string
}

func (s *stack) push(v string) {
	s.items = append(s.items, v)
}

func (s *stack) pop() (string, bool) {
	if len(s.items) == 0 {
		return "", false
	}
	last := len(s.items) - 1
	top := s.items[last]
	s.items = s.items[:last]
	return top, true
}

func (s *stack) peek() (string, bool) {
	if len(s.items) == 0 {
		return "", false
	}
	return s.items[len(s.items)-1], true
}

func (s *stack) size() int {
	return len(s.items)
}

func main() {
	s := stack{}
	s.push("a")
	s.push("b")
	s.push("c")

	fmt.Println("size:", s.size()) // size: 3
	top, _ := s.peek()
	fmt.Println("top:", top) // top: c

	v, _ := s.pop()
	fmt.Println("popped:", v) // popped: c
	v, _ = s.pop()
	fmt.Println("popped:", v) // popped: b

	for s.size() > 0 {
		v, _ := s.pop()
		fmt.Println("popped:", v) // popped: a
	}

	v, ok := s.pop()
	fmt.Printf("empty pop: %q %v\n", v, ok) // empty pop: "" false
}
```

Output:

    size: 3
    top: c
    popped: c
    popped: b
    popped: a
    empty pop: "" false

**Kesalahan umum.**

- Memberi `push` receiver nilai, `func (s stack) push(v string)`. Ia menambah ke
  salinan, dan `s.size()` di `main` tetap `0`.
- Menulis `s.items[:last-1]`. Ujung rentang slice tidak ikut, jadi `[:last]` sudah
  membuang item puncak; `last-1` membuang dua.
- Membaca `s.items[len(s.items)-1]` sebelum memeriksa panjangnya. Pada stack kosong itu
  indeks `-1`, dan program berhenti dengan `index out of range [-1]`.

## Tantangan — Anjing dan temannya

**Soal.** Anjing yang temannya berupa pointer ke anjing lain, atau `nil`.

**Cara berpikir.** Field `*dog` berarti "mengarah ke seekor anjing, atau tidak ke
mana-mana". `newDog` tidak mengisinya, jadi nilainya mulai dari `nil`. `describe` harus
memeriksa `nil` sebelum membaca `d.friend.name`.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

type dog struct {
	name   string
	friend *dog
}

func newDog(name string) *dog {
	return &dog{name: name}
}

func (d *dog) describe() {
	if d.friend == nil {
		fmt.Printf("%s has no friend.\n", d.name)
		return
	}
	fmt.Printf("%s is friends with %s.\n", d.name, d.friend.name)
}

func main() {
	rex := newDog("Rex")
	lassie := newDog("Lassie")
	rex.describe()
	lassie.describe()

	rex.friend = lassie
	rex.describe()
	lassie.describe()

	rex.friend.name = "Lady"
	rex.describe()
	lassie.describe()
}
```

Output:

    Rex has no friend.
    Lassie has no friend.
    Rex is friends with Lassie.
    Lassie has no friend.
    Rex is friends with Lady.
    Lady has no friend.

Dua baris terakhir menunjukkan pembagiannya. `rex.friend` dan `lassie` mengarah ke anjing
yang sama, jadi mengubah nama lewat yang satu terlihat lewat yang lain. Field `dog`
sebagai ganti `*dog` bahkan tidak bisa dikompilasi, dengan pesan
`invalid recursive type: dog refers to itself`, karena seekor anjing harus berisi seekor
anjing utuh, yang berisi seekor anjing utuh lagi, tanpa akhir. Pointer punya ukuran yang
tetap.

**Kesalahan umum.**

- Membaca `d.friend.name` tanpa pemeriksaan `nil`. Pemanggilan `describe` pertama crash
  dengan `invalid memory address or nil pointer dereference`.

## Selesai?

Sekarang kamu bisa mengubah nilai lewat pointer, dan memilih receiver untuk sebuah method.
Berikutnya, **Banyak struct bersama** menempatkan struct di dalam slice dan map, tempat
salinan dari Bab 26 kembali sebagai jebakan.
