# 33. Error lebih dalam — Solusi PR

File solusi `.go` ada di `exercises/33/homework/solutions/`. Jalankan masing-masing dari
`go-work`, seperti biasa.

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

## Soal 3 — Tipe error buatanmu sendiri

**Soal.** Baca file pengaturan. Baris yang salah mengembalikan error yang membawa nomor
barisnya sebagai nilai.

**Cara berpikir.** Ada tiga jenis baris: dilewati (kosong atau `#`), salah (tanpa `=`), dan
benar. `strings.Index` dari Bab 14 menemukan `=` dan memberi `-1` kalau tidak ada. Bagian
sebelum dan sesudahnya adalah `line[:i]` dan `line[i+1:]`, dengan spasinya dipangkas. File
yang tidak ada ditangani langsung setelah `os.Open`, seperti di Bab 31, dan pemeriksaan umum
menyusul sesudahnya. `Error` menyusun pesan dari field-field-nya, dan `errors.As` di `main`
mendapatkan field-field itu kembali.

**Solusi yang dikerjakan.**

```go
func (e lineError) Error() string {
	return fmt.Sprintf("%s:%d: %q has no \"=\"", e.file, e.line, e.text)
}

func loadSettings(name string) (map[string]string, error) {
	settings := map[string]string{}

	f, err := os.Open(name)
	if errors.Is(err, os.ErrNotExist) {
		return settings, nil
	}
	if err != nil {
		return nil, err
	}
	defer f.Close()

	number := 0
	scanner := bufio.NewScanner(f)
	for scanner.Scan() {
		number++
		line := strings.TrimSpace(scanner.Text())
		if line == "" || strings.HasPrefix(line, "#") {
			continue
		}

		i := strings.Index(line, "=")
		if i < 0 {
			return nil, lineError{file: name, line: number, text: line}
		}
		key := strings.TrimSpace(line[:i])
		value := strings.TrimSpace(line[i+1:])
		settings[key] = value
	}
	return settings, scanner.Err()
}
```

Dan di `main`:

```go
if err != nil {
	fmt.Println("Error:", err)
	var le lineError
	if errors.As(err, &le) {
		fmt.Printf("Look at line %d.\n", le.line)
	}
	continue
}
```

Output:

    Error: exercises/33/homework/settings.txt:4: "sound off" has no "="
    Look at line 4.
    exercises/33/homework/no-settings.txt: 0 settings

Ubah baris 4 di `settings.txt` menjadi `sound = off`, dan baris pertama output menjadi
`exercises/33/homework/settings.txt: 4 settings`.

`\"` di dalam string format adalah tanda kutip ganda di dalam string Go, seperti di Bab 12.

**Kesalahan umum.**

- Menulis `errors.As(err, le)` tanpa `&`. Go menghentikan program dengan panic, karena
  `errors.As` butuh pointer untuk diisi.
- Mendeklarasikan `var le *lineError` padahal `loadSettings` mengembalikan nilai
  `lineError`. Tipenya tidak cocok, jadi `errors.As` mengembalikan `false` dan nomor
  barisnya tidak pernah tercetak.
- Menaruh pemeriksaan `os.ErrNotExist` setelah `if err != nil`. Pemeriksaan umum menangkap
  file yang tidak ada lebih dulu dan mengembalikannya sebagai error.

## Tantangan — Pemeriksa file skor

**Soal.** Periksa beberapa file skor, laporkan setiap baris yang salah di setiap file,
dengan kode keluar yang tepat.

**Cara berpikir.** Bagi pekerjaannya menjadi lapisan, masing-masing dengan satu tugas:

- `checkLine` melihat satu baris dan mengembalikan apa yang salah dengannya, sebagai teks,
  atau `""`. Dia tidak tahu apa-apa tentang file.
- `checkFile` membuka satu file, menambahkan nama file dan nomor baris ke setiap masalah
  sebagai `lineError`, dan menggabungkannya. Dia mengembalikan `nil` untuk file yang benar.
- `run` memeriksa setiap file, mencetak `ok` untuk yang benar, dan menggabungkan error dari
  yang salah. File yang tidak bisa dibuka adalah satu error lagi di daftar, jadi
  loop-nya jalan terus.
- `main` mengubah hasilnya menjadi pesan dan kode keluar, seperti di bab tadi.

