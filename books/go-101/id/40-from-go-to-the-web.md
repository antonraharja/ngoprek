# 40. Dari Go ke web

Sampai sekarang, setiap program yang kamu tulis berjalan di terminal, mengerjakan tugasnya, lalu
berhenti. Server web berbeda. Dia dimulai, menunggu, menjawab siapa pun yang bertanya, dan terus
menunggu sampai kamu menghentikannya. Bagian ini membuat server web dengan standard library Go, dan
Bagian 10 mengubahnya menjadi aplikasi sungguhan. Tidak ada yang perlu dipasang, karena semuanya sudah menjadi bagian dari Go.

Go-nya sudah kamu kenal. Hanya pekerjaannya yang baru.

## Browser dan server

Ada dua program yang terlibat ketika kamu membuka halaman web:

- **Browser** (Edge, Chrome, Firefox) adalah program di depanmu. Dia meminta halaman dan
  menampilkannya.
- **Server** adalah program yang menunggu permintaan itu dan menjawabnya. Server bisa berada di
  benua lain, atau di komputermu sendiri.

Permintaan itu disebut **request**, dan jawabannya disebut **response**. Setiap request mendapat
satu response, lalu pertukaran itu selesai. Aturan penulisan keduanya disebut **HTTP**.

Sebuah request kira-kira berbunyi:

    GET /about

**`GET`** adalah **method** HTTP, yaitu jenis request-nya. `GET` berarti "berikan ini kepadaku".
`/about` adalah **path**, yaitu hal yang diminta. Sebuah response mengatakan bagaimana hasilnya,
lalu memberikan isinya:

    200 OK

    This is the about page.

## URL, localhost, dan port

Kamu mengetik **URL** di bilah alamat browser. Ini salah satunya, per bagian:

    http://localhost:8080/about

| Bagian | Arti |
|--------|------|
| `http://` | Pakai aturan HTTP. |
| `localhost` | Komputer yang dihubungi. |
| `8080` | Port di komputer itu. |
| `/about` | Path yang diminta. |

**`localhost`** adalah nama khusus yang selalu berarti *komputer ini*. Request ke `localhost` tidak
pernah keluar dari mesinmu, jadi ini tempat yang baik untuk belajar.

Sebuah komputer bisa menjalankan banyak server sekaligus, jadi masing-masing mendengarkan di
**port** yang bernomor. Port seperti nomor pintu di sebuah gedung: `localhost` adalah gedungnya, dan
`8080` adalah pintunya. Situs web biasa memakai port 80 untuk `http://` atau 443 untuk `https://`, yaitu HTTP dengan enkripsi, dan browser tidak menampilkannya di alamat. Untuk latihan, programmer biasanya memilih angka seperti 8080.

## Status code

Baris pertama setiap response berisi **status code**, angka yang mengatakan bagaimana hasil request
itu. Berikut yang dipakai buku ini:

| Kode | Nama | Arti |
|------|------|------|
| 200 | OK | Berhasil. Ini isinya. |
| 303 | See Other | Pergi dan mintalah alamat lain ini. |
| 400 | Bad Request | Request-nya mengandung kesalahan. |
| 404 | Not Found | Tidak ada apa-apa di path ini. |
| 405 | Method Not Allowed | Path ini ada, tetapi tidak untuk method ini. |
| 500 | Internal Server Error | Server sendiri mengalami masalah. |

Kode yang diawali 2 berarti semuanya baik, 3 berarti "lihat ke tempat lain", 4 berarti request-nya
yang salah, dan 5 berarti server-nya yang salah. Memilih kode yang tepat adalah bagian dari menulis
server, karena error sebaiknya mengatakan siapa yang salah.

## Server terkecil

Ini `exercises/40/01-smallest-server.go`:

```go
// Chapter 40 example: the smallest web server.
// Run with: go run exercises/40/01-smallest-server.go
// Then open http://localhost:8080 in a browser. Press Ctrl+C to stop it.

package main

import (
	"fmt"
	"net/http"
)

func handleHome(w http.ResponseWriter, r *http.Request) {
	fmt.Fprintln(w, "Hello from Go!")
}

func main() {
	http.HandleFunc("/", handleHome)

	fmt.Println("Server running at http://localhost:8080")
	fmt.Println("Press Ctrl+C to stop it.")

	err := http.ListenAndServe("localhost:8080", nil)
	if err != nil {
		fmt.Println("Server stopped:", err)
	}
}
```

