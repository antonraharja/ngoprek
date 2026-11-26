# 33. Error lebih dalam

Kamu sudah menangani error sejak Bab 21. Sebuah fungsi mengembalikan `error` sebagai nilai
terakhirnya, pemanggilnya memeriksa `if err != nil` di baris berikutnya, dan `errors.New`
atau `fmt.Errorf` membuat error baru. Bab 29 menunjukkan bahwa `error` adalah interface,
jadi tipe buatanmu sendiri bisa menjadi error. Bab 31 memakai
`errors.Is(err, os.ErrNotExist)` tanpa menjelaskannya, dan Bab 32 mengirim pesan ke
standard error dan berakhir dengan kode keluar.

Itu cukup untuk program kecil. Di alat yang membaca file, beberapa pertanyaan muncul
berulang kali:

- Error-nya berbunyi `invalid syntax`. Di file mana, di baris berapa?
- Bagaimana menambahkan detail itu tanpa kehilangan error aslinya?
- Bagaimana pemanggil tahu *jenis* error yang dia dapat, untuk memutuskan apa yang harus
  dilakukan?
- Fungsi mana yang sebaiknya mencetak error, dan mana yang hanya meneruskannya?

Bab ini menjawabnya, dan diakhiri dengan cara rapi untuk mengubah error menjadi pesan dan
kode keluar, seperti yang dijanjikan Bab 32.

## Error sebaiknya mengatakan apa dan di mana

Ini sebuah file skor kecil, `exercises/33/bad-scores.txt`. Setiap baris berisi nama dan
jumlah poin, dan baris 3 mengandung kesalahan:

    Keiko 12
    Arif 9
    Budi ten
    Sari 15

`exercises/33/01-add-context.go` menjumlahkan poinnya dua kali. `totalBare` langsung
mengembalikan error dari `strconv.Atoi`, seperti yang selama ini kamu lakukan:

```go
points, err := strconv.Atoi(fields[1])
if err != nil {
	return 0, err
}
```

`totalWithContext` menghitung barisnya, dan menaruh nama file serta nomor baris di depan
error-nya:

```go
points, err := strconv.Atoi(fields[1])
if err != nil {
	return 0, fmt.Errorf("%s:%d: %w", name, number, err)
}
```

`main` menjalankan keduanya pada file yang salah itu. Output:

    Bare:         strconv.Atoi: parsing "ten": invalid syntax
    With context: exercises/33/bad-scores.txt:3: strconv.Atoi: parsing "ten": invalid syntax

Pesan pertama benar, tetapi tidak berguna di file berisi seribu baris. Pesan kedua
mengatakan dengan tepat di mana harus mencari. `nama:baris:` di depan adalah bentuk yang
dipakai compiler Go untuk error-nya sendiri, seperti yang ditunjukkan Bab 10, dan banyak
alat menirunya.

`%w` adalah verb yang hanya dimiliki `fmt.Errorf`. Di dalam pesan, dia mencetak error
seperti `%v`. Apa lagi yang dia lakukan dibahas di bagian berikutnya.

`strconv.Atoi` sendiri sudah mengikuti aturannya: dia mengatakan apa yang sedang
dikerjakan (`parsing`) dan dengan teks apa (`"ten"`). Programmer Go menulis pesan error
dengan cara tertentu, karena pesan-pesan itu disambung-sambung seperti yang ini:

- Katakan apa yang sedang dikerjakan, dan dengan nilai apa: `parsing "ten"`,
  `open notes.txt`.
- Tambahkan hanya yang belum dikatakan error-nya. Error dari `os.Open` sudah memuat nama
  file, jadi `fmt.Errorf("open %s: %w", name, err)` akan mencetak nama itu dua kali.
- Mulai dengan huruf kecil dan jangan pakai titik di akhir. Pesan itu sering menjadi
  bagian tengah dari pesan yang lebih panjang, dan `reading settings: Open failed.: ...`
  tidak enak dibaca.

::: note
Kedua fungsi membaca `fields[1]` tanpa memeriksa bahwa barisnya punya dua bagian. Baris
yang hanya berisi nama akan menghentikan program dengan `index out of range`. Parser
lengkap yang muncul nanti di bab ini memeriksanya.
:::

## Membungkus: error di dalam error