`errors.Join` muncul dua kali: masalah-masalah dalam satu file, lalu file-file-nya. Pesan
hasilnya adalah setiap masalah, satu per baris.

**Solusi yang dikerjakan.**

```go
var errUsage = errors.New("wrong usage")

// lineError reports one bad line in a scores file.
type lineError struct {
	file    string
	line    int
	problem string
}

func (e lineError) Error() string {
	return fmt.Sprintf("%s:%d: %s", e.file, e.line, e.problem)
}

func main() {
	err := run(os.Args[1:])
	if errors.Is(err, errUsage) {
		fmt.Fprintln(os.Stderr, "usage: check FILE...")
		os.Exit(2)
	}
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
}

func run(args []string) error {
	if len(args) == 0 {
		return errUsage
	}

	var problems []error
	for _, name := range args {
		err := checkFile(name)
		if err != nil {
			problems = append(problems, err)
			continue
		}
		fmt.Printf("%s: ok\n", name)
	}
	return errors.Join(problems...)
}

// checkFile returns every problem in one file, or nil if it is good.
func checkFile(name string) error {
	f, err := os.Open(name)
	if err != nil {
		return err
	}
	defer f.Close()

	var problems []error
	number := 0
	scanner := bufio.NewScanner(f)
	for scanner.Scan() {
		number++
		line := strings.TrimSpace(scanner.Text())
		if line == "" {
			continue
		}

		problem := checkLine(line)
		if problem != "" {
			problems = append(problems, lineError{file: name, line: number, problem: problem})
		}
	}

	err = scanner.Err()
	if err != nil {
		problems = append(problems, fmt.Errorf("%s: %w", name, err))
	}
	return errors.Join(problems...)
}

// checkLine returns what is wrong with one line, or "" if nothing is.
func checkLine(line string) string {
	fields := strings.Fields(line)
	if len(fields) != 2 {
		return "want a name and a score"
	}
	points, err := strconv.Atoi(fields[1])
	if err != nil {
		return fmt.Sprintf("score %q is not a whole number", fields[1])
	}
	if points < 0 {
		return fmt.Sprintf("score %d is below 0", points)
	}
	return ""
}
```

Output di Windows:

    go run exercises/33/homework/solutions/04-check-scores.go exercises/33/scores.txt exercises/33/homework/messy-scores.txt nothing.txt
    exercises/33/scores.txt: ok
    exercises/33/homework/messy-scores.txt:2: want a name and a score
    exercises/33/homework/messy-scores.txt:3: score "ten" is not a whole number
    exercises/33/homework/messy-scores.txt:6: score -3 is below 0
    open nothing.txt: The system cannot find the file specified.
    exit status 1

    go run exercises/33/homework/solutions/04-check-scores.go exercises/33/scores.txt
    exercises/33/scores.txt: ok

    go run exercises/33/homework/solutions/04-check-scores.go
    usage: check FILE...
    exit status 2

Baris 4 di `messy-scores.txt` kosong, jadi dilewati, dan nomor barisnya tetap cocok dengan
file karena penghitungnya naik sebelum `continue`.

Error dari `scanner.Err()` dibungkus dengan nama file, karena error scanner tidak menyebut
file mana yang sedang dibacanya. Error dari `os.Open` sudah menyebutnya.

**Kesalahan umum.**

- Kembali di baris salah yang pertama. Itu `parseScores` dari bab tadi, dan dia hanya
  melaporkan baris 2. Kumpulkan masalahnya dan gabungkan di akhir.
- Memanggil `os.Exit(1)` di dalam loop di `run` ketika sebuah file tidak ada.
  File-file sesudahnya tidak pernah diperiksa.
- Mencetak setiap masalah di `checkFile` sekaligus mengembalikannya. Setiap masalah lalu
  muncul dua kali. Tangani error sekali saja.

## Selesai?

Error-mu sekarang mengatakan apa yang salah dan di mana, menyimpan aslinya di dalam, dan
sampai ke `main` sebagai satu pesan yang jelas dan kode keluar. Bab berikutnya memeriksa
kodemu secara otomatis: `go test` menjalankan fungsi-fungsi test kecil, dan memberi tahu
begitu ada perubahan yang merusak sesuatu yang tadinya berjalan.
