# 31. File dan defer

Bagian 6 berakhir dengan dua monster yang bertarung di terminal. Semua yang diketahui
program-program itu hilang begitu mereka berhenti. Bagian 7 membahas alat-alat kecil yang
benar-benar dipakai orang setiap hari: program yang membaca file, mengubah atau menghitung
isinya, menulis hasilnya ke file lain, dan menerima perintah dari baris perintah. Di akhir
bagian ini kamu akan sudah membuat alat daftar tugas yang dijalankan sebagai
`.\todo.exe add "buy milk"`, lengkap dengan test yang memeriksa bahwa alat itu bekerja.

Bab ini membahas file: membacanya, menulisnya, menambah isinya, dan menemukannya di dalam
folder. Bab ini dimulai dengan `defer`, fitur kecil Go yang membuat bekerja dengan file
menjadi aman.

## defer

`defer` menunda sebuah pemanggilan sampai fungsi tempatnya berada selesai, bagaimanapun
cara fungsi itu selesai. Ini `exercises/31/01-defer.go`:

```go
func check(n int) {
	fmt.Println("Start")
	defer fmt.Println("End")

	if n < 0 {
		fmt.Println("Negative, so return early")
		return
	}
	fmt.Println("Not negative")
}

func main() {
	check(5)
	check(-5)
}
```

Output:

    Start
    Not negative
    End
    Start
    Negative, so return early
    End

`End` tercetak paling akhir pada kedua kali, bahkan setelah `return` yang lebih awal. Baris
`defer` dijalankan ketika Go mencapainya, tetapi pemanggilan yang dipegangnya menunggu
sampai fungsinya selesai.

Sebuah fungsi bisa menunda beberapa pemanggilan. Pemanggilan itu berjalan dengan urutan
terbalik dari urutan penundaannya, yang terakhir lebih dulu, seperti tumpukan piring yang
piring teratasnya kamu ambil lebih dulu:

```go
func stack() {
	defer fmt.Println("Deferred first")
	defer fmt.Println("Deferred second")
	defer fmt.Println("Deferred third")
	fmt.Println("The body is done")
}
```

    The body is done
    Deferred third
    Deferred second
    Deferred first

Ada satu detail yang bisa mengejutkan. *Argumen* dari pemanggilan yang ditunda dihitung di
baris `defer`, bukan di akhir:

```go
func valueNow() {
	x := 1
	defer fmt.Println("Deferred x:", x)
	x = 2
	fmt.Println("x at the end:", x)
}
```

    x at the end: 2
    Deferred x: 1

Mengapa ini penting untuk file? File yang dibuka harus **ditutup** ketika kamu selesai
memakainya, supaya sistem operasi bisa melepaskannya. Fungsi yang membuka file sering
punya beberapa jalan keluar: error di sini, `return` lebih awal di sana. Menulis
pemanggilan penutup sebelum setiap `return` gampang salah. Dengan `defer f.Close()` tepat
setelah file dibuka, setiap jalan keluar menutupnya.

## Membaca seluruh file

`os.ReadFile` membaca seluruh file dalam satu pemanggilan. Ini
`exercises/31/02-read-file.go`, di dalam `main`:

```go
data, err := os.ReadFile("exercises/31/poem.txt")
if err != nil {
	fmt.Println("Error:", err)
	return
}

fmt.Println("Bytes read:", len(data))
fmt.Print(string(data))
```

Output:

    Bytes read: 199
    The kettle sings before the sun,
    the cat is waiting by the door.
    A program starts when it is run,
    and stops when there is nothing more.

    Save your work before you go:
    a file remembers what you know.

`os.ReadFile` mengembalikan dua nilai, seperti `strconv.Atoi`: isinya dan sebuah error.
Isinya bertipe `[]byte`, sebuah slice berisi **byte**. Bab 12 menunjukkan bahwa string
terdiri dari byte. File juga terdiri dari byte, dan isinya tidak harus teks: foto juga
sebuah file. Karena itu Go memberikan byte mentahnya, dan `string(data)` mengubahnya
menjadi string yang bisa kamu cetak dan cari. Puisi itu berukuran 199 byte, termasuk akhir
barisnya.