`fmt.Errorf` dengan `%v` membuat error baru dari *teks* error lama. Dengan `%w`, dia
**membungkus** (wrap) error lama: error baru menyimpan error lama di dalamnya, seperti
surat di dalam amplop dengan catatan yang ditulis di luarnya. Teksnya terlihat sama, tetapi
aslinya masih ada untuk siapa pun yang ingin melihat. Ini `exercises/33/02-wrap.go`:

```go
func readWithW(name string) error {
	_, err := os.ReadFile(name)
	if err != nil {
		return fmt.Errorf("reading settings: %w", err)
	}
	return nil
}
```

`readWithV` sama persis, tetapi dengan `%v`. `main` memanggil keduanya pada file yang
tidak ada:

```go
errW := readWithW("no-such-file.txt")
errV := readWithV("no-such-file.txt")

fmt.Println(errW)
fmt.Println(errV)

fmt.Printf("readWithW still holds ErrNotExist: %v\n", errors.Is(errW, os.ErrNotExist))
fmt.Printf("readWithV still holds ErrNotExist: %v\n", errors.Is(errV, os.ErrNotExist))

fmt.Println("Unwrapped once:", errors.Unwrap(errW))
```

Output di Windows:

    reading settings: open no-such-file.txt: The system cannot find the file specified.
    reading settings: open no-such-file.txt: The system cannot find the file specified.
    readWithW still holds ErrNotExist: true
    readWithV still holds ErrNotExist: false
    Unwrapped once: open no-such-file.txt: The system cannot find the file specified.

Kedua pesan sama, tetapi hanya error yang dibungkus yang masih tahu bahwa file-nya tidak
ada. Versi `%v` sekarang hanya teks: pemanggil yang ingin menganggap file yang tidak ada
sebagai "pakai nilai bawaan", seperti di Bab 31, tidak bisa lagi membedakannya.

`errors.Unwrap` membuka satu amplop dan memberikan error di dalamnya, atau `nil` kalau
tidak ada. Kamu jarang memanggilnya sendiri, tetapi dia menunjukkan apa yang dilakukan
`errors.Is`: membandingkan error dengan targetnya, dan kalau tidak sama, membuka bungkusnya
dan membandingkan lagi, terus sampai ke dasar.

Inilah penjelasan yang dijanjikan Bab 31. Bahkan tanpa kamu bungkus, error dari
`os.ReadFile` sudah berupa amplop. Tipenya `*fs.PathError`, dari package `io/fs`, dan dia
menyimpan tiga hal: operasinya (`open`), path-nya (`no-such-file.txt`), dan error dari
sistem operasi. Yang terakhir itulah error "tidak ada". Jadi `err == os.ErrNotExist`
bernilai `false`, karena amplop luarnya adalah `PathError`, sedangkan `errors.Is`
membukanya dan menemukan yang cocok di dalam.

::: warn
Selalu bandingkan error dengan `errors.Is`, bukan `==`. `==` hanya melihat amplop luarnya,
jadi dia berhenti bekerja begitu seseorang, mungkin kamu sendiri, menambahkan bungkus.
:::

Pakai `%w` ketika kamu menambahkan konteks ke error yang kamu teruskan. Pakai `%v` hanya
ketika kamu sengaja ingin menyembunyikan aslinya, supaya pemanggil tidak bergantung
padanya.

## Error sentinel

`os.ErrNotExist` adalah **error sentinel**: satu nilai error, dibuat sekali, yang mewakili
satu jenis masalah. Pemanggil memeriksanya dengan `errors.Is`. Kamu sudah mengenal satu
lagi dari Bab 21 tanpa tahu namanya: ketika `ReadString` kehabisan input, error yang dia
kembalikan adalah `io.EOF` ("end of file").

Error sentinel buatanmu sendiri adalah variabel tingkat package yang dibuat dengan
`errors.New`. Ini `exercises/33/03-sentinel.go`:

```go
var errNoName = errors.New("no name given")
var errNotFound = errors.New("no such player")

// findScore returns the score of the named player.
func findScore(scores map[string]int, name string) (int, error) {
	if name == "" {
		return 0, errNoName
	}
	score, ok := scores[name]
	if !ok {
		return 0, fmt.Errorf("%w: %s", errNotFound, name)
	}
	return score, nil
}
```

