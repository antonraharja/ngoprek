# 43. Template HTML — Solusi PR

File solusi `.go` ada di `exercises/43/homework/solutions/`. Tantangannya berupa module, jadi masuk ke foldernya untuk
menjalankannya:

```bash
cd exercises/43/homework/solutions/04-players
go run .
```

## Soal 1 — Halaman profil

**Soal.** Tampilkan tiga field struct di halaman.

**Cara berpikir.** Field butuh huruf kapital, karena package template harus melihatnya. Struct bisa dibuat di dalam
handler. Satu `{{.Field}}` untuk setiap nilai, dan judul juga bisa memakai salah satunya. Struct yang memuat int tidak
butuh konversi: template mencetaknya.

**Solusi yang dikerjakan.**

```go
package main

import (
	"bytes"
	"fmt"
	"html/template"
	"net/http"
)

type profile struct {
	Name  string
	City  string
	Level int
}

const profileText = `<!DOCTYPE html>
<html>
<head>
<meta charset="utf-8">
<title>Profile of {{.Name}}</title>
</head>
<body>
<h1>{{.Name}}</h1>
<p>City: {{.City}}</p>
<p>Level: {{.Level}}</p>
</body>
</html>
`

var profileTemplate = template.Must(template.New("profile").Parse(profileText))

func handleHome(w http.ResponseWriter, r *http.Request) {
	data := profile{Name: "Keiko", City: "Bandung", Level: 7}

	var page bytes.Buffer
	err := profileTemplate.Execute(&page, data)
	if err != nil {
		fmt.Println("Template error:", err)
		http.Error(w, "The page could not be built.", http.StatusInternalServerError)
		return
	}

	w.Header().Set("Content-Type", "text/html; charset=utf-8")
	page.WriteTo(w)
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

Inilah baris body yang memuat datanya.

Output:

    <title>Profile of Keiko</title>
    <h1>Keiko</h1>
    <p>City: Bandung</p>
    <p>Level: 7</p>

**Kesalahan umum.**

- Field huruf kecil. Compiler menerimanya, dan halamannya gagal ketika dijalankan.
- Menulis `{{Name}}` tanpa titik. Go berhenti di awal dengan `function "Name" not defined`, karena kata tanpa titik
  adalah nama fungsi.
- Mengimpor `text/template`. Semuanya tampak benar sampai teks pengunjung sampai ke sana.

## Soal 2 — Daftar tugas

**Soal.** Daftar dengan tanda pada tugas yang selesai, dan pesan untuk daftar kosong.

**Cara berpikir.** `Execute` menerima slice itu sendiri, jadi titik adalah slice-nya, dan `{{range .}}` mengulanginya.
Di dalam range, titik adalah satu tugas. `{{if .Done}}` menambahkan teks ekstra, dan butuh `{{end}}`-nya sendiri.
`{{else}}` milik range, dan muncul sebelum `{{end}}` milik range.

**Solusi yang dikerjakan.**

```go
package main

import (
	"bytes"
	"fmt"
	"html/template"
	"net/http"
)

type task struct {
	Name string
	Done bool
}

var tasks = []task{
	{Name: "Install Go", Done: true},
	{Name: "Write a server", Done: true},
	{Name: "Finish this homework", Done: false},
}

const tasksText = `<!DOCTYPE html>
<html>
<head>
<meta charset="utf-8">
<title>Tasks</title>
</head>
<body>
<h1>Tasks</h1>
<ul>
{{range .}}
<li>{{.Name}}{{if .Done}} (done){{end}}</li>
{{else}}
<li>Nothing to do.</li>
{{end}}
</ul>
</body>
</html>
`

var tasksTemplate = template.Must(template.New("tasks").Parse(tasksText))

