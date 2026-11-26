# 35. Waktu dan tanggal

Daftar tugas sebaiknya ingat kapan setiap tugas ditambahkan. Pengingat perlu tahu berapa lama
harus menunggu. Laporan ingin tanggal hari ini di bagian atasnya. Semua itu butuh package
`time`, alat terakhir sebelum mini-proyek Bagian 7.

Bab ini menunjukkan cara mendapatkan waktu sekarang, membuat tanggal sendiri, mengubahnya
menjadi teks dan sebaliknya, bekerja dengan lama waktu, menambah tanggal dan menghitung hari
di antaranya, menunggu dan mengukur, serta mengetes kode yang bergantung pada jam.

## Waktu sekarang

`time.Now()` mengembalikan tanggal dan waktu saat ini, sebagai nilai bertipe `time.Time`. Ini
`exercises/35/01-now.go`, di dalam `main`:

```go
now := time.Now()
fmt.Println(now)

fmt.Println("Year:   ", now.Year())
fmt.Println("Month:  ", now.Month())
fmt.Println("Day:    ", now.Day())
fmt.Println("Weekday:", now.Weekday())
fmt.Printf("Time:    %02d:%02d\n", now.Hour(), now.Minute())
```

Output-nya bergantung pada kapan kamu menjalankannya. Pada suatu Minggu siang di bulan Agustus
2025, di Jakarta, program ini mencetak:

    2025-08-17 14:05:09.4515339 +0700 +07 m=+0.000519801
    Year:    2025
    Month:   August
    Day:     17
    Weekday: Sunday
    Time:    14:05

Baris pertama adalah nilai lengkapnya: tanggal, waktu sampai bagian detik yang sangat kecil,
dan **zona waktu**, di sini 7 jam lebih cepat dari UTC. Nama zona di ujungnya bergantung pada
pengaturan komputermu. Bagian `m=` adalah sesuatu yang disimpan Go untuk mengukur waktu, yang
dibahas nanti di bab ini. Kamu tidak pernah perlu membacanya.

`time.Time` punya method untuk setiap bagiannya: `Year`, `Month`, `Day`, `Hour`, `Minute`,
`Second`, dan `Weekday`. `Year`, `Day`, `Hour`, dan `Minute` memberi `int`. `Month` dan
`Weekday` memberi tipe mereka sendiri, `time.Month` dan `time.Weekday`, yang dicetak sebagai
nama. `%02d` adalah `%5d` dari Bab 14 dengan `0` di depannya: dia mengisi angka sampai dua
digit dengan nol, bukan spasi, jadi 9:05 dicetak sebagai `09:05`.

## Tanggal buatanmu sendiri

Kebanyakan tanggal dalam program bukanlah "sekarang": hari ulang tahun, deadline, tanggal di
dalam file. `time.Date` membuatnya dari bagian-bagiannya. Ini `exercises/35/02-date.go`, di
dalam `main`:

```go
start := time.Date(2025, time.August, 17, 9, 30, 0, 0, time.UTC)
fmt.Println(start)
fmt.Println(start.Year(), start.Month(), start.Day())
fmt.Println(start.Weekday())

// Go moves values that are too big into the next month.
odd := time.Date(2025, time.January, 32, 0, 0, 0, 0, time.UTC)
fmt.Println(odd.Month(), odd.Day())

// time.Local is the time zone of your computer.
meeting := time.Date(2025, time.August, 18, 14, 0, 0, 0, time.Local)
fmt.Println(meeting.Hour(), meeting.Minute())
```

Output:

    2025-08-17 09:30:00 +0000 UTC
    2025 August 17
    Sunday
    February 1
    14 0

`time.Date` menerima delapan nilai, selalu dengan urutan ini: tahun, bulan, hari, jam, menit,
detik, nanodetik (sepersemiliar detik, hampir selalu `0`), dan zona waktu. Bulan berupa
konstanta, `time.January` sampai `time.December`, jadi kamu tidak bisa tertukar antara bulan
dan hari.

Zona waktu disebut **location**:

- **`time.UTC`** adalah waktu acuan dunia, sama di mana pun. Pakai untuk tanggal yang jamnya
  tidak penting, seperti "hari sebuah tugas ditambahkan".
