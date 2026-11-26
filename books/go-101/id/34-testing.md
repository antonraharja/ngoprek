# 34. Testing dengan go test

Bagaimana kamu tahu sebuah fungsi bekerja? Sampai sekarang, kamu menjalankan programnya dan
melihat apa yang dicetak. Itu berhasil sekali. Tetapi setiap kali kodenya diubah, kamu
harus menjalankannya lagi, mencoba semua kasusnya lagi, dan membaca semua output-nya lagi.
Tidak ada yang tahan melakukan itu lama-lama, jadi kesalahan diam-diam masuk lagi.

Sebuah **test** adalah potongan kode kecil yang memeriksa untukmu. Dia memanggil
fungsimu dengan sebuah input, membandingkan jawabannya dengan jawaban yang kamu harapkan, dan
mengeluh kalau keduanya berbeda. Go sudah membawa test di dalamnya: package `testing`
untuk menulis test, dan perintah `go test` untuk menjalankannya. Bab ini menunjukkan
cara menulis test, cara menjalankannya, dan cara mengetes kasus-kasus yang paling
penting: tepi, error, dan kode yang menulis file.

## Test pertama

Test tinggal di samping kode yang di-test, di folder yang sama dan package yang sama.
Ini `exercises/34/examples/01-first-test/`:

    01-first-test/
        go.mod
        words.go
        words_test.go

`words.go` adalah package biasa dengan dua fungsi, seperti di Bab 25:

```go
package words

import "strings"

// Count returns the number of words in s. Words are separated by spaces,
// tabs or line endings.
func Count(s string) int {
	return len(strings.Fields(s))
}

// Shout returns s in upper case with "!" added.
func Shout(s string) string {
	return strings.ToUpper(s) + "!"
}
```

`words_test.go` berisi test-nya:

```go
package words

import "testing"

func TestCount(t *testing.T) {
	got := Count("the quick brown fox")
	if got != 4 {
		t.Errorf("Count(\"the quick brown fox\") = %d, want 4", got)
	}

	got = Count("  two   words  ")
	if got != 2 {
		t.Errorf("Count(\"  two   words  \") = %d, want 2", got)
	}
}

func TestShout(t *testing.T) {
	got := Shout("hello")
	if got != "HELLO!" {
		t.Errorf("Shout(\"hello\") = %q, want %q", got, "HELLO!")
	}
}
```

Empat aturan membuat file ini menjadi file test:

- **Nama filenya berakhiran `_test.go`.** `go test` membaca file-file ini. `go run` dan
  `go build` melewatinya, jadi test tidak pernah ikut masuk ke programmu.
- **Baris `package`-nya sama** dengan kode yang di-test, `package words`. Karena package-nya
  sama, test juga bisa memanggil nama berhuruf kecil, yang tidak bisa dipanggil package
  lain.
- **Dia meng-import `testing`.**
- **Setiap test adalah fungsi yang namanya diawali `Test`**, diikuti huruf kapital, dan
  menerima satu parameter, `t *testing.T`. Fungsinya tidak mengembalikan apa-apa.

Isinya Go biasa: panggil fungsinya, dan periksa jawabannya dengan `if`. Kalau jawabannya
salah, `t.Errorf` melaporkannya. Dia menerima format, seperti `fmt.Printf`, dan menandai
test-nya sebagai gagal. `\"` di dalam pesan itu adalah tanda kutip di dalam string,
seperti di Bab 12.

Pesannya mengikuti kebiasaan yang dipakai bersama para programmer Go: **pemanggilannya, apa
yang diberikan, dan apa yang diinginkan**, seperti `Shout("hello") = "HELLO?", want "HELLO!"`.
Ketika sebuah test gagal berbulan-bulan kemudian, baris itu saja sudah memberi tahu apa
yang salah, tanpa membuka file test-nya. `%q` memberi tanda kutip di sekitar string,
supaya spasi nyasar atau string kosong mudah terlihat.

## Menjalankan test

`go test` bekerja pada sebuah module, seperti `go run .` di Bab 25, jadi masuk dulu ke
foldernya. Dari `go-work`:

    cd exercises/34/examples/01-first-test
    go test

Output:

    PASS
    ok  	words	0.215s

`PASS` berarti semua test lulus. Baris terakhir menyebut nama package-nya, `words`, dan
berapa lama prosesnya. Waktu itu berbeda di setiap kali jalan, dan di komputermu.

