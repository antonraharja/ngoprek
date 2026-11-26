# 35. Waktu dan tanggal — Solusi PR

Solusinya ada di `exercises/35/homework/solutions/`. Jalankan tiga yang pertama dari
`go-work`, seperti biasa. Tantangannya adalah module: masuk ke foldernya untuk menjalankan
test-nya.

    cd exercises/35/homework/solutions/04-due-label
    go test -v

## Soal 1 — Format tanggal

**Soal.** Cetak satu waktu dalam lima bentuk, masing-masing dengan layout.

**Cara berpikir.** Tulis setiap baris yang kamu mau, lalu ganti setiap bagiannya dengan bagian
yang sama dari tanggal acuan, Senin, 2 Januari 2006, pukul 15:04:05. `2025` menjadi `2006`,
`08` menjadi `01`, `17` menjadi `02`. Untuk hari tanpa nol di depan, pakai `2`. Untuk
nama-nama, `Monday` dan `January`. Untuk jam 12 jam, `3` dan `PM`. Semua yang lain, yaitu
`-`, `/`, `,` dan spasi, tetap seperti adanya.

**Solusi yang dikerjakan.**

```go
t := time.Date(2025, time.August, 17, 14, 5, 0, 0, time.UTC)

fmt.Println(t.Format("2006-01-02"))
fmt.Println(t.Format("02/01/2006"))
fmt.Println(t.Format("Monday, 2 January 2006"))
fmt.Println(t.Format("15:04"))
fmt.Println(t.Format("3:04 PM"))
```

Output:

    2025-08-17
    17/08/2025
    Sunday, 17 August 2025
    14:05
    2:05 PM

**Kesalahan umum.**

- `t.Format("YYYY-MM-DD")` atau `t.Format("dd/mm/yyyy")`. Go mencetak huruf-hurufnya tanpa
  diubah.
- `t.Format("2025-08-17")`. Layout harus memakai tanggal acuan, bukan tanggalmu sendiri. Go
  tetap menemukan potongan-potongan tanggal acuan di dalamnya: `2` adalah hari, `1` bulan,
  `5` detik. Hasilnya `17170-08-87`.
- `t.Format("01/02/2006")` untuk baris kedua. Itu bulan dulu, `08/17/2025`, urutan Amerika.
  Urutan layout adalah urutan output-nya.
- `03:04 PM` untuk baris terakhir. Hasilnya `02:05 PM`, dengan nol. `3` tidak punya nol.

## Soal 2 — Hitung mundur

**Soal.** Flag durasi, sebuah pemeriksaan, dan hitung mundur satu detik setiap kali.

**Cara berpikir.** `flag.Duration` dari `08-timer.go` memberi flag-nya. Periksa nilainya
langsung sesudah `flag.Parse()`, sebelum pekerjaan apa pun, lalu keluar seperti yang
ditunjukkan Bab 32. Loop-nya menghitung mundur sebuah *durasi*: mulai dari `*from`, kurangi
`time.Second` setiap putaran, dan berhenti ketika tidak ada yang tersisa. Durasi mencetak
dirinya sebagai `3s`, jadi variabel loop-nya sekaligus yang dicetak. Tidur satu detik sesudah
setiap baris.

**Solusi yang dikerjakan.**

```go
func main() {
	from := flag.Duration("from", 5*time.Second, "where to count down from, such as 10s")
	flag.Parse()

	if *from <= 0 {
		fmt.Fprintln(os.Stderr, "countdown: -from must be more than 0")
		os.Exit(1)
	}

	for left := *from; left > 0; left -= time.Second {
		fmt.Println(left)
		time.Sleep(time.Second)
	}
	fmt.Println("Go!")
}
```

Dua kali jalan:

    go run exercises/35/homework/solutions/02-countdown.go -from 3s
    3s
    2s
    1s
    Go!

    go run exercises/35/homework/solutions/02-countdown.go -from 0s
    countdown: -from must be more than 0
    exit status 1

`left -= time.Second` sama dengan `left = left - time.Second`, seperti pada angka. Dengan
`-from 2.5s` program mencetak `2.5s`, `1.5s` dan `500ms`: hitung mundurnya tetap bekerja,
hanya saja tidak pada detik yang bulat.

**Kesalahan umum.**

