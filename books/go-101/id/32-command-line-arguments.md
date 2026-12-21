# 32. Argumen baris perintah

Program-program di Bab 31 menulis nama filenya langsung di dalam kode. Untuk menghitung
baris dari file lain, kamu harus mengubah programnya. Alat sungguhan tidak bekerja seperti
itu. Kamu memberi tahu apa yang harus dikerjakan ketika menjalankannya.

Windows:

```bash
.\wc.exe notes.txt
```

Ubuntu:

```bash
./wc notes.txt
```

Semua yang ada setelah nama program adalah **argumen baris perintah** (command-line
argument). Bab ini menunjukkan bagaimana program Go membacanya, bagaimana program
melaporkan masalah seperti yang dilakukan alat-alat lain, bagaimana program membaca teks
yang dialirkan (pipe) ke dalamnya dari perintah lain, dan bagaimana mengubahnya menjadi
file program yang bisa kamu jalankan tanpa `go run`.

## os.Args

`os.Args` adalah slice berisi string yang menyimpan kata-kata yang diketik di baris
perintah. Ini `exercises/32/01-args.go`, di dalam `main`:

```go
fmt.Println("Program:", filepath.Base(os.Args[0]))
fmt.Println("Arguments:", len(os.Args)-1)

for i, arg := range os.Args[1:] {
	fmt.Printf("%d: %s\n", i+1, arg)
}
```

Jalankan dengan tiga argumen setelah nama file:

```bash
go run exercises/32/01-args.go hello "two words" 42
```

Output:

    Program: 01-args.exe
    Arguments: 3
    1: hello
    2: two words
    3: 42

Di Ubuntu, baris pertamanya `Program: 01-args`: program di sana tidak punya `.exe` di
akhir namanya.

- `os.Args[0]` selalu program itu sendiri. `go run` membangun program ke dalam folder
  tersendiri, jadi path lengkapnya panjang. `filepath.Base` dari Bab 31a hanya mengambil
  bagian terakhirnya.
- Argumen yang kamu ketik dimulai di `os.Args[1]`. `os.Args[1:]` adalah slice yang hanya
  berisi argumen-argumen itu, seperti di Bab 22.
- Terminal memecah baris di spasi. Tanda kutip menjaga kata-kata tetap bersama:
  `"two words"` tiba sebagai satu argumen, tanpa tanda kutipnya.
