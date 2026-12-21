# 43. Template HTML

Bab 42 berakhir dengan sebuah masalah: mencetak teks pengunjung ke HTML membuat pengunjung bisa menulis
sebagian halamanmu. Package `html/template` milik Go menyelesaikan ini. Kamu menulis halaman sekali, dengan
celah di dalamnya, dan package itu mengisi celah dan meng-escape nilainya untukmu.

## Template pertama

**Template** adalah teks dengan **aksi** di antara `{{` dan `}}`. Ini `exercises/43/01-first-template.go`:

```go
// Chapter 43 example: a template in a string, filled from a struct.
// Run with: go run exercises/43/01-first-template.go

package main

import (
	"fmt"
	"html/template"
	"net/http"
)

type playerPage struct {
	Name  string
	Level int
}

const playerText = `<!DOCTYPE html>
<html>
<head>
<meta charset="utf-8">
<title>{{.Name}}</title>
</head>
<body>
<h1>{{.Name}}</h1>
<p>Level {{.Level}}</p>
</body>
</html>
`

var playerTemplate = template.Must(template.New("player").Parse(playerText))

func handleHome(w http.ResponseWriter, r *http.Request) {
	data := playerPage{Name: "Keiko", Level: 7}

	w.Header().Set("Content-Type", "text/html; charset=utf-8")
	err := playerTemplate.Execute(w, data)
	if err != nil {
		fmt.Println("Template error:", err)
	}
}

func main() {
	http.HandleFunc("GET /{$}", handleHome)

	fmt.Println("Server running at http://localhost:8080")
	fmt.Println("Press Ctrl+C to stop it.")

	err := http.ListenAndServe("localhost:8080", nil)
	if err != nil {
		fmt.Println("Server stopped:", err)
	}
}
```

Buka `http://localhost:8080`, dan halaman menampilkan judul `Keiko` dan baris `Level 7`. Body response memuat baris-baris ini.

Output:

    <title>Keiko</title>
    <h1>Keiko</h1>
    <p>Level 7</p>

Ada tiga hal baru.

**`{{.Name}}`** berarti "taruh field `Name` di sini". Titik itu adalah nilai yang kamu berikan.

**`template.Must(template.New("player").Parse(playerText))`** dibaca dari dalam ke luar. `template.New` membuat
template kosong dengan sebuah nama, yang muncul di pesan error-nya. `Parse` membaca teksmu, dan mengembalikan
template dan error. `template.Must` menerima keduanya, dan membuat program crash kalau error-nya bukan `nil`.
Crash terdengar kasar, tetapi ini berjalan sekali, ketika program dimulai, pada teks yang kamu tulis. Kesalahan
di sana tidak mungkin disebabkan pengunjung, dan lebih baik segera ditemukan. Jadi variabel di luar `main` bisa
menyimpan hasilnya. Misalnya, `}` yang hilang di baris `<h1>`, seperti pada `{{.Name}`, langsung
menghentikan program.

Output:

    panic: template: player:8: bad character U+007D '}'

**`playerTemplate.Execute(w, data)`** mengisi celah dan menulis hasilnya ke `w`.

## Field harus diekspor

Package template berbeda dari package-mu, jadi aturan Bab 25 berlaku: dia hanya bisa melihat nama yang diawali
huruf kapital. Dengan field bernama `name` dan `{{.name}}` di template, halamannya berhenti di tengah, dan
terminal mengatakan ini.

Output:

    Template error: template: player:5:9: executing "player" at <.name>: name is an unexported field of struct type main.playerPage

Kalau kamu mengubah field menjadi `name` dan membiarkan template dengan `{{.Name}}`, pesannya berbeda, tetapi
penyebabnya sama.

Output:

    Template error: template: player:5:9: executing "player" at <.Name>: can't evaluate field Name in type main.playerPage

Go tidak bisa menangkap ini saat kompilasi, karena template hanyalah string sampai program berjalan. Compiler Go
memeriksa kodemu, bukan templatemu.

## Ketika Execute gagal

Error itu punya jebakan. `Execute` menulis sambil berjalan, jadi ketika dia gagal, sebagian halaman sudah keluar
dengan status 200. Sudah terlambat untuk mengubah status. `exercises/43/02-execute-error.go` menunjukkan ini,
dengan template yang meminta field yang tidak ada:

Windows:

```bash
curl.exe -i http://localhost:8080/direct
```

