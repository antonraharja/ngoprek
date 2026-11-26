# 45. Membangun API JSON

Bagian 9 membangun halaman untuk manusia: browser bertanya, dan server menjawab dengan HTML. Bagian 10 membahas aplikasi
yang sungguh dipakai orang, dan banyak di antaranya berbicara dengan *program*, bukan dengan manusia. Aplikasi ponsel, skrip,
atau server lain meminta data, menerimanya dalam bentuk JSON, lalu memutuskan sendiri cara menampilkannya. Server yang menjawab
program seperti ini disebut **API** (application programming interface).

Bab ini membangun API JSON untuk daftar belanja, dan mengetesnya tanpa menjalankan server sama sekali. Bab berikutnya menulis
sisi lainnya: program Go yang memanggilnya.

## Halaman untuk manusia, data untuk program

Server di bab ini tidak punya HTML dan tidak punya form. Setiap route menerima JSON, memberikan JSON, atau keduanya:

| Route | Yang dilakukan |
|------|----------------|
| `GET /api/items` | Menjawab dengan semua item, sebagai array JSON. `?q=tea` hanya menyisakan item yang namanya mengandung `tea`. |
| `GET /api/items/{id}` | Menjawab dengan satu item. |
| `POST /api/items` | Membuat item dari JSON di body, dan menjawab dengan item itu. |
| `DELETE /api/items/{id}` | Menghapus item. |

Method mengatakan *apa yang dilakukan*, dan path mengatakan *benda yang mana*. `GET` dan `POST` pada path yang sama melakukan
pekerjaan yang berbeda, dan `DELETE` adalah method yang belum pernah kamu pakai: method ini meminta server menghapus sesuatu.
Path-nya diawali `/api/`, kebiasaan umum yang memisahkan API dari halaman-halaman lain yang mungkin dimiliki server yang sama.

Satu item dalam JSON terlihat seperti ini:

```json
{
  "id": 1,
  "name": "Rice",
  "quantity": 2
}
```

Nama-namanya huruf kecil. Di Bab 44, JSON memakai nama field Go, seperti `"Text"`, karena filenya hanya dibaca oleh programmu
sendiri. API dibaca oleh program orang lain, jadi kamu memilih namanya sendiri, dan menjaganya tetap sama selamanya.

## Struct tag

Field harus diekspor, dengan huruf kapital, supaya `encoding/json` bisa melihatnya. **Struct tag** memberinya nama lain di
JSON. Ini `exercises/45/01-struct-tags.go`, yang tidak punya server:

```go
type item struct {
	ID       int    `json:"id"`
	Name     string `json:"name"`
	Quantity int    `json:"quantity"`
	Note     string `json:"note,omitempty"`
}

func show(value any) {
	data, err := json.Marshal(value)
	if err != nil {
		fmt.Println("Error:", err)
		return
	}
	fmt.Println(string(data))
}

func main() {
	show(item{ID: 1, Name: "Rice", Quantity: 2})
	show(item{ID: 2, Name: "Tea", Quantity: 1, Note: "green"})

	var fromText item
	text := `{"name": "Soap", "colour": "white"}`
	err := json.Unmarshal([]byte(text), &fromText)
	if err != nil {
		fmt.Println("Error:", err)
		return
	}
	fmt.Printf("%+v\n", fromText)

	var none []item
	show(none)
	show([]item{})
}
```

Output:

    {"id":1,"name":"Rice","quantity":2}
    {"id":2,"name":"Tea","quantity":1,"note":"green"}
    {ID:0 Name:Soap Quantity:0 Note:}
    null
    []

Tag adalah teks di dalam backquote setelah tipe. Tag bukan kode: tag adalah catatan yang bisa dibaca package, dan
`encoding/json` membaca bagian yang diawali `json:`. Tulis persis seperti ini, tanpa spasi di sekitar titik dua. Salah ketik
seperti `json: "id"` tidak memberikan error, dan tag-nya diabaikan begitu saja.

- **`json:"id"`** memberi field itu nama `id` di JSON, baik saat menulis maupun saat membaca.
- **`,omitempty`** menghilangkan field itu ketika isinya nilai nol, di sini string kosong. Item pertama sama sekali tidak punya
  `note`.
