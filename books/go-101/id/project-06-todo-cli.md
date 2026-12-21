# Mini-proyek Bagian 7: Alat Daftar Tugas

Bab 31 menjanjikan alat daftar tugas yang kamu jalankan dengan `.\todo.exe add "buy milk"` di
Windows atau `./todo add "buy milk"` di Ubuntu, lengkap dengan test yang memeriksa bahwa alat itu bekerja. Inilah alatnya. Proyek
ini memakai setiap bab di Bagian 7: file yang dibaca baris demi baris lalu ditulis kembali (Bab 31), subcommand dan flag (Bab 32), error sentinel, error yang dibungkus, dan tipe error (Bab 33 dan 33a),
test dengan `go test` dan `t.TempDir` (Bab 34 dan 34a), serta tanggal (Bab 35 dan 35a).

## Apa yang harus dibuat

Program `todo` dengan empat subcommand:

| Perintah | Yang dilakukan |
|----------|----------------|
| `add "TEXT"` | Menambahkan tugas di akhir daftar. |
| `list` | Menampilkan tugas yang belum selesai. `list -all` menampilkan semua tugas. |
| `done N` | Menandai tugas N sebagai selesai. |
| `remove N` | Mengeluarkan tugas N dari daftar. Tugas-tugas sesudahnya naik satu nomor. |

Aturannya:

- Tugas diberi nomor mulai dari 1, sesuai urutan ditambahkannya.
- Spasi di sekitar teks tugas dipangkas. Tugas tanpa teks adalah error, begitu juga teks yang memuat tab atau pindah baris.
- Setiap tugas mengingat hari saat dia ditambahkan, dan `list` menunjukkan sudah berapa lama: `today`, `yesterday`, atau `3 days ago`.
- Tugas-tugas disimpan di `todo.txt`, di folder tempat program berjalan. Flag `-file NAME` memilih file lain. File yang tidak ada berarti daftar kosong, bukan error.
- Setiap masalah mencetak satu baris di standard error, diawali `todo:`. Kesalahan cara menjalankan alat ini, misalnya perintah yang tidak dikenal, berakhir dengan exit code 2, seperti di Bab 32. Masalah lainnya berakhir dengan exit code 1.

Alat yang sudah selesai, di-build dan dijalankan di foldernya pada satu hari.

Windows:

```bash
go build -o todo.exe
.\todo.exe add "buy milk"
```

Ubuntu:

```bash
go build -o todo
./todo add "buy milk"
```

Output:

    Added task 1: buy milk

Windows:

```bash
.\todo.exe add "call Arif"
```

Ubuntu:

```bash
./todo add "call Arif"
```

Output:

    Added task 2: call Arif

Windows:

```bash
.\todo.exe add "water the plants"
```

Ubuntu:

```bash
./todo add "water the plants"
```

Output:

    Added task 3: water the plants

Windows:

```bash
.\todo.exe done 1
```

Ubuntu:

```bash
./todo done 1
```

Output:

    Done: buy milk

Windows:

```bash
.\todo.exe list
```

Ubuntu:

```bash
./todo list
```

Output:

      2. [ ] call Arif (today)
      3. [ ] water the plants (today)

Windows:

```bash
.\todo.exe list -all
```

Ubuntu:

```bash
./todo list -all
```

Output:

      1. [x] buy milk (today)
      2. [ ] call Arif (today)
      3. [ ] water the plants (today)

Windows:

```bash
.\todo.exe remove 1
```

Ubuntu:

```bash
./todo remove 1
```

Output:

    Removed: buy milk

Windows:

```bash
.\todo.exe list
```

Ubuntu:

```bash
./todo list
```

Output:

      1. [ ] call Arif (today)
      2. [ ] water the plants (today)

Jalankan `list` lagi besok, dan kedua tugas menunjukkan `(yesterday)`. Ketika semua tugas selesai, atau tidak ada tugas sama sekali, `list` mencetak `Nothing to do.`

Dan kesalahan-kesalahannya.

Windows:

```bash
.\todo.exe done 7
```

Ubuntu:

```bash
./todo done 7
```

Output:

    todo: task 7: no such task

Windows:

```bash
$LASTEXITCODE
```

Ubuntu:

```bash
echo $?
```

Output:

    1

Windows:

```bash
.\todo.exe done 1
```

Ubuntu:

```bash
./todo done 1
```

Output:

    Done: call Arif

Windows:

```bash
.\todo.exe done 1
```

Ubuntu:

```bash
./todo done 1
```

Output:

    todo: task 1 is already done

Windows:

```bash
.\todo.exe done two
```

Ubuntu:

```bash
./todo done two
```

Output:

    todo: "two" is not a task number

Windows:

```bash
.\todo.exe add buy bread
```

Ubuntu:

```bash
./todo add buy bread
```

Output:

    todo: add needs the task text in quotes, as in: todo add "buy milk"

Windows:

```bash
.\todo.exe fly
```

Ubuntu:

```bash
./todo fly
```

Output:

    todo: unknown command "fly" (try add, list, done or remove)

Windows:

```bash
$LASTEXITCODE
```

Ubuntu:

```bash
echo $?
```

Output:

    2

`done 7` adalah masalah pada tugas-tugasnya, jadi berakhir dengan 1. `fly` adalah kesalahan cara menjalankan alat ini, jadi berakhir dengan 2.

`add buy bread` tanpa tanda kutip sampai ke program sebagai dua argumen, `buy` dan `bread`, seperti yang ditunjukkan Bab 32. Alat ini menolaknya daripada menebak-nebak.
Untuk teks yang berisi `$`, pakai tanda kutip tunggal, seperti yang dijelaskan Bab 32:
`add 'pay $5 to Arif'`.

Tanpa perintah sama sekali, alat ini mencetak bantuannya, lalu masalahnya.

Windows:

```bash
.\todo.exe
```

Ubuntu:

```bash
./todo
```

Output:

    Usage: todo [-file NAME] COMMAND

    Commands:
      add "TEXT"     add a task
      list [-all]    show the tasks not done yet (-all: every task)
      done N         mark task N as done
      remove N       remove task N

    Flags:
      -file string
        	the file that holds the tasks (default "todo.txt")
    todo: no command given

Flag `-file` ditulis sebelum perintah, karena `flag.Parse` berhenti di argumen pertama yang bukan flag.

Windows:

```bash
.\todo.exe -file work.txt add "send the report"
```

Ubuntu:

```bash
./todo -file work.txt add "send the report"
```

Output:

    Added task 1: send the report

## File-nya

`todo.txt` adalah file teks biasa dengan satu tugas per baris. Satu baris punya tiga bagian, dipisahkan tab: keadaannya (`todo` atau `done`), hari tugas itu ditambahkan, dan
teksnya. Sesudah sesi di atas, file itu memuat dua baris seperti ini, dengan tanggal hari ini:

    done	2025-08-17	call Arif
    todo	2025-08-17	water the plants

Tab tidak boleh muncul di teks tugas, dan itulah sebabnya `add` menolaknya: tab akan memecah baris menjadi terlalu banyak bagian. Buka file itu di VS Code, dan kamu bisa membacanya,
bahkan mengubahnya. VS Code mengetik spasi, bukan tab, ketika kamu menekan tombol Tab, jadi
untuk menambah baris sendiri, salin baris yang sudah ada dan ubah teksnya saja. Kalau kamu
merusak sebuah baris, alat ini menyebutkan di mana.

Output:

    todo: todo.txt line 2: the state "maybe" is not todo or done

## Susunan file

Proyek ini berupa module dengan satu package buatanmu sendiri, seperti di Bagian 6. Kedua versi ada di `projects/06-todo-cli/`:

    starter/
        go.mod
        main.go
        tasks/
            tasks.go
            tasks_test.go
    finished/
        go.mod
        main.go
        tasks/
            tasks.go
            tasks_test.go

Proyek ini adalah folder berisi beberapa file, jadi ambil dari file zip di Bab 6. Untuk
mengerjakan starter, masuk ke foldernya. `go run .` menjalankan alatnya, dan `go test ./...` menjalankan test semua package di module itu:

```bash
cd projects/06-todo-cli/starter
go run . list
go test ./...
```

Untuk menjalankan versi yang sudah selesai, dan mem-build-nya menjadi file program.

Windows:

```bash
cd projects/06-todo-cli/finished
go test ./...
go build -o todo.exe
.\todo.exe list
```

Ubuntu:

```bash
cd projects/06-todo-cli/finished
go test ./...
go build -o todo
./todo list
```

Tanpa nama file, `go build` mem-build package di folder saat ini. `todo.exe` (atau `todo` di Ubuntu) dan `todo.txt` muncul
di sebelah `main.go`. Hapus `todo.txt` untuk memulai dengan daftar kosong.

Untuk kembali ke folder `Go`-mu sesudahnya:

```bash
cd ../../..
```

Test versi yang sudah selesai lolos.

Output:

    ?   	todoapp	[no test files]
    ok  	todoapp/tasks	0.012s

Baris pertama mengatakan bahwa package `main` tidak punya test, dan itu tidak masalah: aturannya ada di `tasks`. Waktu di baris kedua akan berbeda di komputermu.

