# 40. Dari Go ke web — Solusi PR

File solusi `.go` ada di `exercises/40/homework/solutions/`. Masing-masing adalah server: jalankan,
buka alamatnya di browser, dan hentikan dengan **Ctrl + C**.

## Soal 1 — Jawabanmu sendiri

**Soal.** Jawab dengan dua baris teks.

**Cara berpikir.** `fmt.Fprintln` menambahkan akhir baris, sama seperti `fmt.Println`. Jadi dua
pemanggilan menghasilkan dua baris. Bagian lain dari file tidak perlu berubah. Hentikan server lama
dan jalankan lagi, atau kamu akan melihat teks lama.

**Solusi yang dikerjakan.**

```go
package main

import (
	"fmt"
	"net/http"
)

func handleHome(w http.ResponseWriter, r *http.Request) {
	fmt.Fprintln(w, "Keiko")
	fmt.Fprintln(w, "Fried rice")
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

**Kesalahan umum.**

- Mengubah kode dan memuat ulang browser tanpa memulai ulang server. Program yang sedang berjalan
  tidak membaca filemu lagi.
- Menulis `fmt.Println("Keiko")`. Kode itu bisa dikompilasi, dan teksnya masuk ke terminal, bukan ke
  browser. Browser mendapat halaman kosong.

## Soal 2 — Port lain

**Soal.** Dengarkan di port `8081`.

**Cara berpikir.** Port ditulis dalam pemanggilan `ListenAndServe`. Pesan yang dicetak hanyalah teks,
jadi Go tidak akan membetulkannya untukmu. Pesan itu juga harus diubah. Tantangan menunjukkan cara
berhenti menulisnya dua kali.

**Solusi yang dikerjakan.**

```go
package main

import (
	"fmt"
	"net/http"
)

func handleHome(w http.ResponseWriter, r *http.Request) {
	fmt.Fprintln(w, "Hello from port 8081!")
}

func main() {
	http.HandleFunc("/", handleHome)

	fmt.Println("Server running at http://localhost:8081")
	fmt.Println("Press Ctrl+C to stop it.")

	err := http.ListenAndServe("localhost:8081", nil)
	if err != nil {
		fmt.Println("Server stopped:", err)
	}
}
```

Selagi ini berjalan, `http://localhost:8081` menampilkan halamannya, dan `http://localhost:8080`
memberikan error koneksi di browser, karena tidak ada yang mendengarkan di sana.

**Kesalahan umum.**

- Hanya mengubah pesannya, atau hanya pemanggilan `ListenAndServe`. Yang pertama masih mendengarkan di
  `8080`, dan yang kedua mencetak alamat yang salah.

## Soal 3 — Menggemakan path

**Soal.** Jawab dengan method dan path.

**Cara berpikir.** Keduanya ada di request, jadi keduanya berasal dari `r`. `fmt.Fprintf` bekerja
seperti `fmt.Printf`, dengan `w` di depan. Pola `"/"` cocok dengan semua path, jadi satu handler
melihat semuanya.

**Solusi yang dikerjakan.**

```go
package main

import (
	"fmt"
	"net/http"
)

func handleHome(w http.ResponseWriter, r *http.Request) {
	fmt.Fprintf(w, "%s %s\n", r.Method, r.URL.Path)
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

Dengan `curl.exe -i http://localhost:8080/some/page` (`curl -i` di Ubuntu), body-nya berisi baris ini.

Output:

    GET /some/page

**Kesalahan umum.**

- Menulis `r.Path`. Path ada di dalam URL, jadi tulisannya `r.URL.Path`. Go berhenti dengan
  `r.Path undefined`.
- Lupa `\n` di akhir format. Program tetap berjalan, tetapi barisnya tidak punya akhir.

## Tantangan — Error awal yang jelas

**Soal.** Taruh alamat dalam konstanta, dan cetak pesan yang jelas ketika server tidak bisa dimulai.

**Cara berpikir.** Alamat adalah satu fakta yang muncul di beberapa tempat, dan untuk itulah konstanta
ada. `ListenAndServe` hanya kembali ketika gagal, jadi kode di dalam `if` adalah tempat yang tepat
untuk pesannya. Tetap cetak error-nya sendiri: tebakanmu tentang penyebabnya bisa salah, dan error itu
mengatakan apa yang sebenarnya terjadi.

**Solusi yang dikerjakan.**

```go
package main

import (
	"fmt"
	"net/http"
)

const address = "localhost:8080"

func handleHome(w http.ResponseWriter, r *http.Request) {
	fmt.Fprintln(w, "Hello from Go!")
}

func main() {
	http.HandleFunc("/", handleHome)

	fmt.Println("Server running at http://" + address)
	fmt.Println("Press Ctrl+C to stop it.")

	err := http.ListenAndServe(address, nil)
	if err != nil {
		fmt.Println("Could not start the server on " + address + ".")
		fmt.Println("Is another copy still running?")
		fmt.Println(err)
	}
}
```

Dengan salinan lain yang sedang berjalan, yang kedua mencetak baris-baris ini.

Output:

    Server running at http://localhost:8080
    Press Ctrl+C to stop it.
    Could not start the server on localhost:8080.
    Is another copy still running?
    listen tcp 127.0.0.1:8080: bind: Only one usage of each socket address (protocol/network address/port) is normally permitted.

Di Ubuntu, baris terakhir diakhiri dengan `bind: address already in use`.

**Kesalahan umum.**

- Mengganti error dengan pesanmu sendiri, dan tidak mencetaknya. Kalau penyebab sebenarnya lain, tidak
  ada yang bisa tahu.
- Menulis `const address := "localhost:8080"`. Konstanta memakai `=`, dan boleh berada di luar fungsi.
  `:=` hanya berlaku di dalam fungsi.