Ubah namanya menjadi `poem.tx` dan jalankan lagi. Di Windows kamu mendapat:

    Error: open exercises/31/poem.tx: The system cannot find the file specified.

Error itu mengatakan apa yang dicoba Go (`open`), file mana, dan apa yang salah. Di Linux
atau macOS, bagian terakhirnya berbunyi `no such file or directory`. Bagaimanapun juga,
program tidak crash: dia memeriksa `err` dan berhenti dengan sopan.

`os.ReadFile` adalah cara paling sederhana untuk membaca file, dan cara yang tepat untuk
file kecil. Fungsi ini menyimpan seluruh file di memori sekaligus, jadi untuk file
berukuran beberapa gigabyte, bacalah baris demi baris, seperti yang ditunjukkan di bawah.

## Menulis seluruh file

`os.WriteFile` adalah arah sebaliknya. Fungsi ini membuat file kalau belum ada, dan
**mengganti** seluruh isinya kalau sudah ada. Ini `exercises/31/03-write-file.go`, di
dalam `main`:

```go
text := "Hello from Go!\nThis file was written by a program.\n"

err := os.WriteFile("greeting.txt", []byte(text), 0644)
if err != nil {
	fmt.Println("Error:", err)
	return
}
fmt.Println("Wrote greeting.txt")
```

Lalu program membaca file itu kembali dan mencetaknya:

    Wrote greeting.txt
    Hello from Go!
    This file was written by a program.

Tiga hal yang perlu diperhatikan:

- `[]byte(text)` mengubah string menjadi byte, karena itulah yang diterima
  `os.WriteFile`. Ini kebalikan dari `string(data)`.
- `0644` adalah **izin** (permission) file: siapa yang boleh membaca dan menulisnya. Izin
  ini penting di Linux dan macOS, tempat `0644` berarti "aku bisa membaca dan menulisnya,
  orang lain hanya bisa membacanya". Di Windows izin ini hampir tidak berpengaruh. Tulis
  `0644` untuk file biasa, lalu lanjutkan.
- Fungsi ini hanya mengembalikan `error`, karena tidak ada hal lain yang perlu
  dikembalikan.

Lihat folder `go-work`-mu: `greeting.txt` ada di sana. Buka di VS Code, dan kamu akan
melihat bahwa itu file teks biasa.

::: try-this
Ubah teks di `exercises/31/03-write-file.go` lalu jalankan lagi. Buka `greeting.txt`: teks
lama sudah hilang, diganti yang baru.
:::

## Membaca baris demi baris

Sebagian besar file teks adalah daftar baris, dan sebagian besar program ingin membacanya
satu per satu. Itu butuh tiga langkah: buka file, bungkus dengan **scanner** yang
memecahnya menjadi baris, lalu lakukan loop. Ini `exercises/31/04-line-numbers.go`:

```go
func printNumbered(name string) error {
	f, err := os.Open(name)
	if err != nil {
		return err
	}
	defer f.Close()

	scanner := bufio.NewScanner(f)
	number := 0
	for scanner.Scan() {
		number++
		fmt.Printf("%2d  %s\n", number, scanner.Text())
	}
	return scanner.Err()
}

func main() {
	err := printNumbered("exercises/31/poem.txt")
	if err != nil {
		fmt.Println("Error:", err)
	}
}
```

Output:

     1  The kettle sings before the sun,
     2  the cat is waiting by the door.
     3  A program starts when it is run,
     4  and stops when there is nothing more.
     5
     6  Save your work before you go:
     7  a file remembers what you know.

Langkah demi langkah:

- **`os.Open(name)`** membuka file untuk dibaca. Fungsi ini mengembalikan file yang
  terbuka, `f`, dan sebuah error. Saat membuka itulah file yang tidak ada ketahuan.
- **`defer f.Close()`** datang tepat setelah pemeriksaan error. Bukan sebelumnya: kalau
  membuka gagal, tidak ada file yang perlu ditutup.
