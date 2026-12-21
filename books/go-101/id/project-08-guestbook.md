# Mini-proyek Bagian 9: Buku Tamu

Bab 1 menjanjikan tiga program: game menebak angka, petualangan teks, dan halaman web buku tamu kecil. Kamu sudah membuat dua yang pertama. Inilah yang ketiga: pengunjung
meninggalkan pesan, programmu menyimpannya, dan menampilkannya kepada pengunjung berikutnya. Ini proyek pertama yang kamu buka di browser.

## Apa yang harus dibuat

Server di `http://localhost:8080` dengan dua route:

| Route | Yang dilakukan |
|------|----------------|
| `GET /` | Menampilkan semua pesan, yang terlama lebih dulu, dan form. |
| `POST /messages` | Memeriksa form, menyimpan pesan, dan melakukan redirect ke `/`. |

Aturannya:

- Pesan punya nama dan teks. Spasi di sekitarnya dipangkas.
- Nama paling banyak 40 karakter, dan teks paling banyak 500. Keduanya tidak boleh kosong.
- Form yang buruk mendapat status 400. Halaman menampilkan form lagi, dengan pesan yang mengatakan apa yang salah, dan dengan isian pengunjung tetap ada di kotaknya.
- Form yang baik mendapat status 303, lalu browser meminta `/`.
- Pesan disimpan ke `messages.json`, dan masih ada setelah server dimulai ulang.
- `<script>` di dalam pesan tampil sebagai teks.

Server yang sudah selesai, dari jalan yang sebenarnya. Baris-baris ini dari halaman sesudah tiga pesan, dan yang terakhir adalah percobaan menyerangnya.

