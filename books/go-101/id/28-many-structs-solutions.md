# 28. Banyak struct bersama — Solusi PR

File solusi ada di `exercises/28/homework/solutions/`. Keempatnya memakai struct `hero`
kecil dan fungsi `newHero` yang sama dari bagian atas setiap starter.

## Soal 1 — Regu pahlawan

**Soal.** Method `line`, fungsi `rollCall` yang memberi nomor pada regu, dan regu yang
bertambah satu.

**Cara berpikir.** `line` hanya membaca, jadi receiver nilai sudah cukup, dan method ini
mengembalikan teksnya dengan `fmt.Sprintf`, bukan mencetaknya. `rollCall` menerima slice
sebagai parameter, jadi loop yang sama mencetak regu sebelum dan sesudah Dan bergabung.
`range` memberi posisi sekaligus pahlawannya. Posisi dimulai dari 0, jadi nomor di layar
adalah `i+1`. `append` mengembalikan slice yang lebih panjang, yang disimpan kembali ke
`party`, seperti di Bab 22.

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

func (h hero) line() string {
	return fmt.Sprintf("%s (%d HP)", h.name, h.hp)
}

func rollCall(party []hero) {
	for i, h := range party {
		fmt.Printf("%d. %s\n", i+1, h.line())
	}
}

func main() {
	party := []hero{
		newHero("Ada", 100),
		newHero("Ben", 80),
		newHero("Cara", 120),
	}
	rollCall(party)

	party = append(party, newHero("Dan", 90))
	fmt.Println("Dan joins the party.")
	rollCall(party)
}
```

Output:

    1. Ada (100 HP)
    2. Ben (80 HP)
    3. Cara (120 HP)
    Dan joins the party.
    1. Ada (100 HP)
    2. Ben (80 HP)
    3. Cara (120 HP)
    4. Dan (90 HP)

**Kesalahan umum.**

- Mencetak `i`, bukan `i+1`. Daftarnya lalu dimulai dari `0. Ada (100 HP)`.
- Menulis `append(party, newHero("Dan", 90))` di barisnya sendiri. Go berhenti dengan
  `append(party, newHero("Dan", 90)) (value of type []hero) is not used`. Simpan
  kembali hasilnya: `party = append(...)`.

## Soal 2 — Total HP

**Soal.** Jumlahkan HP regu dan HP maksimumnya, lalu tunjukkan seberapa sehat regunya
sebagai persentase.

**Cara berpikir.** Pola akumulasi dari Bab 20, dengan dua total berjalan dalam loop yang
sama, masing-masing membaca *field* yang berbeda. Loop ini hanya membaca, jadi salinan di
`h` tidak masalah. Persentasenya adalah `total * 100 / totalMax`. Kalikan dulu: pada
bilangan bulat, `250 / 300` hasilnya `0`, seperti yang ditunjukkan Bab 13.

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
	party[2].hp = 70 // Cara took 50 damage

	total := 0
	totalMax := 0
	for _, h := range party {
		total = total + h.hp
		totalMax = totalMax + h.maxHP
	}
	percent := total * 100 / totalMax
	fmt.Printf("Party HP: %d / %d, %d percent\n", total, totalMax, percent) // Party HP: 250 / 300, 83 percent
}
```

Output:

    Party HP: 250 / 300, 83 percent

**Kesalahan umum.**

- Menulis `total / totalMax * 100`. Pembagiannya dikerjakan lebih dulu dan hasilnya `0`,
  jadi barisnya berbunyi `0 percent`.
- Menambahkan `h.hp` ke kedua total, setelah menyalin baris pertama. Barisnya lalu berbunyi
  `250 / 250, 100 percent`, dan pahlawan yang terluka tidak terlihat.

## Soal 3 — Siapa yang terluka?

**Soal.** Method `takeDamage`, jebakan yang melukai setiap pahlawan dengan jumlah berbeda,
dan laporan siapa yang terluka atau tumbang.

