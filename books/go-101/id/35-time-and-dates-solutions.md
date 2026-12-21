# 35. Waktu dan tanggal — Solusi PR

Solusinya ada di `exercises/35/homework/solutions/`. Jalankan dari folder `Go`-mu, seperti
biasa.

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

## Soal 2 — Hari di antara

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
		os.Exit(2)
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

```bash
go run exercises/35/homework/solutions/03-days-between.go 2025-08-17 2025-12-25
```

Output:

    From Sunday 2025-08-17 to Thursday 2025-12-25: 130 days

```bash
go run exercises/35/homework/solutions/03-days-between.go 2025-12-25 2025-08-17
```

Output:

    From Sunday 2025-08-17 to Thursday 2025-12-25: 130 days

```bash
go run exercises/35/homework/solutions/03-days-between.go 2025-08-17 25-12-2025
```

Output:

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

## Selesai?

Sekarang kamu bisa membaca jam, menulis dan membaca tanggal, bekerja dengan lama waktu, dan
menghitung hari. Bab ini berlanjut di [35a. Menunggu, mengukur, dan men-test jam](35a-waiting-measuring-testing.html),
yang memakai jam selagi program berjalan.