Jalankan dari folder `Go`-mu, seperti biasa:

```bash
go run exercises/40/01-smallest-server.go
```

Program itu mencetak dua baris.

Output:

    Server running at http://localhost:8080
    Press Ctrl+C to stop it.

Lalu tidak terjadi apa-apa lagi, dan prompt tidak kembali. **Itu benar.** Program tidak macet. Dia
sedang menunggu request, dan tidak selesai dengan sendirinya.

Sekarang buka browser, dan ketik ini di bilah alamat:

    http://localhost:8080

Halamannya berbunyi `Hello from Go!`.

::: note
Saat pertama kali kamu menjalankan server, Windows mungkin menampilkan jendela firewall yang
menanyakan apakah server boleh diizinkan. Server ini hanya mendengarkan di `localhost`, jadi tidak
butuh akses lewat firewall. Kamu boleh memilih untuk tidak mengizinkannya, dan halamannya tetap berjalan di browsermu. Ubuntu tidak menyalakan firewall secara bawaan, jadi tidak ada jendela seperti itu.
:::

## Menghentikannya

Klik di terminal tempat server berjalan, lalu tekan **Ctrl + C**. Prompt kembali, dan `go run`
mungkin mencetak satu baris pendek tentang bagaimana program berakhir. Di Ubuntu, barisnya `signal: interrupt`. Baris itu normal. Muat ulang
halaman di browser sekarang, dan browser mengatakan tidak bisa terhubung, karena tidak ada lagi yang
menjawab.

Setiap kali kamu mengubah kode, hentikan server dan jalankan lagi. Program yang sedang berjalan
tidak tahu bahwa filenya berubah.

## Apa yang dilakukan setiap bagian

**`func handleHome(w http.ResponseWriter, r *http.Request)`** adalah fungsi biasa dengan dua
parameter. Fungsi dengan parameter persis seperti ini disebut **handler**. Kamu tidak memanggilnya
sendiri. Server memanggilnya sekali untuk setiap request, dan menjalankan setiap request di
goroutine-nya sendiri, seperti di Bab 36. Dua pengunjung bisa dilayani pada waktu yang sama. Bab 44
menunjukkan apa artinya itu bagi data yang dipakai bersama oleh handler.

- `r` adalah pointer ke struct yang menjelaskan **r**equest: method, path, dan sebagainya.
- `w` adalah tempat kamu menulis (**w**rite) response.

**`fmt.Fprintln(w, "Hello from Go!")`** adalah `fmt.Println` dengan satu perubahan. `F` tambahan
berarti dia menulis ke tempat yang kamu sebut lebih dulu, di sini `w`, bukan ke terminal. `w` adalah
nilai interface, seperti di Bab 29, itulah sebabnya `fmt` bisa menulis ke sana tanpa tahu apa-apa
tentang web.

**`http.HandleFunc("/", handleHome)`** menghubungkan path dengan handler. Kamu memberikan nama
fungsinya tanpa `()`, seperti pada `slices.SortFunc`, karena server akan memanggilnya nanti. Pola
`"/"` cocok dengan semua path, jadi `/anything` mendapat jawaban yang sama. Bab 41 mengubah itu.

**`http.ListenAndServe("localhost:8080", nil)`** memulai server. Fungsi ini tidak kembali selama
server berjalan, dan itulah sebabnya program tidak selesai. Dia hanya kembali kalau ada yang salah,
jadi kalau baris berikutnya berjalan, ada error yang perlu dilaporkan. `nil` berarti memakai route
yang disiapkan `http.HandleFunc`.

## Mengapa `localhost:8080`

Alamat ini punya dua bagian: jaringan mana yang didengarkan, dan port-nya. `"localhost:8080"` berarti
hanya program di komputermu sendiri yang bisa terhubung. Tidak ada orang di Wi-Fi atau di sekolahmu
yang bisa mencapainya.

