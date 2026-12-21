# 47b. Merilis program — Solusi PR

Solusinya ada di `exercises/47/homework/solutions/`. Jalankan soal 1 dan 2 dari folder `Go`-mu, seperti biasa. Tantangannya
berupa folder dengan `go.mod` sendiri. Di semua output-nya, waktunya akan sesuai milikmu.

## Soal 1 — Embed aturannya

**Soal.** Masukkan `06-rules.txt` ke dalam program sebagai `string`, dan cetak jumlah barisnya sesudahnya.

**Cara berpikir.** `//go:embed` mengisi tiga jenis variabel: `embed.FS` untuk folder, seperti di bab tadi, serta `string` atau
`[]byte` untuk satu file. Program ini hanya mencetak teksnya, jadi `string` yang paling sederhana. Directive-nya menyebut nama
file, yang ada di sebelah file `.go`, dan `os.ReadFile` beserta pemeriksaan error-nya hilang: tidak ada lagi yang perlu dibaca
saat program mulai. Kodenya tidak pernah menulis `embed.`, jadi import-nya `_ "embed"`. Setiap baris teks diakhiri newline, jadi
jumlah newline sama dengan jumlah baris.

**Solusi yang dikerjakan.**

```go
package main

import (
	_ "embed"
	"fmt"
	"strings"
)

// rules holds the text of 06-rules.txt, read when the program is built.
//
//go:embed 06-rules.txt
var rules string

func main() {
	fmt.Print(rules)
	fmt.Printf("(%d lines)\n", strings.Count(rules, "\n"))
}
```

```bash
go run exercises/47/homework/solutions/06-rules.go
```

Output:

    Rules of Guess the Number
    1. The program picks a whole number from 1 to 100.
    2. You guess, and it says "higher" or "lower".
    3. You have seven guesses.
    4. Fewer guesses means a better score.
    (5 lines)

Sekarang build ke folder `Go`-mu, lalu jalankan dari folder `exercises`, yang tidak punya `06-rules.txt`:

Windows:

```bash
go build -o rules.exe exercises/47/homework/solutions/06-rules.go
cd exercises
..\rules.exe
cd ..
```

Ubuntu:

```bash
go build -o rules exercises/47/homework/solutions/06-rules.go
cd exercises
../rules
cd ..
```

Aturan yang sama tercetak. Starter-nya, di-build dan dijalankan dengan cara yang sama, berhenti dengan error
`open exercises/47/homework/06-rules.txt`, karena path itu tidak ada dari folder `exercises`.

**Kesalahan umum.**

- Menulis `import "embed"` tanpa `_`. Kodenya tidak pernah memakai nama `embed`, jadi Go berhenti dengan
  `"embed" imported and not used`. Kalau import-nya dihilangkan, error-nya
  `go:embed requires import "embed" (or import _ "embed", if package is not used)`.
- Menulis `// go:embed 06-rules.txt`, dengan spasi. Baris itu lalu hanya komentar, `rules` tetap kosong, dan programnya hanya
  mencetak `(0 lines)`.
- Mengubah `06-rules.txt` lalu menjalankan program `rules` yang lama lagi. Teks di dalamnya adalah teks saat build. Build lagi
  setiap kali file-nya berubah.

## Soal 2 — Tanya go vet

**Soal.** Biarkan `go vet` menemukan tiga kesalahan, lalu perbaiki satu per satu.

**Cara berpikir.** Jalankan `go vet` sebelum membaca kodenya. Setiap pesan menyebut file, baris, dan kolom, dan mengatakan apa
yang salah. Perbaiki satu per satu, dan jalankan `go vet` lagi setelah setiap perbaikan.

```bash
go vet exercises/47/homework/07-vet-these.go
```

Output:

    exercises\47\homework\07-vet-these.go:30:27: fmt.Printf format %d has arg customer of wrong type string
    exercises\47\homework\07-vet-these.go:31:2: fmt.Println call has possible Printf formatting directive %d
    exercises\47\homework\07-vet-these.go:32:39: slog.Logger.Info arg "total" should be a string or a slog.Attr (possible missing key or value)

Di Ubuntu, path-nya memakai `/`.

- **Baris 30.** `%d` untuk bilangan bulat, dan `customer` berupa string. Yang dibutuhkan `%s`.
- **Baris 31.** `fmt.Println` tidak membaca `%d`. Teksnya dicetak apa adanya, lalu angkanya: `Total: %d 4500`. Baris dengan `%d`
  butuh `fmt.Printf`, dan `Printf` tidak menambahkan newline, jadi teksnya diakhiri `\n`.
- **Baris 32.** `slog` menerima key dan value berpasangan. Setelah `"id", id` datang `total`, di tempat yang seharusnya key, jadi
  baris log-nya menampilkan `!BADKEY=4500`. Yang dibutuhkan key-nya: `"total", total`.

**Solusi yang dikerjakan.** Ketiga baris itu, sesudah diperbaiki:

```go
fmt.Printf("Order %d for %s: %d items\n", id, customer, items)
fmt.Printf("Total: %d\n", total)
logger.Info("order saved", "id", id, "total", total)
```

```bash
go vet exercises/47/homework/solutions/07-vet-these.go
go run exercises/47/homework/solutions/07-vet-these.go
```

`go vet` tidak mencetak apa pun, dan programnya mencetak ketiga baris itu.

