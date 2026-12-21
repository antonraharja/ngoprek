# 34. Testing dengan go test

Bagaimana kamu tahu sebuah fungsi bekerja? Sampai sekarang, kamu menjalankan programnya dan
melihat apa yang dicetak. Itu berhasil sekali. Tetapi setiap kali kodenya diubah, kamu
harus menjalankannya lagi, mencoba semua kasusnya lagi, dan membaca semua output-nya lagi.
Tidak ada yang tahan melakukan itu lama-lama, jadi kesalahan diam-diam masuk lagi.

Sebuah **test** adalah potongan kode kecil yang memeriksa untukmu. Dia memanggil
fungsimu dengan sebuah input, membandingkan jawabannya dengan jawaban yang kamu harapkan, dan
mengeluh kalau keduanya berbeda. Go sudah membawa test di dalamnya: package `testing`
untuk menulis test, dan perintah `go test` untuk menjalankannya. Bab ini menunjukkan
cara menulis test, cara menjalankannya, dan cara memeriksa banyak kasus dengan satu tabel.
Bab 34a lalu men-test kasus-kasus yang paling penting: error, dan kode yang menulis file.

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

`go test` bekerja pada package di folder saat ini, yang harus berada di dalam sebuah module,
seperti `go run .` di Bab 25. Jadi masuk dulu ke foldernya. Setiap contoh adalah folder
dengan beberapa file dan sebuah `go.mod`, jadi cara termudah untuk mendapatkannya adalah
file zip dari Bab 6. Dari folder `Go`-mu:

```bash
cd exercises/34/examples/01-first-test
go test
```

Output:

    PASS
    ok  	words	0.215s

`PASS` berarti semua test lulus. Baris terakhir menyebut nama package-nya, `words`, dan
berapa lama prosesnya. Waktu itu berbeda di setiap kali jalan, dan di komputermu.

Ketika semuanya lulus, `go test` hanya bicara sedikit. Untuk melihat setiap test,
tambahkan `-v` ("verbose"):

```bash
go test -v
```

Output:

    === RUN   TestCount
    --- PASS: TestCount (0.00s)
    === RUN   TestShout
    --- PASS: TestShout (0.00s)
    PASS
    ok  	words	0.198s

`=== RUN` dicetak ketika sebuah test dimulai, dan `--- PASS` ketika selesai. Go
menemukan test dari namanya: setiap fungsi `Test` di setiap file `_test.go` dalam
folder itu. Kamu tidak pernah memanggilnya sendiri.

## Test yang gagal

Test hanya berguna kalau dia gagal ketika kodenya salah. Buat kodenya salah dengan
sengaja. Di `words.go`, ubah `"!"` menjadi `"?"` di `Shout`, lalu jalankan `go test` lagi.

Output:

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

Kalau sudah selesai di folder ini, kembali ke folder `Go`-mu. Folder ini berada empat tingkat di
bawah:

```bash
cd ../../../..
```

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

Dan `grade_test.go` men-test-nya dengan tabel:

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
adalah function literal, seperti di Bab 31a. Parameternya juga dinamai `t`: di dalamnya, `t`
berarti subtest itu. Setiap baris lulus atau gagal sendiri-sendiri, dan namanya muncul di
output:

```bash
cd exercises/34/examples/02-table-test
go test -v
```

Output:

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
`>` padahal maksudnya `>=` membuat `85` benar tetapi `90` salah. Tabel yang baik men-test
setiap tepi dari kedua sisinya, ditambah nilai paling atas dan paling bawah.

## Menjalankan sebagian test

`-run` memilih test mana yang dijalankan. Dia menerima sebagian nama test, dan
menjalankan test yang namanya mengandung bagian itu. Untuk subtest, tulis nama
test-nya, sebuah `/`, dan sebagian nama barisnya:

```bash
go test -v -run TestLetter/lowest
```

Output:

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

Kembali ke folder `Go`-mu dengan `cd ../../../..` sebelum contoh berikutnya.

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
:::

Buntu atau sudah selesai? Buka [halaman solusi PR](34-testing-solutions.html).

Bab ini berlanjut di [34a. Men-test error dan file](34a-testing-errors-and-files.html).