func handleHome(w http.ResponseWriter, r *http.Request) {
	var page bytes.Buffer
	err := tasksTemplate.Execute(&page, tasks)
	if err != nil {
		fmt.Println("Template error:", err)
		http.Error(w, "The page could not be built.", http.StatusInternalServerError)
		return
	}

	w.Header().Set("Content-Type", "text/html; charset=utf-8")
	page.WriteTo(w)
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

Inilah daftar di body, dengan baris kosong dilewatkan.

Output:

    <li>Install Go (done)</li>
    <li>Write a server (done)</li>
    <li>Finish this homework</li>

Handler hanya membaca `tasks`, dan tidak ada yang pernah mengubahnya, jadi mereka bisa berbagi dengan aman. Bab 44
menjelaskan apa yang berubah ketika handler mengubah data bersama.

**Kesalahan umum.**

- Menulis `{{.Tasks}}`. Titik di sini sudah berupa slice, dan slice tidak punya field.
- Lupa `{{end}}`. Go berhenti di awal dengan `unexpected EOF`.

## Soal 3 — Sapaan yang aman

**Soal.** Tampilkan nama dari pengunjung di halaman HTML, dengan aman.

**Cara berpikir.** Ini handler dari PR Bab 42 dengan template sebagai ganti `fmt.Fprintf`. Pemeriksaannya tetap sama.
Tidak ada yang perlu di-escape dengan tangan, karena package itu yang melakukannya. Jawabannya sekarang berupa HTML,
jadi `Content-Type` berubah.

**Solusi yang dikerjakan.**

```go
package main

import (
	"bytes"
	"fmt"
	"html/template"
	"net/http"
)

type greetPage struct {
	Name string
}

const greetText = `<!DOCTYPE html>
<html>
<head>
<meta charset="utf-8">
<title>Hello</title>
</head>
<body>
<p>Hello, {{.Name}}!</p>
</body>
</html>
`

var greetTemplate = template.Must(template.New("greet").Parse(greetText))

func handleGreet(w http.ResponseWriter, r *http.Request) {
	name := r.URL.Query().Get("name")
	if name == "" {
		http.Error(w, "Please give a name.", http.StatusBadRequest)
		return
	}

	var page bytes.Buffer
	err := greetTemplate.Execute(&page, greetPage{Name: name})
	if err != nil {
		fmt.Println("Template error:", err)
		http.Error(w, "The page could not be built.", http.StatusInternalServerError)
		return
	}

	w.Header().Set("Content-Type", "text/html; charset=utf-8")
	page.WriteTo(w)
}

func main() {
	http.HandleFunc("GET /greet", handleGreet)

	fmt.Println("Server running at http://localhost:8080")
	fmt.Println("Press Ctrl+C to stop it.")

	err := http.ListenAndServe("localhost:8080", nil)
	if err != nil {
		fmt.Println("Server stopped:", err)
	}
}
```

Baris yang memuat nama, untuk dua request:

Windows:

```bash
curl.exe "http://localhost:8080/greet?name=Keiko"
```

Ubuntu:

```bash
curl "http://localhost:8080/greet?name=Keiko"
```

Output:

    <p>Hello, Keiko!</p>

Windows:

```bash
curl.exe -G --data-urlencode "name=<b>Keiko</b>" http://localhost:8080/greet
```

Ubuntu:

```bash
curl -G --data-urlencode "name=<b>Keiko</b>" http://localhost:8080/greet
```

Output:

    <p>Hello, &lt;b&gt;Keiko&lt;/b&gt;!</p>

**Kesalahan umum.**

- Memakai `template.HTML(name)` untuk menghentikan escape karena nama tampak salah. Tipe itu menyuruh package memercayai
  nilainya, yang mematikan perlindungannya.
- Meng-escape nama sendiri juga. Package itu akan meng-escape hasil escape-mu, dan pengunjung akan melihat `&lt;`.

## Tantangan — Pemain dari file template

**Soal.** Saring daftar baca-saja dengan nilai dari query string, dengan template di dalam file.

**Cara berpikir.** Tidak ada `min` sama sekali itu boleh, jadi hanya nilai yang ada yang diubah. Slice baru menyimpan
pemain yang ditampilkan, sehingga `allPlayers` tetap seperti semula. Itu penting: para handler berbagi `allPlayers`, jadi
mereka tidak boleh mengubahnya. `shown` yang kosong membuat `{{else}}` di template berjalan ketika tidak ada yang lolos.

Form menyimpan `min` pengunjung sebagai string dan menampilkannya lagi. Nilai itu sudah diperiksa saat itu, dan
template akan meng-escape-nya juga.

**Solusi yang dikerjakan.** `templates/players.html`:

```html
<!DOCTYPE html>
<html>
<head>
<meta charset="utf-8">
<title>Players</title>
</head>
<body>
<h1>Players</h1>
<form action="/" method="get">
<p><label>Lowest score: <input type="text" name="min" value="{{.Min}}"></label></p>
<p><button type="submit">Filter</button></p>
</form>
<ul>
{{range .Players}}
<li>{{.Name}}: {{.Score}}</li>
{{else}}
<li>No player has that many points.</li>
{{end}}
</ul>
</body>
</html>
```

`main.go`:

```go
package main

import (
	"bytes"
	"fmt"
	"html/template"
	"net/http"
	"strconv"
)

type player struct {
	Name  string
	Score int
}

type playersPage struct {
	Min     string
	Players []player
}

// Nothing changes this slice, so the handlers can share it.
var allPlayers = []player{
	{Name: "Keiko", Score: 70},
	{Name: "Arif", Score: 45},
	{Name: "Ada", Score: 90},
}

var playersTemplate *template.Template

func handleHome(w http.ResponseWriter, r *http.Request) {
	minText := r.URL.Query().Get("min")

	lowest := 0
	if minText != "" {
		number, err := strconv.Atoi(minText)
		if err != nil {
			http.Error(w, "min must be a whole number.", http.StatusBadRequest)
			return
		}
		lowest = number
	}

	shown := []player{}
	for _, p := range allPlayers {
		if p.Score >= lowest {
			shown = append(shown, p)
		}
	}

	data := playersPage{Min: minText, Players: shown}

	var page bytes.Buffer
	err := playersTemplate.Execute(&page, data)
	if err != nil {
		fmt.Println("Template error:", err)
		http.Error(w, "The page could not be built.", http.StatusInternalServerError)
		return
	}

	w.Header().Set("Content-Type", "text/html; charset=utf-8")
	page.WriteTo(w)
}

func main() {
	parsed, err := template.ParseFiles("templates/players.html")
	if err != nil {
		fmt.Println("Could not read the template:", err)
		fmt.Println("Run this program from its own folder, and check the template.")
		return
	}
	playersTemplate = parsed

	http.HandleFunc("GET /{$}", handleHome)

	fmt.Println("Server running at http://localhost:8080")
	fmt.Println("Press Ctrl+C to stop it.")

	err = http.ListenAndServe("localhost:8080", nil)
	if err != nil {
		fmt.Println("Server stopped:", err)
	}
}
```

Hasilnya, hanya dengan baris daftar dari body:

Windows:

```bash
curl.exe http://localhost:8080/
```

Ubuntu:

```bash
curl http://localhost:8080/
```

Output:

    <li>Keiko: 70</li>
    <li>Arif: 45</li>
    <li>Ada: 90</li>

Windows:

```bash
curl.exe "http://localhost:8080/?min=50"
```

Ubuntu:

```bash
curl "http://localhost:8080/?min=50"
```

Output:

    <li>Keiko: 70</li>
    <li>Ada: 90</li>

Windows:

```bash
curl.exe "http://localhost:8080/?min=1000"
```

Ubuntu:

```bash
curl "http://localhost:8080/?min=1000"
```

Output:

    <li>No player has that many points.</li>

Windows:

```bash
curl.exe -i "http://localhost:8080/?min=abc"
```

Ubuntu:

```bash
curl -i "http://localhost:8080/?min=abc"
```

Output:

    HTTP/1.1 400 Bad Request
    min must be a whole number.

**Kesalahan umum.**

- Menjalankan `go run main.go` dari folder lain, dan mendapat error tentang template. Masuk ke foldernya dulu.
- Menganggap `min` yang kosong sebagai error. Maka halaman biasa di `/` memberikan status 400.
- Menghapus item dari `allPlayers` untuk menyaringnya. Request berikutnya akan melihat lebih sedikit pemain, dan para
  handler akan mengubah data bersama.