- **`time.Local`** adalah zona waktu yang diatur di komputermu. Pakai untuk waktu yang dibaca
  orang dari jam, seperti rapat pukul 14:00.

Go tidak menolak hari yang terlalu besar. 32 Januari menjadi 1 Februari, seolah kamu terus
menghitung melewati akhir bulan. Itu berguna untuk hitungan tanggal, seperti yang akan kamu
lihat, tetapi itu juga berarti `time.Date` tidak pernah memberi tahu bahwa sebuah tanggal
salah. Untuk memeriksa tanggal yang diketik pengguna, pakai `time.Parse`, di bawah.

## Mengubah waktu menjadi teks

`Format` mengubah waktu menjadi string. Kamu memberi tahu bentuk yang kamu mau dengan sebuah
**layout**: contoh bagaimana satu tanggal tertentu seharusnya terlihat. Tanggal itu selalu
sama: Senin, 2 Januari 2006, pukul 15:04:05. Ini `exercises/35/03-format.go`, di dalam `main`:

```go
t := time.Date(2025, time.August, 17, 14, 5, 9, 0, time.UTC)

fmt.Println(t.Format("2006-01-02"))
fmt.Println(t.Format("02/01/2006"))
fmt.Println(t.Format("15:04"))
fmt.Println(t.Format("3:04 PM"))
fmt.Println(t.Format("2006-01-02 15:04:05"))
fmt.Println(t.Format("Monday, 2 January 2006"))
fmt.Println(t.Format("Mon 2 Jan"))

// A common mistake: letters are not a layout.
fmt.Println(t.Format("YYYY-MM-DD"))
```

Output:

    2025-08-17
    17/08/2025
    14:05
    2:05 PM
    2025-08-17 14:05:09
    Sunday, 17 August 2025
    Sun 17 Aug
    YYYY-MM-DD

`Format` mencari bagian-bagian tanggal acuan di dalam layout-mu, lalu menaruh bagian yang sama
dari waktumu di tempatnya. Semua yang lain, seperti `-`, `/`, `,` dan spasi, disalin apa
adanya. Bagian-bagian yang dikenalnya:

| Di layout | Artinya | Untuk 2025-08-17 14:05:09 |
|-----------|---------|---------------------------|
| `2006` | tahun | `2025` |
| `01` | bulan, dua digit | `08` |
| `Jan` / `January` | nama bulan | `Aug` / `August` |
| `02` | hari, dua digit | `17` |
| `2` | hari | `17` |
| `Mon` / `Monday` | nama hari | `Sun` / `Sunday` |
| `15` | jam, 0 sampai 23 | `14` |
| `3` / `03` | jam, 1 sampai 12 | `2` / `02` |
| `04` | menit | `05` |
| `05` | detik | `09` |
| `PM` | `AM` atau `PM` | `PM` |

Untuk mengingat tanggal acuannya, tulis dengan cara Amerika, bulan dulu: `01/02 03:04:05PM
'06`. Angka-angkanya berurutan 1, 2, 3, 4, 5, 6.

Baris terakhir output menunjukkan kesalahan yang paling umum. `YYYY-MM-DD` adalah cara banyak
bahasa lain menulis layout, tetapi Go tidak mengenal huruf-huruf itu, jadi dia menyalinnya
tanpa diubah. Kalau sebuah tanggal keluar dengan aneh, cocokkan layout-nya dengan tabel di
atas.

::: try-this
Tambahkan satu baris ke `exercises/35/03-format.go` yang mencetak waktunya sebagai
`17 Aug 2025, 2:05 PM`.
:::

## Mengubah teks menjadi waktu

`time.Parse` adalah arah sebaliknya. Dia menerima layout, ditulis dengan cara yang sama, dan
sebuah string, lalu mengembalikan `time.Time` dan error. Ini `exercises/35/04-parse.go`, di
dalam `main`:

```go
day, err := time.Parse("2006-01-02", "2025-08-17")
if err != nil {
	fmt.Println("Error:", err)
	return
}
fmt.Println(day)
fmt.Println(day.Weekday())

clock, err := time.Parse("15:04", "07:45")
if err != nil {
	fmt.Println("Error:", err)
	return
}
fmt.Println(clock.Hour(), clock.Minute())

// Text that does not match the layout gives an error.
_, err = time.Parse("2006-01-02", "17-08-2025")
fmt.Println("Error:", err)

_, err = time.Parse("2006-01-02", "2025-02-30")
fmt.Println("Error:", err)
```