**Cara berpikir.** `takeDamage` mengubah pahlawannya, jadi butuh receiver pointer, dan
aturan tidak pernah di bawah 0 sama dengan aturan karakter di Bab 27. Kedua slice sejajar
menurut posisi, jadi satu indeks melayani keduanya: dalam `for i := range party`,
`party[i]` adalah pahlawannya dan `damage[i]` adalah serangannya.
`party[i].takeDamage(...)` bekerja pada pahlawan di dalam slice, bukan pada salinan.
Laporannya hanya membaca, jadi loop kedua boleh memakai `for _, h := range party`. Periksa
0 lebih dulu: pahlawan yang tumbang juga di bawah `maxHP`.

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

// takeDamage lowers hp by amount, but never below 0.
func (h *hero) takeDamage(amount int) {
	h.hp = h.hp - amount
	if h.hp < 0 {
		h.hp = 0
	}
}

func main() {
	party := []hero{
		newHero("Ada", 100),
		newHero("Ben", 80),
		newHero("Cara", 120),
	}
	damage := []int{0, 100, 30}

	for i := range party {
		party[i].takeDamage(damage[i])
	}

	for _, h := range party {
		if h.hp == 0 {
			fmt.Printf("%s is down.\n", h.name) // Ben is down.
		} else if h.hp < h.maxHP {
			fmt.Printf("%s is hurt: %d / %d HP\n", h.name, h.hp, h.maxHP) // Cara is hurt: 90 / 120 HP
		}
	}
}
```

Output:

    Ben is down.
    Cara is hurt: 90 / 120 HP

**Kesalahan umum.**

- Memberikan serangan di dalam `for _, h := range party` dengan `h.takeDamage(...)`. Itu
  mengubah salinan `h`. Pahlawan di dalam slice tidak terluka, dan program tidak mencetak
  apa-apa.
- Menulis `else if` terbalik, dengan pemeriksaan `hp < maxHP` lebih dulu. Nilai 0 milik Ben
  juga di bawah 80, jadi ia dilaporkan sebagai `Ben is hurt: 0 / 80 HP` dan tidak pernah
  sebagai tumbang.

## Tantangan — Pahlawan terkuat

**Soal.** Temukan pahlawan dengan HP terbanyak, dan buat pahlawan itu di dalam regu
menerima serangan.

**Cara berpikir.** Akumulasi nilai maksimum seperti sebelumnya, tetapi simpan posisi
pahlawan terbaik, `best`, bukan salinannya. Mulai dari `0`, pahlawan pertama.
Perbandingannya membaca `party[best].hp`, jadi selalu melihat pahlawan di dalam slice.
Setelah loop selesai, `party[best].takeDamage(50)` mengubah pahlawan itu. Loop terakhir
hanya membaca, jadi salinan di `h` tidak masalah di sana.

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

// takeDamage lowers hp by amount, but never below 0.
func (h *hero) takeDamage(amount int) {
	h.hp = h.hp - amount
	if h.hp < 0 {
		h.hp = 0
	}
}

func main() {
	party := []hero{
		newHero("Ada", 100),
		newHero("Ben", 80),
		newHero("Cara", 120),
	}

	best := 0 // position of the strongest hero so far
	for i := range party {
		if party[i].hp > party[best].hp {
			best = i
		}
	}
	fmt.Printf("Strongest: %s\n", party[best].name) // Strongest: Cara

	party[best].takeDamage(50)

	for _, h := range party {
		fmt.Printf("%s: %d / %d HP\n", h.name, h.hp, h.maxHP)
	}
}
```

Output:

    Strongest: Cara
    Ada: 100 / 100 HP
    Ben: 80 / 80 HP
    Cara: 70 / 120 HP

**Kesalahan umum.**

- Menyimpan salinan, `strongest := party[0]` dan `strongest = h` di dalam loop, lalu
  memanggil `strongest.takeDamage(50)`. Namanya benar, tetapi serangannya kena salinan, dan
  baris terakhir tetap `Cara: 120 / 120 HP`.
- Memakai `party[0]` pada regu kosong. Program crash dengan
  `index out of range [0] with length 0`. Kalau regunya bisa kosong, periksa `len(party)`
  lebih dulu.

## Selesai?

Sekarang kamu bisa mengelola seluruh kumpulan struct dengan loop yang sudah kamu
kenal, dan kamu tahu di mana `range` memberimu salinan. Berikutnya, **Komposisi dan
interface** menunjukkan cara menulis perilaku bersama cukup sekali.
