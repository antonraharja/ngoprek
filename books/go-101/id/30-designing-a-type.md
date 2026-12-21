# 30. Merancang tipe kecil

Kamu bisa mendefinisikan struct, memberinya method, membuatnya banyak, dan meng-embed-nya.
Bab terakhir Bagian 6 ini hanya punya sedikit sintaks baru. Bab ini membahas pertimbangan:
merancang tipe yang enak dan aman dipakai. Gagasan besarnya, **enkapsulasi**, lebih
sederhana daripada kedengarannya.

## Enkapsulasi: biarkan method menjaga data

Enkapsulasi berarti menjaga data sebuah tipe tetap valid dengan mengubahnya hanya lewat
method-nya sendiri. Kode lain meminta nilai itu melakukan sesuatu, dan tidak pernah masuk
untuk mengacak field-nya.

Ini sebuah rekening bank. Saldonya tidak boleh negatif, dan kamu tidak bisa menyetor
jumlah negatif. *Method-nya* menegakkan aturan itu, dan melaporkan penolakan dengan
`error`, seperti di Bab 21a. Ini `exercises/30/01-account.go`:

```go
type account struct {
	owner   string
	balance int
}

func newAccount(owner string) *account {
	return &account{owner: owner}
}

func (a *account) deposit(amount int) error {
	if amount <= 0 {
		return fmt.Errorf("cannot deposit %d", amount)
	}
	a.balance = a.balance + amount
	return nil
}

func (a *account) withdraw(amount int) error {
	if amount <= 0 {
		return fmt.Errorf("cannot withdraw %d", amount)
	}
	if amount > a.balance {
		return fmt.Errorf("cannot withdraw %d: the balance is %d", amount, a.balance)
	}
	a.balance = a.balance - amount
	return nil
}

func (a *account) getBalance() int {
	return a.balance
}
```

Cara memakainya:

```go
func main() {
	acc := newAccount("Keiko")

	err := acc.deposit(100)
	if err != nil {
		fmt.Println("Error:", err)
	}

	err = acc.withdraw(30)
	if err != nil {
		fmt.Println("Error:", err)
	}
	fmt.Println(acc.getBalance()) // 70

	err = acc.withdraw(1000)
	if err != nil {
		fmt.Println("Error:", err) // Error: cannot withdraw 1000: the balance is 70
	}
	fmt.Println(acc.getBalance()) // 70
}
```

Penarikan yang ditolak tidak mengubah apa pun. Karena setiap perubahan melewati method
yang memeriksa lebih dulu, rekening tidak pernah bisa mencapai keadaan yang mustahil.
Memeriksa sebelum mengubah apa pun itu penting: method yang mengembalikan error sebaiknya
membiarkan nilainya seperti semula.

::: try-this
Buka `exercises/30/01-account.go`. Tambahkan method `canAfford(amount int) bool` yang
mengembalikan `true` kalau saldonya minimal `amount`, tanpa mengubahnya. Pakai method itu
sebelum menarik uang.
:::

## Menyimpan aturan di satu tempat dengan package

Ada celah di sini. Semua kode itu ada di `package main`, dan Bab 25 mengatakan bahwa nama
huruf kecil bersifat pribadi bagi *package*-nya, bukan bagi tipenya. Jadi fungsi mana pun
di file itu bisa masuk, dan Go tidak mengatakan apa-apa:

```go
func main() {
	acc := newAccount("Keiko")
	acc.balance = -500
	fmt.Println(acc.getBalance()) // -500
}
```

Aturannya hanya bertahan kalau semua orang mengingatnya. Supaya Go yang menegakkannya,
pindahkan tipe itu ke package-nya sendiri. Field tetap huruf kecil, sedangkan tipe dan
method-nya memakai huruf kapital. Ini `exercises/30/02-account-package/`:

    02-account-package/
        go.mod
        main.go
        bank/
            bank.go

`bank/bank.go`:

```go
// Chapter 30 example: package bank. Every rule about an account is here, and
// other packages cannot reach past these methods to the fields.

package bank

import (
	"errors"
	"fmt"
)

// Account is one bank account. Make one with NewAccount.
type Account struct {
	owner   string
	balance int
}

// NewAccount returns an account with a balance of 0. The owner must not be
// empty.
func NewAccount(owner string) (*Account, error) {
	if owner == "" {
		return nil, errors.New("an account needs an owner")
	}
	return &Account{owner: owner}, nil
}

// checkAmount is a helper for this package only.
func checkAmount(amount int) error {
	if amount <= 0 {
		return fmt.Errorf("the amount %d is not above 0", amount)
	}
	return nil
}

// Deposit adds to the balance. The amount must be above 0.
func (a *Account) Deposit(amount int) error {
	err := checkAmount(amount)
	if err != nil {
		return err
	}
	a.balance = a.balance + amount
	return nil
}

// Withdraw takes from the balance. The amount must be above 0, and no more
// than the balance.
func (a *Account) Withdraw(amount int) error {
	err := checkAmount(amount)
	if err != nil {
		return err
	}
	if amount > a.balance {
		return fmt.Errorf("cannot withdraw %d: the balance is %d", amount, a.balance)
	}
	a.balance = a.balance - amount
	return nil
}

// Owner returns the name on the account.
func (a *Account) Owner() string {
	return a.owner
}

// Balance returns the current balance.
func (a *Account) Balance() int {
	return a.balance
}
```

