# 33. Error secara mendalam

Kamu sudah menangani error sejak Bab 21a. Sebuah fungsi mengembalikan `error` sebagai nilai
terakhirnya, pemanggilnya memeriksa `if err != nil` di baris berikutnya, dan `errors.New`
atau `fmt.Errorf` membuat error baru. Bab 29a menunjukkan bahwa `error` adalah interface,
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

Bab ini menjawab dua pertanyaan pertama dengan membungkus error, dan mulai menjawab
pertanyaan ketiga dengan error sentinel. Bab 33a menyelesaikan pertanyaan ketiga dengan
tipe error buatanmu sendiri, menjawab pertanyaan keempat, dan diakhiri dengan cara rapi
untuk mengubah error menjadi pesan dan kode keluar, seperti yang dijanjikan Bab 32.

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

`main` menjalankan keduanya pada file yang salah itu.

Output:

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
lengkap di Bab 33a memeriksanya.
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

Di Windows, program ini mencetak berikut.

Output:

    reading settings: open no-such-file.txt: The system cannot find the file specified.
    reading settings: open no-such-file.txt: The system cannot find the file specified.
    readWithW still holds ErrNotExist: true
    readWithV still holds ErrNotExist: false
    Unwrapped once: open no-such-file.txt: The system cannot find the file specified.

Di Ubuntu, `The system cannot find the file specified.` berbunyi
`no such file or directory`. Begitu juga di output lain di bab ini dan di Bab 33a.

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
sistem operasi. Yang terakhir itu bukan `os.ErrNotExist` itu sendiri, tetapi `errors.Is`
mengenalinya sebagai "tidak ada". Jadi `err == os.ErrNotExist`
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
lagi dari Bab 21a tanpa tahu namanya: ketika `ReadString` kehabisan input, error yang dia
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
:::

Buntu atau sudah selesai? Buka [halaman solusi PR](33-errors-in-depth-solutions.html).

Bab ini berlanjut di [33a. Tipe error dan kode keluar](33a-error-types.html).