- Di dalam tanda kutip ganda, PowerShell maupun terminal Ubuntu menganggap `$` sebagai
  awal nama variabel, jadi `"pay $5"` tiba sebagai `pay `. Tanda kutip tunggal menjaga
  teksnya persis seperti yang diketik di kedua sistem: `'pay $5'`. Di PowerShell, backtick
  `` ` `` juga punya arti khusus di dalam tanda kutip ganda.
- Setiap argumen adalah string, bahkan `42`. Untuk memakainya sebagai angka, ubah dengan
  `strconv.Atoi`, dan periksa error-nya, seperti apa pun yang diketik pengguna.

Dengan `go run`, argumen untuk programmu datang setelah nama file. Apa pun sebelum nama
file ditujukan untuk `go` sendiri.

## Standard output, standard error, dan kode keluar

Setiap program dimulai dengan dua tempat untuk menulis teks. **Standard output** (stdout)
untuk hasil program. `fmt.Println` menulis ke sana. **Standard error** (stderr) untuk pesan
tentang masalah. Di terminal keduanya muncul di jendela yang sama, jadi terlihat sama.
Perbedaannya muncul ketika kamu mengirim hasilnya ke tempat lain.

Setiap program juga berakhir dengan **kode keluar** (exit code): bilangan bulat yang
diserahkannya kembali kepada siapa pun yang menjalankannya. `0` berarti sukses. Selain itu
berarti ada yang salah. Script dan program lain memeriksanya untuk memutuskan apa yang
dilakukan berikutnya. `main` yang selesai dengan normal memberikan `0`. `os.Exit(1)`
langsung mengakhiri program dengan kode `1`.

Ini `exercises/32/02-greet.go`:

```go
func main() {
	if len(os.Args) < 2 {
		fmt.Fprintln(os.Stderr, "usage: greet NAME...")
		os.Exit(1)
	}

	for _, name := range os.Args[1:] {
		fmt.Printf("Hello, %s!\n", name)
	}
}
```

`fmt.Fprintln(os.Stderr, ...)` adalah `fmt.Fprintln` dari Bab 31, yang menulis ke
standard error, bukan ke file. Dua kali jalan:

```bash
go run exercises/32/02-greet.go Keiko Arif
```

Output:

    Hello, Keiko!
    Hello, Arif!

```bash
go run exercises/32/02-greet.go
```

Output:

    usage: greet NAME...
    exit status 1

Baris `exit status 1` bukan dari programmu. `go run` mencetaknya ketika program berakhir
dengan kode yang bukan `0`. Baris **usage** seperti `usage: greet NAME...` adalah cara
yang lazim bagi sebuah alat untuk mengatakan cara menjalankannya. Kata berhuruf kapital
mewakili sesuatu yang kamu isi, dan `...` berarti "satu atau lebih".

Sebagian besar alat mengikuti aturan ini, dan alatmu juga sebaiknya begitu:

| Kode keluar | Arti |
|-------------|------|
| `0` | Berhasil. |
| `1` | Gagal: file tidak ada, input-nya buruk. |
| `2` | Dijalankan dengan cara yang salah: flag tidak dikenal, argumen kurang. |

Di PowerShell, `$LASTEXITCODE` menyimpan kode keluar program terakhir. Di terminal Ubuntu,
`echo $?` mencetaknya. Dengan `go run`, nilainya selalu `1` setelah kegagalan, karena itu
kode keluar `go` sendiri. Baris `exit status` menunjukkan kode sebenarnya dari programmu.
Begitu kamu membangun program menjadi file tersendiri, di akhir bab ini, kode keluarnya
adalah milik program itu sendiri.

::: warn
`os.Exit` langsung mengakhiri program. Pemanggilan yang ditunda **tidak** berjalan.
`exercises/32/03-exit-skips-defer.go` menunjukkannya:

```go
func main() {
	defer fmt.Println("This line never prints")

	fmt.Println("Stopping with exit code 3")
	os.Exit(3)
}
```

Output:

    Stopping with exit code 3
    exit status 3

`Flush` atau `Close` yang ditunda juga akan terlewat, dan akhir sebuah file bisa hilang.
Panggil `os.Exit` hanya di `main`, setelah pekerjaannya selesai. Bab 33a menunjukkan cara
yang rapi untuk mengaturnya.
:::

## Flag

Argumen posisional, seperti nama-nama di atas, cocok untuk daftar sesuatu. Untuk
**opsi**, pengaturan yang mengubah cara kerja program, alat-alat memakai **flag**: argumen
yang diawali `-`, seperti `-times 3`. Package `flag` membacanya untukmu. Ini
`exercises/32/04-flags.go`, di dalam `main`:

```go
name := flag.String("name", "World", "who to greet")
times := flag.Int("times", 1, "how many times to greet")
shout := flag.Bool("shout", false, "greet in capital letters")
flag.Parse()

greeting := fmt.Sprintf("Hello, %s!", *name)
if *shout {
	greeting = strings.ToUpper(greeting)
}

for range *times {
	fmt.Println(greeting)
}
```

Masing-masing dari `flag.String`, `flag.Int`, dan `flag.Bool` menerima tiga hal: nama flag
tanpa `-`, nilai bawaannya, dan deskripsi singkat untuk teks bantuan. Masing-masing
mengembalikan **pointer**, seperti di Bab 27. Pada titik ini flag-nya belum dibaca, jadi
tidak ada yang bisa dikembalikan selain tempat nilainya nanti berada. `flag.Parse()`
membaca `os.Args` dan mengisi tempat-tempat itu. Setelahnya, `*name` adalah nilainya.
Beberapa kali jalan:

```bash
go run exercises/32/04-flags.go
```

Output:

    Hello, World!

```bash
go run exercises/32/04-flags.go -name Keiko -times 2 -shout
```

Output:

    HELLO, KEIKO!
    HELLO, KEIKO!

```bash
go run exercises/32/04-flags.go -name=Arif
```

Output:

    Hello, Arif!

Nilai sebuah flag bisa menyusul setelah spasi atau setelah `=`. Flag bool berbeda:
`-shout` saja berarti `true`, dan untuk memberi nilai kamu harus memakai `=`, seperti
`-shout=false`.

Package `flag` juga menuliskan bantuannya untukmu. Jalankan program dengan `-h`:

```bash
go run exercises/32/04-flags.go -h
```

Output:

    Usage of C:\Users\Keiko\AppData\Local\go-build\...\04-flags.exe:
      -name string
        	who to greet (default "World")
      -shout
        	greet in capital letters
      -times int
        	how many times to greet (default 1)

Di Ubuntu, baris pertamanya menunjukkan path panjang yang lain, tanpa `.exe`.

Package itu juga menangani kesalahan. Flag yang tidak dikenal, atau nilai dengan tipe yang
salah, mencetak masalahnya dan bantuan yang sama, lalu keluar dengan kode 2:

```bash
go run exercises/32/04-flags.go -nmae Keiko
```

Output:

    flag provided but not defined: -nmae
    Usage of C:\Users\Keiko\AppData\Local\go-build\...\04-flags.exe:
    ...
    exit status 2

```bash
go run exercises/32/04-flags.go -times abc
```

Output:

    invalid value "abc" for flag -times: parse error
    ...

Semua ini ditulis ke standard error. Kodemu setelah `flag.Parse()` hanya pernah melihat
nilai yang baik.

## Flag dan argumen lain bersama-sama

Setelah flag, baris perintah bisa membawa argumen biasa, seperti nama file. `flag.Args()`
mengembalikan argumen yang tersisa setelah flag, sebagai slice berisi string, dan
`flag.NArg()` mengatakan berapa banyaknya. `flag.Arg(0)` adalah yang pertama.

Bantuan di atas dimulai dengan path yang panjang. `flag.Usage` adalah fungsi yang dipanggil
package `flag` untuk mencetak bantuan, dan kamu bisa menggantinya dengan fungsimu sendiri.
Ini `exercises/32/05-usage.go`:

```go
func usage() {
	fmt.Fprintln(os.Stderr, "usage: greet [flags] NAME...")
	fmt.Fprintln(os.Stderr, "Greets each NAME. Flags:")
	flag.PrintDefaults()
}