- `time.Sleep(1)`. `1` saja berarti satu *nanodetik*, jadi hitung mundurnya lewat dalam
  sekejap. Selalu kalikan dengan satuan: `time.Sleep(time.Second)`.
- Menghitung dengan `int`, seperti `for i := 3; i > 0; i--`, lalu `time.Sleep(i * time.Second)`.
  Go berhenti dengan `mismatched types int and time.Duration`. Program itu juga akan tidur 3, 2
  dan 1 detik, enam detik seluruhnya.
- Menulis `left >= 0` di loop. Itu mencetak `0s` tambahan sebelum `Go!`.

## Soal 3 — Hari di antara

**Soal.** Parse dua tanggal dari baris perintah dan cetak jumlah hari di antaranya.

**Cara berpikir.** Pecah menjadi langkah-langkah: periksa jumlah argumen, parse setiap
tanggal, urutkan, kurangkan, cetak. Parsing terjadi dua kali, dengan pesan ramah yang sama,
jadi dia mendapat fungsi kecil sendiri yang membungkus `time.Parse`. Mengurutkan cukup satu
`if` dengan `Before` dan penukaran. `time.Parse` memberi tengah malam UTC, jadi setiap hari
tepat 24 jam, dan `Sub(...).Hours() / 24` adalah bilangan bulat.

**Solusi yang dikerjakan.**

```go
const layout = "2006-01-02"

// parseDate turns text into a date, with an error message for a person.
func parseDate(text string) (time.Time, error) {
	date, err := time.Parse(layout, text)
	if err != nil {
		return time.Time{}, fmt.Errorf("%q is not a date like 2025-08-17", text)
	}
	return date, nil
}

func main() {
	if len(os.Args) != 3 {
		fmt.Fprintln(os.Stderr, "usage: days-between FIRST-DATE SECOND-DATE")
		os.Exit(1)
	}

	first, err := parseDate(os.Args[1])
	if err != nil {
		fmt.Fprintln(os.Stderr, "days-between:", err)
		os.Exit(1)
	}
	second, err := parseDate(os.Args[2])
	if err != nil {
		fmt.Fprintln(os.Stderr, "days-between:", err)
		os.Exit(1)
	}

	if second.Before(first) {
		first, second = second, first
	}

	days := int(second.Sub(first).Hours() / 24)
	fmt.Printf("From %s %s to %s %s: %d days\n",
		first.Weekday(), first.Format(layout),
		second.Weekday(), second.Format(layout), days)
}
```

Beberapa kali jalan:

    go run exercises/35/homework/solutions/03-days-between.go 2025-08-17 2025-12-25
    From Sunday 2025-08-17 to Thursday 2025-12-25: 130 days

    go run exercises/35/homework/solutions/03-days-between.go 2025-12-25 2025-08-17
    From Sunday 2025-08-17 to Thursday 2025-12-25: 130 days

    go run exercises/35/homework/solutions/03-days-between.go 2025-08-17 25-12-2025
    days-between: "25-12-2025" is not a date like 2025-08-17
    exit status 1

`time.Time{}` adalah nilai nol sebuah waktu, dikembalikan di samping error karena harus ada
sesuatu yang dikembalikan. `first, second = second, first` menukar keduanya dalam satu baris:
Go menghitung kedua nilai di kanan sebelum mengubah salah satu variabelnya.

**Kesalahan umum.**

- Mencetak error dari `time.Parse` apa adanya. `parsing time "25-12-2025" as
  "2006-01-02": cannot parse ...` memang benar, tetapi pengguna tidak tahu apa itu layout.
- Membandingkan dengan `second < first`. `<` hanya berlaku untuk angka dan string, dan Go
  berhenti dengan `invalid operation: second < first (operator < not defined on struct)`.
  Pakai `Before`.
- Lupa menukar. Tanggal yang terbalik memberi durasi negatif, dan `-130 days`.

## Tantangan — Label deadline

**Soal.** Gambarkan deadline dengan kata-kata, dengan menghitung hari kalender.

**Cara berpikir.** Jalankan test-nya dulu. Kedua baris gagal, karena starter-nya
mengembalikan `"TODO"`:

    --- FAIL: TestLabel (0.00s)
        --- FAIL: TestLabel/tomorrow (0.00s)
            due_test.go:34: Label(Aug 18 09:00) = "TODO", want "due tomorrow"
        --- FAIL: TestLabel/in_five_days (0.00s)
            due_test.go:34: Label(Aug 22 12:00) = "TODO", want "due in 5 days"

