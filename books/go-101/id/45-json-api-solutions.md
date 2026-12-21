# 45. JSON masuk dan keluar — Solusi PR

Solusinya ada di `exercises/45/homework/solutions/`. Keduanya berupa file tunggal, dijalankan dari
folder `Go`-mu.

## Soal 1 — Resep dalam JSON

**Soal.** Tulis resep sebagai JSON dengan nama yang dipilih, pastikan daftar kosong tampil sebagai
`[]`, dan baca kembali sebuah resep.

**Cara berpikir.** Tag-nya sejenis dengan yang di `item`, dengan satu tipe field baru: slice string.
`encoding/json` menulis slice sebagai array JSON, entah slice itu berdiri sendiri atau ada di dalam
struct. Jebakan dari bab tadi berlaku juga untuk field: struct yang dibuat dengan
`recipe{Name: "Soup"}` punya slice `nil`, yang menjadi `null`. Jadi `newRecipe` mengisi `Ingredients`
dengan `[]string{}`, dan setiap resep dibuat dengannya. Menambah bahan memakai `append`, seperti
untuk slice mana pun. Saat membaca, nama `"Minutes"` cocok dengan tag `minutes`, karena huruf besar
dan kecil tidak berpengaruh, dan `"rating"` tidak punya field, jadi dilewati.

**Solusi yang dikerjakan.**

```go
type recipe struct {
	Name        string   `json:"name"`
	Minutes     int      `json:"minutes"`
	Ingredients []string `json:"ingredients"`
	Note        string   `json:"note,omitempty"`
}

// newRecipe makes a recipe with an empty list of ingredients, so that the
// list is written as [] and not as null.
func newRecipe(name string, minutes int) recipe {
	return recipe{Name: name, Minutes: minutes, Ingredients: []string{}}
}

func main() {
	omelette := newRecipe("Omelette", 10)
	omelette.Ingredients = append(omelette.Ingredients, "eggs", "butter", "salt")
	omelette.Note = "Keep the heat low."

	soup := newRecipe("Soup", 40)

	data, err := json.MarshalIndent([]recipe{omelette, soup}, "", "  ")
	if err != nil {
		fmt.Println("Error:", err)
		return
	}
	fmt.Println(string(data))

	text := `{"name": "Toast", "Minutes": 3, "ingredients": ["bread"], "rating": 5}`
	var toast recipe
	err = json.Unmarshal([]byte(text), &toast)
	if err != nil {
		fmt.Println("Error:", err)
		return
	}
	fmt.Printf("%+v\n", toast)
}
```

Output:

    [
      {
        "name": "Omelette",
        "minutes": 10,
        "ingredients": [
          "eggs",
          "butter",
          "salt"
        ],
        "note": "Keep the heat low."
      },
      {
        "name": "Soup",
        "minutes": 40,
        "ingredients": []
      }
    ]
    {Name:Toast Minutes:3 Ingredients:[bread] Note:}

**Kesalahan umum.**

- Membuat sup dengan `recipe{Name: "Soup", Minutes: 40}`. Programnya berjalan, tetapi sup itu
  menampilkan `"ingredients": null`, dan client yang melakukan loop pada daftarnya bisa rusak.
- Menulis `json:"note, omitempty"` dengan spasi. Programnya tetap bisa dikompilasi, tetapi opsinya
  tidak dikenali, dan sup itu mendapat `"note": ""`. VS Code menandai tag itu dengan peringatan
  tentang spasi yang mencurigakan.
- Mengira `json.Unmarshal` menolak `"rating"`. Fungsi itu melewati field yang tidak dikenal.
  Menolaknya butuh decoder dengan `DisallowUnknownFields`, seperti di soal berikutnya.

## Soal 2 — Pembaca pesanan yang ketat

**Soal.** Baca pesanan dengan ketat, lalu periksa nilainya, dan bedakan dua jenis kegagalannya.

**Cara berpikir.** `decodeOrder` adalah `decodeInput` dari bab tadi dengan struct lain. Fungsi ini
menjawab satu pertanyaan: apakah JSON ini satu objek dengan bentuk yang benar? Fungsi ini tidak
bisa tahu apakah `30` terlalu banyak, atau apakah `"   "` itu produk sungguhan. Itu tugas
`checkOrder`, yang hanya berjalan kalau decoding berhasil. Memisahkan keduanya membuat `main` bisa
mencetak kata yang berbeda untuk masing-masing: `Invalid JSON` adalah body yang sama sekali tidak
bisa dipakai, dan `Refused` adalah body yang bentuknya benar tetapi meminta sesuatu yang tidak
diizinkan. `quantity` yang tidak ada bukan error decoding. Field itu tetap bernilai nol, `0`, dan
pemeriksaannya menolak nilai itu. Pangkas spasi di produk sebelum diperiksa, kalau tidak `"   "`
dihitung sebagai nama.

**Solusi yang dikerjakan.**

```go
// checkOrder checks the values that decoding cannot check.
func checkOrder(o order) error {
	if o.Product == "" {
		return errors.New("the product is empty")
	}
	if o.Quantity < 1 || o.Quantity > 10 {
		return errors.New("the quantity must be from 1 to 10")
	}
	return nil
}

	for _, body := range bodies {
		o, err := decodeOrder(strings.NewReader(body))
		if err != nil {
			fmt.Println("Invalid JSON:", err)
			continue
		}

		o.Product = strings.TrimSpace(o.Product)
		err = checkOrder(o)
		if err != nil {
			fmt.Println("Refused:", err)
			continue
		}
		fmt.Printf("OK: %d x %s\n", o.Quantity, o.Product)
	}
```

Output:

    OK: 3 x Tea
    Refused: the quantity must be from 1 to 10
    Refused: the product is empty
    Refused: the quantity must be from 1 to 10
    Invalid JSON: json: unknown field "amount"
    Invalid JSON: the body must hold one JSON object only

**Kesalahan umum.**

- Memeriksa produk sebelum memangkas spasinya. Lalu `"   "` lolos pemeriksaan, dan program
  mencetak `OK: 1 x` diikuti spasi.
- Memakai `json.Unmarshal`. `{"product": "Tea", "amount": 3}` lalu diterima, dengan jumlah 0, dan
  hanya pemeriksaan yang menghentikannya, dengan pesan tentang jumlah yang tidak membantu
  pengirimnya menemukan salah ketiknya.
- Melewatkan `Decode` yang kedua. Body terakhir lalu dihitung sebagai `OK: 3 x Tea`, dan `]` yang
  nyasar sesudahnya tidak pernah ketahuan.

## Selesai?

Sekarang kamu bisa menulis struct sebagai JSON dengan nama yang kamu pilih, dan membaca JSON dengan
ketat. [Bab 45a](45a-items-api.html) menaruh keduanya di belakang route sebuah API JSON.