`errNoName` dikembalikan apa adanya. `errNotFound` dibungkus, supaya pesannya juga
mengatakan nama *mana* yang tidak ada. `%w` boleh ada di mana saja dalam format, di sini di
awal. `main` menanyakan setiap pemain dan memilih jawaban dengan `switch` dari Bab 16:

```go
for _, name := range []string{"Keiko", "Budi", ""} {
	score, err := findScore(scores, name)
	switch {
	case errors.Is(err, errNotFound):
		fmt.Println("Not on the board:", err)
	case errors.Is(err, errNoName):
		fmt.Println("Type a name first.")
	case err != nil:
		fmt.Println("Error:", err)
	default:
		fmt.Printf("%s has %d points.\n", name, score)
	}
}
```

Output:

    Keiko has 12 points.
    Not on the board: no such player: Budi
    Type a name first.

`errors.Is(nil, errNotFound)` bernilai `false`, jadi error `nil` jatuh ke `default`. Baris
`case err != nil` menangkap error lain apa pun, berjaga-jaga kalau suatu hari `findScore`
mengembalikan jenis baru. Tanpa baris itu, error tersebut akan dianggap berhasil.

Nama sentinel dimulai dengan `err`, atau `Err` kalau package lain perlu melihatnya, seperti
yang dijelaskan Bab 25 untuk semua nama: `os.ErrNotExist`, `io.EOF`. Pemanggil memutuskan
dengan `errors.Is`, tidak pernah dengan membaca pesannya. Pesan itu untuk manusia, dan kamu
sebaiknya bebas mengubahnya tanpa merusak program yang memeriksanya.

::: try-this
Di `exercises/33/03-sentinel.go`, tambahkan sentinel `errBanned` dan pemeriksaan di
`findScore` yang mengembalikannya untuk nama `"Cheater"`. Beri dia `case` sendiri di
`main`.
:::

## Tipe error buatanmu sendiri

Sentinel mengatakan *jenis* masalahnya, tetapi tidak membawa detail yang bisa dipakai
program. Pesan `exercises/33/bad-scores.txt:3: ...` memuat file dan baris, tetapi hanya
sebagai teks. Ketika pemanggil butuh detail itu sebagai nilai, buat tipe error, seperti
yang dilakukan Bab 29 dengan `levelError`. Ini `exercises/33/04-custom-type.go`:

```go
// parseError reports a line in a scores file that could not be read.
type parseError struct {
	file    string
	line    int
	problem string
}

func (e parseError) Error() string {
	return fmt.Sprintf("%s:%d: %s", e.file, e.line, e.problem)
}
```

`parseScores` membaca file itu ke dalam slice berisi struct `score`. Setiap baris yang
salah mengembalikan `parseError`. Pemeriksaan pertama memperbaiki masalah
`index out of range` dari awal bab:

```go
fields := strings.Fields(line)
if len(fields) != 2 {
	return nil, parseError{file: name, line: number, problem: "want a name and a score"}
}
points, err := strconv.Atoi(fields[1])
if err != nil {
	problem := fmt.Sprintf("score %q is not a whole number", fields[1])
	return nil, parseError{file: name, line: number, problem: problem}
}
scores = append(scores, score{name: fields[0], points: points})
```

Masalahnya sekarang berbunyi `score "ten" is not a whole number`, bukan meneruskan
`strconv.Atoi: parsing "ten": invalid syntax`. Pesan itu tentang fungsi Go, padahal orang
yang membacanya peduli pada file-nya. Ketika sebuah error berarti "input-nya salah", pesan
dalam bahasa input itu sendiri membantu mereka memperbaikinya.

Untuk mendapatkan detailnya kembali, pemanggil memakai **`errors.As`**:

```go
func report(name string) {
	scores, err := parseScores(name)
	if err != nil {
		fmt.Println("Error:", err)

		var pe parseError
		if errors.As(err, &pe) {
			fmt.Printf("Open %s and fix line %d.\n", pe.file, pe.line)
		}
		return
	}
	...
}
```

`main` memanggil `report` untuk file yang benar, file yang salah, dan file yang tidak ada.
Output di Windows:

    exercises/33/scores.txt: 3 players, 36 points
    Error: exercises/33/bad-scores.txt:3: score "ten" is not a whole number
    Open exercises/33/bad-scores.txt and fix line 3.
    Error: open exercises/33/no-such-file.txt: The system cannot find the file specified.

