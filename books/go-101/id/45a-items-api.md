# 45a. API item

Bab 45 mengubah struct menjadi JSON dan membaca JSON dengan ketat, tanpa server. Halaman ini
menaruhnya di belakang route: API daftar belanja yang menyimpan item-itemnya di file, memilih handler
dari method dan path, menjawab dalam JSON dengan status code yang tepat, dan menolak body yang
terlalu besar. Di akhir, kamu mencoba setiap route dengan curl.

## API item

Server-nya berupa folder dengan `go.mod` sendiri, di `exercises/45/03-items-api/`, karena
punya dua file sumber dan satu file test:

| File | Isinya |
|------|--------|
| `store.go` | Item-item, disimpan di memori dan di `items.json`, aman untuk banyak request. |
| `main.go` | Handler, route, dan `main`. |
| `main_test.go` | Test, di Bab 45b. |

`store.go` menggabungkan yang diajarkan Bagian 8 dan Bab 44. Item-item tinggal di dalam struct dengan mutex, seperti di Bab
38, dan setiap perubahan disimpan lewat file sementara, seperti di Bab 44:

```go
type item struct {
	ID       int    `json:"id"`
	Name     string `json:"name"`
	Quantity int    `json:"quantity"`
}

// storeFile is what the JSON file holds.
type storeFile struct {
	NextID int    `json:"next_id"`
	Items  []item `json:"items"`
}

// itemStore keeps the items in memory and in a JSON file. Its methods are
// safe to call from many requests at the same time.
type itemStore struct {
	path string

	mu     sync.Mutex // protects the fields below
	items  []item
	nextID int
}
```

Setiap item mendapat **ID**, angka yang dipilih server, yang tidak pernah berubah dan tidak pernah dipakai lagi. `nextID`
adalah ID berikutnya yang akan dibagikan, dan ikut disimpan di file, supaya ID item yang sudah dihapus tidak dipakai lagi
setelah server dimulai ulang. Method-method-nya:

| Method | Yang dilakukan |
|--------|----------------|
| `openItemStore(path)` | Memuat file. File yang tidak ada berarti store kosong. |
| `All()` | Mengembalikan salinan semua item. |
| `Get(id)` | Mengembalikan satu item, atau `errNotFound`. |
| `Add(name, quantity)` | Memberi item ID berikutnya, menyimpan, dan mengembalikannya. |
| `Delete(id)` | Menghapus satu item dan menyimpan, atau mengembalikan `errNotFound`. |

`errNotFound` adalah sentinel error, dibuat dengan `errors.New`, seperti di Bab 33. Handler memeriksanya dengan `errors.Is`.
Ini `Add`:

```go
// Add gives the item the next ID, saves, and returns it with its ID.
func (s *itemStore) Add(name string, quantity int) (item, error) {
	s.mu.Lock()
	defer s.mu.Unlock()

	it := item{ID: s.nextID, Name: name, Quantity: quantity}
	updated := append(slices.Clone(s.items), it)

	err := s.save(updated, s.nextID+1)
	if err != nil {
		return item{}, err
	}
	s.items = updated
	s.nextID++
	return it, nil
}
```

Urutannya penting. `Add` membangun daftar baru di sebuah salinan, menyimpan salinan itu, dan baru setelah itu mengganti
daftar di memori. Kalau penyimpanan gagal, memori tetap cocok dengan file, dan client diberi tahu bahwa tidak ada yang
ditambahkan. `All` mengembalikan salinan dengan alasan yang mirip: handler bisa menelusurinya setelah lock dilepas, sementara
request lain mengubah daftar yang asli.

Variabelnya bernama `it` dan bukan `item`, karena `item` adalah nama tipenya.

## Route dengan method dan ID

Di bagian bawah `main.go`, satu fungsi menghubungkan setiap pola ke handler-nya:

```go
// routes connects every pattern to its handler.
func routes() *http.ServeMux {
	mux := http.NewServeMux()
	mux.HandleFunc("GET /api/items", handleListItems)
	mux.HandleFunc("GET /api/items/{id}", handleGetItem)
	mux.HandleFunc("POST /api/items", handleCreateItem)
	mux.HandleFunc("DELETE /api/items/{id}", handleDeleteItem)
	return mux
}
```