Starter bisa langsung dijalankan. `go run . list` mencetak `Nothing to do.`, dan `go run . add "buy milk"` berhenti dengan `todo: TODO: Add is not written yet`. `main.go`
sudah selesai, dan semua TODO ada di `tasks/tasks.go`. File test-nya juga sudah selesai: di starter, sebagian besar test-nya gagal, dan setiap kegagalan menunjuk ke
fungsi yang belum ditulis. Tugasmu adalah membuat `go test ./...` mengatakan `ok`.

## Bahan untuk membuatnya

`main.go` mengetahui soal command line: argumen, flag, dan mencetak. Package `tasks` mengetahui soal daftar dan file, dan tidak tahu apa-apa tentang command line. Pembagian itulah
yang membuat daftarnya bisa di-test: test memanggil `Add` dan `Done` secara langsung, tanpa argumen yang perlu diurai dan tanpa ada yang dicetak.

`main` sendiri hanya memanggil `run` dan melaporkan error-nya, jadi hanya ada satu tempat di mana program mencetak masalah dan keluar, seperti saran Bab 33a. Kesalahan pemakaian adalah `usageError`, tipe error kecil seperti di Bab 33a, dan `errors.As` menemukannya untuk memilih exit code 2:

```go
type usageError struct {
	problem string
}

func (e usageError) Error() string {
	return e.problem
}

func main() {
	err := run()
	if err == nil {
		return
	}

	fmt.Fprintln(os.Stderr, "todo:", err)
	var wrongUsage usageError
	if errors.As(err, &wrongUsage) {
		os.Exit(2)
	}
	os.Exit(1)
}
```

`run` mengurai flag, memuat daftar, dan memilih subcommand, seperti di Bab 32:

```go
func run() error {
	file := flag.String("file", "todo.txt", "the file that holds the tasks")
	flag.Usage = func() {
		fmt.Fprintln(os.Stderr, usage)
		flag.PrintDefaults()
	}
	flag.Parse()

	args := flag.Args()
	if len(args) == 0 {
		flag.Usage()
		return usageError{"no command given"}
	}
	command := args[0]
	rest := args[1:]

	list, err := tasks.Load(*file)
	if err != nil {
		return err
	}

	switch command {
	case "add":
		return add(list, *file, rest)
	case "list":
		return show(list, rest)
	case "done":
		return done(list, *file, rest)
	case "remove":
		return remove(list, *file, rest)
	default:
		return usageError{fmt.Sprintf("unknown command %q (try add, list, done or remove)", command)}
	}
}
```

`flag.Usage` diberi function literal dari Bab 31a, karena teks bantuannya hanya dibutuhkan
di situ.

Setiap fungsi perintah memeriksa argumennya, mengubah daftar, menyimpannya, dan mencetak satu baris. `add` meneruskan `time.Now()` ke `list.Add`, dan `show` meneruskannya ke
`tasks.Age`. Package itu tidak pernah menanyakan waktu sendiri, jadi test bisa memberinya hari apa saja.

Package `tasks` punya, sudah tertulis di starter:

- `Task`, dengan field `Text`, `Done`, dan `Created`.
- `List`, dengan satu field yang tidak diekspor, `tasks`, berupa slice berisi `Task`.
- `ErrEmptyText` dan `ErrNoTask`, dua error sentinel.
- `(l *List) Tasks()`, yang mengembalikan salinan tugas-tugasnya.
- `calendarDay(t)`, dari Bab 35a, yang hanya menyimpan tanggal dari `t`.
- `(l *List) Save(filename)` dan `formatLine(task)`, yang menulis file.

TODO-nya:

- `(l *List) Add(text, now)` mengembalikan nomor tugas baru dan error.
- `(l *List) Done(n)` dan `(l *List) Remove(n)` mengembalikan tugasnya dan error.
- `(l *List) check(n)` mengembalikan error yang membungkus `ErrNoTask` kalau `n` bukan nomor tugas.
- `Age(created, now)` mengembalikan `"today"`, `"yesterday"`, atau `"3 days ago"`.
- `Load(filename)` membaca file menjadi `*List`.
- `parseLine(line)` adalah kebalikan dari `formatLine`.

