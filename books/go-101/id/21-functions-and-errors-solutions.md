# 21. Fungsi — Solusi PR

File solusi `.go` ada di `exercises/21/homework/solutions/`.

## Soal 1 — Sapa

**Soal.** Fungsi `greet` yang mencetak sapaan, dipanggil tiga kali.

**Cara berpikir.** Satu parameter, satu baris cetak. Fungsinya berada di luar `main`, dan
`main` memberikan string pada setiap panggilan.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

func greet(name string) {
	fmt.Printf("Hello, %s!\n", name)
}

func main() {
	greet("Keiko")
	greet("Arif")
	greet("World")
}
```

Output:

    Hello, Keiko!
    Hello, Arif!
    Hello, World!

**Kesalahan umum.**

- Menulis `return` dan tipe kembalian padahal fungsinya harus mencetak. Fungsi ini
  langsung mencetak, dan pemanggil tidak butuh nilai kembalian.
- Tidak menulis tipe parameter, seperti `func greet(name) {`. Go membaca `name` sebagai
  tipe yang belum pernah didengarnya, dan berhenti dengan `undefined: name`.

## Soal 2 — isEven

**Soal.** Kembalikan `true` atau `false` sesuai genap atau tidaknya sebuah bilangan.
Tidak ada pencetakan di dalam fungsi.

**Cara berpikir.** `n%2 == 0` sudah berupa bool. Langsung `return`, dan biarkan pemanggil
yang mencetaknya.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

func isEven(n int) bool {
	return n%2 == 0
}

func main() {
	fmt.Println(isEven(4))  // true
	fmt.Println(isEven(7))  // false
	fmt.Println(isEven(0))  // true
	fmt.Println(isEven(-2)) // true
}
```

Satu baris itu adalah seluruh isi fungsinya: Go menghitung `n%2`, membandingkannya dengan
`0`, lalu mengembalikan bool-nya.

**Kesalahan umum.**

- Menulis fungsinya seperti ini:

  ```go
  func isEven(n int) bool {
  	if n%2 == 0 {
  		return true
  	} else {
  		return false
  	}
  }
  ```

  Lima baris untuk hal yang dikerjakan satu baris di atas. `n%2 == 0` sudah berupa bool.

## Soal 3 — Clamp

**Soal.** `clamp` mengembalikan `x`, dijaga tetap di dalam rentang dari `lo` sampai `hi`.

**Cara berpikir.** Dua pemeriksaan penjaga di atas menangani kasus di luar rentang. Selain
itu, kembalikan `x` tanpa diubah.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

func clamp(x int, lo int, hi int) int {
	if x < lo {
		return lo
	}
	if x > hi {
		return hi
	}
	return x
}

func main() {
	fmt.Println(clamp(5, 0, 10))  // 5
	fmt.Println(clamp(-3, 0, 10)) // 0
	fmt.Println(clamp(99, 0, 10)) // 10
}
```

Kedua blok `if` berdiri sendiri karena masing-masing melakukan `return`: yang pertama
berjalan mengakhiri fungsi. Kalau tidak ada, `return x` yang berjalan.

**Kesalahan umum.**

- Mengira `clamp(99, 0, 10)` menghasilkan `99`. Hasilnya dipaksa masuk ke dalam rentang,
  jadi nilainya `10`.

## Selesai?

Sekarang kamu bisa menulis fungsi yang menerima nilai dan mengembalikan hasil. Bab ini
berlanjut di [Bab 21a — Error dan input](21a-errors-and-input.html), yang menjelaskan nilai
kedua dari `strconv.Atoi` dan `ReadString`.