- **`bufio.NewScanner(f)`** membuat scanner, dari package `bufio` yang sama dengan reader
  di Bab 15.
- **`scanner.Scan()`** membaca baris berikutnya dan mengembalikan `true`, atau
  mengembalikan `false` kalau sudah tidak ada lagi. Itu membuatnya cocok sekali sebagai
  kondisi `for`.
- **`scanner.Text()`** memberikan baris yang baru saja dibaca, tanpa akhir barisnya. Akhir
  baris Windows (`\r\n`) dan Linux (`\n`) sama-sama dibuang.
- **`scanner.Err()`** diperiksa setelah loop. `Scan` mengembalikan `false` baik di
  akhir file maupun ketika ada yang salah, dan `Err` membedakan keduanya: nilainya `nil`
  pada akhir yang normal.

Satu contoh "ada yang salah": scanner menolak satu baris yang lebih panjang dari 64 KB, dan
`scanner.Err()` lalu melaporkan `bufio.Scanner: token too long`. File teks biasa tidak
pernah mendekati batas itu, tetapi kalau pemeriksaan `Err` dilewati, program akan diam-diam
berhenti di tengah jalan dan melaporkan sukses.

Scanner membaca sedikit demi sedikit, jadi cara ini berjalan untuk file sebesar apa pun.

::: try-this
Ubah `exercises/31/04-line-numbers.go` supaya baris kosong dilewati dan tidak diberi nomor.
:::

## Menulis sepotong demi sepotong

Untuk menulis file dalam banyak potongan kecil, misalnya satu baris per putaran
loop, pakai `os.Create` dan `bufio.Writer`. Ini `exercises/31/05-write-table.go`:

```go
func writeTable(name string, n int) error {
	f, err := os.Create(name)
	if err != nil {
		return err
	}
	defer f.Close()

	w := bufio.NewWriter(f)
	for i := 1; i <= 10; i++ {
		fmt.Fprintf(w, "%2d x %d = %3d\n", i, n, i*n)
	}

	err = w.Flush()
	if err != nil {
		return err
	}
	return f.Close()
}
```

`main` memanggil `writeTable("table.txt", 7)`, dan `table.txt` lalu berisi:

     1 x 7 =   7
     2 x 7 =  14
     3 x 7 =  21
    ...
    10 x 7 =  70

- **`os.Create(name)`** membuka file untuk ditulis. Seperti `os.WriteFile`, fungsi ini
  membuat file, atau mengosongkannya kalau sudah ada.
- **`bufio.NewWriter(f)`** mengumpulkan apa yang kamu tulis di memori dan mengirimkannya
  ke file dalam potongan besar, jauh lebih cepat daripada banyak penulisan kecil.
- **`fmt.Fprintf(w, ...)`** adalah `fmt.Printf` dengan satu argumen tambahan di depan:
  tempat menulis. `fmt.Fprintln` dan `fmt.Fprint` bekerja dengan cara yang sama. Huruf `F`
  berarti "file".
- **`w.Flush()`** mengirim apa pun yang masih menunggu di memori ke file.

::: warn
Lupakan `w.Flush()`, dan program berjalan tanpa error, tetapi filenya kosong, atau bagian
akhirnya hilang. Writer masih memegang teksnya ketika program berakhir. Selalu lakukan
flush, dan periksa error-nya.
:::

Tinggal dua pertanyaan tentang error. Pertama, error dari `fmt.Fprintf` tidak diperiksa di
dalam loop. `bufio.Writer` mengingat error pertama yang ditemuinya dan menolak menulis
setelah itu, lalu `Flush` mengembalikan error tersebut. Jadi memeriksa `Flush` sudah
mencakup seluruh loop.

Kedua, file ditutup dua kali: `return f.Close()` di akhir, dan `f.Close()` yang ditunda.
Saat menulis, menutup file bisa gagal, misalnya pada disk yang penuh, dan error itu berarti
datanya mungkin tidak tersimpan. Jadi di jalur sukses kamu menutup file sendiri dan
mengembalikan error-nya. `Close` yang ditunda adalah jaring pengaman untuk `return` yang
lebih awal. Ketika dia berjalan setelah file sudah ditutup, dia mengembalikan error yang
tidak dilihat siapa pun, dan itu tidak masalah: hasil yang sebenarnya sudah dikembalikan.

