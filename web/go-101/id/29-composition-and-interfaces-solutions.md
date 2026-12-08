# 29. Komposisi dan interface — Solusi PR

File solusi `.go` ada di `exercises/29/homework/solutions/`.

## Soal 1 — Kendaraan dan mobil

**Soal.** `car` yang mendapat `describe` dari `vehicle` yang di-embed.

**Cara berpikir.** Tipenya sudah tersedia. Literalnya mengisi field yang dinamai sesuai
tipe yang di-embed, dan method yang dipromosikan mengerjakan sisanya.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

type vehicle struct {
	name string
}

func (v vehicle) describe() {
	fmt.Printf("%s is a vehicle.\n", v.name)
}

type car struct {
	vehicle
}

func main() {
	beetle := car{vehicle: vehicle{name: "Beetle"}}
	beetle.describe() // Beetle is a vehicle.
}
```

**Kesalahan umum.**

- Menulis `car{name: "Beetle"}`. Promosi berlaku untuk membaca dan memanggil, tetapi tidak
  di literal. Go berhenti dengan `unknown field name in struct literal of type car`.

## Soal 2 — Mengganti method

**Soal.** `describe` milik `car` mengatakan "car", bukan "vehicle".

**Cara berpikir.** Method dengan nama yang sama pada tipe di luar yang menang. `c.name`
tetap bisa dipakai di dalamnya, karena field-nya dipromosikan.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

type vehicle struct {
	name string
}

func (v vehicle) describe() {
	fmt.Printf("%s is a vehicle.\n", v.name)
}

type car struct {
	vehicle
}

func (c car) describe() {
	fmt.Printf("%s is a car.\n", c.name)
}

func main() {
	cart := vehicle{name: "Cart"}
	beetle := car{vehicle: vehicle{name: "Beetle"}}

	cart.describe()   // Cart is a vehicle.
	beetle.describe() // Beetle is a car.
}
```

Nilai `vehicle` memakai method-nya sendiri. `car` menemukan method-nya sendiri lebih dulu.

## Soal 3 — Memperluas method yang di-embed

**Soal.** `describe` milik `car` menjalankan versi yang di-embed, lalu menambah satu
baris.

**Cara berpikir.** Lewat field-nya, `c.vehicle`, untuk mencapai method di dalam.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

type vehicle struct {
	name string
}

func (v vehicle) describe() {
	fmt.Printf("%s is a vehicle.\n", v.name)
}

type car struct {
	vehicle
}

func (c car) describe() {
	c.vehicle.describe()
	fmt.Println("  It has four wheels.")
}

func main() {
	beetle := car{vehicle: vehicle{name: "Beetle"}}
	beetle.describe()
}
```

Output:

    Beetle is a vehicle.
      It has four wheels.

**Kesalahan umum.**

- Memanggil `c.describe()` di dalam `describe`. Itu memanggil method yang sama lagi dan
  lagi, sampai program crash dengan stack overflow. Pakai `c.vehicle.describe()`.

## Tantangan — Dua jenis

**Soal.** `bird` dan `fish` dalam satu slice, masing-masing dengan `move`-nya sendiri.

**Cara berpikir.** `[]animal` tidak bisa menyimpan keduanya, karena burung bukan `animal`.
Yang mereka miliki bersama adalah sebuah method, jadi tipe slice-nya adalah interface
dengan method itu. Kedua tipe tidak perlu menyebut `mover`.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

type mover interface {
	move()
}

type animal struct {
	name string
}

type bird struct {
	animal
}

func (b bird) move() {
	fmt.Printf("%s flies.\n", b.name)
}

type fish struct {
	animal
}

func (f fish) move() {
	fmt.Printf("%s swims.\n", f.name)
}

func main() {
	creatures := []mover{
		bird{animal: animal{name: "Robin"}},
		fish{animal: animal{name: "Nemo"}},
	}

	for _, c := range creatures {
		c.move()
	}
}
```

Output:

    Robin flies.
    Nemo swims.

Embedding membagi field `name`. Interface membagi cara memanggilnya. Keduanya mengerjakan
tugas yang berbeda, dan sering muncul bersama.

**Kesalahan umum.**

- Memberi `animal` method `move` dan mengharapkan method `animal` bisa mencapai `move`
  milik burung. Tipe yang di-embed tidak tahu apa yang berisi dirinya.

## Selesai?

Kamu bisa membagi kode dengan embedding, dan memperlakukan tipe yang berbeda dengan cara
yang sama lewat interface. Bab terakhir Bagian 6, **Merancang tipe kecil**, membahas cara
membuat tipe yang aman dan enak dipakai.
