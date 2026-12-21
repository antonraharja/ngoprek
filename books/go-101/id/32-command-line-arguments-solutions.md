# 32. Argumen baris perintah — Solusi PR

File solusi `.go` ada di `exercises/32/homework/solutions/`. Jalankan masing-masing dari
folder `Go`-mu, dengan argumen setelah nama file.

## Soal 1 — Ulangi

**Soal.** Sebuah flag untuk jumlahnya, kata-kata untuk teksnya, dan dua pemeriksaan
dengan kode keluar 2.

**Cara berpikir.** Definisikan flag-nya, lalu `flag.Parse()`, lalu periksa. Pemeriksaan
datang sebelum pekerjaan apa pun, sebagai penjaga. Keduanya masalah cara pakai, pengguna
menjalankan alat dengan cara yang salah, jadi keduanya keluar dengan 2. Kata-katanya ada di
`flag.Args()`, dan `strings.Join` mengubahnya kembali menjadi satu baris.

**Solusi yang dikerjakan.**

```go
func main() {
	n := flag.Int("n", 2, "how many times to print the line")
	flag.Parse()

	if flag.NArg() == 0 {
		fmt.Fprintln(os.Stderr, "usage: repeat [-n N] WORD...")
		os.Exit(2)
	}
	if *n < 1 {
		fmt.Fprintf(os.Stderr, "repeat: -n must be 1 or more, not %d\n", *n)
		os.Exit(2)
	}

	line := strings.Join(flag.Args(), " ")
	for range *n {
		fmt.Println(line)
	}
}
```

Beberapa kali jalan:

```bash
go run exercises/32/homework/solutions/01-repeat.go -n 3 hello world
```

Output:

    hello world
    hello world
    hello world

```bash
go run exercises/32/homework/solutions/01-repeat.go hi
```

Output:

    hi
    hi

```bash
go run exercises/32/homework/solutions/01-repeat.go -n 0 hi
```

Output:

    repeat: -n must be 1 or more, not 0
    exit status 2

**Kesalahan umum.**

- Memakai `n` alih-alih `*n`. `n` adalah pointer, jadi `for range n` berhenti dengan
  `cannot range over n (variable of type *int)`.
- Membaca `os.Args[1:]` untuk kata-katanya. Slice itu masih berisi `-n` dan `3`, jadi
  keduanya ikut tercetak. Setelah `flag.Parse()`, pakai `flag.Args()`.
- Memeriksa `*n` sebelum `flag.Parse()`. Nilainya masih bawaan, 2, apa pun yang diketik
  pengguna.

## Soal 2 — Jumlah

**Soal.** Ubah setiap argumen menjadi angka dan jumlahkan, berhenti pada argumen pertama
yang bukan angka.

**Cara berpikir.** Tidak ada flag, jadi `os.Args[1:]` biasa sudah cukup. Loop-nya
adalah total berjalan, seperti di Bab 20, dengan pemeriksaan `strconv.Atoi` di dalamnya.
Angka yang buruk bukan kesalahan cara pakai melainkan input yang buruk, jadi
keluar dengan kode 1. `%q` menaruh tanda kutip di sekitar argumen, supaya argumen yang
kosong, atau yang berisi spasi, tetap terlihat di pesannya.

**Solusi yang dikerjakan.**

```go
func main() {
	if len(os.Args) < 2 {
		fmt.Fprintln(os.Stderr, "usage: sum NUMBER...")
		os.Exit(2)
	}

	total := 0
	for _, arg := range os.Args[1:] {
		number, err := strconv.Atoi(arg)
		if err != nil {
			fmt.Fprintf(os.Stderr, "sum: %q is not a whole number\n", arg)
			os.Exit(1)
		}
		total += number
	}
	fmt.Println(total)
}
```

Beberapa kali jalan:

```bash
go run exercises/32/homework/solutions/02-sum.go 3 4 5
```

Output:

    12

```bash
go run exercises/32/homework/solutions/02-sum.go 3 abc 5
```

Output:

    sum: "abc" is not a whole number
    exit status 1

Angka negatif juga bisa: `-4 10` mencetak `6`. Karena program ini tidak memakai package
`flag`, tidak ada yang mencoba membaca `-4` sebagai flag.

**Kesalahan umum.**

- Memulai dari `os.Args[0]`. Itu path program itu sendiri, dan tidak pernah berupa angka.
- Mencetak error dengan `fmt.Println`. Di layar kelihatannya sama, tetapi pesannya masuk ke
  standard output, bercampur dengan hasilnya.

