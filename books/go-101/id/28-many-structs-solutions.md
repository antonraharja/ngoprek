# 28. Banyak struct bersama — Solusi PR

File solusi ada di `exercises/28/homework/solutions/`. Keempatnya memakai struct `hero`
kecil dan fungsi `newHero` yang sama dari bagian atas setiap starter.

## Soal 1 — Regu pahlawan

**Soal.** Buat slice berisi tiga pahlawan dan cetak masing-masing.

**Cara berpikir.** `newHero` mengembalikan `hero`, jadi literalnya berisi tiga
pemanggilan. Perulangannya hanya membaca, jadi salinan dari `range` tidak masalah.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

type hero struct {
	name  string
	hp    int
	maxHP int
}

func newHero(name string, hp int) hero {
	return hero{name: name, hp: hp, maxHP: hp}
}

func main() {
	party := []hero{
		newHero("Ada", 100),
		newHero("Ben", 80),
		newHero("Cara", 120),
	}

	for _, h := range party {
		fmt.Printf("%s: %d HP\n", h.name, h.hp)
	}
}
```

Output:

    Ada: 100 HP
    Ben: 80 HP
    Cara: 120 HP

## Soal 2 — Total HP

**Soal.** Jumlahkan HP semua pahlawan.

**Cara berpikir.** Pola akumulasi dari Bab 20, dengan membaca *field*, bukan angka biasa.
Perulangan ini juga hanya membaca.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

type hero struct {
	name  string
	hp    int
	maxHP int
}

func newHero(name string, hp int) hero {
	return hero{name: name, hp: hp, maxHP: hp}
}

func main() {
	party := []hero{
		newHero("Ada", 100),
		newHero("Ben", 80),
		newHero("Cara", 120),
	}

	total := 0
	for _, h := range party {
		total = total + h.hp
	}
	fmt.Printf("Team HP: %d\n", total) // Team HP: 300
}
```

## Soal 3 — Siapa yang terluka?

**Soal.** Cetak setiap pahlawan yang `hp`-nya di bawah `maxHP`-nya.

**Cara berpikir.** Serangannya lewat posisi, `party[1].hp`, karena itulah yang mengubah
pahlawan di dalam slice. Lalu `if` membandingkan dua field dari pahlawan yang sama.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

type hero struct {
	name  string
	hp    int
	maxHP int
}

func newHero(name string, hp int) hero {
	return hero{name: name, hp: hp, maxHP: hp}
}

func main() {
	party := []hero{
		newHero("Ada", 100),
		newHero("Ben", 80),
		newHero("Cara", 120),
	}

	party[1].hp = 30 // Ben took some damage

	for _, h := range party {
		if h.hp < h.maxHP {
			fmt.Printf("%s is hurt.\n", h.name) // Ben is hurt.
		}
	}
}
```

**Kesalahan umum.**

- Memberikan serangan di dalam `for _, h := range party` dengan `h.hp = 30`. Itu mengubah
  salinannya. Pahlawan di dalam slice tidak terluka, dan program tidak mencetak apa-apa.

## Tantangan — Pahlawan terkuat

**Soal.** Temukan pahlawan dengan HP terbanyak.

**Cara berpikir.** Akumulasi nilai maksimum: simpan variabel untuk pahlawan terbaik sejauh
ini, dan ganti setiap kali ada yang lebih kuat. Mulai dari pahlawan pertama. `strongest`
adalah salinan, dan itu tidak masalah, karena kamu hanya membacanya.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

type hero struct {
	name  string
	hp    int
	maxHP int
}

func newHero(name string, hp int) hero {
	return hero{name: name, hp: hp, maxHP: hp}
}

func main() {
	party := []hero{
		newHero("Ada", 100),
		newHero("Ben", 80),
		newHero("Cara", 120),
	}

	strongest := party[0]
	for _, h := range party {
		if h.hp > strongest.hp {
			strongest = h
		}
	}
	fmt.Printf("Strongest: %s\n", strongest.name) // Strongest: Cara
}
```

**Kesalahan umum.**

- Memulai dengan `var strongest *hero` dan membaca `strongest.hp` di giliran pertama.
  Pointernya `nil`, jadi program crash dengan
  `invalid memory address or nil pointer dereference`. Mulai dari pahlawan pertama, atau
  periksa `nil` di giliran pertama.
- Memakai `party[0]` pada regu yang kosong. Program crash dengan
  `index out of range [0] with length 0`. Kalau regu bisa kosong, periksa `len(party)`
  dulu.

## Selesai?

Sekarang kamu bisa mengelola seluruh kumpulan struct dengan perulangan yang sudah kamu
kenal, dan kamu tahu di mana `range` memberimu salinan. Berikutnya, **Komposisi dan
interface** menunjukkan cara menulis perilaku bersama cukup sekali.
