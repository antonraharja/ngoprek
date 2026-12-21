# 29a. Error sebagai interface — Solusi PR

File solusi `.go` ada di `exercises/29/homework/solutions/`.

## Soal 1 — Error umur

**Soal.** Tipe error buatanmu sendiri yang pesannya bergantung pada nilai yang disimpannya.

**Cara berpikir.** Tipe apa pun yang punya method `Error() string` adalah `error`. Method
itu method biasa, jadi ia bisa memutuskan apa yang dikatakan: `if` pada `e.age` memilih
salah satu dari dua pesan, dan `fmt.Sprintf` memasukkan umurnya. `checkAge` mengembalikan
nilai `ageError` sebagai `error`-nya, atau `nil` kalau umurnya baik. Pemanggil mencetak
error-nya dengan `%v`, dan `fmt` memanggil `Error()` untuk teksnya.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

type ageError struct {
	age int
}

func (e ageError) Error() string {
	if e.age < 0 {
		return fmt.Sprintf("age %d is below 0", e.age)
	}
	return fmt.Sprintf("age %d is above 150", e.age)
}

func checkAge(age int) error {
	if age < 0 || age > 150 {
		return ageError{age: age}
	}
	return nil
}

func report(age int) {
	err := checkAge(age)
	if err != nil {
		fmt.Printf("%d: %v\n", age, err)
		return
	}
	fmt.Printf("%d: OK\n", age)
}

func main() {
	report(30)  // 30: OK
	report(-3)  // -3: age -3 is below 0
	report(200) // 200: age 200 is above 150
}
```

Output:

    30: OK
    -3: age -3 is below 0
    200: age 200 is above 150

**Kesalahan umum.**

- Menamai method-nya `error()`, dengan huruf kecil. Maka `ageError` tidak punya method
  `Error`, dan `return ageError{age: age}` berhenti dengan
  `ageError does not implement error (missing method Error)`.
- Mengembalikan `ageError{}` tanpa umur. Field-nya `0`, jadi pesannya berbunyi
  `age 0 is above 150`.

## Soal 2 — Gold tidak cukup

**Soal.** Fungsi yang mengembalikan error dengan informasi tambahan, dan pemanggil yang
membacanya.

**Cara berpikir.** Pesannya saja tidak menyebut berapa gold yang kurang, tetapi nilai
`goldError` menyebutnya, di field `need`. `buy` mengisinya: `price - gold`. Pemanggil hanya
memegang `error`, dan interface hanya punya method-nya, jadi `err.need` tidak bisa dipakai.
Type assertion `short, ok := err.(goldError)` mengeluarkan `goldError`-nya, dan `short.need`
lalu menjadi field biasa. `else` menangani jenis error lain, kalau suatu saat `buy`
mengembalikannya.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

type goldError struct {
	need int
}

func (e goldError) Error() string {
	return "not enough gold"
}

func buy(gold int, price int) (int, error) {
	if gold < price {
		return gold, goldError{need: price - gold}
	}
	return gold - price, nil
}

func tryBuy(gold int) {
	left, err := buy(gold, 50)
	if err != nil {
		short, ok := err.(goldError)
		if ok {
			fmt.Printf("You need %d more gold.\n", short.need)
		} else {
			fmt.Println("Error:", err)
		}
		return
	}
	fmt.Printf("Bought. %d gold left.\n", left)
}

func main() {
	tryBuy(30) // You need 20 more gold.
	tryBuy(80) // Bought. 30 gold left.
}
```

Output:

    You need 20 more gold.
    Bought. 30 gold left.

**Kesalahan umum.**

- Menulis `err.need`. Go berhenti dengan
  `err.need undefined (type error has no field or method need)`. Minta tipe sebenarnya
  lebih dulu.
- Menulis assertion `err.(*goldError)`. `buy` mengembalikan nilai `goldError`, bukan
  pointer, jadi `ok` bernilai `false`, dan program mencetak `Error: not enough gold`. Tipe
  di assertion harus sama dengan yang dikembalikan fungsinya.

## Selesai?

Kamu bisa membuat tipe error sendiri, dan meminta nilai di dalam sebuah interface. Bab
terakhir Bagian 6, **Merancang tipe kecil**, membahas cara
membuat tipe yang aman dan enak dipakai.