func main() {
	flag.Usage = usage
	shout := flag.Bool("shout", false, "greet in capital letters")
	flag.Parse()

	if flag.NArg() == 0 {
		usage()
		os.Exit(2)
	}

	for _, name := range flag.Args() {
		greeting := fmt.Sprintf("Hello, %s!", name)
		if *shout {
			greeting = strings.ToUpper(greeting)
		}
		fmt.Println(greeting)
	}
}
```

`flag.Usage = usage` menyimpan fungsimu, lewat namanya tanpa `()`, seperti yang dilakukan
Bab 24 dengan `slices.SortFunc`. `flag.PrintDefaults()` mencetak daftar flag, bagian bawah
dari bantuan. Di baris usage, `[flags]` dalam kurung siku berarti "opsional".

```bash
go run exercises/32/05-usage.go -shout Keiko Arif
```

Output:

    HELLO, KEIKO!
    HELLO, ARIF!

```bash
go run exercises/32/05-usage.go
```

Output:

    usage: greet [flags] NAME...
    Greets each NAME. Flags:
      -shout
        	greet in capital letters
    exit status 2

Flag harus datang **sebelum** argumen lain. Package `flag` berhenti mencari flag pada
argumen pertama yang bukan flag:

```bash
go run exercises/32/05-usage.go Keiko -shout
```

Output:

    Hello, Keiko!
    Hello, -shout!

## Subperintah

Alat yang lebih besar mengerjakan beberapa pekerjaan, yang dipilih lewat argumen pertama:
`go run`, `go build`, dan `go version` semuanya adalah satu program, `go`. Setiap pekerjaan
adalah **subperintah** (subcommand), dan masing-masing bisa punya flag sendiri.
`exercises/32/06-notes.go` adalah alat catatan kecil dengan dua subperintah, `add` dan
`list`. Alat ini menyimpan catatan di `notes.txt`, satu per baris.

`main` memilih subperintah dengan `switch` pada `os.Args[1]`, dan menyerahkan sisa
argumennya ke fungsi untuk pekerjaan itu:

```go
func main() {
	if len(os.Args) < 2 {
		usage()
		os.Exit(2)
	}

	var err error
	switch os.Args[1] {
	case "add":
		err = addCommand(os.Args[2:])
	case "list":
		err = listCommand(os.Args[2:])
	default:
		fmt.Fprintf(os.Stderr, "unknown command %q\n", os.Args[1])
		usage()
		os.Exit(2)
	}

	if err != nil {
		fmt.Fprintln(os.Stderr, "error:", err)
		os.Exit(1)
	}
}
```

Fungsi-fungsi perintah mengembalikan error alih-alih mencetaknya, dan `main` mencetaknya
di satu tempat. Setiap perintah mengurai flag-nya sendiri dengan **flag set**, kelompok
flag terpisah yang dibuat dengan `flag.NewFlagSet`:

```go
func listCommand(args []string) error {
	flags := flag.NewFlagSet("list", flag.ExitOnError)
	last := flags.Int("last", 0, "show only the last n notes (0 shows all)")
	flags.Parse(args)

	notes, err := readNotes()
	if err != nil {
		return err
	}
	...
}
```

Flag set punya method yang sama dengan package `flag`: `Int`, `String`, `Bool`, `Parse`,
`Args`, `NArg`. Argumen pertama untuk `NewFlagSet` adalah nama yang ditampilkan di
bantuannya. `flag.ExitOnError` mengatakan apa yang dilakukan terhadap flag yang buruk:
cetak masalahnya dan bantuannya, lalu keluar dengan kode 2, seperti yang dilakukan package
`flag` biasa. Itulah sebabnya error dari `flags.Parse` tidak diperiksa: dengan
`ExitOnError`, dia tidak pernah mengembalikan error.

`addCommand` menggabungkan argumen menjadi satu baris dengan `strings.Join(words, " ")`,
yang menaruh argumen keduanya di antara kata-kata, dan menambahkan baris itu ke file
dengan `os.OpenFile` seperti di Bab 31. `readNotes` membaca baris-barisnya dengan scanner,
dan file yang tidak ada berarti belum ada catatan. Sebuah sesi:

```bash
go run exercises/32/06-notes.go add Buy rice
```

Output:

    Added: Buy rice

```bash
go run exercises/32/06-notes.go add "Call Arif"
```

Output:

    Added: Call Arif

```bash
go run exercises/32/06-notes.go add Water the plants
```

Output:

    Added: Water the plants

```bash
go run exercises/32/06-notes.go list -last 2
```

Output:

    2. Call Arif
    3. Water the plants

```bash
go run exercises/32/06-notes.go add
```

Output:

    error: add needs the text of the note
    exit status 1

```bash
go run exercises/32/06-notes.go delete 1
```

Output:

    unknown command "delete"
    usage:
      notes add TEXT...      add a note
      notes list [-last N]   show the notes
    exit status 2

::: try-this
Tambahkan subperintah `count` ke `exercises/32/06-notes.go` yang mencetak berapa banyak
catatan yang ada. Tambahkan juga ke teks usage.
:::

## Membaca standard input

Bab 15 membaca apa yang diketik pengguna dari `os.Stdin`, **standard input**. Standard
input tidak harus berupa keyboard. Dalam sebuah **pipe**, yang ditulis dengan `|`, output
dari satu perintah menjadi standard input untuk perintah berikutnya.

Windows:

```bash
Get-Content exercises/31/poem.txt | go run exercises/32/07-wc.go
```

Ubuntu:

```bash
cat exercises/31/poem.txt | go run exercises/32/07-wc.go
```

`Get-Content` adalah perintah PowerShell yang mencetak sebuah file, dan `cat` melakukan
hal yang sama di Ubuntu. Di sini output-nya tidak pernah sampai ke layar: output itu masuk
ke standard input program. Alat yang membaca standard input ketika tidak diberi nama file
bisa bekerja dalam pipe, dan begitulah alat-alat kecil digabungkan untuk pekerjaan yang
lebih besar.

::: note
Windows PowerShell 5.1, yang dibuka Windows 11 secara bawaan, mengirim teks ke dalam pipe
sebagai ASCII biasa, jadi huruf seperti `é` tiba sebagai `?`. Terminal Ubuntu, dan
PowerShell 7 kalau kamu memasangnya, meneruskan huruf seperti itu tanpa berubah.
:::

`exercises/32/07-wc.go` menghitung baris, kata, dan karakter, seperti alat bernama `wc`
("word count") yang ada di Ubuntu. Ini fungsi penghitungnya:

```go
type counts struct {
	lines int
	words int
	chars int
}

