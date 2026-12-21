# 33. Error secara mendalam — Solusi PR

File solusi `.go` ada di `exercises/33/homework/solutions/`. Jalankan masing-masing dari
folder `Go`-mu, seperti biasa.

## Soal 1 — Error yang mengatakan di mana

**Soal.** Jumlahkan sebuah file berisi bilangan, dan buat baris yang salah melaporkan file
dan nomor barisnya tanpa kehilangan error aslinya.

**Cara berpikir.** Loop bacanya adalah `printNumbered` dari Bab 31, dengan total
alih-alih mencetak. Penghitung baris naik di awal setiap putaran, jadi nilainya benar
bahkan ketika putaran itu gagal. Nama file adalah parameternya, dan nomor baris adalah
penghitungnya: keduanya hal yang diketahui `sumFile` dan tidak diketahui `strconv.Atoi`,
dan itulah yang perlu ditambahkan. Pakai `%w`, karena `main` melihat ke dalam error-nya.

**Solusi yang dikerjakan.**

```go
func sumFile(name string) (int, error) {
	f, err := os.Open(name)
	if err != nil {
		return 0, err
	}
	defer f.Close()

	total := 0
	number := 0
	scanner := bufio.NewScanner(f)
	for scanner.Scan() {
		number++
		n, err := strconv.Atoi(strings.TrimSpace(scanner.Text()))
		if err != nil {
			return 0, fmt.Errorf("%s:%d: %w", name, number, err)
		}
		total += n
	}
	return total, scanner.Err()
}
```

Output:

    exercises/33/homework/numbers.txt: total 108
    Error: exercises/33/homework/bad-numbers.txt:3: strconv.Atoi: parsing "thirty": invalid syntax
    (a line is not a whole number)

Error dari `os.Open` dikembalikan apa adanya, karena dia sudah menyebut nama file-nya.

**Kesalahan umum.**

- Menulis `%v` alih-alih `%w`. Pesannya sama, tetapi baris terakhir output hilang:
  `errors.Is` tidak bisa lagi menemukan `strconv.ErrSyntax`.
- Menghitung baris hanya setelah `Atoi` berhasil. Baris yang salah lalu dilaporkan sebagai
  baris 2, kurang satu, karena penghitungnya melewatkan baris yang gagal.
- Menambahkan nama file ke error dari `os.Open` juga. Namanya tercetak dua kali:
  `nothing.txt: open nothing.txt: ...`.

## Soal 2 — Error sentinel

**Soal.** Beri `borrow` dua jenis kegagalan yang bisa dibedakan oleh `main`.

**Cara berpikir.** Setiap jenis kegagalan adalah satu sentinel, dideklarasikan sekali di
atas dengan `errors.New`. Pencarian map dengan `, ok` dari Bab 23 membedakan judul yang
tidak ada dari buku yang sedang dipinjam: `ok` mengatakan apakah judulnya ada, dan nilainya
mengatakan apakah bukunya sedang keluar. Hanya judul yang tidak ada yang butuh detail
tambahan, jadi hanya itu yang dibungkus. Di `main`, `switch` dengan `errors.Is` memilih
jawaban, dan case `err != nil` menangkap error lainnya.

**Solusi yang dikerjakan.**

```go
var errNoSuchBook = errors.New("no such book")
var errAlreadyOut = errors.New("book is already out")

func borrow(library map[string]bool, title string) error {
	out, ok := library[title]
	if !ok {
		return fmt.Errorf("%w: %s", errNoSuchBook, title)
	}
	if out {
		return errAlreadyOut
	}
	library[title] = true
	return nil
}

func main() {
	library := map[string]bool{"Dune": false, "Emma": false, "Ulysses": true}

	for _, title := range []string{"Dune", "Dune", "Hamlet", "Ulysses"} {
		err := borrow(library, title)
		switch {
		case errors.Is(err, errNoSuchBook):
			fmt.Println("We do not have that one:", err)
		case errors.Is(err, errAlreadyOut):
			fmt.Printf("Sorry, %s is out. Try again next week.\n", title)
		case err != nil:
			fmt.Println("Error:", err)
		default:
			fmt.Printf("You borrowed %s.\n", title)
		}
	}
}
```

Output:

    You borrowed Dune.
    Sorry, Dune is out. Try again next week.
    We do not have that one: no such book: Hamlet
    Sorry, Ulysses is out. Try again next week.

`Dune` yang kedua gagal karena pemanggilan pertama sudah mengubah map-nya. Map dibagi,
bukan disalin, ketika diberikan ke sebuah fungsi, seperti yang ditunjukkan Bab 23.

**Kesalahan umum.**

- Memeriksa dengan `err == errNoSuchBook`. Hasilnya `false` untuk `Hamlet`, karena error
  yang kembali adalah pembungkusnya, bukan sentinelnya. Pakai `errors.Is`.
- Membuat sentinel di dalam `borrow`, dengan `return errors.New("no such book")`. Setiap
  pemanggilan lalu membuat error baru yang berbeda, dan `errors.Is` tidak pernah cocok.
  Sentinel dibuat sekali, di luar fungsi mana pun.
- Memakai `library[title]` tanpa `, ok`. Judul yang tidak ada memberi `false`, sama dengan
  buku yang ada di rak, jadi `Hamlet` "dipinjam" dan ditambahkan ke map.

## Selesai?

Sekarang error-mu mengatakan apa yang salah dan di mana, dan menyimpan error aslinya di
dalam, jadi pemanggil tetap bisa bertanya dengan `errors.Is`. [Bab 33a](33a-error-types.html)
memberi error detail yang bisa dibaca program, dan membawanya ke `main` sebagai satu pesan
dan kode keluar.