Pekerjaannya ada dua bagian. Pertama, sebuah angka: berapa hari kalender dari `now` sampai
`due`. Peringatan terakhir di bab ini memberi caranya: salin setiap waktu ke tengah malam UTC
di tanggalnya sendiri, kurangkan, lalu bagi jamnya dengan 24. Salinan itu berguna dua kali,
jadi dia mendapat fungsi pembantu kecil, `calendarDay`. Kedua, ubah angkanya menjadi kata:
sebuah `switch` dengan satu case per label. Angkanya negatif untuk deadline yang terlewat, jadi
`-days` memberi hitungan positifnya.

Lalu tambahkan baris-barisnya. Setiap baris baru mengetes sesuatu yang tidak di-test dua baris
pertama: hari yang sama di jam lebih siang dan lebih pagi, terlambat satu hari dan beberapa
hari, tanggal di bulan berikutnya, dan kasus larut malam dalam test tersendiri, karena
dia butuh `now` yang berbeda.

**Solusi yang dikerjakan.** `due.go`:

```go
// calendarDay keeps only the year, month and day of t, at midnight UTC. A day
// in UTC is always exactly 24 hours long.
func calendarDay(t time.Time) time.Time {
	return time.Date(t.Year(), t.Month(), t.Day(), 0, 0, 0, 0, time.UTC)
}

func Label(due time.Time, now time.Time) string {
	days := int(calendarDay(due).Sub(calendarDay(now)).Hours() / 24)

	switch {
	case days == 0:
		return "due today"
	case days == 1:
		return "due tomorrow"
	case days > 1:
		return fmt.Sprintf("due in %d days", days)
	case days == -1:
		return "overdue by 1 day"
	default:
		return fmt.Sprintf("overdue by %d days", -days)
	}
}
```

Baris-baris baru di `due_test.go`, dan test larut malamnya:

```go
		{"today, later", day(17, 23), "due today"},
		{"today, earlier", day(17, 1), "due today"},
		{"yesterday", day(16, 12), "overdue by 1 day"},
		{"three days ago", day(14, 8), "overdue by 3 days"},
		{"next month", time.Date(2025, time.September, 1, 0, 0, 0, 0, time.UTC), "due in 15 days"},
```

```go
func TestLabelLateAtNight(t *testing.T) {
	now := day(17, 23)
	due := day(18, 1)

	got := Label(due, now)
	if got != "due tomorrow" {
		t.Errorf("two hours later, after midnight: got %q, want %q", got, "due tomorrow")
	}
}
```

`go test -v` sekarang menunjukkan `TestLabel` dengan tujuh subtest, dan `TestLabelLateAtNight`,
semuanya lulus. `"due in 15 days"` memeriksa bahwa hitungannya benar melewati akhir bulan:
Agustus punya 31 hari, jadi dari 17 Agustus sampai 1 September adalah 15 hari.

Alat Daftar Tugas di mini-proyek memakai `calendarDay` yang sama untuk menunjukkan umur setiap
tugas.

**Kesalahan umum.**

- Mengurangkan waktunya apa adanya, tanpa `calendarDay`. Test larut malam gagal dengan
  `due today`, karena dua jam dibagi 24 hasilnya 0. Baris lain yang jamnya tidak sejajar juga
  meleset satu hari: `"tomorrow"`, pukul 09:00 dibanding 10:00, memberi `due today`.
- Menulis case-case `switch` dengan urutan lain, dengan `days > 0` sebelum `days == 1`. Case
  pertama yang bernilai benar yang menang, jadi besok akan dicetak `due in 1 days`.
- Menulis `overdue by %d days` dengan `days`. Hasilnya `overdue by -3 days`.

## Selesai?

Sekarang kamu bisa membaca jam, menulis dan membaca tanggal, menghitung hari, menunggu,
mengukur, dan mengetes kode yang bergantung pada waktu. Itu semua yang dibutuhkan mini-proyek
Bagian 7: lanjut ke [Alat Daftar Tugas](project-06-todo-cli.html), alat baris perintah dengan
subcommand, sebuah file, tanggal, dan test.
