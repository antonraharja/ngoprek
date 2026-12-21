# 35a. Menunggu, mengukur, dan men-test jam — Solusi PR

Solusinya ada di `exercises/35/homework/solutions/`. Jalankan dua soalnya dari folder `Go`-mu,
seperti biasa. Tantangannya adalah module: masuk ke foldernya untuk menjalankan test-nya.

```bash
cd exercises/35/homework/solutions/04-due-label
go test -v
```

## Soal 1 — Hitung mundur

**Soal.** Flag durasi, sebuah pemeriksaan, dan hitung mundur satu detik setiap kali.

**Cara berpikir.** `flag.Duration` dari `08-timer.go` memberi flag-nya. Periksa nilainya
langsung sesudah `flag.Parse()`, sebelum pekerjaan apa pun, lalu keluar dengan kode 2,
seperti yang dilakukan Bab 32 untuk nilai flag yang salah. Loop-nya menghitung mundur sebuah *durasi*: mulai dari `*from`, kurangi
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
		os.Exit(2)
	}

	for left := *from; left > 0; left -= time.Second {
		fmt.Println(left)
		time.Sleep(time.Second)
	}
	fmt.Println("Go!")
}
```

Dua kali jalan:

```bash
go run exercises/35/homework/solutions/02-countdown.go -from 3s
```

Output:

    3s
    2s
    1s
    Go!

```bash
go run exercises/35/homework/solutions/02-countdown.go -from 0s
```

Output:

    countdown: -from must be more than 0
    exit status 2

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

## Soal 2 — Pengukur waktu mengetik

**Soal.** Ukur berapa lama pengguna mengetik sebuah kalimat, dan hitung kecepatannya.

**Cara berpikir.** Ini stopwatch dari `09-measure.go` di sekitar satu `ReadString` dari Bab
15. Panggil `time.Now()` tepat sesudah mencetak kalimatnya, dan `time.Since` tepat sesudah
`ReadString` selesai, supaya hanya waktu mengetik yang diukur. Sepersepuluh detik adalah 100
milidetik, jadi bulatkan dengan `Round(100*time.Millisecond)`. Untuk kecepatannya,
`elapsed.Seconds()` memberi waktunya sebagai `float64`, tetapi `len(sentence)` adalah `int`:
ubah menjadi `float64` sebelum membagi, seperti di Bab 13. `ReadString` menyimpan Enter di
ujung teksnya, jadi buang dulu sebelum membandingkan. Kalau input berakhir tanpa ada yang
diketik, pemeriksaan error dari Bab 21a menghentikan program sebelum membagi.

**Solusi yang dikerjakan.**

```go
const sentence = "The quick brown fox jumps over the lazy dog"

func main() {
	reader := bufio.NewReader(os.Stdin)

	fmt.Println("Type this sentence and press Enter:")
	fmt.Println(sentence)

	start := time.Now()
	text, err := reader.ReadString('\n')
	elapsed := time.Since(start)

	typed := strings.TrimSpace(text)
	if err != nil && typed == "" {
		fmt.Println("Nothing was typed.")
		return
	}
	speed := float64(len(sentence)) / elapsed.Seconds()

	fmt.Println("Time:", elapsed.Round(100*time.Millisecond))
	fmt.Printf("Speed: %.1f characters per second\n", speed)
	if typed == sentence {
		fmt.Println("Perfect!")
	} else {
		fmt.Println("Not quite the same.")
	}
}
```

```bash
go run exercises/35/homework/solutions/05-typing-timer.go
```

Input:

```text
The quick brown fox jumps over the lazy dog
```

Output:

    Type this sentence and press Enter:
    The quick brown fox jumps over the lazy dog
    The quick brown fox jumps over the lazy dog
    Time: 8.3s
    Speed: 5.2 characters per second
    Perfect!

Waktunya berbeda setiap kali jalan. Kalimatnya punya 43 karakter, dan 43 dibagi 8,3 detik
kira-kira 5,2. Waktu yang dibulatkan menjadi tepat 9 detik dicetak sebagai `9s`, bukan
`9.0s`: durasi hanya mencetak bagian yang dia punya.

**Kesalahan umum.**

- `len(sentence) / elapsed.Seconds()`. Go berhenti dengan `invalid operation: len(sentence) /
  elapsed.Seconds() (mismatched types int and float64)`. Tulis `float64(len(sentence))`.
- Membandingkan `text == sentence` tanpa `strings.TrimSpace`. `text` berakhir dengan Enter,
  jadi jawabannya selalu `Not quite the same.`
- Memanggil `time.Now()` sebelum mencetak kalimatnya. Mencetak begitu cepat sehingga di sini
  hampir tidak berpengaruh, tetapi pada umumnya mulai jamnya tepat sebelum hal yang ingin
  kamu ukur.

## Tantangan — Label deadline

**Soal.** Gambarkan deadline dengan kata-kata, dengan menghitung hari kalender.

**Cara berpikir.** Jalankan test-nya dulu. Kedua baris gagal, karena starter-nya
mengembalikan `"TODO"`.

Output:

    --- FAIL: TestLabel (0.00s)
        --- FAIL: TestLabel/tomorrow (0.00s)
            due_test.go:36: Label(Aug 18 09:00) = "TODO", want "due tomorrow"
        --- FAIL: TestLabel/in_five_days (0.00s)
            due_test.go:36: Label(Aug 22 12:00) = "TODO", want "due in 5 days"

Pekerjaannya ada dua bagian. Pertama, sebuah angka: berapa hari kalender dari `now` sampai
`due`. Bagian akhir "Hitungan tanggal" di Bab 35 memberi caranya: salin setiap waktu ke tengah
malam UTC di tanggalnya sendiri, kurangkan, lalu bagi jamnya dengan 24. Salinan itu berguna dua kali,
jadi dia mendapat fungsi pembantu kecil, `calendarDay`. Kedua, ubah angkanya menjadi kata:
sebuah `switch` dengan satu case per label. Angkanya negatif untuk deadline yang terlewat, jadi
`-days` memberi hitungan positifnya.

Lalu tambahkan baris-barisnya. Setiap baris baru men-test sesuatu yang tidak di-test dua baris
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

Sekarang kamu bisa menunggu, mengukur, dan men-test kode yang bergantung pada waktu. Bersama
Bab 35, itu semua yang dibutuhkan mini-proyek Bagian 7: lanjut ke
[Alat Daftar Tugas](project-06-todo-cli.html), alat baris perintah dengan subcommand, sebuah
file, tanggal, dan test.