Output:

    <p><strong>Keiko</strong> wrote:</p>
    <p class="text">Hello there</p>
    <p><strong>Arif</strong> wrote:</p>
    <p class="text">Nice page</p>
    <p><strong>&lt;script&gt;alert(&#34;hello&#34;)&lt;/script&gt;</strong> wrote:</p>
    <p class="text">&lt;script&gt;alert(&#34;hello&#34;)&lt;/script&gt;</p>

Response untuk form yang baik dan beberapa yang buruk:

Windows:

```bash
curl.exe -i -d "name=Keiko&text=Hello there" http://localhost:8080/messages
```

Ubuntu:

```bash
curl -i -d "name=Keiko&text=Hello there" http://localhost:8080/messages
```

Output:

    HTTP/1.1 303 See Other
    Location: /

Windows:

```bash
curl.exe -i -d "name=&text=x" http://localhost:8080/messages
```

Ubuntu:

```bash
curl -i -d "name=&text=x" http://localhost:8080/messages
```

Output:

    HTTP/1.1 400 Bad Request
    <p class="error">Please enter your name.</p>

Windows:

```bash
curl.exe -i -d "name=Keiko&text=" http://localhost:8080/messages
```

Ubuntu:

```bash
curl -i -d "name=Keiko&text=" http://localhost:8080/messages
```

Output:

    HTTP/1.1 400 Bad Request
    <p class="error">Please enter a message.</p>

Windows:

```bash
curl.exe -i http://localhost:8080/messages
```

Ubuntu:

```bash
curl -i http://localhost:8080/messages
```

Output:

    HTTP/1.1 405 Method Not Allowed
    Allow: POST

    Method Not Allowed

Dua request lagi, satu dengan teks sepanjang 501 karakter dan satu dengan nama sepanjang 41 karakter, memberikan baris-baris ini.

Output:

    <p class="error">The message can have at most 500 characters.</p>
    <p class="error">The name can have at most 40 characters.</p>

`messages.json` yang rusak menghentikan server di awal.

Output:

    Could not load the messages: messages.json is not valid: invalid character 'o' looking for beginning of object key string
    Fix or remove the file, then start the server again.

## Susunan file

Proyek ini berupa module dengan satu package buatanmu sendiri, seperti di Bagian 6. Kedua versi ada di `projects/08-guestbook/`:

    starter/
        go.mod
        main.go
        guestbook/
            guestbook.go
        templates/
            home.html
    finished/
        go.mod
        main.go
        guestbook/
            guestbook.go
        templates/
            home.html

Untuk mengerjakan starter, masuk ke foldernya dan pakai `go run .`:

```bash
cd projects/08-guestbook/starter
go run .
```

Untuk menjalankan versi yang sudah selesai:

```bash
cd projects/08-guestbook/finished
go run .
```

Untuk kembali ke folder `Go`-mu sesudahnya:

```bash
cd ../../..
```

Kedua path di program ini relatif terhadap folder tempat dia berjalan: dia membaca `templates/home.html`, serta membaca dan menulis `messages.json`. File data muncul di sebelah
`main.go` saat pesan pertama disimpan. Hapus untuk memulai dengan buku kosong. Menjalankan dari folder lain memberikan ini.

Output:

    Could not read the template: open templates/home.html: The system cannot find the path specified.
    Run this program from its own folder, and check the template.

Di Ubuntu, baris pertama diakhiri dengan `no such file or directory`.

Menyebut nama file dari folder `Go`-mu gagal lebih awal, karena alasan di Bab 25. Program berhenti dengan error yang memuat `package guestbookapp/guestbook is not in std`.

Starter bisa langsung dijalankan. `main.go` sudah selesai, jadi baca dulu. Halamannya menampilkan form dan baris `TODO` di tempat pesan-pesan seharusnya berada. Mengirim
form mendapat status 400, dengan baris `TODO: NewMessage is not written yet.` di halaman. TODO-nya ada di `guestbook/guestbook.go` dan `templates/home.html`. Jalankan
`go vet ./...` di folder yang sama untuk memeriksa kedua package.

## Bahan untuk membuatnya

`main.go` mengetahui soal web dan tidak tahu apa-apa tentang aturan. Package `guestbook` mengetahui aturan dan file, dan tidak tahu apa-apa tentang web. Package itu bisa dipakai
oleh program terminal tanpa perubahan. Ini `finished/main.go`, yang juga dimiliki starter:

```go
// Guestbook -- main (finished).
//
// Run from this folder, because the template and the data file are relative to
// it:
//   cd projects/08-guestbook/finished
//   go run .

package main

import (
	"bytes"
	"fmt"
	"html/template"
	"net/http"

	"guestbookapp/guestbook"
)

const templateFile = "templates/home.html"
const dataFile = "messages.json"

// homeData is everything the template needs.
type homeData struct {
	Error    string
	Name     string
	Text     string
	Messages []guestbook.Message
}

var homeTemplate *template.Template
var book *guestbook.Book

// showHome builds the page in memory, and sends it only if that worked.
func showHome(w http.ResponseWriter, status int, data homeData) {
	data.Messages = book.Messages()

	var page bytes.Buffer
	err := homeTemplate.Execute(&page, data)
	if err != nil {
		fmt.Println("Template error:", err)
		http.Error(w, "The page could not be built.", http.StatusInternalServerError)
		return
	}

	w.Header().Set("Content-Type", "text/html; charset=utf-8")
	w.WriteHeader(status)
	page.WriteTo(w)
}

func handleHome(w http.ResponseWriter, r *http.Request) {
	showHome(w, http.StatusOK, homeData{})
}

func handleAdd(w http.ResponseWriter, r *http.Request) {
	name := r.FormValue("name")
	text := r.FormValue("text")

	message, err := guestbook.NewMessage(name, text)
	if err != nil {
		// Show the form again, with what the visitor typed.
		data := homeData{Error: err.Error(), Name: name, Text: text}
		showHome(w, http.StatusBadRequest, data)
		return
	}

	err = book.Add(message)
	if err != nil {
		fmt.Println("Save error:", err)
		http.Error(w, "The message could not be saved.", http.StatusInternalServerError)
		return
	}

	http.Redirect(w, r, "/", http.StatusSeeOther)
}

func main() {
	parsed, err := template.ParseFiles(templateFile)
	if err != nil {
		fmt.Println("Could not read the template:", err)
		fmt.Println("Run this program from its own folder, and check the template.")
		return
	}
	homeTemplate = parsed

	opened, err := guestbook.Open(dataFile)
	if err != nil {
		fmt.Println("Could not load the messages:", err)
		fmt.Println("Fix or remove the file, then start the server again.")
		return
	}
	book = opened

	http.HandleFunc("GET /{$}", handleHome)
	http.HandleFunc("POST /messages", handleAdd)

	fmt.Println("Guestbook running at http://localhost:8080")
	fmt.Println("Press Ctrl+C to stop it.")

	err = http.ListenAndServe("localhost:8080", nil)
	if err != nil {
		fmt.Println("Server stopped:", err)
	}
}
```

Package `guestbook` membutuhkan:

- `Message`, struct dengan field `Name` dan `Text`.
- `NewMessage(name, text)`, yang memangkas, memeriksa, dan mengembalikan `Message` dan error. Pesan error-nya ditulis untuk pengunjung, karena `main.go` menampilkannya di halaman.
- `Book`, struct dengan `sync.Mutex`, nama file, dan slice berisi pesan.
- `Open(filename)`, yang mengembalikan `*Book` dan error, dengan file yang tidak ada memberikan buku kosong.
- `(b *Book) Messages()`, yang mengembalikan salinan pesan-pesan.
- `(b *Book) Add(message)`, yang menyimpan lebih dulu dan mempertahankan slice baru hanya kalau penyimpanan berhasil.

## Petunjuk

- Seperti di Bab 38, mutex menjadi field dari `Book`, di sebelah data yang dilindunginya, dan kamu menulis `b.mu.Lock()`. Method-nya butuh receiver pointer. Dengan receiver nilai, setiap
  pemanggilan akan menyalin lock-nya, dan `go vet` melaporkan `Messages passes lock by value`.
- `Message` punya field yang diekspor, yang sedikit melanggar saran di Bab 30. `encoding/json` dan `html/template` hanya bisa melihat field yang diekspor, jadi tidak ada pilihan
  lain. `Book` menjaga field-nya tetap privat, jadi slice hanya bisa dicapai lewat method-nya, dan di sanalah aturannya berada.
- `NewMessage` tidak menyentuh buku, jadi tidak butuh lock. `main.go` memanggilnya lebih dulu, dan begitulah dia bisa membedakan kesalahan pengunjung (400) dari masalah disk (500).
- Hitung karakter dengan `utf8.RuneCountInString`, supaya nama dalam alfabet lain tidak diukur dalam byte.
- Error dari `NewMessage` diawali huruf kapital dan diakhiri titik, yang sengaja melanggar aturan di Bab 33: error itu
  ditampilkan di halaman sebagai kalimat untuk pengunjung.
- Di template, `{{range .Messages}}` punya `{{else}}` untuk kasus kosong. Pesan di dalam `<p>` akan kehilangan akhir barisnya, jadi blok `<style>` kecil di template mengatur
  `white-space: pre-wrap` pada kelas `text`, yang mempertahankannya. Semuanya ada di halaman itu sendiri, tanpa stylesheet dari luar.
- Nilai form kembali ke halaman saat ada error. Itu aman, karena template juga meng-escape-nya di sana.

## Tantangan lebih besar (opsional)

- **Terbaru lebih dulu.** Pakai `slices.Reverse` pada salinan di `Messages`.
- **Batas.** Tolak pesan baru begitu buku memuat 1000, karena seluruh file ditulis ulang setiap kali menyimpan.
- **Hitungan.** Tampilkan `3 messages` di atas, memakai `{{len .Messages}}` di template.
- **Testing.** Tulis `guestbook/guestbook_test.go`, seperti di Bab 34 dan 34a: test berbentuk tabel untuk `NewMessage`, dan test yang membuka buku di `t.TempDir()`,
  menambah satu pesan, lalu membukanya lagi. Jalankan `go test` di folder `guestbook`. Test-nya tidak butuh web, begitu juga package-nya.

Tidak ada yang wajib supaya proyek ini selesai.

## Selesai?

Ketika sebuah pesan bertahan setelah server dimulai ulang, form kosong mendapat error yang berguna, memuat ulang halaman sesudah mengirim tidak mengirim pesan dua kali, dan
`<script>` tampil sebagai teks, buku tamumu selesai. Itu yang terakhir dari tiga program yang dijanjikan Bab 1. Proyek berikutnya adalah [Papan Skor
Web](project-web-scoreboard.html), yang menyatukan bagian ini.