Ini pola-pola dari Bab 41 dan 42: method, spasi, dan path dengan wildcard kalau perlu. Yang baru adalah **`http.ServeMux`**,
router-nya. Sampai sekarang kamu memanggil `http.HandleFunc`, yang menambah route ke router yang disimpan package `http`
untukmu, lalu memberikan `nil` ke `http.ListenAndServe` untuk memakainya. `http.NewServeMux()` membuat router milikmu sendiri,
dengan method `HandleFunc` yang sama. `main` memberikannya ke server:

```go
err = http.ListenAndServe("localhost:8080", routes())
```

Untuk apa repot? Karena test juga bisa memanggil `routes()`, dan mendapat router baru dengan route yang persis sama dengan
server sungguhan.

`{id}` adalah string, seperti setiap wildcard. `readID` mengubahnya menjadi angka, dan menjawab sendiri kalau tidak bisa:

```go
// readID reads the {id} part of the path. On failure it has already replied.
func readID(w http.ResponseWriter, r *http.Request) (int, bool) {
	id, err := strconv.Atoi(r.PathValue("id"))
	if err != nil {
		writeError(w, http.StatusBadRequest, "the id must be a whole number")
		return 0, false
	}
	return id, true
}
```

Fungsi ini mengembalikan `bool` yang mengatakan apakah berhasil, supaya handler tahu apakah harus berhenti.

## Menulis jawaban JSON

Setiap jawaban di API ini berupa JSON, termasuk error. Dua fungsi kecil mengurusnya:

```go
// writeJSON sends value as JSON with the given status.
func writeJSON(w http.ResponseWriter, status int, value any) {
	data, err := json.MarshalIndent(value, "", "  ")
	if err != nil {
		fmt.Println("JSON error:", err)
		http.Error(w, "Internal Server Error", http.StatusInternalServerError)
		return
	}
	data = append(data, '\n')

	w.Header().Set("Content-Type", "application/json")
	w.WriteHeader(status)
	// An error here means the client has gone, so there is no one to tell.
	w.Write(data)
}

// writeError sends {"error": message} with the given status.
func writeError(w http.ResponseWriter, status int, message string) {
	writeJSON(w, status, errorReply{Error: message})
}
```

`errorReply` adalah struct dengan satu field, dengan tag `json:"error"`. `writeJSON` mengikuti urutan dari Bab 41: header,
lalu status, lalu body. Fungsi ini mengubah nilai menjadi JSON *sebelum* menulis apa pun. Kalau itu gagal di tengah
penulisan, client sudah terlanjur mendapat status 200 dan setengah jawaban. Dengan melakukan marshal lebih dulu, fungsi ini masih bisa
mengirim 500 yang bersih. Header **`Content-Type: application/json`** memberi tahu client bahwa body-nya JSON. Baris baru di akhir
membuat jawabannya rapi di terminal.

Dengan keduanya, handler daftar menjadi pendek:

```go
func handleListItems(w http.ResponseWriter, r *http.Request) {
	items := store.All()

	search := strings.ToLower(r.URL.Query().Get("q"))
	if search != "" {
		found := []item{}
		for _, it := range items {
			if strings.Contains(strings.ToLower(it.Name), search) {
				found = append(found, it)
			}
		}
		items = found
	}

	writeJSON(w, http.StatusOK, items)
}
```

`r.URL.Query().Get("q")` adalah query string dari Bab 42. `found` dimulai sebagai `[]item{}`, bukan `nil`, jadi pencarian tanpa
hasil memberikan `[]`, tidak pernah `null`. `openItemStore` juga dimulai dengan `[]item{}`, dengan alasan yang sama.

## Membaca body request

`readJSON` adalah `decodeInput` dari Bab 45, dibuat umum dan diberi batas ukuran:

```go
// readJSON decodes the request body into dst. It allows one JSON value of
// at most maxBodyBytes, with no fields that dst does not have.
func readJSON(w http.ResponseWriter, r *http.Request, dst any) error {
	r.Body = http.MaxBytesReader(w, r.Body, maxBodyBytes)

	decoder := json.NewDecoder(r.Body)
	decoder.DisallowUnknownFields()

	err := decoder.Decode(dst)
	if err != nil {
		return err
	}
	err = decoder.Decode(&struct{}{})
	if !errors.Is(err, io.EOF) {
		return errors.New("the body must hold one JSON object only")
	}
	return nil
}
```