Sekarang tipenya `bank.Account`, dan `main` hanya bisa memakai yang berhuruf kapital.
Kalau `main.go` mencoba trik yang sama dengan menambahkan `acc.balance = -500` setelah
`fmt.Println` pertama, Go berhenti.

Output:

    # accountpackage
    .\main.go:60:6: acc.balance undefined (type *bank.Account has no field or method balance, but does have method Balance)

Di Ubuntu, path-nya diawali `./`, bukan `.\`.

Setiap aturan tentang rekening sekarang tinggal di `bank.go`. Kalau saldonya pernah salah,
hanya ada satu file yang perlu dibaca.

Perhatikan apa lagi yang berubah:

- `NewAccount` mengembalikan dua nilai, karena membuat rekening sekarang bisa gagal. Ini
  kebiasaan yang sama dengan `newDog`, dan begitulah sebuah tipe memeriksa nilainya sejak
  awal. Sebuah package biasanya menyediakan fungsi `NewThing` seperti ini, atau cukup
  `New` kalau package itu dinamai sesuai tipe utamanya.
- `checkAmount` berhuruf kecil. Ini fungsi pembantu, seperti di Bab 25, dan package lain
  tidak bisa memanggilnya.
- Field bisa dibaca lewat `Owner()` dan `Balance()`. Sesuai kebiasaan, method yang membaca
  field dinamai `Balance`, bukan `GetBalance`. Versi pertama memakai `getBalance` hanya
  karena method tidak boleh bernama sama dengan field `balance`, dan huruf `B` kapital
  menghindari bentrokan itu di sini.

::: note
Package lain masih bisa menulis `var acc bank.Account` atau `bank.Account{}`, karena
tipenya diekspor, dan melewati `NewAccount`. Hasilnya rekening tanpa pemilik dengan
saldo 0. Aturan saldo tetap berlaku, karena field-nya bernilai nol dan method-nya tetap
memeriksa. Saat merancang tipe, pastikan nilai nolnya aman, atau katakan di komentar bahwa
nilainya harus dibuat dengan `New`.
:::

Ini program yang memakainya. `main.go` membaca perintah dengan `readLine` dari Bab 21a:

```go
// Chapter 30 example: a small command loop that uses package bank.
//
// Run from this folder:
//   cd exercises/30/02-account-package
//   go run .

package main

import (
	"bufio"
	"fmt"
	"os"
	"strconv"
	"strings"

	"accountpackage/bank"
)

var reader = bufio.NewReader(os.Stdin)

// readLine prints the prompt and gives back one trimmed line. The error is
// not nil when there is no more input.
func readLine(prompt string) (string, error) {
	fmt.Print(prompt)
	text, err := reader.ReadString('\n')
	line := strings.TrimSpace(text)
	if err != nil && line == "" {
		return "", err
	}
	return line, nil
}

// doAmount runs "deposit" or "withdraw" with the amount the user typed.
func doAmount(acc *bank.Account, verb string, amountText string) {
	amount, err := strconv.Atoi(amountText)
	if err != nil {
		fmt.Println("That is not a whole number.")
		return
	}

	if verb == "deposit" {
		err = acc.Deposit(amount)
	} else {
		err = acc.Withdraw(amount)
	}
	if err != nil {
		fmt.Println("Error:", err)
		return
	}
	fmt.Println("Balance:", acc.Balance())
}