Untuk membaca, `defer f.Close()` biasa sudah cukup. Tidak ada yang kamu baca yang bisa
hilang saat menutup.

## Menambah ke akhir file

`os.Create` dan `os.WriteFile` sama-sama membuang isi file sebelumnya. Untuk menambahkan
baris ke akhir file, untuk log atau buku harian, pakai `os.OpenFile`. Ini
`exercises/31/06-append-log.go`:

```go
func appendLine(name string, line string) error {
	f, err := os.OpenFile(name, os.O_APPEND|os.O_CREATE|os.O_WRONLY, 0644)
	if err != nil {
		return err
	}
	defer f.Close()

	_, err = fmt.Fprintln(f, line)
	if err != nil {
		return err
	}
	return f.Close()
}
```

`os.OpenFile` menerima nama, sekumpulan **flag** yang mengatakan bagaimana file dibuka, dan
izinnya. Flag-flag itu digabung dengan `|`:

| Flag | Arti |
|------|------|
| `os.O_APPEND` | Tulis di akhir, setelah isi yang sudah ada. |
| `os.O_CREATE` | Buat file kalau belum ada. |
| `os.O_WRONLY` | Buka hanya untuk ditulis. |

`fmt.Fprintln` menulis langsung ke file di sini, tanpa `bufio.Writer`, karena hanya ada
satu baris. Fungsi ini mengembalikan dua nilai: jumlah byte yang ditulis, yang tidak
diperlukan, dan sebuah error.

`main` menambahkan `The program ran.` ke `log.txt`, lalu mencetak filenya. Jalankan tiga
kali, dan jalannya yang terakhir mencetak:

    The program ran.
    The program ran.
    The program ran.

## Ketika file tidak ada

Kadang file yang tidak ada sama sekali bukan masalah. File pengaturan yang belum dibuat
pengguna hanya berarti "pakai nilai bawaan". Ini `exercises/31/07-missing-file.go`:

```go
// loadName returns the name in name.txt, or "World" if there is no such file.
func loadName() (string, error) {
	data, err := os.ReadFile("name.txt")
	if errors.Is(err, os.ErrNotExist) {
		return "World", nil
	}
	if err != nil {
		return "", err
	}
	return strings.TrimSpace(string(data)), nil
}
```

`errors.Is(err, os.ErrNotExist)` bertanya: apakah error ini berarti "file tidak ada"? Kalau
ya, fungsi mengembalikan nilai bawaan tanpa error. Masalah lain, seperti tidak diizinkan
membaca file, tetap dikembalikan sebagai error. Jalankan, dan program mencetak
`Hello, World!`. Buat file `name.txt` di `go-work` yang berisi namamu, lalu jalankan lagi.

Mengapa `errors.Is` dan bukan perbandingan dengan `==`? Error dari `os.ReadFile` menyimpan
lebih dari sekadar "tidak ada": dia juga menyimpan operasinya dan nama filenya. Bab 33
menjelaskan bagaimana error bisa membawa error lain di dalamnya, dan bagaimana `errors.Is`
melihat ke dalam. Untuk sekarang, pakai baris itu apa adanya.

## Tempat file ditemukan