// count reads f line by line. Characters are counted without the line endings.
func count(f *os.File) (counts, error) {
	var c counts
	scanner := bufio.NewScanner(f)
	for scanner.Scan() {
		line := scanner.Text()
		c.lines++
		c.words += len(strings.Fields(line))
		c.chars += utf8.RuneCountInString(line)
	}
	return c, scanner.Err()
}
```

Parameternya bertipe `*os.File`: file yang terbuka, yaitu yang dikembalikan `os.Open`.
`os.Stdin` punya tipe yang sama, jadi `count` bekerja untuk keduanya. `strings.Fields` dari
Bab 14 memecah baris menjadi kata, dan `utf8.RuneCountInString` dari Bab 12 menghitung
karakter, bukan byte.

`main` membaca standard input kalau tidak ada nama file, dan kalau ada, menghitung setiap
file:

```go
func main() {
	flag.Usage = usage
	flag.Parse()

	if flag.NArg() == 0 {
		c, err := count(os.Stdin)
		if err != nil {
			fmt.Fprintln(os.Stderr, "wc:", err)
			os.Exit(1)
		}
		fmt.Printf("%6d %6d %6d\n", c.lines, c.words, c.chars)
		return
	}

	exitCode := 0
	for _, name := range flag.Args() {
		c, err := countFile(name)
		if err != nil {
			fmt.Fprintln(os.Stderr, "wc:", err)
			exitCode = 1
			continue
		}
		fmt.Printf("%6d %6d %6d %s\n", c.lines, c.words, c.chars, name)
	}
	os.Exit(exitCode)
}
```

File yang tidak bisa dibuka tidak menghentikan file lainnya. Error-nya ditulis ke standard
error, dan kode keluar di akhir adalah `1`, supaya siapa pun yang menjalankan alat itu tahu
bahwa tidak semuanya berhasil. Mengawali pesan error dengan nama alatnya, seperti `wc:`,
adalah kebiasaan alat baris perintah: ketika beberapa alat digabungkan, kamu bisa melihat
alat mana yang mengeluh.

Membuka dan menutup file ada di fungsinya sendiri, `countFile`:

```go
func countFile(name string) (counts, error) {
	f, err := os.Open(name)
	if err != nil {
		return counts{}, err
	}
	defer f.Close()

	return count(f)
}
```

Mengapa tidak membuka file di loop di `main`, dengan `defer f.Close()` di sana?
Karena pemanggilan yang ditunda menunggu *fungsinya* selesai, bukan putaran loop-nya.
Setiap file akan tetap terbuka sampai `main` selesai. Dengan seribu file, itu berarti seribu
file terbuka sekaligus, dan sistem mungkin menolak membuka lebih banyak lagi. Fungsi kecil
per file menutup masing-masing begitu selesai.

Tiga kali jalan, dengan sebuah file, dengan file yang tidak ada, dan dalam pipe:

```bash
go run exercises/32/07-wc.go exercises/31/poem.txt
```

Output:

         7     39    192 exercises/31/poem.txt

```bash
go run exercises/32/07-wc.go exercises/31/poem.txt nothing.txt
```

Output:

         7     39    192 exercises/31/poem.txt
    wc: open nothing.txt: The system cannot find the file specified.
    exit status 1

Di Ubuntu, baris error-nya berbunyi `wc: open nothing.txt: no such file or directory`.

Windows:

```bash
Get-Content exercises/31/poem.txt | go run exercises/32/07-wc.go
```

Ubuntu:

```bash
cat exercises/31/poem.txt | go run exercises/32/07-wc.go
```

Output:

         7     39    192

Jalankan tanpa file dan tanpa pipe, dan program menunggu kamu mengetik. Ketik beberapa
baris, lalu akhiri input-nya seperti di Bab 21a: **Ctrl + Z** lalu **Enter** di Windows,
**Ctrl + D** di Ubuntu.

## Membangun file program

`go run` mengompilasi program dan menjalankannya, tetapi tidak meninggalkan salinan
yang sudah dikompilasi di folder kamu, seperti yang dijelaskan Bab 7. Untuk menyimpan
salinan itu, pakai `go build`. Di Windows, file program berakhiran `.exe`; di Ubuntu,
file program tidak punya ekstensi.

Windows:

```bash
go build -o wc.exe exercises/32/07-wc.go
```

Ubuntu:

```bash
go build -o wc exercises/32/07-wc.go
```

`-o` menamai file output-nya. Tidak ada yang tercetak kalau berhasil, dan `wc.exe` atau
`wc` muncul di folder `Go`-mu. Itu program yang lengkap: kamu bisa menyalinnya ke komputer
lain dengan sistem yang sama dan menjalankannya di sana, tanpa Go terpasang. Jalankan
dengan `.\` di depannya di Windows, atau `./` di Ubuntu, yang menyuruh terminal mencari di
folder saat ini.

Windows:

```bash
.\wc.exe exercises\31\poem.txt
```

Output:

         7     39    192 exercises\31\poem.txt

Ubuntu:

```bash
./wc exercises/31/poem.txt
```

Output:

         7     39    192 exercises/31/poem.txt

Pipe bekerja dengan cara yang sama.

Windows:

```bash
Get-Content exercises\31\poem.txt | .\wc.exe
```

Ubuntu:

```bash
cat exercises/31/poem.txt | ./wc
```

Output:

         7     39    192

Tanpa `.\`, PowerShell tidak mencari di folder saat ini, dan mengatakan bahwa istilah
`wc.exe` tidak dikenali. Tanpa `./`, Ubuntu menjalankan alat `wc` miliknya sendiri, bukan
milikmu, dan angka yang dicetaknya berbeda.

Sekarang kode keluarnya milik program itu sendiri, dan stdout serta stderr bisa dibedakan.
`>` mengirim standard output ke sebuah file, di kedua sistem. Standard error tetap datang
ke layar.

Windows:

```bash
.\wc.exe exercises\31\poem.txt nothing.txt > counts.txt
```

Output:

    wc: open nothing.txt: The system cannot find the file specified.

Ubuntu:

```bash
./wc exercises/31/poem.txt nothing.txt > counts.txt
```

Output:

    wc: open nothing.txt: no such file or directory

Lalu tanyakan kode keluarnya.

Windows:

```bash
$LASTEXITCODE
```

Ubuntu:

```bash
echo $?
```

Output:

    1

`counts.txt` berisi baris untuk puisi itu, dan error-nya tidak ikut masuk ke sana. Itulah
gunanya standard error: masalah tetap terlihat bahkan ketika hasilnya dikirim ke tempat
lain. Windows PowerShell 5.1 menyimpan file yang dibuat dengan `>` sebagai UTF-16, yang
bisa dibuka VS Code tetapi tidak oleh beberapa alat lain. Ubuntu menyimpan teksnya persis
seperti yang dicetak.

Setelah mengubah kode, bangun lagi. File program adalah salinan program pada saat kamu
membangunnya. Bab 47b membahas cara membangun dengan benar: nomor versi, file yang lebih
kecil, dan membangun untuk sistem yang lain.

::: try-this
Bangun `exercises/32/05-usage.go` sebagai `greet.exe` di Windows atau `greet` di Ubuntu.
Jalankan `.\greet.exe -h` atau `./greet -h`, dan lihat bahwa bantuannya tidak lagi dimulai
dengan path yang panjang, karena fungsi `usage` milikmu sendiri yang mencetaknya.
:::

## PR

Starter PR ada di `exercises/32/homework/`. Masing-masing bisa langsung dijalankan, dengan
isian pengganti. Pesan error ditulis ke standard error, dan kode keluarnya mengikuti tabel
di atas.

::: homework
### Soal 1 — Ulangi

Buka `exercises/32/homework/01-repeat.go`. Tambahkan flag `-n` (sebuah int, bawaannya 2).
Gabungkan kata-kata setelah flag dengan spasi, dan cetak baris itu `n` kali. Tanpa kata,
cetak baris usage dan keluar dengan kode 2. Kalau `n` di bawah 1, cetak error dan keluar
dengan kode 2.

### Soal 2 — Jumlah

Buka `exercises/32/homework/02-sum.go`. Jumlahkan bilangan bulat yang diberikan sebagai
argumen, dan cetak totalnya: `3 4 5` mencetak `12`. Tanpa argumen, cetak baris usage dan
keluar dengan kode 2. Kalau sebuah argumen bukan bilangan bulat, cetak pesan yang
menyebutnya dan keluar dengan kode 1.

### Soal 3 — Filter huruf kapital

Buka `exercises/32/homework/03-upper.go`. Baca standard input baris demi baris, dan cetak
setiap baris dalam huruf kapital. Tambahkan flag bool `-n` yang menaruh nomor baris di
depan setiap baris. Coba dalam pipe dengan `Get-Content` di Windows atau `cat` di Ubuntu.

### Tantangan — Alat pencari

Buka `exercises/32/homework/04-search.go`. Tulis `search [-i] WORD [FILE...]`, yang
mencetak setiap baris yang mengandung `WORD`, sebagai `name:number: line`. Tanpa file, alat
ini membaca standard input. `-i` mengabaikan huruf besar dan kecil. Alat ini keluar dengan
`0` kalau ada baris yang cocok, `1` kalau tidak ada, dan `2` untuk cara pakai yang salah
atau file yang tidak bisa dibaca. Bangun sebagai `search.exe` di Windows atau `search` di
Ubuntu, dan coba pada beberapa file sekaligus.
:::

Buntu atau sudah selesai? Buka [halaman solusi PR](32-command-line-arguments-solutions.html).