Ketika semuanya lulus, `go test` hanya bicara sedikit. Untuk melihat setiap test,
tambahkan `-v` ("verbose"):

    go test -v

    === RUN   TestCount
    --- PASS: TestCount (0.00s)
    === RUN   TestShout
    --- PASS: TestShout (0.00s)
    PASS
    ok  	words	0.198s

`=== RUN` dicetak ketika sebuah test dimulai, dan `--- PASS` ketika selesai. Go
menemukan test dari namanya: setiap fungsi `Test` di setiap file `_test.go` dalam
folder itu. Kamu tidak pernah memanggilnya sendiri.

Kalau sudah selesai di folder ini, kembali ke `go-work`. Folder ini berada empat tingkat di
bawah:

    cd ../../../..

## Test yang gagal

Test hanya berguna kalau dia gagal ketika kodenya salah. Buat kodenya salah dengan
sengaja. Di `words.go`, ubah `"!"` menjadi `"?"` di `Shout`, lalu jalankan `go test` lagi:

    --- FAIL: TestShout (0.00s)
        words_test.go:22: Shout("hello") = "HELLO?", want "HELLO!"
    FAIL
    exit status 1
    FAIL	words	0.231s

Baca dari atas:

- `--- FAIL: TestShout` menyebut test yang gagal. `TestCount` lulus, dan test
  yang lulus tidak mencetak apa-apa tanpa `-v`.
- `words_test.go:22` adalah file dan baris pemanggilan `t.Errorf`, diikuti pesannya.
- `FAIL` di akhir, dan exit code `1`, berarti setidaknya satu test gagal. Sebuah skrip
  bisa memeriksa exit code itu, seperti yang dijelaskan Bab 32.

Ubah `"?"` kembali menjadi `"!"`, dan test-nya lulus lagi.

::: try-this
Rusak `Count` saja: ubah supaya mengembalikan `len(strings.Split(s, " "))`. Jalankan
`go test`. Pemeriksaan mana di `TestCount` yang gagal, dan kenapa yang satunya lulus?
Kembalikan seperti semula sesudahnya.
:::

## Test berbentuk tabel

`TestCount` memeriksa dua kasus dengan dua blok `if` yang hampir sama. Dengan sepuluh
kasus, itu sepuluh salinan. Programmer Go menulisnya dengan cara lain: mereka menaruh
kasus-kasusnya dalam sebuah **tabel**, yaitu slice dengan satu baris per kasus, lalu
mengulanginya dengan satu `if`. Ini `exercises/34/examples/02-table-test/`. Fungsi di
`grade.go` mengubah skor menjadi huruf:

```go
// Letter turns a score from 0 to 100 into a letter grade.
func Letter(score int) string {
	switch {
	case score >= 90:
		return "A"
	case score >= 80:
		return "B"
	case score >= 70:
		return "C"
	case score >= 60:
		return "D"
	default:
		return "F"
	}
}
```

Dan `grade_test.go` mengetesnya dengan tabel:

```go
func TestLetter(t *testing.T) {
	tests := []struct {
		name  string
		score int
		want  string
	}{
		{"top score", 100, "A"},
		{"lowest A", 90, "A"},
		{"just below A", 89, "B"},
		{"lowest C", 70, "C"},
		{"lowest D", 60, "D"},
		{"just below D", 59, "F"},
		{"zero", 0, "F"},
	}

	for _, tc := range tests {
		t.Run(tc.name, func(t *testing.T) {
			got := Letter(tc.score)
			if got != tc.want {
				t.Errorf("Letter(%d) = %q, want %q", tc.score, got, tc.want)
			}
		})
	}
}
```

Ada dua hal baru di sini.

**Struct tanpa nama.** `[]struct { ... }` adalah slice berisi struct yang tipenya ditulis
tepat di tempat dia dipakai, tanpa baris `type`. Tabel ini satu-satunya tempat yang butuh
tipe itu, jadi tipenya tidak diberi nama. Setiap baris di pasangan kurung kurawal kedua
mengisi field-nya secara berurutan: `{"lowest A", 90, "A"}` mengisi `name`, `score`, dan
`want`. Variabel loop-nya biasanya dinamai `tc`, singkatan dari "test case".