`"greeting.txt"` dan `"exercises/31/poem.txt"` adalah **path relatif**. Path ini tidak
dimulai dari puncak sebuah drive, seperti `C:\`. Go mencarinya mulai dari **direktori
kerja** (working directory): folder tempat terminal berada ketika kamu menjalankan program.
Kamu menjalankan setiap program dari `C:\go-work`, jadi `greeting.txt` berarti
`C:\go-work\greeting.txt`, dan `exercises/31/poem.txt` berarti
`C:\go-work\exercises\31\poem.txt`.

Artinya, *program yang sama* menemukan file yang berbeda tergantung dari mana kamu
menjalankannya. Kalau kamu `cd exercises` dulu lalu menjalankan
`go run 31/02-read-file.go`, program mencari
`C:\go-work\exercises\exercises\31\poem.txt`, yang tidak ada. Ketika program tidak bisa
menemukan file yang bisa kamu lihat, periksa dulu folder tempat kamu menjalankannya.

Untuk menyusun path dari beberapa bagian, pakai `filepath.Join` dari package
`path/filepath`. Fungsi ini menaruh pemisah yang tepat di antara bagian-bagiannya: `\` di
Windows dan `/` di Linux dan macOS. Go juga menerima `/` di Windows, itulah sebabnya
`"exercises/31/poem.txt"` berjalan di atas, tetapi `filepath.Join` memberikan bentuk yang
diharapkan pengguna. Ini `exercises/31/08-paths.go`, di dalam `main`:

```go
dir, err := os.Getwd()
if err != nil {
	fmt.Println("Error:", err)
	return
}
fmt.Println("Working directory:", dir)

path := filepath.Join("exercises", "31", "poem.txt")
fmt.Println("Path:", path)
fmt.Println("Base:", filepath.Base(path))
fmt.Println("Dir: ", filepath.Dir(path))
fmt.Println("Ext: ", filepath.Ext(path))

data, err := os.ReadFile(path)
if err != nil {
	fmt.Println("Error:", err)
	return
}
fmt.Println("Bytes:", len(data))
```

Output di Windows:

    Working directory: C:\go-work
    Path: exercises\31\poem.txt
    Base: poem.txt
    Dir:  exercises\31
    Ext:  .txt
    Bytes: 199

`os.Getwd` ("get working directory") memberi tahu di mana program sedang berjalan.
`filepath.Base` memberikan bagian terakhir dari path, `filepath.Dir` semua yang ada
sebelumnya, dan `filepath.Ext` ekstensinya, beserta titiknya.

## Melihat isi folder

`os.ReadDir` mendaftar apa yang ada di dalam satu folder. Ini
`exercises/31/09-list-folder.go`, di dalam `main`:

```go
folder := filepath.Join("exercises", "31", "sample")

entries, err := os.ReadDir(folder)
if err != nil {
	fmt.Println("Error:", err)
	return
}

for _, entry := range entries {
	if entry.IsDir() {
		fmt.Println("[folder]", entry.Name())
	} else {
		fmt.Println("        ", entry.Name())
	}
}
```

Output:

             readme.txt
    [folder] recipes
             shopping.txt

Entri-entrinya kembali dalam urutan nama. Masing-masing punya method `Name` dan method
`IsDir`, yang mengatakan apakah entri itu sebuah folder. `os.ReadDir` tidak melihat *ke
dalam* `recipes`. Untuk itu, kamu menjelajah (walk).

## Menjelajahi pohon folder

`filepath.WalkDir` mengunjungi sebuah folder, setiap file di dalamnya, setiap folder di
dalamnya, setiap file di folder-folder itu, dan seterusnya, sampai paling bawah. Untuk
masing-masing, dia memanggil fungsi yang kamu berikan. Ini `exercises/31/10-walk.go`, di
dalam `main`:

```go
root := filepath.Join("exercises", "31", "sample")
files := 0
var total int64

err := filepath.WalkDir(root, func(path string, d fs.DirEntry, err error) error {
	if err != nil {
		return err
	}
	if d.IsDir() {
		fmt.Println("[folder]", path)
		return nil
	}

	info, err := d.Info()
	if err != nil {
		return err
	}
	fmt.Printf("%8d %s\n", info.Size(), path)
	files++
	total += info.Size()
	return nil
})
if err != nil {
	fmt.Println("Error:", err)
	return
}

