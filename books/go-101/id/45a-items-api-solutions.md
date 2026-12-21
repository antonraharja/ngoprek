# 45a. API item — Solusi PR

Solusinya ada di `exercises/45/homework/solutions/`. Keduanya berupa file tunggal, dijalankan dari
folder `Go`-mu.

## Soal 1 — API quote

**Soal.** Sajikan daftar quote yang tetap sebagai JSON, semuanya atau satu berdasarkan ID.

**Cara berpikir.** Tag-nya dulu, karena tag menentukan apa yang dilihat client. Lalu dua helper, disalin dari bab tadi,
bersama struct `errorReply` untuk `writeError`. Handler daftar cukup satu baris: slice-nya sudah menjadi jawabannya. Handler
satu quote punya tiga kemungkinan hasil yang sama dengan `handleGetItem`: ID yang buruk, quote yang tidak ada, atau
quote-nya. Tanpa store, mencari quote adalah loop pencarian dari Bab 20. Daftar quote-nya tidak pernah berubah,
jadi handler bisa membacanya tanpa mutex, seperti di Bab 44.

**Solusi yang dikerjakan.**

```go
type quote struct {
	ID     int    `json:"id"`
	Text   string `json:"text"`
	Author string `json:"author"`
}

type errorReply struct {
	Error string `json:"error"`
}

func handleListQuotes(w http.ResponseWriter, r *http.Request) {
	writeJSON(w, http.StatusOK, quotes)
}

func handleGetQuote(w http.ResponseWriter, r *http.Request) {
	id, err := strconv.Atoi(r.PathValue("id"))
	if err != nil {
		writeError(w, http.StatusBadRequest, "the id must be a whole number")
		return
	}

	for _, q := range quotes {
		if q.ID == id {
			writeJSON(w, http.StatusOK, q)
			return
		}
	}
	writeError(w, http.StatusNotFound, fmt.Sprintf("no quote has the id %d", id))
}
```

`writeJSON` dan `writeError` sama dengan yang di bab tadi, tanpa perubahan. Hasilnya:

Windows:

```bash
curl.exe -i http://localhost:8080/api/quotes/2
```

Ubuntu:

```bash
curl -i http://localhost:8080/api/quotes/2
```

Output:

    HTTP/1.1 200 OK
    Content-Type: application/json

    {
      "id": 2,
      "text": "Errors are values.",
      "author": "Rob Pike"
    }

Windows:

```bash
curl.exe -i http://localhost:8080/api/quotes/9
```

Ubuntu:

```bash
curl -i http://localhost:8080/api/quotes/9
```

Output:

    HTTP/1.1 404 Not Found
    Content-Type: application/json

    {
      "error": "no quote has the id 9"
    }

Windows:

```bash
curl.exe -i http://localhost:8080/api/quotes/abc
```

Ubuntu:

```bash
curl -i http://localhost:8080/api/quotes/abc
```

Output:

    HTTP/1.1 400 Bad Request
    Content-Type: application/json

    {
      "error": "the id must be a whole number"
    }

`return` di dalam loop itu penting. Tanpanya, handler berlanjut setelah loop dan menulis 404 setelah quote-nya.
Go lalu mencetak `superfluous response.WriteHeader call` di terminal, seperti di Bab 41.

**Kesalahan umum.**

- Tag dengan spasi, seperti `json: "text"`. Go tidak protes, tag-nya diabaikan, dan JSON-nya menulis `"Text"`.
- Menulis jawaban tidak-ditemukan di dalam loop, di sebuah `else`. Maka quote pertama yang tidak cocok langsung
  mengirim 404, dan loop tidak pernah sampai ke quote yang benar.
- Mengirim error dengan `http.Error`. Itu berjalan, tetapi body-nya teks biasa, dan client yang mengharapkan JSON tidak bisa
  membacanya. Di API, setiap jawaban sebaiknya JSON.

## Soal 2 — API suhu

**Soal.** Konversi suhu yang dikirim sebagai JSON, dan tolak input yang buruk dengan pesan yang jelas.