**`t.Run`** menjalankan satu baris sebagai **subtest**, dengan namanya sendiri. Test-nya
adalah function literal, seperti di Bab 31. Parameternya juga dinamai `t`: di dalamnya, `t`
berarti subtest itu. Setiap baris lulus atau gagal sendiri-sendiri, dan namanya muncul di
output:

    cd exercises/34/examples/02-table-test
    go test -v

    === RUN   TestLetter
    === RUN   TestLetter/top_score
    === RUN   TestLetter/lowest_A
    === RUN   TestLetter/just_below_A
    === RUN   TestLetter/lowest_C
    === RUN   TestLetter/lowest_D
    === RUN   TestLetter/just_below_D
    === RUN   TestLetter/zero
    --- PASS: TestLetter (0.00s)
        --- PASS: TestLetter/top_score (0.00s)
        --- PASS: TestLetter/lowest_A (0.00s)
        --- PASS: TestLetter/just_below_A (0.00s)
        --- PASS: TestLetter/lowest_C (0.00s)
        --- PASS: TestLetter/lowest_D (0.00s)
        --- PASS: TestLetter/just_below_D (0.00s)
        --- PASS: TestLetter/zero (0.00s)
    PASS
    ok  	grade	0.204s

Nama lengkap sebuah subtest adalah nama test-nya, sebuah `/`, dan nama barisnya, dengan
spasi diganti `_`.

Menambah kasus sekarang cukup satu baris. Lihat kasus apa saja yang ada di tabel: `90` dan
`89`, `60` dan `59`. Kesalahan bersembunyi di **tepi**, tempat jawabannya berubah. Menulis
`>` padahal maksudnya `>=` membuat `85` benar tetapi `90` salah. Tabel yang baik mengetes
setiap tepi dari kedua sisinya, ditambah nilai paling atas dan paling bawah.

## Menjalankan sebagian test

`-run` memilih test mana yang dijalankan. Dia menerima sebagian nama test, dan
menjalankan test yang namanya mengandung bagian itu. Untuk subtest, tulis nama
test-nya, sebuah `/`, dan sebagian nama barisnya:

    go test -v -run TestLetter/lowest

    === RUN   TestLetter
    === RUN   TestLetter/lowest_A
    === RUN   TestLetter/lowest_C
    === RUN   TestLetter/lowest_D
    --- PASS: TestLetter (0.00s)
        --- PASS: TestLetter/lowest_A (0.00s)
        --- PASS: TestLetter/lowest_C (0.00s)
        --- PASS: TestLetter/lowest_D (0.00s)
    PASS
    ok  	grade	0.187s

Ini berguna ketika satu baris gagal: jalankan baris itu saja selagi kamu memperbaikinya.
Tulis garis bawahnya, seperti di output: `-run TestLetter/just_below_D`.

::: warn
`-run` yang tidak cocok dengan apa pun bukanlah error. Salah ketik namanya, dan `go test`
tidak menjalankan test sama sekali, mencetak `testing: warning: no tests to run`, dan
tetap bilang `ok`. Pakai `-v` bersama `-run`, supaya kamu bisa melihat apa yang benar-benar
dijalankan.
:::

Kembali ke `go-work` dengan `cd ../../../..` sebelum contoh berikutnya.

## Errorf dan Fatalf

`t.Errorf` menandai test sebagai gagal lalu **melanjutkan**. Biasanya memang itu yang
kamu mau: kalau beberapa pemeriksaan salah, kamu melihat semuanya dalam sekali jalan.

Kadang melanjutkan tidak masuk akal. `exercises/34/examples/03-testing-errors/` punya fungsi
yang membaca persentase, seperti `"85"` atau `"85%"`, dan mengembalikan error untuk teks yang
buruk. Di `percent.go`:

```go
// ErrOutOfRange means the number was not from 0 to 100.
var ErrOutOfRange = errors.New("percent must be from 0 to 100")

// Parse turns text such as "85" or "85%" into a number from 0 to 100.
func Parse(text string) (int, error) {
	text = strings.TrimSpace(text)
	text = strings.TrimSuffix(text, "%")

	number, err := strconv.Atoi(text)
	if err != nil {
		return 0, fmt.Errorf("%q is not a number", text)
	}
	if number < 0 || number > 100 {
		return 0, fmt.Errorf("%d: %w", number, ErrOutOfRange)
	}
	return number, nil
}
```