`r.Body` adalah body request, sebuah `io.Reader`. Tidak ada yang menghalangi client mengirim satu gigabyte.
**`http.MaxBytesReader`** membungkus body itu supaya membaca lebih dari `maxBodyBytes` (di sini 4096) gagal dengan error. Satu
item hanya beberapa puluh byte, jadi 4 KB sudah lebih dari cukup. `dst` bertipe `any`, supaya satu fungsi bisa mengisi struct
apa pun. Pemanggilnya memberikan pointer, seperti untuk `json.Unmarshal`.

Ini handler yang membuat item:

```go
func handleCreateItem(w http.ResponseWriter, r *http.Request) {
	var input itemInput
	err := readJSON(w, r, &input)
	var tooBig *http.MaxBytesError
	if errors.As(err, &tooBig) {
		writeError(w, http.StatusRequestEntityTooLarge,
			fmt.Sprintf("the body can be at most %d bytes", tooBig.Limit))
		return
	}
	if err != nil {
		writeError(w, http.StatusBadRequest, "invalid JSON: "+err.Error())
		return
	}

	input.Name = strings.TrimSpace(input.Name)
	err = checkInput(input)
	if err != nil {
		writeError(w, http.StatusBadRequest, err.Error())
		return
	}

	it, err := store.Add(input.Name, input.Quantity)
	if err != nil {
		fmt.Println("Save error:", err)
		writeError(w, http.StatusInternalServerError, "the item could not be saved")
		return
	}

	w.Header().Set("Location", fmt.Sprintf("/api/items/%d", it.ID))
	writeJSON(w, http.StatusCreated, it)
}
```

Handler ini punya empat langkah, dan setiap langkah bisa menghentikan request:

1. **Decode.** Body yang terlalu besar mendapat status 413. Masalah decode lainnya mendapat 400, dengan pesan dari decoder,
   supaya client bisa melihat apa yang salah.
2. **Periksa.** `checkInput` menolak nama kosong, nama yang lebih dari 50 karakter, dan jumlah di luar 1 sampai 1000. Decode
   hanya mengatakan bahwa JSON-nya punya *bentuk* yang benar. Apakah nilainya masuk akal adalah urusanmu, seperti di Bab 42.
3. **Simpan.** Kegagalan di sini adalah kesalahan server, bukan client. Detailnya masuk ke terminal, dan client mendapat pesan
   pendek dengan status 500, seperti di Bab 44.
4. **Jawab.** Status 201 Created, header **`Location`** yang mengatakan di mana item baru itu tinggal, dan item itu sendiri,
   sekarang dengan ID-nya.

`itemInput` tidak punya field `ID`. Server yang memilih ID, jadi body yang berisi `"id"` adalah field yang tidak dikenal dan
ditolak.

**`errors.As`** berasal dari Bab 33a. `errors.Is` bertanya "apakah error ini, atau apa pun yang terbungkus di dalamnya, adalah *nilai*
ini?". `errors.As` bertanya "apakah error ini, atau apa pun di dalamnya, ber*tipe* ini?", dan kalau ya, fungsi ini mengisi
variabelmu dengan error itu. `http.MaxBytesReader` memberikan error bertipe `*http.MaxBytesError`, yang punya field `Limit`.
Jadi: deklarasikan variabel bertipe itu, berikan pointer ke variabel itu, dan kalau `errors.As` mengembalikan `true`, variabel
itu berisi error-nya, dan `tooBig.Limit` bernilai 4096. Ketika `err` bernilai `nil`, `errors.As` hanya mengembalikan `false`.

Handler hapus memakai `readID`, lalu `store.Delete`, dan menjawab dengan `w.WriteHeader(http.StatusNoContent)`: status 204,
yang berarti "berhasil, dan tidak ada yang perlu dikirim balik".

## Status code untuk API

Browser menampilkan halaman, apa pun statusnya. Program membaca statusnya lebih dulu, dan memutuskan apa yang dilakukan
berdasarkan status itu. Jadi API harus memilih kodenya dengan hati-hati:

| Status | Konstanta | Kapan API ini mengirimnya |
|--------|-----------|---------------------------|
| 200 OK | `http.StatusOK` | `GET` berhasil. |
| 201 Created | `http.StatusCreated` | `POST` membuat item. |
| 204 No Content | `http.StatusNoContent` | `DELETE` berhasil. Tidak ada body. |
| 400 Bad Request | `http.StatusBadRequest` | Body atau ID-nya salah. Mengirim request yang sama lagi tidak akan membantu. |
| 404 Not Found | `http.StatusNotFound` | Tidak ada item dengan ID itu, atau tidak ada route dengan path itu. |
| 405 Method Not Allowed | | Path-nya ada, tetapi tidak dengan method ini. Router yang mengirimnya. |
| 413 Request Entity Too Large | `http.StatusRequestEntityTooLarge` | Body-nya melewati batas. |
| 500 Internal Server Error | `http.StatusInternalServerError` | Sesuatu gagal di server, misalnya saat menyimpan. |

Kode 4xx berarti "kamu, si client, melakukan kesalahan". Kode 5xx berarti "aku, si server, gagal". Untuk 500, client bisa mencoba
lagi nanti. 400 akan gagal setiap kali sampai request-nya berubah.

## Mencobanya dengan curl

Jalankan server dari foldernya, karena server ini membaca dan menulis `items.json` di folder tempat dia dijalankan:

```bash
cd exercises/45/03-items-api
go run .
```

Buka terminal kedua di VS Code, dengan tombol **+** di panel terminal. Terminal itu dimulai di folder `Go`-mu. Request `GET`
bekerja seperti di Bagian 9:

Windows:

```bash
curl.exe -i http://localhost:8080/api/items
```

Ubuntu:

```bash
curl -i http://localhost:8080/api/items
```

Output:

    HTTP/1.1 200 OK
    Content-Type: application/json

    []

Mengirim JSON dari PowerShell lebih sulit. PowerShell mengubah tanda kutip di dalam argumen sebelum `curl.exe` melihatnya,
jadi `-d '{"name": "Rice"}'` bisa sampai sebagai JSON yang rusak. Bash di Ubuntu meneruskannya apa adanya, tetapi supaya ada
satu cara yang jalan di keduanya, body-body-nya ada di file, di `exercises/45/requests/`. `-d "@file"` menyuruh curl mengirim
isi sebuah file sebagai body. Biarkan tanda kutip ganda di
sekelilingnya: di PowerShell, kata yang diawali `@` punya arti lain. `-H` menambah header, di sini `Content-Type`:

Windows:

```bash
curl.exe -i -H "Content-Type: application/json" -d "@exercises/45/requests/rice.json" http://localhost:8080/api/items
```

Ubuntu:

```bash
curl -i -H "Content-Type: application/json" -d "@exercises/45/requests/rice.json" http://localhost:8080/api/items
```

Output:

    HTTP/1.1 201 Created
    Content-Type: application/json
    Location: /api/items/1

    {
      "id": 1,
      "name": "Rice",
      "quantity": 2
    }

`rice.json` berisi `{"name": "Rice", "quantity": 2}`. Kirim `tea.json` dan `soap.json` dengan cara yang sama, dan keduanya
mendapat ID 2 dan 3. Lalu minta daftarnya, sebuah pencarian, dan item satu per satu:

Windows:

```bash
curl.exe "http://localhost:8080/api/items?q=tea"
```

Ubuntu:

```bash
curl "http://localhost:8080/api/items?q=tea"
```

Output:

    [
      {
        "id": 2,
        "name": "Green tea",
        "quantity": 1
      }
    ]

Windows:

```bash
curl.exe -i http://localhost:8080/api/items/99
```

Ubuntu:

```bash
curl -i http://localhost:8080/api/items/99
```

Output:

    HTTP/1.1 404 Not Found
    Content-Type: application/json

    {
      "error": "no item has the id 99"
    }

Windows:

```bash
curl.exe -i http://localhost:8080/api/items/abc
```

Ubuntu:

```bash
curl -i http://localhost:8080/api/items/abc
```