**Cara berpikir.** Dua struct: satu untuk request dan satu untuk jawaban. Bagian yang licin adalah `celsius` yang tidak ada.
Dengan field `float64` biasa, `{}` ter-decode menjadi `0`, dan server dengan senang hati menjawab 32 °F. Field pointer dimulai
sebagai `nil`, dan decoder hanya mengisinya kalau field-nya ada. Jadi `nil` berarti tidak ada, dan `0` berarti nol yang
sungguhan. Setelah itu, handler-nya punya langkah yang sama dengan `handleCreateItem`: decode, periksa, jawab. Pembulatan ke
satu angka desimal adalah `math.Round(x*10) / 10` dari Bab 13.

**Solusi yang dikerjakan.**

```go
const maxBodyBytes = 1024
const absoluteZero = -273.15

// convertRequest uses a pointer, so that a missing celsius is nil and not 0.
type convertRequest struct {
	Celsius *float64 `json:"celsius"`
}

type convertReply struct {
	Celsius    float64 `json:"celsius"`
	Fahrenheit float64 `json:"fahrenheit"`
}

func handleConvert(w http.ResponseWriter, r *http.Request) {
	var input convertRequest
	err := readJSON(w, r, &input)
	if err != nil {
		writeError(w, http.StatusBadRequest, "invalid JSON: "+err.Error())
		return
	}
	if input.Celsius == nil {
		writeError(w, http.StatusBadRequest, "celsius is missing")
		return
	}

	celsius := *input.Celsius
	if celsius < absoluteZero {
		writeError(w, http.StatusBadRequest, "celsius cannot be below -273.15")
		return
	}

	fahrenheit := celsius*9/5 + 32
	fahrenheit = math.Round(fahrenheit*10) / 10
	writeJSON(w, http.StatusOK, convertReply{Celsius: celsius, Fahrenheit: fahrenheit})
}
```

`readJSON`, `writeJSON`, dan `writeError` sama dengan yang di bab tadi, dengan batas yang lebih kecil. Untuk mencobanya dengan
curl, taruh setiap body di sebuah file, seperti di bab tadi, dan kirim dengan `-d "@file"`. Jawabannya:

| Body | Status | Jawaban |
|------|--------|---------|
| `{"celsius": 21.5}` | 200 | `{"celsius": 21.5, "fahrenheit": 70.7}` |
| `{"celsius": 0}` | 200 | `{"celsius": 0, "fahrenheit": 32}` |
| `{"celsius": -40}` | 200 | `{"celsius": -40, "fahrenheit": -40}` |
| `{}` | 400 | `celsius is missing` |
| `{"celsius": -300}` | 400 | `celsius cannot be below -273.15` |
| `{"celsius": 20, "kelvin": 293}` | 400 | `invalid JSON: json: unknown field "kelvin"` |

Di output yang sebenarnya, jawabannya diberi indentasi. JSON menulis `32.0` sebagai `32`: di JSON, angka ya angka saja. PR
bab berikutnya menulis client Go untuk server ini.

**Kesalahan umum.**

- Field `float64` biasa. `{}` memberikan 32 °F, dengan status 200, dan client tidak pernah tahu bahwa dia lupa mengirim suhunya.
- Membaca `*input.Celsius` sebelum memeriksa `nil`. Body `{}` lalu membuat handler crash dengan `invalid memory address or nil
  pointer dereference`. Package `net/http` menangkap crash itu dan menutup koneksinya, jadi client sama sekali tidak mendapat
  jawaban.
- Membulatkan dengan `float64(int(x*10)) / 10`. Cara itu memotong, bukan membulatkan, dan salah arah untuk angka negatif.

## Selesai?

Sekarang kamu bisa menyajikan JSON: route berdasarkan method dan path, jawaban dengan status code
yang tepat, dan body yang dibaca dengan ketat dengan batas ukuran. [Bab 45b](45b-testing-handlers.html)
men-test handler seperti ini tanpa menjalankan server.