Output:

    2025-08-17 00:00:00 +0000 UTC
    Sunday
    7 45
    Error: parsing time "17-08-2025" as "2006-01-02": cannot parse "17-08-2025" as "2006"
    Error: parsing time "2025-02-30": day out of range

- Bagian yang tidak ada di layout mendapat nilai nolnya: tanpa jam berarti tengah malam.
  Tanpa zona waktu di teksnya, hasilnya dalam UTC.
- Teks dengan bentuk lain ditolak. Go mengharapkan empat digit tahun di awal, dan menemukan
  `17-0`.
- Tidak seperti `time.Date`, `time.Parse` memeriksa tanggalnya. Februari tidak punya tanggal
  30, jadi dia memberi error, bukan pindah ke Maret.

Ini membuat `time.Parse` menjadi cara yang tepat untuk membaca tanggal yang diketik pengguna,
atau yang tersimpan di file. Seperti `strconv.Atoi`, error-nya ditujukan untuk programmer.
Untuk pengguna, bungkus dengan pesan yang menunjukkan bentuk yang kamu harapkan, seperti
`"17-08-2025" is not a date like 2025-08-17`.

## Lama waktu

`time.Time` adalah sebuah saat. *Lama* waktu, seperti "90 menit", adalah `time.Duration`.
Package `time` punya konstanta untuk satuannya: `time.Nanosecond`, `time.Millisecond`,
`time.Second`, `time.Minute`, dan `time.Hour`. Kalikan untuk mendapat lama yang kamu mau. Ini
`exercises/35/05-durations.go`, di dalam `main`:

```go
fmt.Println(90 * time.Minute)
fmt.Println(1500 * time.Millisecond)

d := 2*time.Hour + 15*time.Minute
fmt.Println(d)
fmt.Println(d.Minutes())
fmt.Println(d.Hours())

// A number in a variable must be turned into a Duration first.
minutes := 45
wait := time.Duration(minutes) * time.Minute
fmt.Println(wait)

// ParseDuration reads text such as "1h20m" or "90s".
parsed, err := time.ParseDuration("1h20m")
if err != nil {
	fmt.Println("Error:", err)
	return
}
fmt.Println(parsed, parsed.Minutes())

_, err = time.ParseDuration("20 minutes")
fmt.Println("Error:", err)
```

Output:

    1h30m0s
    1.5s
    2h15m0s
    135
    2.25
    45m0s
    1h20m0s 80
    Error: time: unknown unit " minutes" in duration "20 minutes"

- Durasi dicetak dalam bentuk pendek: `h`, `m` dan `s`, serta `ms` untuk milidetik.
- `Minutes()` dan `Hours()` memberi lamanya sebagai `float64`, jadi `2h15m` adalah `2.25` jam.
- `time.Duration` di dalamnya adalah bilangan bulat, yaitu jumlah nanodetik. `90 *
  time.Minute` berhasil karena `90` adalah konstanta, yang disesuaikan Go dengan tipe angka
  apa pun. `minutes` adalah variabel `int`, dan Go tidak mencampur tipe angka, seperti yang
  ditunjukkan Bab 13. Jadi ubah dulu menjadi durasi: `time.Duration(minutes) * time.Minute`.
- `time.ParseDuration` membaca kembali bentuk pendek itu. Dia mengenal `h`, `m`, `s` dan `ms`,
  tetapi tidak menerima spasi atau kata utuh.

## Hitungan tanggal

Saat dan lama waktu bekerja sama. Ini `exercises/35/06-date-math.go`:

```go
const layout = "2006-01-02 15:04"

func main() {
	start := time.Date(2025, time.August, 17, 9, 30, 0, 0, time.UTC)

	end := start.Add(90 * time.Minute)
	fmt.Println("Ends:      ", end.Format(layout))
	fmt.Println("Length:    ", end.Sub(start))
	fmt.Println("Before:    ", start.Add(-15*time.Minute).Format(layout))

	fmt.Println("Next week: ", start.AddDate(0, 0, 7).Format(layout))
	fmt.Println("Next month:", start.AddDate(0, 1, 0).Format(layout))
	fmt.Println("Yesterday: ", start.AddDate(0, 0, -1).Format(layout))

	newYear := time.Date(2026, time.January, 1, 9, 30, 0, 0, time.UTC)
	days := int(newYear.Sub(start).Hours() / 24)
	fmt.Println("Days to new year:", days)

	fmt.Println(start.Before(end))
	fmt.Println(start.After(end))
	fmt.Println(end.Equal(start.Add(time.Hour + 30*time.Minute)))
}
```