- **`json.Marshal`** adalah `json.MarshalIndent` dari Bab 44 tanpa pindah baris. Program tidak membutuhkannya, tetapi server di
  bab ini tetap memberi indentasi pada jawabannya, supaya kamu bisa membacanya.
- **`any`** adalah nama pendek untuk `interface{}`, interface kosong: parameter bertipe `any` menerima nilai bertipe apa pun.
  `json.Marshal` sendiri menerima `any`.

Baris ketiga menunjukkan apa yang dilakukan `json.Unmarshal` dengan JSON yang tidak cocok dengan struct. `"colour"` tidak punya
field, jadi dilewati tanpa error. `id` dan `quantity` tidak ada, jadi tetap bernilai nol. Untuk file yang ditulis programmu
sendiri, itu praktis. Untuk request dari orang asing, itu menyembunyikan kesalahan, seperti yang ditunjukkan bagian berikutnya.

Dua baris terakhir adalah jebakan. Slice yang dideklarasikan dan tidak pernah diisi bernilai `nil`, dan JSON menampilkan `nil`
sebagai `null`. Slice kosong yang dibuat dengan `[]item{}` menjadi `[]`. Program yang meminta daftar mengharapkan daftar,
meskipun kosong, dan sebagian program akan rusak karena `null`. Jadi API sebaiknya selalu mengirim slice kosong, jangan
pernah slice `nil`.

::: try-this
Di `exercises/45/01-struct-tags.go`, hapus `,omitempty` dari tag `Note` dan jalankan programnya lagi. Lalu ubah `json:"name"`
menjadi `json:"Name"`. Apa yang berubah di output-nya?
:::

## Membaca JSON dengan ketat

Client bisa mengirim apa saja: tipe yang salah, field yang salah ketik, setengah objek, atau tidak ada apa-apa. Server
sebaiknya menolak semua itu dengan pesan yang jelas, bukannya menyimpan item dengan jumlah 0. Ini
`exercises/45/02-strict-decoding.go`, lagi-lagi tanpa server:

```go
type itemInput struct {
	Name     string `json:"name"`
	Quantity int    `json:"quantity"`
}

// decodeInput reads exactly one JSON object with only known fields.
func decodeInput(body io.Reader) (itemInput, error) {
	var input itemInput

	decoder := json.NewDecoder(body)
	decoder.DisallowUnknownFields()

	err := decoder.Decode(&input)
	if err != nil {
		return itemInput{}, err
	}

	// A second Decode must find nothing at all, or there was extra data.
	err = decoder.Decode(&struct{}{})
	if !errors.Is(err, io.EOF) {
		return itemInput{}, errors.New("the body must hold one JSON object only")
	}
	return input, nil
}
```

`main` mencoba enam body, masing-masing sesuatu yang mungkin dikirim client:

```go
bodies := []string{
	`{"name": "Rice", "quantity": 2}`,
	`{"name": "Rice", "quantity": "two"}`,
	`{"name": "Rice", "colour": "white"}`,
	`{"name": "Rice"`,
	``,
	`{"name": "Rice"} {"name": "Tea"}`,
}
```

Output:

    OK: {Name:Rice Quantity:2}
    Error: json: cannot unmarshal string into Go struct field itemInput.quantity of type int
    Error: json: unknown field "colour"
    Error: unexpected EOF
    Error: EOF
    Error: the body must hold one JSON object only

Hanya body pertama yang lolos. Ini yang baru:

- **`io.Reader`** adalah interface dari package `io` untuk apa saja yang bisa kamu baca byte-nya, sedikit demi sedikit: file
  yang terbuka, string lewat `strings.NewReader`, atau body sebuah request. `decodeInput` tidak peduli yang mana.
- **`json.NewDecoder(body)`** membuat decoder yang membaca JSON dari sebuah reader. `json.Unmarshal` butuh semua byte di dalam
  slice dulu. Body request datang sebagai reader, jadi decoder adalah pasangan yang wajar.
- **`decoder.DisallowUnknownFields()`** mengubah field yang tidak punya pasangan di struct menjadi error. Tanpa ini,
  `{"name": "Rice", "qty": 2}` akan diterima dengan jumlah 0, dan client tidak akan pernah tahu soal salah ketiknya.
- **`decoder.Decode(&input)`** membaca satu nilai JSON dan mengisi `input`, seperti `json.Unmarshal`.
- **`Decode` yang kedua** memeriksa bahwa tidak ada apa-apa setelah objek itu. Ketika reader sudah habis, `Decode`
  mengembalikan `io.EOF` ("end of file"). Apa pun selain itu, misalnya objek kedua, ditolak. `&struct{}{}` adalah pointer ke
  struct kosong, tempat untuk men-decode yang tidak menyimpan apa-apa.

Dua error pendek itu perlu dijelaskan. `unexpected EOF` berarti JSON-nya berhenti di tengah. `EOF` biasa dari `Decode`
*pertama* berarti body-nya kosong.

## API item

Sekarang server yang sungguhan. Server ini berupa folder dengan `go.mod` sendiri, di `exercises/45/03-items-api/`, karena
punya dua file sumber dan satu file test:

| File | Isinya |
|------|--------|
| `store.go` | Item-item, disimpan di memori dan di `items.json`, aman untuk banyak request. |
| `main.go` | Handler, route, dan `main`. |
| `main_test.go` | Test, di akhir bab ini. |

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
penulisan, client sudah terlanjur mendapat status 200 dan setengah jawaban. Dengan marshal lebih dulu, fungsi ini masih bisa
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

`readJSON` adalah `decodeInput` dari awal bab, dibuat umum dan diberi batas ukuran:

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

**`errors.As`** itu baru. `errors.Is` bertanya "apakah error ini, atau apa pun yang terbungkus di dalamnya, adalah *nilai*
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

Kode 4xx berarti "kamu, si client, melakukan kesalahan". Kode 5xx berarti "aku, si server, gagal". Client bisa mencoba lagi
untuk 500 nanti. 400 akan gagal setiap kali sampai request-nya berubah.

## Mencobanya dengan curl.exe

Jalankan server dari foldernya, karena server ini membaca dan menulis `items.json` di folder tempat dia dijalankan:

    cd exercises/45/03-items-api
    go run .

Buka terminal kedua di VS Code, dengan tombol **+** di panel terminal. Terminal itu dimulai di `go-work`. Request `GET`
bekerja seperti di Bagian 9:

    curl.exe -i http://localhost:8080/api/items
    HTTP/1.1 200 OK
    Content-Type: application/json

    []

Mengirim JSON dari PowerShell lebih sulit. PowerShell mengubah tanda kutip di dalam argumen sebelum `curl.exe` melihatnya,
jadi `-d '{"name": "Rice"}'` bisa sampai sebagai JSON yang rusak. Untuk menghindari masalah itu, body-body-nya ada di file, di
`exercises/45/requests/`. `-d "@file"` menyuruh `curl.exe` mengirim isi sebuah file sebagai body. Biarkan tanda kutip ganda di
sekelilingnya: di PowerShell, kata yang diawali `@` punya arti lain. `-H` menambah header, di sini `Content-Type`:

    curl.exe -i -H "Content-Type: application/json" -d "@exercises/45/requests/rice.json" http://localhost:8080/api/items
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

    curl.exe "http://localhost:8080/api/items?q=tea"
    [
      {
        "id": 2,
        "name": "Green tea",
        "quantity": 1
      }
    ]

    curl.exe -i http://localhost:8080/api/items/99
    HTTP/1.1 404 Not Found
    Content-Type: application/json

    {
      "error": "no item has the id 99"
    }

    curl.exe -i http://localhost:8080/api/items/abc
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

    curl.exe -i -X DELETE http://localhost:8080/api/items/3
    HTTP/1.1 204 No Content

    curl.exe -i -X DELETE http://localhost:8080/api/items/3
    HTTP/1.1 404 Not Found
    Content-Type: application/json

    {
      "error": "no item has the id 3"
    }

Dan method yang tidak dimiliki route mana pun:

    curl.exe -i -X PUT http://localhost:8080/api/items
    HTTP/1.1 405 Method Not Allowed
    Allow: GET, HEAD, POST

    Method Not Allowed

Body itu teks biasa, bukan JSON, karena router yang menulisnya, bukan kodemu. Client harus siap untuk itu. Client di bab
berikutnya siap.

Hentikan server dengan Ctrl+C, lalu jalankan lagi. Rice dan Green tea masih ada, di `items.json` di folder server. Item baru
berikutnya mendapat ID 4, bukan 3, karena `next_id` ikut disimpan. Biarkan item-itemnya: bab berikutnya memakainya. Kembali ke
`go-work` dengan `cd ../../..` kalau sudah selesai.

::: try-this
Tulis file request-mu sendiri, `milk.json`, di `exercises/45/requests/`, lalu kirim. Kemudian coba jumlah `0`, nama sepanjang
60 huruf, dan body yang berisi `"id": 5`. Status dan pesan apa yang didapat masing-masing?
:::

## Mengetes handler dengan httptest

Mencoba setiap route dengan `curl.exe` setelah setiap perubahan cepat membosankan. Bab 34 mengetes fungsi dengan `go test`.
Handler juga fungsi, tetapi butuh `http.ResponseWriter` dan `*http.Request`. Package **`net/http/httptest`** membuat keduanya,
tanpa server dan tanpa jaringan. Ini bagian atas `exercises/45/03-items-api/main_test.go`:

```go
// useTempStore gives the handlers an empty store in a temporary folder.
func useTempStore(t *testing.T) {
	s, err := openItemStore(filepath.Join(t.TempDir(), "items.json"))
	if err != nil {
		t.Fatalf("openItemStore: %v", err)
	}
	store = s
}

// send runs one request through the routes and returns what was written.
func send(method string, target string, body string) *httptest.ResponseRecorder {
	request := httptest.NewRequest(method, target, strings.NewReader(body))
	recorder := httptest.NewRecorder()
	routes().ServeHTTP(recorder, request)
	return recorder
}
```

- **`httptest.NewRequest`** membuat request, seolah-olah client mengirimnya. Body-nya berupa reader, jadi `strings.NewReader`
  mengubah string menjadi reader.
- **`httptest.NewRecorder`** membuat `ResponseWriter` yang tidak menulis apa pun ke jaringan. Dia menyimpan apa yang ditulis
  handler: `Code` berisi status, `Header()` berisi header, dan `Body` berisi body.
- **`routes().ServeHTTP(recorder, request)`** memberikan request ke router, yang memilih handler dari method dan path, persis
  seperti server sungguhan. Pola yang salah juga tertangkap oleh test.
- **`useTempStore`** mengarahkan `store` tingkat package ke store baru yang kosong di `t.TempDir()`, dari Bab 34. Setiap test
  dimulai tanpa item, dan `items.json` yang asli tidak pernah disentuh.

Dengan kedua helper itu, sebuah test terbaca seperti percakapan:

```go
func TestCreateThenGet(t *testing.T) {
	useTempStore(t)

	response := send("POST", "/api/items", `{"name": " Rice ", "quantity": 2}`)
	if response.Code != http.StatusCreated {
		t.Fatalf("POST status = %d, want %d; body %s", response.Code, http.StatusCreated, response.Body)
	}
	if got := response.Header().Get("Location"); got != "/api/items/1" {
		t.Errorf("Location = %q, want /api/items/1", got)
	}

	response = send("GET", "/api/items/1", "")
	if response.Code != http.StatusOK {
		t.Fatalf("GET status = %d, want %d", response.Code, http.StatusOK)
	}
	var got item
	err := json.Unmarshal(response.Body.Bytes(), &got)
	if err != nil {
		t.Fatalf("body is not an item: %v", err)
	}
	want := item{ID: 1, Name: "Rice", Quantity: 2}
	if got != want {
		t.Errorf("got %+v, want %+v", got, want)
	}
}
```

Test ini men-decode jawaban ke sebuah `item` dan membandingkan struct, bukan membandingkan teks. Dengan begitu, perubahan spasi
atau urutan field tidak merusaknya. Dua struct bisa dibandingkan dengan `==` kalau semua field-nya bisa. Nama `" Rice "` sengaja
diberi spasi: test ini juga memeriksa bahwa handler memangkasnya.

Input yang buruk di-test dengan table-driven test, dengan satu subtest per body, seperti di Bab 34:

```go
tests := []struct {
	name string
	body string
	want int
}{
	{"not JSON", `hello`, http.StatusBadRequest},
	{"unknown field", `{"name": "Rice", "quantity": 2, "colour": "white"}`, http.StatusBadRequest},
	{"empty name", `{"name": "  ", "quantity": 2}`, http.StatusBadRequest},
	{"no quantity", `{"name": "Rice"}`, http.StatusBadRequest},
	{"two objects", `{"name": "Rice", "quantity": 2} {}`, http.StatusBadRequest},
	{"too big", `{"name": "` + strings.Repeat("a", 5000) + `"}`, http.StatusRequestEntityTooLarge},
}
```

Setiap subtest mengirim body-nya, memeriksa statusnya, dan memeriksa bahwa `store.All()` masih kosong: request yang buruk tidak
boleh menambah apa pun. Test lainnya memeriksa daftar kosong, ID yang buruk dan yang tidak ada, menghapus dua kali, dan bahwa
item bertahan ketika file dibuka untuk kedua kalinya.

Jalankan dari folder server:

    cd exercises/45/03-items-api
    go test -v

Output-nya dimulai seperti ini, dan diakhiri dengan baris yang penting:

    === RUN   TestListEmpty
    --- PASS: TestListEmpty (0.00s)
    === RUN   TestCreateThenGet
    --- PASS: TestCreateThenGet (0.00s)
    === RUN   TestCreateRejectsBadInput
    === RUN   TestCreateRejectsBadInput/not_JSON
    ...
    PASS
    ok      itemsapi        0.215s

Waktunya berbeda dari satu kali jalan ke kali berikutnya. Go menulis spasi di nama subtest sebagai `_`.

Semua test ini mengganti `store` tingkat package, dan itu tidak masalah karena test berjalan satu per satu. Test yang memanggil
`t.Parallel()` tidak bisa berbagi seperti ini. Untuk server kecil, satu variabel tingkat package yang disiapkan oleh `main`
sudah cukup.

::: try-this
Rusak server dengan sengaja: di `handleCreateItem`, ubah `http.StatusCreated` menjadi `http.StatusOK`, lalu jalankan `go test`.
Kemudian ubah route `"DELETE /api/items/{id}"` menjadi `"DELETE /api/item/{id}"`. Test mana yang gagal, dan apa katanya?
Kembalikan keduanya.
:::

## PR

Starter PR ada di `exercises/45/homework/`. Masing-masing bisa langsung dijalankan dan menampilkan pengganti. Soal 3 dan
tantangannya berupa folder dengan `go.mod` sendiri, jadi `cd` ke foldernya dan pakai `go run .` dan `go test -v`.

::: homework
### Soal 1 — API quote

Buka `exercises/45/homework/01-quotes-api.go`. Tambahkan struct tag supaya nama-nama di JSON menjadi `id`, `text`, dan `author`.
Tulis `writeJSON` dan `writeError` seperti di bab tadi. Lalu tulis handler-nya: `GET /api/quotes` menjawab dengan semua
quote, dan `GET /api/quotes/{id}` dengan satu quote, atau dengan status 400 untuk ID yang bukan bilangan bulat dan 404
untuk ID yang tidak punya quote.

### Soal 2 — API suhu

Buka `exercises/45/homework/02-convert-api.go`. `POST /api/convert` menerima `{"celsius": 21.5}` dan menjawab dengan
`{"celsius": 21.5, "fahrenheit": 70.7}`, dibulatkan ke satu angka desimal. Decode dengan ketat, dengan batas 1024 byte. Jawab
dengan 400 dan sebuah error untuk JSON yang buruk, `celsius` yang tidak ada, dan suhu di bawah -273.15. Field `*float64`
bernilai `nil` ketika field-nya tidak ada, yang membedakan "tidak ada" dari `0`.

### Soal 3 — Mengetes API penghitung

Buka folder `exercises/45/homework/03-test-counter`. Server-nya sudah selesai. Di `main_test.go`, tulis tiga test: penghitung
dimulai dari 0, menambah 5 lalu 3 memberikan 8, dan sebuah tabel body buruk yang masing-masing mendapat status 400 dan
membiarkan penghitung tetap 0.

### Tantangan — Mengubah item

Buka folder `exercises/45/homework/04-update-items`, salinan API dari bab tadi. Tambahkan `PUT /api/items/{id}`, yang mengganti
nama dan jumlah sebuah item. Body-nya sama seperti untuk `POST`, dan diperiksa dengan cara yang sama. Jawab dengan 200 dan item
yang sudah diubah, 400 untuk ID atau body yang buruk, dan 404 untuk ID yang tidak punya item. Tulis method `Update` milik
store, lalu handler-nya, lalu `TestUpdate`.
:::

Stuck atau sudah selesai? Buka [halaman solusi PR](45-json-api-solutions.html).