Di tempat lain kamu akan melihat contoh yang menulis `":8080"`, tanpa apa pun di depan titik dua. Itu
mendengarkan di semua jaringan yang terhubung ke komputer, jadi komputer lain mungkin bisa mencapai
programmu. Selama kamu belajar, servermu akan mengandung kesalahan, seperti semua program pertama,
jadi simpan di tempat yang hanya bisa kamu capai. Semua program di buku ini memakai `localhost`.

## Ketika port sudah dipakai

Hanya satu program dalam satu waktu yang bisa mendengarkan di sebuah port. Jalankan server di terminal
kedua selagi yang pertama masih berjalan, dan server itu langsung berhenti. Kamu bisa membuka terminal
kedua dengan tombol **+** di panel terminal VS Code.

Output:

    Server running at http://localhost:8080
    Press Ctrl+C to stop it.
    Server stopped: listen tcp 127.0.0.1:8080: bind: Only one usage of each socket address (protocol/network address/port) is normally permitted.

Di Ubuntu, akhir pesan sesudah `bind:` adalah `address already in use`. Artinya sama.

Dua baris pertama tercetak sebelum server mencoba dimulai. Baris ketiga adalah error dari
`ListenAndServe`, itulah sebabnya error ini layak diperiksa: tanpa pemeriksaan itu, program akan
berakhir tanpa penjelasan. `127.0.0.1` adalah angka yang diwakili oleh `localhost`.

Inilah yang harus dilakukan:

1. Cari terminal lain yang masih menjalankan server, lalu tekan **Ctrl + C** di sana. Ini hampir selalu
   jawabannya.
2. Kalau tidak menemukannya, tutup VS Code sepenuhnya dan buka lagi. Itu mengakhiri program-program di
   terminalnya.
3. Kalau program lain di komputermu memakai port itu, ubah `8080` menjadi `8081` di kodemu, di kedua
   tempat, dan pakai angka itu di browser.

## Melihat request

`exercises/40/02-see-the-request.go` punya satu handler, yang melaporkan setiap request di dua tempat:

```go
func handleAll(w http.ResponseWriter, r *http.Request) {
	fmt.Printf("Request: %s %q\n", r.Method, r.URL.Path)
	fmt.Fprintf(w, "You sent %s for the path %s\n", r.Method, r.URL.Path)
}
```

`fmt.Printf` ditujukan ke terminal, untukmu. `fmt.Fprintf` ditujukan ke `w`, untuk pengunjung.
`r.Method` dan `r.URL.Path` adalah field dari request. Buka `http://localhost:8080/some/page`, dan
browser menampilkan baris ini.

Output:

    You sent GET for the path /some/page

Terminalnya mungkin menampilkan lebih banyak dari yang kamu kira.

Output:

    Request: GET "/some/page"
    Request: GET "/favicon.ico"

Kamu meminta satu halaman, dan ada dua request. Browser meminta `/favicon.ico`, gambar kecil di tab,
dengan sendirinya. Server menerima request yang tidak kamu rencanakan, dan ini yang pertama. Browser
mengingat jawabannya untuk sementara, jadi baris kedua mungkin tidak muncul pada setiap muat ulang.

::: try-this
Selagi `02-see-the-request.go` berjalan, buka tiga path berbeda di browser, seperti `/`, `/hello`, dan
`/a/b/c`. Lalu hentikan server, dan muat ulang halamannya untuk melihat apa kata browser.
:::

## Bertanya tanpa browser

Browser menyembunyikan status code dan **header**, baris-baris tambahan berisi fakta tentang response yang dijelaskan di bawah. Perintah bernama `curl` mengirim satu request dan mencetak seluruh response. Windows 11 menyertakannya sebagai `curl.exe`. Di Ubuntu namanya `curl`, dan kalau terminal mengatakan perintahnya tidak ditemukan, pasang dengan `sudo apt install curl`. Selagi server berjalan, buka terminal kedua dan ketik baris untuk sistemmu.

Windows:

```bash
curl.exe -i http://localhost:8080/
```

Ubuntu:

```bash
curl -i http://localhost:8080/
```

`-i` menyertakan status dan header. Dengan `01-smallest-server.go`, response-nya seperti ini.