Output:

    HTTP/1.1 400 Bad Request
    Content-Type: application/json

    {
      "error": "the id must be a whole number"
    }

File request lainnya sengaja dibuat salah. Masing-masing mendapat status 400 dan sebuah pesan:

| File | Body | Error |
|------|------|-------|
| `empty-name.json` | `{"name": "   ", "quantity": 2}` | `the name is empty` |
| `quantity-as-text.json` | `{"name": "Rice", "quantity": "two"}` | `invalid JSON: json: cannot unmarshal string into Go struct field itemInput.quantity of type int` |
| `unknown-field.json` | `{"name": "Rice", "qty": 2}` | `invalid JSON: json: unknown field \"qty\"` |

`\"` di baris terakhir adalah cara JSON menulis `"` di dalam string.

`-X DELETE` mengirim method `DELETE`. Hapus Soap, lalu coba lagi:

Windows:

```bash
curl.exe -i -X DELETE http://localhost:8080/api/items/3
```

Ubuntu:

```bash
curl -i -X DELETE http://localhost:8080/api/items/3
```

Output:

    HTTP/1.1 204 No Content

Windows:

```bash
curl.exe -i -X DELETE http://localhost:8080/api/items/3
```

Ubuntu:

```bash
curl -i -X DELETE http://localhost:8080/api/items/3
```

Output:

    HTTP/1.1 404 Not Found
    Content-Type: application/json

    {
      "error": "no item has the id 3"
    }

Dan method yang tidak dimiliki route mana pun:

Windows:

```bash
curl.exe -i -X PUT http://localhost:8080/api/items
```

Ubuntu:

```bash
curl -i -X PUT http://localhost:8080/api/items
```

Output:

    HTTP/1.1 405 Method Not Allowed
    Allow: GET, HEAD, POST

    Method Not Allowed

Body itu teks biasa, bukan JSON, karena router yang menulisnya, bukan kodemu. Client harus siap untuk itu. Client di Bab 46
siap.

Hentikan server dengan Ctrl+C, lalu jalankan lagi. Rice dan Green tea masih ada, di `items.json` di folder server. Item baru
berikutnya mendapat ID 4, bukan 3, karena `next_id` ikut disimpan. Biarkan item-itemnya: Bab 46 memakainya. Kembali ke
folder `Go`-mu dengan `cd ../../..` kalau sudah selesai.

::: try-this
Tulis file request-mu sendiri, `milk.json`, di `exercises/45/requests/`, lalu kirim. Kemudian coba jumlah `0`, nama sepanjang
60 huruf, dan body yang berisi `"id": 5`. Status dan pesan apa yang didapat masing-masing?
:::

## PR

Starter PR ada di `exercises/45/homework/`. Masing-masing bisa langsung dijalankan dan menampilkan
baris pengganti. Jalankan dari folder `Go`-mu.

::: homework
### Soal 1 — API quote

Buka `exercises/45/homework/01-quotes-api.go`. Tambahkan struct tag supaya nama-nama di JSON menjadi
`id`, `text`, dan `author`. Tulis `writeJSON` dan `writeError` seperti di halaman ini. Lalu tulis
handler-nya: `GET /api/quotes` menjawab dengan semua quote, dan `GET /api/quotes/{id}` dengan satu
quote, atau dengan status 400 untuk ID yang bukan bilangan bulat dan 404 untuk ID yang tidak punya
quote.

### Soal 2 — API suhu

Buka `exercises/45/homework/02-convert-api.go`. `POST /api/convert` menerima `{"celsius": 21.5}` dan
menjawab dengan `{"celsius": 21.5, "fahrenheit": 70.7}`, dibulatkan ke satu angka desimal. Decode
dengan ketat, dengan batas 1024 byte. Jawab dengan 400 dan sebuah error untuk JSON yang buruk,
`celsius` yang tidak ada, dan suhu di bawah -273.15. Field `*float64` bernilai `nil` ketika
field-nya tidak ada, yang membedakan "tidak ada" dari `0`.
:::

Buntu atau sudah selesai? Buka [halaman solusi PR](45a-items-api-solutions.html).

Bab ini berlanjut di [45b. Men-test handler](45b-testing-handlers.html).