`tasks_test.go` sama di kedua versi. File ini memeriksa, di antaranya, bahwa `Add` memangkas teks dan memberi nomor mulai dari 1, bahwa nomor yang salah memberikan error yang
cocok dengan `ErrNoTask` menurut `errors.Is`, bahwa `Age` menghitung hari kalender dan bukan rentang 24 jam, bahwa setiap baris yang buruk ditolak oleh `parseLine`, dan bahwa daftar
yang disimpan di `t.TempDir()` termuat kembali dengan sama persis. Baca file itu sebelum mulai: itulah gambaran paling tepat tentang apa yang harus dilakukan setiap fungsi.
`TestLoadBadFile` membandingkan seluruh pesan error, tidak seperti test di Bab 34a, karena
pesan itulah yang dilihat pengguna: tulis persis seperti di [File-nya](#file-nya).

## Petunjuk

- Mulailah dengan `check`, karena `Done` dan `Remove` memakainya. Bungkus sentinel-nya dengan `%w`, seperti di Bab 33: `fmt.Errorf("task %d: %w", n, ErrNoTask)`. Pesannya lalu
  berbunyi `task 7: no such task`, dan `errors.Is(err, ErrNoTask)` tetap bernilai true.
- Nomor tugas mulai dari 1, sedangkan indeks slice mulai dari 0. Tugas `n` adalah `l.tasks[n-1]`.
- `Done` mengubah tugas di dalam slice, jadi tulis `l.tasks[n-1].Done = true`. Kalau memakai salinan dari `range`, salinan itulah yang berubah, dan daftarnya tetap seperti semula.
- `Remove` menyimpan tugasnya sebelum menghapusnya, dengan `slices.Delete` dari Bab 24. Simpan hasilnya kembali ke `l.tasks`.
- `strings.ContainsAny(text, "\t\n\r")` bernilai true kalau `text` memuat salah satu karakter itu. Periksa sesudah `strings.TrimSpace`, yang membuangnya dari kedua ujung.
- `Age` adalah label tanggal jatuh tempo dari tantangan Bab 35a, dibalik: hitung hari dari `calendarDay(created)` sampai `calendarDay(now)`. Tugas yang ditambahkan pukul 23:00
  sudah `yesterday` pada pukul 01:00 keesokan paginya, walaupun baru lewat dua jam.
- `Load` adalah `printNumbered` dari Bab 31, dengan daftar sebagai ganti pencetakan. Hitung setiap baris, termasuk yang kosong, supaya nomor di pesan error sama dengan baris yang
  dilihat pengguna di VS Code. Periksa `os.ErrNotExist` seperti yang dilakukan `loadName` di Bab 31.
- Di `parseLine`, `strings.Split(line, "\t")` memberikan bagian-bagiannya, dan `time.Parse` dengan `dateLayout` membaca tanggalnya, seperti di Bab 35. Beri setiap masalah pesannya
  sendiri. Pengguna melihatnya sesudah nama file dan nomor baris.
- Jalankan satu test saja selama kamu bekerja, dengan `go test -run TestAdd ./...`, dan tambahkan `-v` untuk melihat nama setiap test.

## Tantangan lebih besar (opsional)

- **Batalkan.** Tambahkan `undone N`, yang mengembalikan tugas yang sudah selesai menjadi belum selesai.
- **Bersihkan.** Tambahkan `clear`, yang menghapus semua tugas yang sudah selesai sekaligus, dan mencetak berapa banyak.
- **Ubah.** Tambahkan `edit N "TEXT"`, yang mengubah teks tugas dengan pemeriksaan yang sama seperti `Add`.
- **Tanggal jatuh tempo.** Tambahkan flag `-due 2025-08-20` ke `add`, simpan tanggalnya sebagai bagian keempat di baris, dan tampilkan label dari tantangan Bab 35a di `list`. File
  lama dengan tiga bagian harus tetap bisa dimuat. Tulis test-nya lebih dulu.
- **Penyimpanan yang lebih aman.** `Save` mengganti seluruh file. Kalau komputer berhenti di tengah jalan, daftarnya hilang. Tulis ke `todo.txt.tmp` lebih dulu, lalu ganti nama
  menjadi `todo.txt` dengan `os.Rename` hanya setelah penulisannya berhasil.

Tidak ada yang wajib supaya proyek ini selesai.

## Selesai?

Ketika `go test ./...` mengatakan `ok`, dan alat buatanmu menyimpan tugas-tugasmu dari satu kali jalan ke kali berikutnya, Bagian 7 selesai. Kamu bisa menyalin `todo.exe` (atau `todo`)
ke mana saja dan memakainya sungguhan. Program ini membaca `todo.txt` dari folder tempat kamu
menjalankannya, seperti yang dijelaskan Bab 31a, jadi jalankan dari folder yang sama setiap
kali, atau beri `-file` sebuah path lengkap. Lanjut ke [Bab 36 — Goroutine](36-goroutines.html), awal dari Bagian 8.
