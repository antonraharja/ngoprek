# 33a. Tipe error dan kode keluar

Bab 33 menambahkan file dan baris ke sebuah error dengan `%w`, dan memakai error sentinel
untuk memberi tahu pemanggil *jenis* masalah yang dia dapat. Halaman ini melanjutkan
dengan error yang membawa detail yang bisa dipakai program, dengan beberapa masalah yang
dilaporkan sekaligus, dan dengan pertanyaan fungsi mana yang mencetak error. Halaman ini
diakhiri dengan alat kecil yang mengubah error apa pun menjadi satu pesan dan kode keluar.

Contoh-contohnya membaca file yang sama dengan Bab 33: `exercises/33/scores.txt` dan
`exercises/33/bad-scores.txt`.

## Tipe error buatanmu sendiri

Sentinel mengatakan *jenis* masalahnya, tetapi tidak membawa detail yang bisa dipakai
program. Pesan `exercises/33/bad-scores.txt:3: ...` memuat file dan baris, tetapi hanya
sebagai teks. Ketika pemanggil butuh detail itu sebagai nilai, buat tipe error, seperti
yang dilakukan Bab 29a dengan `levelError`. Ini `exercises/33/04-custom-type.go`:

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
`index out of range` dari awal Bab 33:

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
Di Windows, program ini mencetak berikut.

Output:

    exercises/33/scores.txt: 3 players, 36 points
    Error: exercises/33/bad-scores.txt:3: score "ten" is not a whole number
    Open exercises/33/bad-scores.txt and fix line 3.
    Error: open exercises/33/no-such-file.txt: The system cannot find the file specified.

Di Ubuntu, baris terakhirnya diakhiri dengan `no such file or directory`.

Hubungan `errors.As` dengan type assertion dari Bab 29a sama seperti hubungan `errors.Is`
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

```bash
go run exercises/33/06-run.go exercises/33/scores.txt
```

Output:

    Keiko     12
    Arif       9
    Sari      15
    Total     36

```bash
go run exercises/33/06-run.go exercises/33/bad-scores.txt
```

Output:

    scores: exercises/33/bad-scores.txt:3: score "ten" is not a whole number
    exit status 1

```bash
go run exercises/33/06-run.go
```

Output:

    usage: scores FILE
    exit status 2

Build programnya, dan kode keluarnya menjadi milik program itu sendiri.

Windows:

```bash
go build -o scores.exe exercises/33/06-run.go
.\scores.exe nothing.txt
```

Output:

    scores: open nothing.txt: The system cannot find the file specified.

Ubuntu:

```bash
go build -o scores exercises/33/06-run.go
./scores nothing.txt
```

Output:

    scores: open nothing.txt: no such file or directory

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
### Soal 1 — Tipe error buatanmu sendiri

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

Buntu atau sudah selesai? Buka [halaman solusi PR](33a-error-types-solutions.html).

Itulah akhir Bab 33. Bab berikutnya adalah [Bab 34 — Testing dengan go test](34-testing.html).
