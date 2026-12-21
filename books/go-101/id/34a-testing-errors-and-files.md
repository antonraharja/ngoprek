# 34a. Men-test error dan file

Bab 34 menulis test yang memeriksa sebuah nilai, dan tabel yang memeriksa banyak nilai
sekaligus. Halaman ini men-test kasus yang lebih sulit: test yang tidak bisa lanjut setelah
sebuah kegagalan, fungsi yang harus menolak input yang salah, dan kode yang menulis file.
Halaman ini diakhiri dengan cara melihat baris mana yang tidak pernah dijalankan test-mu.

Jalankan contoh-contohnya dari folder `Go`-mu, seperti di Bab 34.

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
Bab 21a. Membandingkannya dengan `want` hanya menambah pesan kedua yang membingungkan.
`t.Fatalf` menandai test sebagai gagal dan **menghentikannya** saat itu juga. Di dalam
subtest, hanya subtest itu yang berhenti: baris-baris lainnya tetap dijalankan.

Pegangannya:

- **`t.Errorf`** kalau pemeriksaan berikutnya masih masuk akal.
- **`t.Fatalf`** kalau tidak: error yang tidak kamu duga, file yang gagal ditulis, slice yang
  terlalu pendek untuk diambil indeksnya.

`t.Error` dan `t.Fatal`, tanpa `f`, bekerja sama dengan pesan biasa, seperti `fmt.Println`
dibandingkan dengan `fmt.Printf`.

## Men-test error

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

Sekarang rusak `Parse`: hapus baris dengan `strings.TrimSuffix`. Lalu masuk ke foldernya dari
folder `Go`-mu, dan jalankan test-nya:

```bash
cd exercises/34/examples/03-testing-errors
go test
```

Output:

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

::: try-this
Ubah `TestParseNotANumber` menjadi tabel seperti `TestParseOutOfRange`, dengan baris `"abc"`,
`""`, `"%"`, `"12.5"`, dan `"50%%"`. Sebelum menjalankan `go test -v`, tentukan untuk setiap
baris apakah `Parse` menolaknya. Baris yang kosong tidak punya nama untuk ditampilkan, jadi
`go test` menyebutnya `#00`.
:::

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

- `filepath.Join` dari Bab 31a menyusun path di dalam folder sementara itu.
- `TestSaveThenLoad` memeriksa kedua fungsi bersama-sama: apa yang ditulis `Save` harus dibaca
  kembali sama persis oleh `Load`. **Perjalanan pulang-pergi** (round trip) ini adalah
  test yang wajar untuk setiap pasangan fungsi yang menulis dan membaca sebuah format.
- Slice tidak bisa dibandingkan dengan `==`. `slices.Equal` dari package `slices` (Bab 24)
  memberi tahu apakah dua slice punya panjang yang sama dan isi yang sama dengan urutan yang
  sama. `%q` pada slice berisi string mencetak masing-masing dalam tanda kutip:
  `["buy milk" "call Arif"]`.
- `TestLoadMissingFile` memakai nama di dalam folder kosong, jadi filenya pasti tidak ada.
  Pemeriksaan `os.ErrNotExist` sama dengan yang di Bab 31.

Kembali dulu ke folder `Go`-mu. `03-testing-errors` berada empat tingkat di bawah:

```bash
cd ../../../..
```

Lalu jalankan dari folder contoh ini:

```bash
cd exercises/34/examples/04-temp-dir
go test -v
```

Output:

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

```bash
go test -cover
```

Output:

    PASS
    coverage: 100.0% of statements
    ok  	notes	0.219s

100% berarti setiap baris `Save` dan `Load` dijalankan setidaknya sekali selama test.
Angka yang lebih rendah menunjuk ke kode yang tidak dicapai test mana pun, sering kali
bagian penanganan error. Tetapi baris yang dijalankan belum tentu baris yang diperiksa:
test tanpa satu `if` pun bisa mencapai 100%. Pakai angka itu untuk menemukan apa yang
terlupa, bukan sebagai nilai rapor.

Untuk melihat baris *mana* yang tidak dicapai test, simpan cakupannya ke sebuah file lalu
buka sebagai halaman di browser. Tanda kutip di sekitar setiap flag diperlukan di
PowerShell, yang kalau tidak akan memecah argumennya di titik, dan tidak berpengaruh buruk
di Ubuntu:

```bash
go test "-coverprofile=cover.out"
go tool cover -html="cover.out"
```

Halaman itu menunjukkan kodemu dengan baris yang dijalankan test berwarna hijau dan yang
lain berwarna merah.

## Menulis kode yang mudah di-test

Sebagian kode mudah di-test, sebagian tidak. Bandingkan dua versi penghitung kata:

- Yang pertama membaca nama file dari `os.Args`, membuka filenya, menghitung katanya, lalu
  mencetak hitungannya.
- Yang kedua adalah fungsi `Count(s string) int`.

Yang kedua mudah: beri dia string, periksa angkanya. Untuk men-test yang pertama, kamu harus
menjalankan seluruh program dan membaca output-nya. Jadi kebiasaannya: **taruh pekerjaannya
di fungsi yang menerima nilai dan mengembalikan nilai**, dan buat `main` tetap tipis. `main`
membaca argumen, memanggil fungsi, dan mencetak. Fungsi-fungsinya yang berpikir, dan
test-nya memeriksa fungsi-fungsi itu. Package membantu, seperti di bab ini: pekerjaannya
tinggal di package yang punya test, dan `package main` hanya memakainya.

Mini-proyek Bagian 7 dibangun dengan cara ini. Package `tasks`-nya mengerjakan semua
pekerjaan dan punya test-nya, dan `main.go`-nya hanya mengurus baris perintah. Kalau
sebuah module punya package di beberapa folder, jalankan `go test ./...` dari folder teratasnya
untuk men-test semuanya, sama seperti `go vet ./...` memeriksa semuanya di Bab 25.

## PR

Setiap soal PR adalah module tersendiri di `exercises/34/homework/`. `cd` ke foldernya lalu
jalankan `go test` di sana, seperti di bab ini. Semua starter bisa dijalankan. Sebagian lulus
karena belum memeriksa apa-apa, dan sebagian gagal sampai kamu memperbaikinya.

::: homework
### Soal 1 — Rata-rata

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
dan cari tahu baris mana yang tidak dicapai test mana pun, dengan halaman cakupan dari
"Seberapa banyak yang di-test?".
:::

Buntu atau sudah selesai? Buka [halaman solusi PR](34a-testing-errors-and-files-solutions.html).

Itulah akhir Bab 34. Bab berikutnya adalah [Bab 35 — Waktu dan tanggal](35-time-and-dates.html).