func main() {
	acc, err := bank.NewAccount("Keiko")
	if err != nil {
		fmt.Println("Error:", err)
		return
	}
	fmt.Println("Account for", acc.Owner())

	for {
		line, err := readLine("> ")
		if err != nil {
			fmt.Println()
			fmt.Println("No more input.")
			return
		}

		words := strings.Fields(line)
		if len(words) == 1 && words[0] == "quit" {
			fmt.Println("Goodbye.")
			return
		}
		if len(words) == 1 && words[0] == "balance" {
			fmt.Println("Balance:", acc.Balance())
			continue
		}
		if len(words) == 2 && (words[0] == "deposit" || words[0] == "withdraw") {
			doAmount(acc, words[0], words[1])
			continue
		}
		fmt.Println("Commands: deposit <amount>, withdraw <amount>, balance, quit")
	}
}
```

Jalankan dari foldernya:

```bash
cd exercises/30/02-account-package
go run .
```

Contoh sesi.

Input:

```text
deposit 100
withdraw 30
withdraw 1000
deposit -5
deposit abc
hello
balance
quit
```

Output:

    Account for Keiko
    > deposit 100
    Balance: 100
    > withdraw 30
    Balance: 70
    > withdraw 1000
    Error: cannot withdraw 1000: the balance is 70
    > deposit -5
    Error: the amount -5 is not above 0
    > deposit abc
    That is not a whole number.
    > hello
    Commands: deposit <amount>, withdraw <amount>, balance, quit
    > balance
    Balance: 70
    > quit
    Goodbye.

Semua pemeriksaan jumlah ada di `bank`, dan `main` hanya perlu mencetak apa yang kembali.
Ketika input habis, program mencetak `No more input.`, lalu berhenti.

## Permukaan publik yang rapi

Anggap sebuah tipe punya dua sisi:

- **Sisi dalam**: field dan fungsi pembantunya. Ini detail yang bisa berubah.
- **Sisi luar**: method yang diekspor dan dipanggil kode lain. Ini sekumpulan aksi yang
  kecil dan jelas: `Deposit`, `Withdraw`, `Balance`.

Tipe yang baik menjaga sisi luarnya tetap kecil dan jelas. Pengguna `bank.Account` hanya
butuh beberapa kata kerja, dan tidak pernah perlu tahu bahwa saldo tinggal di field
bernama `balance`. Simpan dalam sen besok, dan selama method-nya berperilaku sama, tidak
ada yang rusak. Nama yang diekspor dan tidak diekspor di Go menarik garis ini untukmu.

## Beri nama method sebagai aksi

Method *melakukan* sesuatu, jadi beri nama dengan kata kerja: `Deposit`, `Withdraw`,
`move`, `attack`, `reset`. Field *menyimpan* sesuatu, jadi beri nama dengan kata benda:
`balance`, `name`, `hp`. `acc.Withdraw(30)` seharusnya terbaca seperti perintah, karena
memang begitu. Pengecualiannya adalah method yang hanya melaporkan sebuah nilai, yang
dinamai sesuai nilai itu, seperti `Balance`.

## Tiga pertanyaan untuk tipe apa pun

Saat merancang tipe, tanyakan:

1. **Apa yang dia *ketahui*?** Field-nya. Rekening mengetahui saldonya.
2. **Apa yang bisa dia *lakukan*?** Method-nya. Setor, tarik, periksa.
3. **Apa yang harus selalu benar?** Aturan yang dilindungi method-nya. Saldo tidak pernah
   negatif.

Untuk tipe yang punya aturan, taruh di package-nya sendiri, dan buat `New` serta method-nya
mengembalikan error ketika diminta melanggar aturan. Jawab tiga pertanyaan itu, dan
tipenya hampir menulis dirinya sendiri.

## PR

Starter PR ada di `exercises/30/homework/`. Tiga starter pertama bisa langsung dijalankan
dan mencetak satu baris pengganti. Tantangannya berupa module, jadi `cd` ke foldernya dan
pakai `go run .`, seperti di Bab 25.

::: homework
### Soal 1 — Penghitung

Buka `exercises/30/homework/01-counter.go`. Rancang `counter` yang dimulai dari `0`,
dengan `increment()`, `get()`, dan `reset()`. Kode lain sebaiknya mengubah hitungan hanya
lewat ketiga method itu. Tunjukkan penghitung itu menghitung, membaca, dan mengatur ulang.

### Soal 2 — Kesehatan yang dibatasi

Buka `exercises/30/homework/02-health.go`. Rancang tipe `health`:

- `newHealth(maxHealth)` mengembalikan `*health` dan error. `maxHealth` harus di atas 0,
  dan kesehatan dimulai dalam keadaan penuh.
- `heal(n)` menaikkan kesehatan, tetapi tidak pernah di atas `maxHealth`.
- `damage(n)` menurunkannya, tetapi tidak pernah di bawah `0`.
- `get()` membacanya.

`heal` dan `damage` mengembalikan error ketika `n` di bawah 0. Aturan yang dilindungi:
kesehatan tetap di antara `0` dan `maxHealth`.

### Soal 3 — Saklar lampu

Buka `exercises/30/homework/03-switch.go`. Rancang `lightSwitch` yang menyala atau mati.
`toggle()` membaliknya, dan `isOn()` melaporkan keadaannya. Mulai dalam keadaan mati,
balik beberapa kali, dan cetak keadaannya setiap kali. Tipenya tidak bisa bernama
`switch`, karena itu kata kunci Go.

### Tantangan — Stack dengan penjaga

Folder: `exercises/30/homework/04-stack/`.

`main.go` sudah selesai. Selesaikan package di `stack/stack.go`, dengan `New()`,
`Push(v)`, `Pop()`, dan `Size()`. Aturan yang dilindungi: `Pop()` pada stack kosong tidak
boleh crash, dan mengembalikan error sebagai gantinya. Field yang menyimpan item-nya
berhuruf kecil, supaya `main` tidak bisa mencapainya.
:::

Buntu atau sudah selesai? Buka [halaman solusi PR](30-designing-a-type-solutions.html).