Ubuntu:

```bash
curl -i http://localhost:8080/direct
```

Output:

    HTTP/1.1 200 OK
    <h1>Keiko</h1>
    <p>

Pengunjung mendapat setengah halaman, yang ditandai sebagai berhasil. Perbaikannya adalah membangun halaman di
memori lebih dulu, dan mengirimnya hanya kalau itu berhasil:

```go
func handleBuffered(w http.ResponseWriter, r *http.Request) {
	data := pageData{Name: "Keiko"}

	var page bytes.Buffer
	err := brokenTemplate.Execute(&page, data)
	if err != nil {
		fmt.Println("Template error:", err)
		http.Error(w, "The page could not be built.", http.StatusInternalServerError)
		return
	}

	w.Header().Set("Content-Type", "text/html; charset=utf-8")
	page.WriteTo(w)
}
```

`bytes.Buffer` dari package `bytes` adalah tempat di memori untuk ditulisi. `Execute` menerimanya dengan alasan
yang sama seperti dia menerima `w`. Parameter pertamanya adalah interface, `io.Writer`, dan tipe apa pun dengan
method `Write` yang tepat memenuhinya, seperti di Bab 29. `Write` punya receiver pointer pada buffer, jadi kamu
memberikan `&page`. Lupa `&` menghentikan compiler.

Output:

    cannot use page (variable of struct type bytes.Buffer) as io.Writer value in argument to brokenTemplate.Execute: bytes.Buffer does not implement io.Writer (method Write has pointer receiver)

`page.WriteTo(w)` mengirim isi buffer. Sekarang hasilnya jujur:

Windows:

```bash
curl.exe -i http://localhost:8080/buffered
```

Ubuntu:

```bash
curl -i http://localhost:8080/buffered
```

Output:

    HTTP/1.1 500 Internal Server Error
    The page could not be built.

Terminal mendapat rinciannya, dan pengunjung mendapat pesan pendek.

Output:

    Template error: template: broken:2:5: executing "broken" at <.Missing>: can't evaluate field Missing in type main.pageData

Rincian programmu adalah untukmu, bukan untuk pengunjung. Mulai dari sini, setiap handler membangun halamannya di
dalam buffer.

## range dan if

Template punya loop dan kondisi. Ini template di `exercises/43/03-range-and-if.go`:

```html
<ul>
{{range .Items}}
<li>{{.Name}}{{if .Rare}} (rare){{end}}</li>
{{else}}
<li>Nothing here yet.</li>
{{end}}
</ul>
```

Dan data yang diterimanya:

```go
type item struct {
	Name string
	Rare bool
}

type listPage struct {
	Title string
	Items []item
}
```

- **`{{range .Items}}`** mengulang semua yang ada sampai `{{end}}`-nya, sekali per item. **Di dalamnya, titik
  berubah** menjadi item saat ini, jadi `{{.Name}}` adalah nama item itu.
- **`{{else}}`** di dalam range berjalan ketika slice kosong. Itulah tempat untuk pesan seperti `Nothing here yet.`
- **`{{if .Rare}}`** menampilkan isinya ketika nilainya true. Untuk string, angka, dan slice, nilai kosong dianggap
  false, jadi `{{if .Error}}` bertanya apakah ada pesan error yang perlu ditampilkan.

Kedua route di program ini memakai template yang sama. Yang ditampilkan hanya judul dan daftarnya, tanpa baris kosong:

Windows:

```bash
curl.exe http://localhost:8080/
```

Ubuntu:

```bash
curl http://localhost:8080/
```

Output:

    <h1>My bag</h1>
    <ul>
    <li>sword</li>
    <li>moon stone (rare)</li>
    <li>potion</li>
    </ul>

Windows:

```bash
curl.exe http://localhost:8080/empty
```

Ubuntu:

```bash
curl http://localhost:8080/empty
```

Output:

    <h1>An empty bag</h1>
    <ul>
    <li>Nothing here yet.</li>
    </ul>

Dalam output yang sebenarnya, akhir baris template di sekitar `{{range}}` meninggalkan baris kosong di HTML.
Browser mengabaikannya, jadi tidak ada ruginya.

::: try-this
Buka `exercises/43/03-range-and-if.go`. Tambahkan field `Weight int` ke `item`, beri berat pada setiap item, dan
tampilkan di daftar. Ingat untuk memakai huruf kapital.
:::

### Indeks di dalam range