Output:

    Order 17 for Keiko: 3 items
    Total: 4500
    time=2026-11-26T10:15:04.512+07:00 level=INFO msg="order saved" id=17 total=4500

**Kesalahan umum.**

- Mengubah baris 31 menjadi `fmt.Printf("Total: %d", total)`, tanpa `\n`. `go vet` diam, tetapi baris log-nya lalu mulai di
  baris yang sama, tepat setelah `Total: 4500`.
- Memperbaiki baris 32 dengan menghapus `total`. `go vet` diam lagi, tetapi baris log-nya kehilangan totalnya. `go vet`
  memeriksa bahwa setiap panggilan berbentuk benar, bukan bahwa panggilan itu mengatakan yang kamu maksud, jadi bandingkan juga
  output-nya dengan yang seharusnya.

## Tantangan — Kirimkan

**Soal.** Embed template-nya, ambil alamat dari pengaturan, tambahkan versi, dan build programnya untuk Windows dan Ubuntu.

**Cara berpikir.** Empat perubahan kecil, masing-masing dari satu bagian Bab 47, 47a, atau 47b. Template yang di-embed mengganti
`template.ParseFiles` dengan `template.ParseFS`. Alamatnya adalah satu flag dengan `envOr`. Versinya adalah `var` yang bisa
diganti `-ldflags`, diberikan ke template menggantikan `"TODO"`. `-version` adalah flag bool, diperiksa langsung setelah
`flag.Parse`, sebelum hal lain terjadi. Server-nya juga mendapat router dan timeout sendiri, seperti seharusnya sekarang.

**Solusi yang dikerjakan.** Bagian-bagian baru di `main.go`:

```go
// version is replaced when building with -ldflags "-X main.version=...".
var version = "dev"

//go:embed templates
var files embed.FS
```

`handleHome` memberikan `version` ke template. `main` dimulai dengan:

```go
addr := flag.String("addr", envOr("HELLO_ADDR", "localhost:8080"),
	"address to listen on (env HELLO_ADDR)")
showVersion := flag.Bool("version", false, "print the version and stop")
flag.Parse()

if *showVersion {
	fmt.Println("hello", version)
	return
}

parsed, err := template.ParseFS(files, "templates/hello.html")
if err != nil {
	slog.Error("could not parse the template", "err", err)
	os.Exit(1)
}
pages = parsed
```

dan diakhiri dengan `http.Server` di `*addr`, dengan keempat batas, seperti di `exercises/47/04-server-timeouts.go`. Build ke
folder `Go`-mu:

Windows:

```bash
cd exercises/47/homework/solutions/04-ship-it
go vet ./...
go build -ldflags "-s -w -X main.version=1.0.0" -o ..\..\..\..\..\hello.exe .
```

Ubuntu:

```bash
cd exercises/47/homework/solutions/04-ship-it
go vet ./...
go build -ldflags "-s -w -X main.version=1.0.0" -o ../../../../../hello .
```

Itu lima folder di atas folder solusi, dan empat dari starter milikmu sendiri. Lalu:

Windows:

```bash
cd ..\..\..\..\..
.\hello.exe -version
```

Ubuntu:

```bash
cd ../../../../..
./hello -version
```

Output:

    hello 1.0.0

Windows:

```bash
.\hello.exe
```

Ubuntu:

```bash
./hello
```

Output:

    2026/11/26 10:15:04 INFO server starting addr=localhost:8080 version=1.0.0

Halamannya bertuliskan `This is version 1.0.0.`, walaupun folder `Go`-mu tidak punya folder `templates`. Untuk sistem yang
lain, kembali ke folder module-nya, lalu build program Linux di Windows, atau `.exe` Windows di Ubuntu:

Windows:

```bash
$env:GOOS = "linux"
$env:GOARCH = "amd64"
go build -ldflags "-s -w -X main.version=1.0.0" -o hello-linux .
Remove-Item Env:GOOS, Env:GOARCH
```

Ubuntu:

```bash
GOOS=windows GOARCH=amd64 go build -ldflags "-s -w -X main.version=1.0.0" -o hello.exe .
```

**Kesalahan umum.**

- Menulis `// go:embed templates`, dengan spasi. Itu hanya komentar, jadi `files` kosong, dan `ParseFS` gagal dengan
  `pattern matches no files`.
- Menulis `//go:embed ../templates` atau path lengkap. Nama yang di-embed harus berada di dalam folder module, di bawah file
  `.go`, jadi `go build` menolaknya.
- Menulis `const version = "dev"`. `-X` tidak bisa mengubah konstanta, jadi programnya mengatakan `dev` tanpa peringatan apa
  pun.
- Meng-embed template tetapi masih memanggil `template.ParseFiles`. Dijalankan dari foldernya sendiri, program ini berhasil,
  karena file-nya ada di disk di sana. Dari folder `Go`-mu, program ini gagal. Selalu coba programnya dari folder lain sebelum kamu
  menyerahkannya.

## Selesai?

Program-programmu sekarang bisa mencatat log, menerima pengaturan, berhenti dengan bersih, dan dikirim sebagai satu file untuk
Windows atau Ubuntu. Bab berikutnya, [Bab 48 — Menyusun program yang lebih besar](48-structuring-a-program.html), memecah program
yang sudah tumbuh panjang menjadi beberapa package, masing-masing dengan satu tugas, siap untuk proyek akhir.
