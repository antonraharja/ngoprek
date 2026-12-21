# 31a. Path dan folder

Bab 31 membaca dan menulis file yang namanya ditulis langsung di dalam kode. Halaman ini
melanjutkan dari situ: di mana Go mencari file ketika kamu memberinya sebuah nama,
bagaimana menyusun path yang berjalan di Windows dan Ubuntu, dan bagaimana melihat isi
folder serta menjelajahinya. Di tengah jalan, halaman ini memperkenalkan fungsi tanpa
nama, yang dibutuhkan untuk menjelajahi folder.

## Tempat file ditemukan

`"greeting.txt"` dan `"exercises/31/poem.txt"` di Bab 31 adalah **path relatif**. Path ini tidak
dimulai dari puncak disk, seperti `C:\` di Windows atau `/` di Ubuntu. Go mencarinya mulai
dari **direktori kerja** (working directory): folder tempat terminal berada ketika kamu
menjalankan program. Kamu menjalankan setiap program dari folder `Go`-mu:

| | Windows | Ubuntu |
|---|---|---|
| Folder kerja | `C:\Workspace\Go` | `~/Workspace/Go` |
| `greeting.txt` | `C:\Workspace\Go\greeting.txt` | `~/Workspace/Go/greeting.txt` |
| `exercises/31/poem.txt` | `C:\Workspace\Go\exercises\31\poem.txt` | `~/Workspace/Go/exercises/31/poem.txt` |

Windows memisahkan bagian-bagian path dengan `\`, Ubuntu dengan `/`. `~` adalah nama
pendek Ubuntu untuk folder home-mu, misalnya `/home/keiko`.

Artinya, *program yang sama* menemukan file yang berbeda tergantung dari mana kamu
menjalankannya. Kalau kamu `cd exercises` dulu lalu menjalankan
`go run 31/02-read-file.go`, program mencari `exercises/31/poem.txt` di dalam
`exercises`, yaitu `C:\Workspace\Go\exercises\exercises\31\poem.txt` di Windows, yang
tidak ada. Ketika program tidak bisa menemukan file yang bisa kamu lihat, periksa dulu
folder tempat kamu menjalankannya.

Untuk menyusun path dari beberapa bagian, pakai `filepath.Join` dari package
`path/filepath`. Fungsi ini menaruh pemisah yang tepat di antara bagian-bagiannya: `\` di
Windows dan `/` di Ubuntu. Go juga menerima `/` di Windows, itulah sebabnya
`"exercises/31/poem.txt"` berjalan di kedua sistem, tetapi `filepath.Join` memberikan
bentuk yang diharapkan pengguna. Ini `exercises/31/08-paths.go`, di dalam `main`:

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

Di Windows, program ini mencetak berikut.

Output:

    Working directory: C:\Workspace\Go
    Path: exercises\31\poem.txt
    Base: poem.txt
    Dir:  exercises\31
    Ext:  .txt
    Bytes: 199

Di Ubuntu, direktori kerjanya adalah path lengkap `~/Workspace/Go`, dan pemisahnya `/`.

Output:

    Working directory: /home/keiko/Workspace/Go
    Path: exercises/31/poem.txt
    Base: poem.txt
    Dir:  exercises/31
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

## Fungsi tanpa nama

Bagian berikutnya memberikan sebuah fungsi kepada fungsi lain, ditulis tepat di tempat
fungsi itu dipakai. Untuk itu dibutuhkan satu ide lagi.

Bab 24 memberikan fungsi bernama, `byLength`, ke `slices.SortFunc`. Go juga membolehkan
kamu menulis fungsi tanpa nama, di tengah kode lain. Ini disebut **function literal**:
`func`, parameter, tipe hasil, dan badan, seperti fungsi biasa, tetapi tanpa nama setelah
`func`. Function literal adalah sebuah nilai, seperti angka atau string, jadi kamu bisa
menyimpannya di variabel, memanggilnya lewat variabel itu, dan memberikannya ke fungsi
lain. Ini `exercises/31/11-function-literal.go`:

```go
// applyToAll calls change on every number and returns the results.
func applyToAll(numbers []int, change func(int) int) []int {
	results := []int{}
	for _, n := range numbers {
		results = append(results, change(n))
	}
	return results
}