Hubungan `errors.As` dengan type assertion dari Bab 29 sama seperti hubungan `errors.Is`
dengan `==`. Dia mencari di setiap lapisan bungkus sebuah error yang bertipe sama dengan
`pe`. Kalau ketemu, dia menyalinnya ke `pe` dan mengembalikan `true`. Itulah sebabnya dia
menerima `&pe`, sebuah pointer: seperti yang ditunjukkan Bab 27, fungsi butuh pointer
untuk mengisi variabelmu. Untuk file yang tidak ada, tidak ada lapisan yang berupa
`parseError`, jadi dia mengembalikan `false`, dan hanya baris `Error:` yang tercetak.

Tipe variabelnya harus persis sama dengan tipe yang dikembalikan. `parseScores`
mengembalikan nilai `parseError`, jadi `pe` adalah `parseError`. Banyak tipe error di
standard library dikembalikan sebagai pointer, seperti `*fs.PathError`, dan variabelnya pun
harus pointer: `var pathErr *fs.PathError`.

::: try-this
Di fungsi `report` pada `exercises/33/04-custom-type.go`, tambahkan pemeriksaan kedua
dengan `var pathErr *fs.PathError` dan `errors.As(err, &pathErr)`, lalu cetak
`pathErr.Path`. Tambahkan `"io/fs"` ke import. File mana dari ketiganya yang sampai ke
sana?
:::

::: note
Kalau tipe error-mu menyimpan error lain, misalnya error dari `strconv.Atoi`, beri dia
method `Unwrap() error` yang mengembalikan error itu. `errors.Is` dan `errors.As` lalu ikut
melihat ke dalam tipemu, seperti yang mereka lakukan pada `*fs.PathError`.
:::

Mana yang dipakai? Mulai dengan `fmt.Errorf` dan `%w`. Tambahkan sentinel ketika pemanggil
perlu bereaksi terhadap satu jenis masalah. Buat tipe error ketika pemanggil butuh
detailnya sebagai nilai.

## Beberapa masalah sekaligus

Fungsi yang berhenti di masalah pertama membuat pengguna memperbaiki satu hal, menjalankan
lagi, menemukan masalah berikutnya, dan menjalankan lagi. Saat memeriksa form atau
seluruh file, lebih ramah melaporkan semuanya sekaligus. `errors.Join` menggabungkan
beberapa error menjadi satu. Ini `exercises/33/05-join.go`:

```go
var errTooLong = errors.New("name is too long")

// checkPlayer returns every problem with a new player, or nil if there are none.
func checkPlayer(name string, points int) error {
	var problems []error
	if name == "" {
		problems = append(problems, errors.New("name is empty"))
	}
	if len(name) > 10 {
		problems = append(problems, fmt.Errorf("%w: %q has %d letters, the most is 10", errTooLong, name, len(name)))
	}
	if points < 0 {
		problems = append(problems, fmt.Errorf("points %d is below 0", points))
	}
	return errors.Join(problems...)
}
```

`problems...` membentangkan slice itu menjadi argumen-argumen terpisah, seperti pada
`append` di Bab 22. `main` memeriksa satu pemain yang benar dan satu yang salah:

```go
fmt.Println("Keiko, 12:", checkPlayer("Keiko", 12))

err := checkPlayer("Bartholomew", -5)
fmt.Println("Bartholomew, -5:")
fmt.Println(err)
fmt.Println("Too long?", errors.Is(err, errTooLong))
```

Output:

    Keiko, 12: <nil>
    Bartholomew, -5:
    name is too long: "Bartholomew" has 11 letters, the most is 10
    points -5 is below 0
    Too long? true

- Kalau tidak ada masalah, slice-nya kosong dan `errors.Join` mengembalikan `nil`. Jadi
  fungsinya mengembalikan `nil` ketika semuanya baik, seperti seharusnya fungsi yang
  mengembalikan error.
- Pesan error gabungan adalah pesan bagian-bagiannya, satu per baris.
- `errors.Is` dan `errors.As` melihat ke dalam setiap bagian.

## Kembalikan, tangani, atau keluar

Setiap kali menulis `if err != nil`, kamu memilih salah satu dari tiga hal.