## Soal 3 — Filter huruf kapital

**Soal.** Baca standard input sampai habis, dan cetak setiap baris yang sudah diubah.

**Cara berpikir.** Ini loop scanner dari Bab 31, dengan `os.Stdin` sebagai ganti
file yang dibuka. Tidak ada yang perlu dibuka, jadi tidak ada yang perlu ditutup. Flag
`-n` hanya mengubah cara setiap baris dicetak, jadi cukup satu `if` di dalam loop.

**Solusi yang dikerjakan.**

```go
func main() {
	numbers := flag.Bool("n", false, "number the lines")
	flag.Parse()

	scanner := bufio.NewScanner(os.Stdin)
	number := 0
	for scanner.Scan() {
		number++
		line := strings.ToUpper(scanner.Text())
		if *numbers {
			fmt.Printf("%3d  %s\n", number, line)
		} else {
			fmt.Println(line)
		}
	}

	err := scanner.Err()
	if err != nil {
		fmt.Fprintln(os.Stderr, "upper:", err)
		os.Exit(1)
	}
}
```

Jalankan dalam pipe.

Windows:

```bash
Get-Content exercises/31/poem.txt | go run exercises/32/homework/solutions/03-upper.go -n
```

Ubuntu:

```bash
cat exercises/31/poem.txt | go run exercises/32/homework/solutions/03-upper.go -n
```

Output:

      1  THE KETTLE SINGS BEFORE THE SUN,
      2  THE CAT IS WAITING BY THE DOOR.
      3  A PROGRAM STARTS WHEN IT IS RUN,
      4  AND STOPS WHEN THERE IS NOTHING MORE.
      5
      6  SAVE YOUR WORK BEFORE YOU GO:
      7  A FILE REMEMBERS WHAT YOU KNOW.

**Kesalahan umum.**

- Menaruh `-n` sebelum nama file, seperti `go run -n exercises/32/homework/solutions/03-upper.go`. Maka flag itu untuk
  `go` sendiri, bukan untuk programmu. Untuk `go run`, `-n` kebetulan berarti "tunjukkan
  apa yang akan kamu lakukan, tetapi jangan jalankan apa pun", jadi kamu melihat path yang
  aneh dan tidak ada puisi. Flag untuk programmu datang setelah nama file.
- Menjalankannya tanpa pipe dan mengira program macet. Program sedang menunggu keyboard.
  Ketik beberapa baris, lalu **Ctrl + Z** dan **Enter** di Windows, atau **Ctrl + D** di
  Ubuntu.

## Tantangan — Alat pencari

**Soal.** Alat sungguhan: satu flag, satu kata yang wajib, file yang opsional, standard
input, dan tiga kode keluar.

**Cara berpikir.** Pecah menjadi pekerjaan-pekerjaan kecil, seperti di Bab 5:

1. Apakah satu baris cocok? Itu tergantung `-i`, jadi dia mendapat fungsinya sendiri,
   `matches`.
2. Cari di satu file yang terbuka, cetak baris yang cocok, dan katakan berapa banyaknya.
   Seperti `count` di bab tadi, fungsi ini menerima `*os.File`, jadi bekerja untuk file
   maupun standard input. Parameter `prefix` membawa nama file, atau kosong untuk standard
   input.
3. Buka, cari, dan tutup satu file berdasarkan namanya: `searchFile`, bentuknya sama
   dengan `countFile`.
4. `main` memeriksa argumen, memilih standard input atau file, dan menentukan kode keluar
   dari dua fakta: apakah ada yang gagal, dan apakah ada yang cocok.

Flag-nya di sini berupa variabel tingkat package, supaya `matches` bisa membacanya tanpa
harus diteruskan lewat setiap fungsi.

**Solusi yang dikerjakan.** Fungsi-fungsi pembantunya:

```go
var ignoreCase = flag.Bool("i", false, "ignore upper and lower case")

// matches reports whether line contains word.
func matches(line string, word string) bool {
	if *ignoreCase {
		return strings.Contains(strings.ToLower(line), strings.ToLower(word))
	}
	return strings.Contains(line, word)
}

// search prints the matching lines of f, each starting with prefix, and
// returns how many lines matched.
func search(f *os.File, word string, prefix string) (int, error) {
	found := 0
	number := 0
	scanner := bufio.NewScanner(f)
	for scanner.Scan() {
		number++
		line := scanner.Text()
		if matches(line, word) {
			fmt.Printf("%s%d: %s\n", prefix, number, line)
			found++
		}
	}
	return found, scanner.Err()
}

func searchFile(name string, word string) (int, error) {
	f, err := os.Open(name)
	if err != nil {
		return 0, err
	}
	defer f.Close()

	return search(f, word, name+":")
}
```