fmt.Printf("%d files, %d bytes\n", files, total)
```

Output di Windows:

    [folder] exercises\31\sample
          85 exercises\31\sample\readme.txt
    [folder] exercises\31\sample\recipes
          80 exercises\31\sample\recipes\rice.txt
          39 exercises\31\sample\recipes\soup.txt
          14 exercises\31\sample\shopping.txt
    4 files, 218 bytes

Ada sesuatu yang baru di tengah kode ini. Bab 24 memberikan fungsi bernama ke
`slices.SortFunc`. Di sini fungsinya ditulis tepat di tempat yang membutuhkannya, dengan
`func` dan tanpa nama. Ini disebut **function literal**. Dia adalah fungsi utuh, dengan
parameter, badan, dan `return`, yang dipakai sebagai nilai. Function literal bisa memakai
variabel dari fungsi di sekitarnya, jadi dia bisa menambah `files` dan `total`, yang milik
`main`. Fungsi bernama di tingkat atas tidak bisa.

`WalkDir` memanggil fungsimu sekali untuk setiap file dan folder, dengan tiga argumen:

- `path`: path dari file atau folder ini, dimulai dengan `root`.
- `d`: sebuah `fs.DirEntry`, jenis entri yang sama dengan yang diberikan `os.ReadDir`, dari
  package `io/fs`. Dia punya `Name`, `IsDir`, dan `Info`.
- `err`: tidak `nil` kalau `WalkDir` tidak bisa membaca entri ini, misalnya folder yang
  tidak boleh kamu buka.

Apa yang dikembalikan fungsimu memberi tahu `WalkDir` apa yang harus dilakukan berikutnya.
`nil` berarti "lanjutkan". Sebuah error langsung menghentikan penjelajahan, dan `WalkDir`
mengembalikan error yang sama itu ke `main`.

`d.Info()` memberikan detail lebih tentang file, termasuk `Size()`, ukurannya dalam byte.
Ukuran itu bertipe `int64`, bilangan bulat yang bisa menyimpan nilai jauh lebih besar
daripada yang pernah kamu hitung dengan tangan, karena file bisa sangat besar. `total`
dideklarasikan sebagai `int64` supaya keduanya bisa dijumlahkan; Go tidak mencampur tipe
angka, seperti yang ditunjukkan Bab 13.

::: try-this
Ubah `exercises/31/10-walk.go` supaya menjelajahi `"exercises"`, dan hanya mencetak file
yang namanya berakhiran `.go`. `strings.HasSuffix` dari Bab 14 akan membantu.
:::

## PR

Starter PR ada di `exercises/31/homework/`. Masing-masing bisa langsung dijalankan, dengan
isian pengganti. File yang ditulis program-program ini dibuat di `go-work`. Hapus file-file
itu untuk mulai lagi.

::: homework
### Soal 1 — File daftar belanja

Buka `exercises/31/homework/01-shopping-list.go`. Tulis `writeList`, yang membuat file dan
menulis satu barang per baris, bernomor mulai dari 1, seperti `1. rice`. Pakai `os.Create`,
`bufio.Writer`, dan `fmt.Fprintf`. `main` sudah selesai: dia menulis `shopping.txt`, lalu
membacanya kembali dan mencetaknya.

### Soal 2 — Baris terpanjang

Buka `exercises/31/homework/02-longest-line.go`. Tulis `longestLine`, yang membaca file
baris demi baris dan mengembalikan nomor dan teks dari baris terpanjangnya. Tutup file
dengan `defer`, dan periksa `scanner.Err()`. Untuk puisi itu, jawabannya baris 4.

### Soal 3 — Penghitung jalan

Buka `exercises/31/homework/03-run-counter.go`. Tulis `countLines`, yang menghitung baris
dalam sebuah file, dengan file yang tidak ada dianggap punya 0 baris dan bukan error. Lalu
tulis `appendLine`, yang menambahkan satu baris ke akhir file. `main` sudah selesai: setiap
kali dijalankan, dia mencetak `This is run N.` dan menambahkan `Run N` ke `runs.txt`.

### Tantangan — Laporan folder

Buka `exercises/31/homework/04-folder-report.go`. Jelajahi `exercises/31/sample` dengan
`filepath.WalkDir`. Hitung file-nya (bukan folder-nya), jumlahkan ukurannya, dan temukan
file terbesar. Cetak ketiga hasilnya.
:::

Stuck atau sudah selesai? Buka [halaman solusi PR](31-files-and-defer-solutions.html).
