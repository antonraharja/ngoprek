# 35a. Menunggu, mengukur, dan men-test jam

Bab 35 bekerja dengan tanggal dan lama waktu: membuatnya, menulis dan membacanya, serta
menghitung dengannya. Halaman ini memakai jam selagi program berjalan. Halaman ini menunggu
selama sebuah durasi, mengukur berapa lama sebuah pekerjaan, dan menunjukkan cara men-test
kode yang bergantung pada jam.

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

```bash
go run exercises/35/08-timer.go -wait 2s
```

Output:

    Waiting 2s...
    Time is up!

Baris kedua muncul dua detik sesudah yang pertama. `flag.Duration` membaca nilainya dengan
`time.ParseDuration`, jadi `-wait "2 seconds"` ditolak dengan bantuan yang sama seperti
`-times abc` di Bab 32.

::: try-this
Jalankan `exercises/35/08-timer.go` dengan `-wait 1500ms`, lalu dengan `-wait 1m` dan tekan
Ctrl+C sebelum satu menit lewat. Bagaimana program mencetak 1500 milidetik? Lalu jalankan
dengan `-wait "2 seconds"` dan baca bantuan yang dicetaknya.
:::

## Mengukur

Untuk mengetahui berapa lama sebuah pekerjaan, catat waktunya sebelum mulai, lalu tanyakan
berapa lama yang sudah lewat sesudahnya. Ini `exercises/35/09-measure.go`. `isPrime` mencoba
setiap pembagi sampai akar kuadrat bilangan itu, satu per satu, jadi pekerjaannya cukup lama
untuk diukur. `main` menghitung bilangan prima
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

Satu kali jalan di satu komputer.

Output:

    Primes below 2,000,000: 148933
    That took 287.4519ms
    Rounded:  287ms

Hitungannya selalu sama. Waktunya berbeda di setiap kali jalan, dan di setiap komputer.

- `time.Since(start)` adalah singkatan dari `time.Now().Sub(start)`: durasi sejak `start`. Di
  sinilah catatan `m=` dari Bab 35 dipakai. Itu adalah jam yang hanya bisa maju, jadi pengukurannya tetap
  benar meskipun jam komputer diubah di tengah jalan.
- `Round` membulatkan durasi ke satuan utuh terdekat yang kamu berikan, supaya lebih mudah
  dibaca.
- `2_000_000` adalah dua juta. Go membolehkan `_` di antara digit supaya angka panjang mudah
  dibaca. Tanda itu tidak mengubah apa pun.

::: try-this
Di `exercises/35/09-measure.go`, hitung bilangan prima di bawah satu juta saja, dan jalankan
beberapa kali. Apakah waktunya menjadi setengah? Lalu bulatkan ke `100*time.Millisecond` dan
bandingkan baris `Rounded:` dari beberapa kali jalan.
:::

## Men-test kode yang memakai jam

Fungsi yang memanggil `time.Now()` sendiri sulit di-test: jawabannya berubah sesuai jam, jadi
test yang lulus di pagi hari gagal di malam hari. Jalan keluarnya adalah kebiasaan dari
Bab 34a: **terima waktunya sebagai parameter**. Program memberikan `time.Now()`, dan test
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
pakai `./...`, seperti yang disebut Bab 34a:

```bash
cd exercises/35/10-greeting
go run .
go test ./...
```

`go run .` mencetak sapaan untuk waktu saat kamu menjalankannya, misalnya `Good afternoon`.
`go test` mencetak satu baris per package.

Output:

    ?   	greetingapp	[no test files]
    ok  	greetingapp/greeting	0.177s

`?` berarti package `main` tidak punya test, dan itu tidak apa-apa: dia hanya memberikan
waktunya. Test-nya lulus di jam berapa pun, dan memang itulah intinya. Kembali dengan
`cd ../../..`.

Daftar tugas di mini-proyek bekerja dengan cara yang sama. Package `tasks`-nya tidak pernah
memanggil `time.Now()`. `main.go` yang memanggilnya, lalu memberikan waktunya.

::: try-this
Di `exercises/35/10-greeting/greeting/greeting.go`, ubah `hour < 12` menjadi `hour <= 12`,
lalu jalankan `go test ./...` di folder module-nya. Baris mana yang gagal, dan apa kata
pesannya? Kembalikan baris itu seperti semula sesudahnya.
:::

## PR

Starter PR ada di `exercises/35/homework/`. Dua soalnya adalah file tunggal yang dijalankan
dari folder `Go`-mu, seperti biasa. Tantangannya adalah module dengan test: `cd` ke
foldernya.

::: homework
### Soal 1 — Hitung mundur

Buka `exercises/35/homework/02-countdown.go`. Tambahkan flag `-from`, sebuah durasi dengan
nilai bawaan 5 detik. Hitung mundur darinya, satu baris per detik, lalu cetak `Go!`. Untuk
`-from 3s`, program mencetak `3s`, `2s`, `1s` dan `Go!`. Kalau `-from` bernilai 0 atau kurang,
cetak error ke standard error dan keluar dengan kode 2, seperti untuk nilai flag yang salah
di Bab 32.

### Soal 2 — Pengukur waktu mengetik

Buka `exercises/35/homework/05-typing-timer.go`. Tampilkan kalimat di `sentence` dan minta
pengguna mengetiknya lalu menekan Enter. Ukur berapa lama dia mengetik, lalu cetak tiga
baris: `Time:` dengan waktunya dibulatkan ke sepersepuluh detik, `Speed:` dengan jumlah
karakter per detik dengan satu angka di belakang koma, dan `Perfect!` kalau teks yang
diketik sama dengan kalimatnya, atau `Not quite the same.` kalau tidak. Durasi punya method
`Seconds`, seperti `Minutes` dan `Hours`. Satu kali jalan, ketika mengetiknya butuh sedikit
lebih dari 8 detik:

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

### Tantangan — Label deadline

Folder: `exercises/35/homework/04-due-label/`. Tulis `Label(due, now)` di `due.go`, yang
menggambarkan deadline dilihat dari `now`: `due today`, `due tomorrow`, `due in 5 days`,
`overdue by 1 day` atau `overdue by 3 days`. Dia menghitung hari kalender, jadi jam tidak
berpengaruh. Dua baris di `due_test.go` gagal sampai fungsinya bekerja. Lalu tambahkan baris
untuk "due today", "overdue by 1 day", "overdue by 3 days", dan deadline pukul 01:00 ketika
`now` adalah pukul 23:00 malam sebelumnya. Tabelnya memakai satu `now` untuk setiap baris,
jadi tulis kasus terakhir itu sebagai fungsi test tersendiri.
:::

Buntu atau sudah selesai? Buka [halaman solusi PR](35a-waiting-measuring-testing-solutions.html).

Itulah akhir Bab 35. Berikutnya adalah [Mini-proyek: Alat Daftar Tugas](project-06-todo-cli.html).