| Di mana kamu berada | Apa yang dilakukan |
|---------------------|--------------------|
| Fungsi yang tidak bisa memperbaiki masalahnya | **Kembalikan**, dibungkus dengan apa yang diketahui fungsi ini dan tidak diketahui pemanggilnya. |
| Fungsi yang tahu arti masalahnya | **Tangani**: pakai nilai bawaan, lewati barisnya, tanya lagi, pilih jawaban. |
| `main` | **Keluar**: cetak satu pesan yang jelas ke standard error, dan akhiri dengan kode selain `0`. |

Sebagian besar fungsi ada di baris pertama. `parseScores` tidak bisa tahu apakah baris
yang salah harus menghentikan program atau cukup dilaporkan, jadi dia mengembalikan
error-nya dengan tambahan file dan baris. `loadName` di Bab 31 ada di baris kedua: file
yang tidak ada berarti "pakai nilai bawaan", dan dia mengatakannya. Hanya `main` yang tahu
bahwa ini alat baris perintah, dengan standard error dan kode keluar, jadi hanya `main` yang
keluar.

Dua kebiasaan muncul dari tabel itu:

- **Tangani error sekali saja.** Fungsi yang mencetak error *dan* mengembalikannya membuat
  pesan itu muncul dua kali, sekali di sini dan sekali di mana pun pemanggilnya
  mencetaknya. Urus sendiri, atau teruskan.

  ```go
  if err != nil {
  	fmt.Println("Error:", err) // printed here...
  	return err                 // ...and again by the caller
  }
  ```

- **Jangan membuang error.** `_` di tempat `err` menyembunyikan setiap masalah. Pakai hanya
  kalau kamu yakin error-nya tidak mungkin penting, dan jelaskan alasannya dalam komentar.

::: note
Kamu sudah melihat Go menghentikan program dengan `panic`, untuk index di luar jangkauan di
Bab 22 dan pointer `nil` di Bab 27. Panic berarti ada **bug**: program melakukan sesuatu
yang seharusnya tidak pernah terjadi. File yang tidak ada atau salah ketik di input bukan
bug. Itu error biasa, dan dikembalikan, bukan di-panic-kan.
:::

## Alat yang keluar dengan rapi

Bab 32 memperingatkan bahwa `os.Exit` melewatkan pemanggilan yang ditunda, dan menyarankan
memanggilnya hanya di `main`, setelah pekerjaan selesai. Cara rapi untuk mengaturnya adalah
memindahkan semua pekerjaan dari `main` ke sebuah fungsi, biasanya bernama `run`, yang
mengembalikan error. `main` lalu hanya punya satu tugas: mengubah error itu menjadi pesan
dan kode keluar. Ini `exercises/33/06-run.go`:

```go
var errUsage = errors.New("wrong usage")

func main() {
	err := run(os.Args[1:])
	if errors.Is(err, errUsage) {
		fmt.Fprintln(os.Stderr, "usage: scores FILE")
		os.Exit(2)
	}
	if err != nil {
		fmt.Fprintln(os.Stderr, "scores:", err)
		os.Exit(1)
	}
}

// run does the whole job, and returns an error instead of exiting.
func run(args []string) error {
	if len(args) != 1 {
		return errUsage
	}

	scores, err := parseScores(args[0])
	if err != nil {
		return err
	}

	total := 0
	for _, s := range scores {
		fmt.Printf("%-8s %3d\n", s.name, s.points)
		total += s.points
	}
	fmt.Printf("%-8s %3d\n", "Total", total)
	return nil
}
```

`parseScores` dan `parseError` sama dengan yang ada di `04-custom-type.go`. Lihat apa yang
kamu dapat dari susunan ini:

- **Pemanggilan yang ditunda selalu berjalan.** Saat `main` memanggil `os.Exit`, `run`
  sudah selesai, begitu juga setiap fungsi yang dia panggil. Setiap `Close` yang ditunda
  sudah terjadi.
- **Satu tempat yang menentukan kode keluar.** Sebuah sentinel, `errUsage`, membedakan
  cara pakai yang salah (kode 2) dari kegagalan (kode 1), sesuai tabel dari Bab 32.