func main() {
	// A function literal stored in a variable.
	double := func(n int) int {
		return n * 2
	}
	fmt.Println(double(4))

	numbers := []int{1, 2, 3}

	// Passing the variable to another function.
	fmt.Println(applyToAll(numbers, double))

	// Writing the literal right where it is passed.
	fmt.Println(applyToAll(numbers, func(n int) int {
		return n + 10
	}))

	// A literal can use and change the variables around it.
	count := 0
	addOne := func() {
		count++
	}
	addOne()
	addOne()
	addOne()
	fmt.Println("count:", count)
}
```

Output:

    8
    [2 4 6]
    [11 12 13]
    count: 3

Langkah demi langkah:

- **`double := func(n int) int { ... }`** membuat sebuah fungsi dan menyimpannya di
  variabel `double`. `double(4)` memanggilnya, seolah-olah `double` adalah namanya.
- **`change func(int) int`** adalah parameter yang menyimpan sebuah fungsi. Tipenya
  menyebutkan fungsi seperti apa yang cocok: fungsi yang menerima `int` dan mengembalikan
  `int`. `double` cocok, jadi `applyToAll(numbers, double)` berjalan.
- **Pemanggilan `applyToAll` yang kedua** menulis function literal langsung di dalam
  pemanggilan. Inilah cara yang paling umum: sepotong kecil pekerjaan, dibutuhkan di satu
  tempat, tanpa alasan untuk memberinya nama.
- **`addOne`** memakai `count`, variabel milik `main`, dan mengubahnya. Function literal
  bisa membaca dan mengubah variabel dari fungsi tempat dia ditulis. Fungsi bernama di
  tingkat atas file tidak bisa melihatnya.

::: try-this
Di `exercises/31/11-function-literal.go`, panggil `applyToAll` dengan function literal
yang mengkuadratkan setiap angka, sehingga program mencetak `[1 4 9]`.
:::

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

Di Windows, program ini mencetak berikut.

Output:

    [folder] exercises\31\sample
          85 exercises\31\sample\readme.txt
    [folder] exercises\31\sample\recipes
          80 exercises\31\sample\recipes\rice.txt
          39 exercises\31\sample\recipes\soup.txt
          14 exercises\31\sample\shopping.txt
    4 files, 218 bytes

Di Ubuntu, path-nya memakai `/` sebagai ganti `\`.

Output:

    [folder] exercises/31/sample
          85 exercises/31/sample/readme.txt
    [folder] exercises/31/sample/recipes
          80 exercises/31/sample/recipes/rice.txt
          39 exercises/31/sample/recipes/soup.txt
          14 exercises/31/sample/shopping.txt
    4 files, 218 bytes

Argumen kedua `WalkDir` adalah function literal, seperti di bagian sebelumnya, yang
ditulis langsung di dalam pemanggilan. Karena dia function literal, dia bisa menambah
`files` dan `total`, yang milik `main`.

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
isian pengganti.

::: homework
### Soal 1 — Path lengkap di dalam folder

Buka `exercises/31/homework/05-list-paths.go`. Lihat isi `exercises/31/sample` dengan
`os.ReadDir`. Untuk setiap entri, susun path lengkapnya dengan `filepath.Join`. Cetak file
sebagai path dan ekstensinya, dan folder sebagai path-nya dan `is a folder`. Akhiri dengan
jumlah file dan folder.

### Tantangan — Laporan folder

Buka `exercises/31/homework/04-folder-report.go`. Jelajahi `exercises/31/sample` dengan
`filepath.WalkDir`. Hitung file-nya (bukan folder-nya), jumlahkan ukurannya, dan temukan
file terbesar. Cetak ketiga hasilnya.
:::

Buntu atau sudah selesai? Buka [halaman solusi PR](31a-paths-and-folders-solutions.html).

Itulah akhir Bab 31. Bab berikutnya adalah [Bab 32 — Argumen baris perintah](32-command-line-arguments.html).