Output:

    HTTP/1.1 200 OK
    Date: Wed, 04 Nov 2026 18:24:43 GMT
    Content-Length: 15
    Content-Type: text/plain; charset=utf-8

    Hello from Go!

Baris pertama adalah status. Baris-baris berikutnya adalah **header**, yaitu fakta tentang response
itu. Setelah satu baris kosong, ada **body**, yaitu isinya sendiri. Tanggalmu akan berbeda. Go mengisi
header itu tanpa diminta.

::: warn
Di PowerShell, ketik `curl.exe` secara lengkap. Nama pendek `curl` mungkin menjalankan perintah lain,
dengan opsi yang berbeda. Di Ubuntu, `curl` adalah perintah yang sebenarnya, jadi ketik tanpa `.exe`.
:::

## Bagaimana yang kamu ketahui dipakai di server

Tidak ada bagian lain dari buku ini yang menggantikan apa yang sudah kamu pelajari. Semuanya punya
tempat:

| Yang kamu pelajari | Di server |
|--------------------|-----------|
| Fungsi (Bab 21) | Setiap path dijawab oleh fungsi handler. |
| Error (Bab 21a) | Error menentukan status yang diterima pengunjung. |
| `if` dan `switch` (Bab 16) | Periksa request, lalu pilih response. |
| Atoi (Bab 21a) | Semua isi request datang sebagai teks. |
| Slice dan map (Bab 22, 23) | Daftar pesan, atau daftar pemain. |
| Struct (Bab 26) | Satu pesan, satu pemain, satu halaman data. |
| Pointer (Bab 27) | `r` adalah pointer, dan dia membagi satu request. |
| Interface (Bab 29) | `w` adalah interface, dan banyak hal bisa ditulisi. |
| Package (Bab 25) | `net/http`, dan package-mu sendiri untuk aturannya. |
| Tipe kecil (Bab 30) | Tipe yang melindungi datanya, dan handler yang memakainya. |
| File (Bab 31) | Data yang bertahan setelah server dimulai ulang. |
| Error secara mendalam (Bab 33) | Membungkus error, dan memilih status darinya. |
| Goroutine (Bab 36) | Setiap request berjalan di goroutine-nya sendiri. |
| Mutex (Bab 38) | Data yang dipakai bersama dan diubah oleh banyak request. |

## PR

Starter PR ada di `exercises/40/homework/`. Masing-masing bisa langsung dijalankan. Tiga yang pertama
menjawab dengan satu baris pengganti, dan tantangannya dimulai sebagai server yang sudah berfungsi. Ingat untuk menghentikan setiap server dengan **Ctrl + C** sebelum memulai yang
berikutnya.

::: homework
### Soal 1 — Jawabanmu sendiri

Buka `exercises/40/homework/01-your-own-reply.go`. Buat server menjawab dengan dua baris teks: namamu
di baris pertama, dan makanan favoritmu di baris kedua.

### Soal 2 — Port lain

Buka `exercises/40/homework/02-another-port.go`. Buat server mendengarkan di port `8081`, dan ubah
alamat yang dicetak agar sesuai. Periksa bahwa `http://localhost:8081` berjalan, dan lihat apa yang
terjadi pada `http://localhost:8080` sekarang.

### Soal 3 — Menggemakan path

Buka `exercises/40/homework/03-echo-the-path.go`. Jawab dengan method dan path dari request, dalam
baris seperti `GET /some/page`. Coba tiga path berbeda di browser, dan satu dengan `curl.exe -i` (`curl -i` di Ubuntu).

### Tantangan — Error awal yang jelas

Buka `exercises/40/homework/04-clear-start-error.go`. Simpan alamatnya dalam satu konstanta, dan pakai
di setiap tempat yang membutuhkannya. Ketika server tidak bisa dimulai, dia harus mencetak dua baris
ini lalu error-nya sendiri:

    Could not start the server on localhost:8080.
    Is another copy still running?

Test dengan menjalankan program di dua terminal pada waktu yang sama.
:::

Buntu atau sudah selesai? Buka [halaman solusi PR](40-from-go-to-the-web-solutions.html).