`ErrOutOfRange` adalah error sentinel, dan `%w` membungkusnya, seperti yang ditunjukkan
Bab 33. `strings.TrimSuffix` membuang `%` dari ujung, kalau ada.

Test untuk input yang baik, di `percent_test.go`:

```go
	for _, tc := range tests {
		t.Run(tc.text, func(t *testing.T) {
			got, err := Parse(tc.text)
			if err != nil {
				t.Fatalf("Parse(%q) gave the error %v", tc.text, err)
			}
			if got != tc.want {
				t.Errorf("Parse(%q) = %d, want %d", tc.text, got, tc.want)
			}
		})
	}
```

Kalau `Parse` mengembalikan error, angka di sebelahnya tidak berarti apa-apa, seperti kata
Bab 21. Membandingkannya dengan `want` hanya menambah pesan kedua yang membingungkan.
`t.Fatalf` menandai test sebagai gagal dan **menghentikannya** saat itu juga. Di dalam
subtest, hanya subtest itu yang berhenti: baris-baris lainnya tetap dijalankan.

Pegangannya:

- **`t.Errorf`** kalau pemeriksaan berikutnya masih masuk akal.
- **`t.Fatalf`** kalau tidak: error yang tidak kamu duga, file yang gagal ditulis, slice yang
  terlalu pendek untuk diambil indeksnya.

`t.Error` dan `t.Fatal`, tanpa `f`, bekerja sama dengan pesan biasa, seperti `fmt.Println`
dibandingkan dengan `fmt.Printf`.

## Mengetes error

Test yang baik juga memeriksa kasus-kasus buruk. Fungsi yang seharusnya menolak input
buruk, tetapi diam-diam menerimanya, adalah bug. Ada tiga hal yang bisa diinginkan sebuah
test dari error, dan `percent_test.go` punya satu dari masing-masing.

**Tidak ada error.** Itu `TestParseGood` di atas: `err != nil` adalah kegagalan.

**Ada error, jenis apa saja.** Teks yang bukan angka harus memberi error. Pesan yang mana
tidak penting di sini:

```go
func TestParseNotANumber(t *testing.T) {
	_, err := Parse("abc")
	if err == nil {
		t.Fatal("Parse(\"abc\") gave no error")
	}
}
```

**Error tertentu.** Angka di luar 0 sampai 100 harus memberi `ErrOutOfRange`, bukan yang
lain. `errors.Is` dari Bab 33 memeriksanya, dan dia melihat menembus bungkusnya:

```go
func TestParseOutOfRange(t *testing.T) {
	for _, text := range []string{"-1", "101", "150%"} {
		t.Run(text, func(t *testing.T) {
			_, err := Parse(text)
			if !errors.Is(err, ErrOutOfRange) {
				t.Errorf("Parse(%q) error = %v, want ErrOutOfRange", text, err)
			}
		})
	}
}
```

Tabel di sini hanya slice berisi string, karena setiap baris tidak butuh apa-apa lagi. Untuk
`"150%"`, teks error-nya `150: percent must be from 0 to 100`, tetapi `errors.Is` tetap
menemukan `ErrOutOfRange` di dalamnya. Kamu bisa saja membandingkan teks error-nya, tetapi
test-nya lalu rusak setiap kali ada yang mengubah kata-kata pesannya. Sentinel itulah yang
diperiksa pemanggil, jadi itu juga yang diperiksa test.

Sekarang rusak `Parse`: hapus baris dengan `strings.TrimSuffix`, lalu jalankan `go test` dari
foldernya:

    --- FAIL: TestParseGood (0.00s)
        --- FAIL: TestParseGood/85% (0.00s)
            percent_test.go:25: Parse("85%") gave the error "85%" is not a number
    --- FAIL: TestParseOutOfRange (0.00s)
        --- FAIL: TestParseOutOfRange/150% (0.00s)
            percent_test.go:46: Parse("150%") error = "150%" is not a number, want ErrOutOfRange
    FAIL
    exit status 1
    FAIL	percent	0.226s

Dua baris gagal, masing-masing dengan satu baris yang jelas. `t.Fatalf` menghentikan baris
`85%` sebelum sempat menambahkan `Parse("85%") = 0, want 85`. Baris `150%` menunjukkan kenapa
memeriksa jenis error itu penting: dia tetap mendapat *sebuah* error, hanya saja error yang
salah. Kembalikan baris tadi sebelum lanjut.