Output:

    Ends:       2025-08-17 11:00
    Length:     1h30m0s
    Before:     2025-08-17 09:15
    Next week:  2025-08-24 09:30
    Next month: 2025-09-17 09:30
    Yesterday:  2025-08-16 09:30
    Days to new year: 137
    true
    false
    true

Method-nya, berpasangan:

- **`Add`** menggeser waktu sejauh sebuah durasi: saat ditambah lama adalah saat. Durasi
  negatif menggesernya mundur.
- **`Sub`** adalah kebalikannya: satu saat dikurangi saat lain adalah lama di antaranya,
  sebuah `time.Duration`.
- **`AddDate(years, months, days)`** menggeser dengan langkah kalender. Dia mempertahankan
  jamnya, dan memakai cara pindah yang sama dengan `time.Date`. Satu bulan sesudah 31 Januari
  adalah "31 Februari", yang menjadi awal Maret, jadi hati-hati dengan bulan di dekat akhir
  bulan.
- **`Before`**, **`After`**, dan **`Equal`** membandingkan dua saat, dan mengembalikan `bool`.

Tidak ada method yang menghitung hari. `Sub` memberi durasinya, `Hours()` mengubahnya menjadi
jam, dan membaginya dengan 24 memberi hari. `int(...)` membuang bagian di belakang koma, jadi
"136 hari dan 23 jam" dihitung sebagai 136.

::: warn
Bandingkan waktu dengan `Equal`, bukan `==`. `time.Time` menyimpan lebih dari sekadar saatnya:
location-nya, dan untuk `time.Now`, catatan `m=` tadi. Pukul 16:30 di Jakarta dan 09:30 UTC
di hari yang sama adalah saat yang sama, dan `Equal` bilang `true`, tetapi `==` bilang
keduanya berbeda. Test di mini-proyek membandingkan tanggal dengan `Equal` karena alasan
ini.
:::

Dua hal lagi penting ketika kamu menghitung hari:

- **Pakai UTC.** Satu hari dalam UTC selalu 24 jam. Di negara yang memajukan jamnya saat musim
  panas, satu hari lokal dalam setahun panjangnya 23 jam dan satu lagi 25 jam, dan membagi
  dengan 24 bisa meleset satu. Indonesia tidak menggeser jamnya, tetapi komputer
  pengguna-penggunamu mungkin berada di tempat lain.
- **Hitung hari kalender, bukan jam.** Pukul 23:00 hari ini dan 01:00 besok hanya berjarak 2
  jam, jadi pembagian memberi 0 hari, padahal yang kedua itu *besok*. Kalau yang kamu maksud
  hari kalender, buat dulu salinan setiap waktu pada tengah malam UTC di tanggalnya sendiri:
  `time.Date(t.Year(), t.Month(), t.Day(), 0, 0, 0, 0, time.UTC)`. Lalu kurangkan.

## Hari dalam seminggu

`Weekday()` memberi `time.Weekday`, yang bisa dibandingkan dengan konstanta `time.Sunday`
sampai `time.Saturday`. Ini `exercises/35/07-weekdays.go`:

```go
func isWeekend(t time.Time) bool {
	day := t.Weekday()
	return day == time.Saturday || day == time.Sunday
}

func main() {
	day := time.Date(2025, time.August, 13, 0, 0, 0, 0, time.UTC)

	for range 7 {
		label := "work day"
		if isWeekend(day) {
			label = "weekend"
		}
		fmt.Printf("%s  %-9s  %s\n", day.Format("2006-01-02"), day.Weekday(), label)
		day = day.AddDate(0, 0, 1)
	}
}
```

Output:

    2025-08-13  Wednesday  work day
    2025-08-14  Thursday   work day
    2025-08-15  Friday     work day
    2025-08-16  Saturday   weekend
    2025-08-17  Sunday     weekend
    2025-08-18  Monday     work day
    2025-08-19  Tuesday    work day