Di dalam `{{range}}`, titik adalah item yang sedang diproses. Kadang kamu juga butuh posisinya,
misalnya untuk memberi setiap baris tombol yang menghapus baris itu. Titik hanya bisa memuat satu
nilai sekaligus, jadi template butuh nama kedua untuk posisinya. Itulah gunanya **variabel
template**. Variabel di template diawali `$`:

```html
<ul>
{{range $i, $task := .}}<li>{{$i}}: {{$task.Name}}
<form action="/delete/{{$i}}" method="post"><button type="submit">Delete</button></form></li>
{{end}}</ul>
```

`{{range $i, $task := .}}` bekerja seperti `for i, task := range tasks` di Go. Di sini titiknya
adalah seluruh slice tugas. Di setiap putaran, `$i` adalah indeksnya, dihitung dari 0, dan `$task`
adalah itemnya, jadi `{{$task.Name}}` adalah namanya. Titik tetap berubah menjadi item itu juga,
jadi `{{.Name}}` akan mencetak hal yang sama, tetapi `$task.Name` menyatakan dengan jelas nilai mana
yang kamu maksud. Variabel berlaku sampai `{{end}}` dari `range`-nya.

`exercises/43/07-range-variables.go` menjalankan template ini pada tiga tugas, dan menulis halamannya
ke terminal, bukan ke browser, supaya kamu bisa langsung membacanya:

```bash
go run exercises/43/07-range-variables.go
```

Output:

    <ul>
    <li>0: Buy milk
    <form action="/delete/0" method="post"><button type="submit">Delete</button></form></li>
    <li>1: Call Grandma
    <form action="/delete/1" method="post"><button type="submit">Delete</button></form></li>
    <li>2: Water the plants
    <form action="/delete/2" method="post"><button type="submit">Delete</button></form></li>
    </ul>

Sekarang setiap form mengirim indeksnya sendiri di path, yang bisa dibaca handler `POST /delete/{n}`
dengan `r.PathValue("n")`, seperti di Bab 42. Untuk menampilkan posisi mulai dari 1, seperti di
peringkat, template tidak bisa menambahkan 1 ke `$i`. Taruh angkanya di field struct dari kode Go-mu,
sebelum kamu memanggil `Execute`.

## Escape otomatis

Inilah gema dari Bab 42, yang sudah dibuat aman. Ini `exercises/43/04-safe-echo.go`:

```go
// Chapter 43 example: the echo from Chapter 42, made safe with html/template.
// Run with: go run exercises/43/04-safe-echo.go

package main

import (
	"bytes"
	"fmt"
	"html/template"
	"net/http"
)

type echoPage struct {
	Text string
}

const echoText = `<!DOCTYPE html>
<html>
<head>
<meta charset="utf-8">
<title>Echo</title>
</head>
<body>
<p>You said: {{.Text}}</p>
<form action="/echo" method="get">
<p><input type="text" name="text" value="{{.Text}}"></p>
<p><button type="submit">Say it again</button></p>
</form>
</body>
</html>
`

var echoTemplate = template.Must(template.New("echo").Parse(echoText))

func handleEcho(w http.ResponseWriter, r *http.Request) {
	data := echoPage{Text: r.URL.Query().Get("text")}

	var page bytes.Buffer
	err := echoTemplate.Execute(&page, data)
	if err != nil {
		fmt.Println("Template error:", err)
		http.Error(w, "The page could not be built.", http.StatusInternalServerError)
		return
	}

	w.Header().Set("Content-Type", "text/html; charset=utf-8")
	page.WriteTo(w)
}

func main() {
	http.HandleFunc("GET /echo", handleEcho)

	fmt.Println("Server running at http://localhost:8080")
	fmt.Println("Press Ctrl+C to stop it.")

	err := http.ListenAndServe("localhost:8080", nil)
	if err != nil {
		fmt.Println("Server stopped:", err)
	}
}
```

Kirim serangan yang sama seperti tadi, dengan perintah yang sejenis:

Windows:

```bash
curl.exe -G --data-urlencode "text=<script>alert('hello')</script>" http://localhost:8080/echo
```

Ubuntu:

```bash
curl -G --data-urlencode "text=<script>alert('hello')</script>" http://localhost:8080/echo
```

Inilah dua baris body yang memuat teks itu.