## Test yang memakai file

Kode yang membaca dan menulis file butuh file untuk di-test. Menulisnya di foldermu sendiri
bukan ide yang baik: test bisa menimpa sesuatu yang penting bagimu, dan file sisa dari
jalan sebelumnya bisa membuat jalan berikutnya lulus padahal seharusnya tidak.

`t.TempDir()` memberi test sebuah folder baru yang kosong miliknya sendiri, di suatu
tempat di folder sementara komputermu. Go menghapusnya, beserta seluruh isinya, ketika
test selesai. Setiap pemanggilan memberi folder yang berbeda, jadi test tidak
pernah melihat file milik test lain.

`exercises/34/examples/04-temp-dir/notes.go` menyimpan catatan ke file dan memuatnya kembali:

```go
// Save writes the notes to a file, one per line.
func Save(filename string, notes []string) error {
	text := strings.Join(notes, "\n") + "\n"
	return os.WriteFile(filename, []byte(text), 0644)
}

// Load reads the notes back. Empty lines are skipped.
func Load(filename string) ([]string, error) {
	data, err := os.ReadFile(filename)
	if err != nil {
		return nil, err
	}

	notes := []string{}
	for _, line := range strings.Split(string(data), "\n") {
		line = strings.TrimSpace(line)
		if line != "" {
			notes = append(notes, line)
		}
	}
	return notes, nil
}
```

Test-nya di `notes_test.go`:

```go
func TestSaveThenLoad(t *testing.T) {
	filename := filepath.Join(t.TempDir(), "notes.txt")
	want := []string{"buy milk", "call Arif"}

	err := Save(filename, want)
	if err != nil {
		t.Fatalf("Save: %v", err)
	}

	got, err := Load(filename)
	if err != nil {
		t.Fatalf("Load: %v", err)
	}
	if !slices.Equal(got, want) {
		t.Errorf("Load gave %q, want %q", got, want)
	}
}

func TestLoadMissingFile(t *testing.T) {
	filename := filepath.Join(t.TempDir(), "missing.txt")

	_, err := Load(filename)
	if !errors.Is(err, os.ErrNotExist) {
		t.Errorf("Load of a missing file: error = %v, want os.ErrNotExist", err)
	}
}
```

- `filepath.Join` dari Bab 31 menyusun path di dalam folder sementara itu.
- `TestSaveThenLoad` memeriksa kedua fungsi bersama-sama: apa yang ditulis `Save` harus dibaca
  kembali sama persis oleh `Load`. **Perjalanan pulang-pergi** (round trip) ini adalah
  test yang wajar untuk setiap pasangan fungsi yang menulis dan membaca sebuah format.
- Slice tidak bisa dibandingkan dengan `==`. `slices.Equal` dari package `slices` (Bab 24)
  memberi tahu apakah dua slice punya panjang yang sama dan isi yang sama dengan urutan yang
  sama. `%q` pada slice berisi string mencetak masing-masing dalam tanda kutip:
  `["buy milk" "call Arif"]`.
- `TestLoadMissingFile` memakai nama di dalam folder kosong, jadi filenya pasti tidak ada.
  Pemeriksaan `os.ErrNotExist` sama dengan yang di Bab 31.

Jalankan dari foldernya:

    cd exercises/34/examples/04-temp-dir
    go test -v

    === RUN   TestSaveThenLoad
    --- PASS: TestSaveThenLoad (0.00s)
    === RUN   TestLoadMissingFile
    --- PASS: TestLoadMissingFile (0.00s)
    PASS
    ok  	notes	0.241s

Lihat foldernya sesudah itu: tidak ada `notes.txt` yang tertinggal.

## Seberapa banyak yang di-test?

`-cover` menambahkan satu angka lagi ke hasilnya: seberapa banyak kode yang dijalankan oleh
test.

    go test -cover

    PASS
    coverage: 100.0% of statements
    ok  	notes	0.219s	coverage: 100.0% of statements

100% berarti setiap baris `Save` dan `Load` dijalankan setidaknya sekali selama test.
Angka yang lebih rendah menunjuk ke kode yang tidak dicapai test mana pun, sering kali
bagian penanganan error. Tetapi baris yang dijalankan belum tentu baris yang diperiksa:
test tanpa satu `if` pun bisa mencapai 100%. Pakai angka itu untuk menemukan apa yang
terlupa, bukan sebagai nilai rapor.