- **`run` mengembalikan `err` apa adanya.** Error dari `parseScores` sudah menyebut file
  dan barisnya, dan error dari `os.Open` sudah menyebut file-nya. Membungkusnya lagi tidak
  menambah apa-apa.
- **`run` mudah di-test.** Dia menerima argumen sebagai slice, jadi sebuah test bisa
  memanggilnya dengan argumen apa pun, tanpa terminal. Bab 34 membahas test.

Bentuk terkecil dari pola ini hanya punya `if` yang kedua: `main` memanggil `run`, mencetak
error apa pun ke standard error dengan nama alat di depannya, lalu memanggil `os.Exit(1)`.
Tambahkan pemeriksaan pemakaian yang salah ketika alatnya butuh kode keluar kedua. Alat
Daftar Tugas di akhir bagian ini melakukannya, dengan tipe error kecil dan `errors.As`
sebagai ganti sentinel, karena setiap kesalahan pemakaiannya punya pesan sendiri.

Tiga kali jalan:

    go run exercises/33/06-run.go exercises/33/scores.txt
    Keiko     12
    Arif       9
    Sari      15
    Total     36

    go run exercises/33/06-run.go exercises/33/bad-scores.txt
    scores: exercises/33/bad-scores.txt:3: score "ten" is not a whole number
    exit status 1

    go run exercises/33/06-run.go
    usage: scores FILE
    exit status 2

Build programnya, dan kode keluarnya menjadi milik program itu sendiri:

    go build -o scores.exe exercises/33/06-run.go
    .\scores.exe nothing.txt
    scores: open nothing.txt: The system cannot find the file specified.

    $LASTEXITCODE
    1

Setiap pesan dimulai dengan nama alatnya, mengatakan apa yang salah dan di mana, dan
dikirim ke standard error. Hanya itu yang dibutuhkan pengguna untuk memperbaiki masalahnya.

::: try-this
Beri `exercises/33/06-run.go` sentinel kedua, `errNoScores`, yang dikembalikan `run` ketika
file-nya tidak berisi skor. Buat `main` mencetak `scores: the file is empty` untuk error
itu dan keluar dengan kode 1. Coba pada file kosong.
:::

## PR

Starter PR ada di `exercises/33/homework/`, beserta file-file yang dibacanya. Masing-masing
bisa langsung dijalankan, dengan placeholder.

::: homework
### Soal 1 — Error yang mengatakan di mana

Buka `exercises/33/homework/01-sum-file.go`. Tulis `sumFile`, yang menjumlahkan file berisi
satu bilangan bulat per baris. Kalau sebuah baris bukan bilangan, bungkus error dari
`strconv.Atoi` dengan nama file dan nomor barisnya, memakai `%w`. `main` sudah selesai. Dia
memeriksa `strconv.ErrSyntax`, sentinel yang dibungkus `strconv` di dalam error-nya
sendiri, dan pemeriksaan itu hanya berhasil kalau bungkusanmu mempertahankan aslinya.

### Soal 2 — Error sentinel

Buka `exercises/33/homework/02-library.go`. Deklarasikan dua error sentinel,
`errNoSuchBook` dan `errAlreadyOut`, lalu tulis `borrow`, yang mengembalikannya. Bungkus
`errNoSuchBook` dengan judul bukunya. Di `main`, pakai `errors.Is` untuk mencetak baris
yang ramah untuk masing-masing.

### Soal 3 — Tipe error buatanmu sendiri

Buka `exercises/33/homework/03-settings.go`. Selesaikan `loadSettings`, yang membaca
baris-baris `key = value`. File yang tidak ada bukan error. Baris tanpa `=` mengembalikan
`lineError`. Tulis method `Error`-nya, dan di `main`, pakai `errors.As` untuk mencetak
nomor barisnya.

### Tantangan — Pemeriksa file skor

Buka `exercises/33/homework/04-check-scores.go`. Tulis `check FILE...`, yang memeriksa
file-file skor dan melaporkan setiap baris yang salah di setiap file, dikumpulkan dengan
`errors.Join`. File yang tidak bisa dibuka adalah satu masalah lagi, bukan akhir. Pakai pola
`run`, dan keluar dengan `0`, `1`, atau `2`. Coba pada
`exercises/33/homework/messy-scores.txt`.
:::

Stuck atau sudah selesai? Buka [halaman solusi PR](33-errors-in-depth-solutions.html).