Output:

    <p>You said: &lt;script&gt;alert(&#39;hello&#39;)&lt;/script&gt;</p>
    <p><input type="text" name="text" value="&lt;script&gt;alert(&#39;hello&#39;)&lt;/script&gt;"></p>

Handlermu tidak melakukan apa-apa yang khusus. `html/template` mengganti setiap karakter khusus dengan kode yang
browser **tampilkan** dan tidak **jalankan**. Pengunjung melihat teks `<script>alert('hello')</script>` di halaman,
sebagai teks biasa, dan tidak ada kotak yang muncul. Buka
`http://localhost:8080/echo?text=<script>alert('hello')</script>` untuk membandingkannya dengan Bab 42.

Package ini juga tahu di mana posisi setiap celah pada halaman. Lihat baris kedua di atas: nilainya berada di dalam
atribut, di antara `"` dan `"`, tempat `"` akan mengakhirinya. Serangan yang mencoba keluar dari atribut itu juga
di-escape tanda kutipnya.

Output:

    <p><input type="text" name="text" value="&#34; onmouseover=&#34;alert(1)"></p>

## Mengapa bukan text/template

Go punya package kedua dengan fungsi yang hampir sama, `text/template`. Package itu tidak meng-escape apa pun,
karena ditujukan untuk teks yang bukan HTML. `exercises/43/05-text-template-danger.go` memasukkan input yang sama
ke keduanya. Program ini tidak punya server, dan memakai alias import dari Bab 25 karena kedua package bernama
`template`:

```go
// Chapter 43 example: the same input through text/template and html/template.
// This program has no server. It prints both results and stops.
// Run with: go run exercises/43/05-text-template-danger.go

package main

import (
	"fmt"
	htmltemplate "html/template"
	"os"
	texttemplate "text/template"
)

const pageText = "<p>{{.}}</p>\n"

const input = `<script>alert("hello")</script>`

func main() {
	wrong := texttemplate.Must(texttemplate.New("wrong").Parse(pageText))
	right := htmltemplate.Must(htmltemplate.New("right").Parse(pageText))

	fmt.Println("text/template:")
	err := wrong.Execute(os.Stdout, input)
	if err != nil {
		fmt.Println("Error:", err)
	}

	fmt.Println("html/template:")
	err = right.Execute(os.Stdout, input)
	if err != nil {
		fmt.Println("Error:", err)
	}
}
```

Output:

    text/template:
    <p><script>alert("hello")</script></p>
    html/template:
    <p>&lt;script&gt;alert(&#34;hello&#34;)&lt;/script&gt;</p>

Selebihnya kodenya identik, dan import yang salah bisa dikompilasi dan tampak baik-baik saja. Jadi **periksa baris
import: untuk halaman web, harus `html/template`.** Import otomatis di editor bisa memilih yang salah.

## Template dalam file

Template yang lebih dari beberapa baris lebih mudah disunting dalam file tersendiri. File itu harus bisa ditemukan
ketika program berjalan, jadi contoh ini berupa module dengan foldernya sendiri, `exercises/43/06-template-file/`:

    06-template-file/
        go.mod
        main.go
        templates/
            scores.html

`templates/scores.html`:

```html
<!DOCTYPE html>
<html>
<head>
<meta charset="utf-8">
<title>Scores of {{.Player}}</title>
</head>
<body>
<h1>Scores of {{.Player}}</h1>
<ul>
{{range .Scores}}
<li>{{.}}</li>
{{end}}
</ul>
</body>
</html>
```

Di dalam `{{range .Scores}}`, setiap item adalah int biasa, jadi `{{.}}` berarti nilai itu sendiri.

`main.go`:

```go
// Chapter 43 example: a template in its own file.
//
// Run from this folder, because the template path is relative to it:
//   cd exercises/43/06-template-file
//   go run .

package main

import (
	"bytes"
	"fmt"
	"html/template"
	"net/http"
)

type scorePage struct {
	Player string
	Scores []int
}

var scoreTemplate *template.Template

func handleHome(w http.ResponseWriter, r *http.Request) {
	data := scorePage{Player: "Keiko", Scores: []int{40, 25, 70}}

	var page bytes.Buffer
	err := scoreTemplate.Execute(&page, data)
	if err != nil {
		fmt.Println("Template error:", err)
		http.Error(w, "The page could not be built.", http.StatusInternalServerError)
		return
	}

	w.Header().Set("Content-Type", "text/html; charset=utf-8")
	page.WriteTo(w)
}

func main() {
	parsed, err := template.ParseFiles("templates/scores.html")
	if err != nil {
		fmt.Println("Could not read the template:", err)
		fmt.Println("Run this program from its own folder, and check the template.")
		return
	}
	scoreTemplate = parsed

	http.HandleFunc("GET /{$}", handleHome)

	fmt.Println("Server running at http://localhost:8080")
	fmt.Println("Press Ctrl+C to stop it.")

	err = http.ListenAndServe("localhost:8080", nil)
	if err != nil {
		fmt.Println("Server stopped:", err)
	}
}
```

`template.ParseFiles` membaca dan mem-parse file itu, dan mengembalikan template dan error. Kali ini error bisa
terjadi karena alasan di luar kode, jadi `main` memeriksanya, mencetak pesan yang jelas, dan berhenti. Dia tidak
memakai `template.Must`, karena crash adalah cara yang buruk untuk memberi tahu orang bahwa dia berada di folder
yang salah.

**Path-nya relatif terhadap folder tempat program berjalan**, sama seperti file di Bab 31a. Jadi jalankan dari foldernya sendiri:

```bash
cd exercises/43/06-template-file
go run .
```

Untuk kembali ke folder `Go`-mu sesudahnya:

```bash
cd ../../..
```

Coba jalankan dari folder `Go`-mu dengan menyebut nama filenya. Program bisa dikompilasi, karena hanya punya satu file
`.go`, lalu tidak bisa menemukan templatenya:

```bash
go run exercises/43/06-template-file/main.go
```

Output:

    Could not read the template: open templates/scores.html: The system cannot find the path specified.
    Run this program from its own folder, and check the template.

Di Ubuntu, baris pertama diakhiri dengan `no such file or directory`.

Halaman di file ini, seperti semua halaman di buku ini, tidak memakai apa pun dari server lain. Tidak ada stylesheet,
skrip, atau font dari luar. Masing-masing akan berarti satu request ke komputer lain setiap kali seseorang membuka
halamanmu.

::: try-this
Masuk ke `exercises/43/06-template-file`. Tambahkan judul ke `templates/scores.html`, lalu mulai ulang server. File
itu dibaca sekali, di awal, jadi perubahannya tidak muncul sampai kamu memulai ulang.
:::

## PR

Starter PR ada di `exercises/43/homework/`. Masing-masing bisa langsung dijalankan dan menampilkan pengganti.
Tantangannya berupa module, jadi `cd` ke foldernya dan pakai `go run .`.

::: homework
### Soal 1 — Halaman profil

Buka `exercises/43/homework/01-profile.go`. Definisikan struct dengan field `Name`, `City`, dan `Level`. Di
`handleHome`, isi satu dengan nilaimu sendiri, dan berikan ke template. Selesaikan template supaya menampilkan
ketiganya.

### Soal 2 — Daftar tugas

Buka `exercises/43/homework/02-task-list.go`. Tugas-tugasnya ada di slice tingkat package, dan tidak ada yang
mengubahnya. Selesaikan template: tampilkan satu `<li>` per tugas, tambahkan ` (done)` sesudah nama tugas yang sudah
selesai, dan tampilkan `Nothing to do.` ketika slice kosong. Slice itu sendiri yang diberikan ke `Execute`, jadi
`{{range .}}` mengulanginya.

### Soal 3 — Sapaan yang aman

Buka `exercises/43/homework/03-safe-greeting.go`. `GET /greet?name=Keiko` menampilkan `Hello, Keiko!` di halaman HTML.
Pakai template, supaya nama seperti `<b>Keiko</b>` tampil sebagai teks dan bukan tebal. Periksa dengan curl, dan
cari `&lt;` di jawabannya. Nama yang tidak ada atau kosong menjawab dengan status 400.

### Tantangan — Pemain dari file template

Folder: `exercises/43/homework/04-players/`.

Selesaikan `templates/players.html` supaya mendaftar para pemain, dan mengatakannya kalau tidak ada. Lalu selesaikan
`handleHome` di `main.go`. `GET /` menampilkan semua pemain, dan `GET /?min=50` hanya menampilkan pemain dengan skor 50
atau lebih. `min` yang bukan bilangan bulat menjawab dengan status 400. Form di halaman menampilkan `min` yang
diminta.
:::

Buntu atau sudah selesai? Buka [halaman solusi PR](43-html-templates-solutions.html).