`AddDate(0, 0, 1)` melangkah ke hari berikutnya, dan loop-nya berjalan selama seminggu. `%-9s`
mengisi nama hari sampai sembilan karakter, panjang `Wednesday`, supaya kolom terakhir rata.
`%s` bisa dipakai untuk hari karena dia tahu cara mencetak dirinya sebagai nama.

::: try-this
Ubah `exercises/35/07-weekdays.go` supaya mencetak seluruh bulan Agustus 2025 dan menghitung
hari kerjanya. Mulai dari 1 Agustus, dan ulangi selama `day.Month() == time.August`.
:::

## Menunggu

`time.Sleep` menghentikan program sejenak selama sebuah durasi. Package `flag` dari Bab 32
punya flag untuk durasi, jadi pengguna bisa mengetik `2s` atau `1m30s`. Ini
`exercises/35/08-timer.go`, di dalam `main`:

```go
wait := flag.Duration("wait", 3*time.Second, "how long to wait, such as 90s or 2m")
flag.Parse()

fmt.Printf("Waiting %v...\n", *wait)
time.Sleep(*wait)
fmt.Println("Time is up!")
```

    go run exercises/35/08-timer.go -wait 2s
    Waiting 2s...
    Time is up!

Baris kedua muncul dua detik sesudah yang pertama. `flag.Duration` membaca nilainya dengan
`time.ParseDuration`, jadi `-wait 2 seconds` ditolak dengan bantuan yang sama seperti
`-times abc` di Bab 32.

## Mengukur

Untuk mengetahui berapa lama sebuah pekerjaan, catat waktunya sebelum mulai, lalu tanyakan
berapa lama yang sudah lewat sesudahnya. Ini `exercises/35/09-measure.go`. `isPrime` memeriksa
setiap pembagi yang mungkin, jadi dia sengaja dibuat lambat. `main` menghitung bilangan prima
di bawah dua juta:

```go
start := time.Now()

count := 0
for n := range 2_000_000 {
	if isPrime(n) {
		count++
	}
}

elapsed := time.Since(start)
fmt.Println("Primes below 2,000,000:", count)
fmt.Println("That took", elapsed)
fmt.Println("Rounded: ", elapsed.Round(time.Millisecond))
```

Output di satu komputer:

    Primes below 2,000,000: 148933
    That took 287.4519ms
    Rounded:  287ms

Hitungannya selalu sama. Waktunya berbeda di setiap kali jalan, dan di setiap komputer.

- `time.Since(start)` adalah singkatan dari `time.Now().Sub(start)`: durasi sejak `start`. Di
  sinilah catatan `m=` dipakai. Itu adalah jam yang hanya bisa maju, jadi pengukurannya tetap
  benar meskipun jam komputer diubah di tengah jalan.
- `Round` membulatkan durasi ke satuan utuh terdekat yang kamu berikan, supaya lebih mudah
  dibaca.
- `2_000_000` adalah dua juta. Go membolehkan `_` di antara digit supaya angka panjang mudah
  dibaca. Tanda itu tidak mengubah apa pun.

## Mengetes kode yang memakai jam

Fungsi yang memanggil `time.Now()` sendiri sulit di-test: jawabannya berubah sesuai jam, jadi
test yang lulus di pagi hari gagal di malam hari. Jalan keluarnya adalah kebiasaan dari
Bab 34: **terima waktunya sebagai parameter**. Program memberikan `time.Now()`, dan test
memberikan waktu apa pun yang dia mau.

Ini `exercises/35/10-greeting/`, sebuah module dengan package `greeting`. Di
`greeting/greeting.go`:

```go
// For returns a greeting that suits the time now. It takes the time as a
// parameter, so that a test can pass in any time it likes.
func For(now time.Time) string {
	hour := now.Hour()
	switch {
	case hour < 5:
		return "Good night"
	case hour < 12:
		return "Good morning"
	case hour < 18:
		return "Good afternoon"
	default:
		return "Good evening"
	}
}
```

`main.go` hanya berisi satu baris pekerjaan:

```go
func main() {
	fmt.Println(greeting.For(time.Now()))
}
```

Dan `greeting/greeting_test.go` membuat waktu-waktu tetap dengan `time.Date`, satu per baris,
di kedua sisi setiap tepi:

```go
	tests := []struct {
		hour int
		want string
	}{
		{0, "Good night"},
		{4, "Good night"},
		{5, "Good morning"},
		{11, "Good morning"},
		{12, "Good afternoon"},
		{17, "Good afternoon"},
		{18, "Good evening"},
		{23, "Good evening"},
	}

	for _, tc := range tests {
		now := time.Date(2025, time.August, 17, tc.hour, 30, 0, 0, time.UTC)
		got := For(now)
		if got != tc.want {
			t.Errorf("For(%s) = %q, want %q", now.Format("15:04"), got, tc.want)
		}
	}
```

Baris-barisnya tidak punya nama, jadi test ini tidak memakai `t.Run`. Pesannya
menunjukkan waktunya dengan `Format`, yang lebih mudah dibaca daripada nilai waktu yang
lengkap.

Jalankan program dan test-nya dari folder module itu. Test-nya ada di subfolder, jadi
pakai `./...`, seperti yang disebut Bab 34:

    cd exercises/35/10-greeting
    go run .
    go test ./...

`go run .` mencetak sapaan untuk waktu saat kamu menjalankannya, misalnya `Good afternoon`.
`go test` mencetak satu baris per package:

    ?   	greetingapp	[no test files]
    ok  	greetingapp/greeting	0.177s

`?` berarti package `main` tidak punya test, dan itu tidak apa-apa: dia hanya memberikan
waktunya. Test-nya lulus di jam berapa pun, dan memang itulah intinya. Kembali dengan
`cd ../../..`.

Daftar tugas di mini-proyek bekerja dengan cara yang sama. Package `tasks`-nya tidak pernah
memanggil `time.Now()`. `main.go` yang memanggilnya, lalu memberikan waktunya.

## PR

Starter PR ada di `exercises/35/homework/`. Tiga yang pertama adalah file tunggal yang
dijalankan dari `go-work`, seperti biasa. Tantangannya adalah module dengan test: `cd` ke
foldernya.

::: homework
### Soal 1 — Format tanggal

Buka `exercises/35/homework/01-formats.go`. Cetak waktu `t` dalam lima cara, satu per baris:
`2025-08-17`, `17/08/2025`, `Sunday, 17 August 2025`, `14:05` dan `2:05 PM`. Pakai
`t.Format` dengan layout untuk masing-masing, dan jangan mengetik angkanya sendiri.

### Soal 2 — Hitung mundur

Buka `exercises/35/homework/02-countdown.go`. Tambahkan flag `-from`, sebuah durasi dengan
nilai bawaan 5 detik. Hitung mundur darinya, satu baris per detik, lalu cetak `Go!`. Untuk
`-from 3s`, program mencetak `3s`, `2s`, `1s` dan `Go!`. Kalau `-from` bernilai 0 atau kurang,
cetak error ke standard error dan keluar dengan kode 1.

### Soal 3 — Hari di antara

Buka `exercises/35/homework/03-days-between.go`. Ambil dua tanggal dari baris perintah,
seperti `2025-08-17 2025-12-25`, lalu cetak jumlah hari di antara keduanya, beserta nama
harinya:

    From Sunday 2025-08-17 to Thursday 2025-12-25: 130 days

Jawabannya tidak pernah negatif: tukar tanggalnya kalau yang kedua datang lebih dulu. Dengan
jumlah argumen yang salah, atau tanggal yang tidak bisa di-parse, cetak pesan yang jelas ke
standard error dan keluar dengan kode 1.

### Tantangan — Label deadline

Folder: `exercises/35/homework/04-due-label/`. Tulis `Label(due, now)` di `due.go`, yang
menggambarkan deadline dilihat dari `now`: `due today`, `due tomorrow`, `due in 5 days`,
`overdue by 1 day` atau `overdue by 3 days`. Dia menghitung hari kalender, jadi jam tidak
berpengaruh. Dua baris di `due_test.go` gagal sampai fungsinya bekerja. Lalu tambahkan baris
untuk "due today", "overdue by 1 day", "overdue by 3 days", dan deadline pukul 01:00 ketika
`now` adalah pukul 23:00 malam sebelumnya.
:::

Stuck atau sudah selesai? Buka [halaman solusi PR](35-time-and-dates-solutions.html).
