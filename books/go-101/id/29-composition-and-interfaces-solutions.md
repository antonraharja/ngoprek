# 29. Komposisi dan interface — Solusi PR

File solusi `.go` ada di `exercises/29/homework/solutions/`.

## Soal 1 — Kendaraan dan mobil

**Soal.** `car` yang berjalan lewat method pointer yang dipromosikan dari `vehicle` yang
di-embed.

**Cara berpikir.** `drive` mengubah `km`, jadi receiver-nya pointer, seperti `describe`.
Method ini milik `vehicle`, dan embedding mempromosikannya, jadi `beetle.drive(120)` adalah
singkatan dari `beetle.vehicle.drive(120)`. `beetle` adalah variabel, jadi Go mengambilkan
lokasi `vehicle`-nya untukmu, dan perubahannya masuk ke mobil itu. `beetle.km` adalah field
yang dipromosikan, jadi membaca angka yang sama.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

type vehicle struct {
	name string
	km   int
}

func (v *vehicle) describe() {
	fmt.Printf("%s has driven %d km.\n", v.name, v.km)
}

func (v *vehicle) drive(km int) {
	v.km = v.km + km
}

type car struct {
	vehicle
}

func main() {
	beetle := car{vehicle: vehicle{name: "Beetle"}}
	beetle.describe() // Beetle has driven 0 km.

	beetle.drive(120)
	beetle.drive(30)
	beetle.describe()      // Beetle has driven 150 km.
	fmt.Println(beetle.km) // 150
}
```

Output:

    Beetle has driven 0 km.
    Beetle has driven 150 km.
    150

**Kesalahan umum.**

- Menulis `func (v vehicle) drive(km int)`, tanpa `*`. Kode ini bisa dikompilasi, tetapi
  setiap perjalanan mengubah salinan, dan mobilnya tetap bilang `0 km`.
- Menulis `car{name: "Beetle"}`. Promosi berlaku untuk membaca dan memanggil, tetapi tidak
  di literal, dan Go berhenti dengan `unknown field name in struct literal of type car`.
  Isi field yang di-embed: `car{vehicle: vehicle{name: "Beetle"}}`.

## Soal 2 — Mengganti method

**Soal.** `car` mendapat `describe` sendiri, dan `intro` yang dipromosikan menunjukkan
`describe` mana yang dipanggilnya.

**Cara berpikir.** Method dengan nama yang sama pada tipe di luar yang menang, jadi
`beetle.describe()` mencetak baris mobil. `c.name` dipromosikan dari vehicle, dan
`c.doors` adalah field milik car sendiri. `intro` berbeda: car tidak punya `intro`, jadi
`beetle.intro()` menjalankan milik vehicle. Di dalamnya, `v` adalah vehicle di dalam mobil,
dan vehicle tidak tahu bahwa ia ada di dalam mobil, seperti kata peringatan di bab tadi.
Jadi `v.describe()` adalah `describe` milik vehicle.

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

func (v vehicle) intro() {
	fmt.Printf("Here comes %s.\n", v.name)
	v.describe()
}

type car struct {
	vehicle
	doors int
}

func (c car) describe() {
	fmt.Printf("%s is a car with %d doors.\n", c.name, c.doors)
}

func main() {
	cart := vehicle{name: "Cart"}
	beetle := car{vehicle: vehicle{name: "Beetle"}, doors: 2}

	cart.describe()   // Cart is a vehicle.
	beetle.describe() // Beetle is a car with 2 doors.

	cart.intro()
	// intro is promoted from vehicle. Inside it, v is the vehicle inside the
	// car, so v.describe() is vehicle's describe: "Beetle is a vehicle."
	beetle.intro()
}
```

Output:

    Cart is a vehicle.
    Beetle is a car with 2 doors.
    Here comes Cart.
    Cart is a vehicle.
    Here comes Beetle.
    Beetle is a vehicle.

**Kesalahan umum.**

- Mengira baris terakhir berbunyi `Beetle is a car with 2 doors.` Itu benar kalau mobil
  adalah sejenis vehicle, seperti di bahasa yang punya inheritance. Di Go, mobil berisi
  sebuah vehicle, dan method milik vehicle hanya melihat vehicle itu. Kalau mobil harus
  memperkenalkan dirinya sebagai mobil, beri `car` method `intro` sendiri.
- Tidak mengisi `doors: 2` di literal. Field-nya mendapat nilai nol, dan barisnya bilang
  `0 doors`.

## Soal 3 — Memperluas String

**Soal.** `vehicle` dan `car` masing-masing menjelaskan dirinya lewat `String()`, dan teks
mobilnya dibangun di atas teks vehicle.