Dan `main`:

```go
func main() {
	flag.Usage = usage
	flag.Parse()

	if flag.NArg() == 0 {
		usage()
		os.Exit(2)
	}
	word := flag.Arg(0)
	files := flag.Args()[1:]

	if len(files) == 0 {
		found, err := search(os.Stdin, word, "")
		if err != nil {
			fmt.Fprintln(os.Stderr, "search:", err)
			os.Exit(2)
		}
		if found == 0 {
			os.Exit(1)
		}
		return
	}

	total := 0
	failed := false
	for _, name := range files {
		found, err := searchFile(name, word)
		if err != nil {
			fmt.Fprintln(os.Stderr, "search:", err)
			failed = true
			continue
		}
		total += found
	}

	if failed {
		os.Exit(2)
	}
	if total == 0 {
		os.Exit(1)
	}
}
```

Dibangun dan dijalankan.

Windows:

```bash
go build -o search.exe exercises/32/homework/solutions/04-search.go
.\search.exe -i SAVE exercises\31\poem.txt
```

Output:

    exercises\31\poem.txt:6: Save your work before you go:

Ubuntu:

```bash
go build -o search exercises/32/homework/solutions/04-search.go
./search -i SAVE exercises/31/poem.txt
```

Output:

    exercises/31/poem.txt:6: Save your work before you go:

Tanpa `-i`, tidak ada yang cocok.

Windows:

```bash
.\search.exe SAVE exercises\31\poem.txt
$LASTEXITCODE
```

Ubuntu:

```bash
./search SAVE exercises/31/poem.txt
echo $?
```

Output:

    1

Dengan file yang tidak ada di depan.

Windows:

```bash
.\search.exe is nothing.txt exercises\31\poem.txt
```

Output:

    search: open nothing.txt: The system cannot find the file specified.
    exercises\31\poem.txt:2: the cat is waiting by the door.
    exercises\31\poem.txt:3: A program starts when it is run,
    exercises\31\poem.txt:4: and stops when there is nothing more.

Ubuntu:

```bash
./search is nothing.txt exercises/31/poem.txt
```

Output:

    search: open nothing.txt: no such file or directory
    exercises/31/poem.txt:2: the cat is waiting by the door.
    exercises/31/poem.txt:3: A program starts when it is run,
    exercises/31/poem.txt:4: and stops when there is nothing more.

Dalam pipe.

Windows:

```bash
Get-Content exercises\31\poem.txt | .\search.exe run
```

Ubuntu:

```bash
cat exercises/31/poem.txt | ./search run
```

Output:

    3: A program starts when it is run,

Jalan ketiga tetap mencari di puisi setelah file yang tidak ada, dan kode keluarnya 2.
Jalan kedua sama sekali tidak mencetak apa-apa. Pencarian tanpa hasil bukan error, jadi
tidak ada pesan: kode keluarnya saja yang mengatakan "tidak ditemukan", untuk diperiksa
oleh script.

**Kesalahan umum.**

- Memakai `flag.Args()[1:]` sebelum memeriksa `flag.NArg()`. Tanpa argumen, slice-nya
  kosong, dan `[1:]` berhenti dengan `panic: runtime error: slice bounds out of range [1:0]`.
- Keluar pada file pertama yang tidak ada. File-file lain masih layak dicari. Catat
  kegagalannya, lanjutkan, dan tentukan kode keluar di akhir.
- Hanya mengecilkan huruf baris untuk `-i`, dan tidak kata yang dicari. `-i SAVE` lalu
  tidak pernah cocok, karena baris yang sudah dikecilkan berisi `save`, bukan `SAVE`.

## Selesai?

Program-programmu sekarang bisa menerima perintah dari baris perintah dan masuk ke dalam
pipe. Program-program itu juga punya banyak `if err != nil`. Bab berikutnya membahas error
dengan sungguh-sungguh: cara menambahkan detail padanya, cara memeriksa jenis error yang
kamu punya, dan di mana menanganinya.