## Menulis kode yang mudah di-test

Sebagian kode mudah di-test, sebagian tidak. Bandingkan dua versi penghitung kata:

- Yang pertama membaca nama file dari `os.Args`, membuka filenya, menghitung katanya, lalu
  mencetak hitungannya.
- Yang kedua adalah fungsi `Count(s string) int`.

Yang kedua mudah: beri dia string, periksa angkanya. Untuk mengetes yang pertama, kamu harus
menjalankan seluruh program dan membaca output-nya. Jadi kebiasaannya: **taruh pekerjaannya
di fungsi yang menerima nilai dan mengembalikan nilai**, dan buat `main` tetap tipis. `main`
membaca argumen, memanggil fungsi, dan mencetak. Fungsi-fungsinya yang berpikir, dan
test-nya memeriksa fungsi-fungsi itu. Package membantu, seperti di bab ini: pekerjaannya
tinggal di package yang punya test, dan `package main` hanya memakainya.

Mini-proyek Bagian 7 dibangun dengan cara ini. Package `tasks`-nya mengerjakan semua
pekerjaan dan punya test-nya, dan `main.go`-nya hanya mengurus baris perintah. Kalau
sebuah module punya package di beberapa folder, jalankan `go test ./...` dari folder teratasnya
untuk mengetes semuanya, sama seperti `go vet ./...` memeriksa semuanya di Bab 25.

## PR

Setiap soal PR adalah module tersendiri di `exercises/34/homework/`. `cd` ke foldernya lalu
jalankan `go test` di sana, seperti di bab ini. Semua starter bisa dijalankan. Sebagian lulus
karena belum memeriksa apa-apa, dan sebagian gagal sampai kamu memperbaikinya.

::: homework
### Soal 1 — Test Clamp

Folder: `exercises/34/homework/01-clamp-test/`. `clamp.go` sudah selesai: `Clamp(x, lo, hi)`
menjaga `x` tetap di dalam rentang dari `lo` sampai `hi`. Di `clamp_test.go`, tulis
`TestClamp` dengan tiga pemeriksaan memakai `t.Errorf`: satu nilai di dalam rentang, satu di
bawahnya, dan satu di atasnya. Setiap pesan menunjukkan pemanggilannya, apa yang diberikan,
dan apa yang diinginkan. Lalu rusak `Clamp` dengan sengaja, dan lihat test-mu
menangkapnya.

### Soal 2 — Tahun kabisat

Folder: `exercises/34/homework/02-leap-table/`. `leap.go` sudah selesai. Ubah pemeriksaan
tunggal di `leap_test.go` menjadi test berbentuk tabel dengan `t.Run`. Setiap baris
punya nama, tahun, dan jawabannya. Cakup setidaknya 2024 (kabisat), 2023 (bukan), 1900
(bukan, habis dibagi 100) dan 2000 (kabisat, habis dibagi 400). Lalu pakai `-run` untuk
menjalankan baris 1900 saja.

### Soal 3 — Rata-rata

Folder: `exercises/34/homework/03-average/`. Jalankan `go test`: satu baris tabel gagal.
Baca pesannya, temukan bug di `average.go`, dan perbaiki. Lalu tulis `TestOfEmpty`, yang
memanggil `Of` dengan slice kosong dan memakai `errors.Is` untuk memeriksa bahwa error-nya
adalah `ErrEmpty`.

### Tantangan — Penghitung kunjungan

Folder: `exercises/34/homework/04-visit-counter/`. `counter.go` sudah selesai: `Next` membaca
angka dari sebuah file, menambahkan 1, menulisnya kembali, dan mengembalikannya. File yang
tidak ada dihitung 0. Tulis test-nya di `counter_test.go`, dengan setiap file di dalam
`t.TempDir()`: pemanggilan pertama mengembalikan 1 dan berikutnya terus naik, dua file
dihitung terpisah, dan file yang berisi `abc` memberi error. Lalu jalankan `go test -cover`,
dan cari tahu baris mana yang tidak dicapai test mana pun.
:::

Stuck atau sudah selesai? Buka [halaman solusi PR](34-testing-solutions.html).