**Cara berpikir.** Kalau hanya ada `vehicle.String()`, method itu dipromosikan, jadi mobil
juga sebuah `fmt.Stringer`, dan tercetak `Beetle, a vehicle`. Itulah hasil langkah 1. Lalu
`car` mendapat `String()` sendiri, yang menggantikan versi yang dipromosikan, seperti
`describe` di Soal 2. Untuk membangun di atas teks di dalam, panggil lewat field-nya,
`c.vehicle.String()`, lalu tambahkan ke string yang dikembalikannya. `String()`
mengembalikan teks, bukan mencetak, jadi `fmt.Sprintf` yang menyusun hasilnya.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

type vehicle struct {
	name string
}

func (v vehicle) String() string {
	return fmt.Sprintf("%s, a vehicle", v.name)
}

type car struct {
	vehicle
	seats int
}

func (c car) String() string {
	return fmt.Sprintf("%s with %d seats", c.vehicle.String(), c.seats)
}

func main() {
	bike := vehicle{name: "Bike"}
	beetle := car{vehicle: vehicle{name: "Beetle"}, seats: 4}

	fmt.Println(bike)   // Bike, a vehicle
	fmt.Println(beetle) // Beetle, a vehicle with 4 seats
}
```

Output:

    Bike, a vehicle
    Beetle, a vehicle with 4 seats

**Kesalahan umum.**

- Memanggil `c.String()` di dalam `String` milik car. Itu memanggil method yang sama lagi,
  dan lagi, sampai program crash karena stack overflow. Pakai `c.vehicle.String()`.
- Menamai method milik car `string`, dengan huruf kecil. `fmt` hanya memakai method yang
  persis `String() string`, jadi ia tetap menemukan `vehicle.String()` yang dipromosikan,
  dan baris mobilnya tetap `Beetle, a vehicle`.
- Mencetak di dalam `String()` dengan `fmt.Println`, bukan mengembalikan teksnya. Method
  `String()` harus mengembalikan string, dan Go berhenti dengan `missing return`.

## Tantangan — Dua jenis

**Soal.** Satu `bird` dan dua `fish` dalam satu slice, diberikan ke satu fungsi yang butuh
nama dan cara bergerak dari masing-masing.

**Cara berpikir.** `[]animal` tidak bisa menyimpan mereka, karena burung bukan `animal`.
Yang mereka miliki bersama adalah sekumpulan method, jadi tipe slice-nya adalah interface
dengan method-method itu. `label()` sama untuk setiap makhluk, jadi ditaruh di `animal`,
dan embedding mempromosikannya ke `bird` dan `fish`. `move()` berbeda, jadi setiap tipe
punya miliknya sendiri. Burung lalu punya kedua method, satu dipromosikan dan satu miliknya
sendiri, dan hanya itu yang diminta `mover`. `parade` hanya melihat `mover`, jadi ia tidak
bisa memanggil apa pun selain `label()` dan `move()`.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

type mover interface {
	label() string
	move() string
}

type animal struct {
	name string
}

func (a animal) label() string {
	return a.name
}

type bird struct {
	animal
}

func (b bird) move() string {
	return "flies"
}

type fish struct {
	animal
}

func (f fish) move() string {
	return "swims"
}

func parade(creatures []mover) {
	for _, c := range creatures {
		fmt.Printf("%s %s.\n", c.label(), c.move())
	}
}

func main() {
	creatures := []mover{
		bird{animal: animal{name: "Robin"}},
		fish{animal: animal{name: "Nemo"}},
		fish{animal: animal{name: "Dory"}},
	}

	parade(creatures)
}
```

Output:

    Robin flies.
    Nemo swims.
    Dory swims.

Embedding membagi field `name` dan method `label`. Interface membagi cara memanggilnya.
Keduanya mengerjakan tugas yang berbeda, dan sering muncul bersama.

**Kesalahan umum.**

- Menulis `c.name` di `parade`. `c` adalah `mover`, dan interface hanya punya method-nya,
  jadi Go berhenti dengan `c.name undefined (type mover has no field or method name)`.
  Pakai `c.label()`.
- Menaruh `animal` di dalam slice. Ia punya `label` tetapi tidak punya `move`, jadi Go
  berhenti dengan `animal does not implement mover (missing method move)`.

## Selesai?

Kamu bisa membagi kode dengan embedding, dan memperlakukan tipe yang berbeda dengan cara
yang sama lewat interface. Bab ini berlanjut di [Bab 29a — Error sebagai
interface](29a-errors-as-interfaces.html), dengan interface yang paling sering kamu pakai.
