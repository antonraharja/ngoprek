# 08. Komentar dan catatan untuk dirimu sendiri

Kamu sudah mengenal komentar sebentar di Bab 7: teks yang diabaikan Go saat
mengompilasi file. Komentar memungkinkanmu meninggalkan catatan untuk programmer
yang paling pelupa yang pernah kamu kenal — dirimu sendiri, minggu depan.
Komentar yang baik mengubah dinding kode menjadi sesuatu yang bisa kamu baca
kembali.

Seperti di Bab 7, contoh pendek hanya menampilkan baris yang masuk ke dalam
`main`.

## Dua jenis komentar

Sebuah **komentar satu baris** dimulai dengan `//`. Semua dari sana hingga
akhir baris diabaikan:

```go
// This whole line is a note for a human.
fmt.Println("Hi") // A note can also sit after some code.
```

Untuk **blok catatan multi-baris**, gunakan beberapa baris `//` berturut-turut,
atau gunakan **komentar blok**. Komentar blok dimulai dengan `/*` dan diakhiri
dengan `*/`, dan Go mengabaikan semua yang ada di antaranya:

```go
/*
	This is a longer note. It can run for several lines.
	Go ignores all of it.
*/
fmt.Println("Still runs.")
```

Gunakan baris `//` untuk catatan pendek dan untuk mematikan satu baris kode.
Gunakan blok `/* */` untuk paragraf di bagian atas file atau penjelasan yang lebih
panjang.

::: try-this
Buka `exercises/08/01-comment-styles.go`. File ini punya tiga panggilan
`fmt.Println`. Tambahkan komentar `//` satu baris di atas yang pertama, komentar
di akhir baris setelah yang kedua, dan blok `/* */` di bagian atas yang menjelaskan
file ini. Jalankan — output-nya tidak boleh berubah.
:::

## Komentar *mengapa*, bukan *apa*

Kesalahan paling umum pada pemula adalah komentar yang hanya mengulang
kode:

```go
fmt.Println("Score:", 0)  // print the score, 0
fmt.Println("Bonus:", 10) // print the bonus, 10
```

Komentar itu tidak menambahkan apa pun — kodenya sudah mengatakan *apa* yang
dilakukannya. Komentar yang berguna menjelaskan *mengapa*, atau memperingatkan
tentang sesuatu yang mengejutkan:

```go
fmt.Println("Score:", 0)  // players always start a round on zero
fmt.Println("Bonus:", 10) // bonus for finishing under par
```

Aturan yang bagus: kalau komentar dan kode mengatakan hal yang sama, hapus
komentarnya. Simpan untuk *mengapa*, *gotcha*, dan *hal yang tidak jelas*.

## Mengomentari kode

Komentar punya pekerjaan kedua: mematikan kode tanpa menghapusnya —
salah satu trik debugging paling berguna.

Misalkan sebuah program berperilaku salah dan kamu mencurigai satu baris.
Taruh `//` di depannya dan jalankan lagi:

```go
fmt.Println("Step 1")
// fmt.Println("Step 2")
fmt.Println("Step 3")
```

Sekarang "Step 2" tidak pernah dicetak. Kalau masalahnya hilang, kamu menemukan
pelakunya. Untuk mengaktifkan kembali baris tersebut, hapus `//` — lebih cepat
dan lebih aman daripada menghapus dan mengetik ulang nanti.

Untuk mematikan seluruh blok, taruh `//` di depan setiap baris, atau bungkus
dengan blok `/* */`:

```go
/*
	fmt.Println("These three")
	fmt.Println("lines are")
	fmt.Println("all switched off")
*/
fmt.Println("Only this line runs.")
```

::: warn
Komentar blok berakhir di `*/` pertama yang dilihat Go, dan blok tidak bisa
bersarang. Apa pun yang mengikuti `*/` pertama itu diperlakukan sebagai kode lagi,
yang biasanya menghasilkan `syntax error`. Kalau kamu lupa penutup `*/` sama sekali,
Go berhenti dengan `comment not terminated`. Simpan penutup `*/` di barisnya sendiri
di akhir.
:::

## Saat mengomentari kode membuat program gagal dikompilasi

Ini aturan yang tidak dimiliki banyak bahasa lain: **Go menolak
mengompilasi file yang meng-import sebuah package tapi tidak memakainya.**

Jadi mengomentari kode bisa menimbulkan error. Misalkan `hello.go` di folder
kerjamu punya satu `fmt.Println` dan kamu mengomentarinya:

```go
package main

import "fmt"

func main() {
	// fmt.Println("Hi")
}
```

Jalankan:

```bash
go run hello.go
```

Go berhenti dengan error.

Output:

    # command-line-arguments
    .\hello.go:3:8: "fmt" imported and not used

Di Ubuntu path-nya diawali `./`, bukan `.\`; sisanya sama. Error-nya menunjuk
ke baris 3, yaitu `import`, bukan ke komentarnya. Mengomentari
baris terakhir yang memakai `fmt` membuat tidak ada lagi yang memakainya. Ada dua
cara keluar: pertahankan setidaknya satu baris yang memakai `fmt`, atau komentari
juga import-nya:

```go
package main

// import "fmt"

func main() {
	// fmt.Println("Hi")
}
```

Versi itu berhasil dikompilasi, dan tidak mencetak apa pun. Variabel mengikuti aturan
yang sama, seperti yang ditunjukkan Bab 10.

::: note
Ekstensi Go untuk VS Code mungkin menghapus baris `import` yang tidak terpakai dengan
sendirinya saat kamu menyimpan. Kalau begitu, kamu tidak akan melihat error ini, dan
baris `import "fmt"` sudah hilang dari file. Saat kamu memakai `fmt` lagi, ekstensi
itu menambahkan barisnya kembali pada penyimpanan berikutnya, atau kamu bisa
mengetiknya sendiri.
:::

## Header untuk setiap file

Kebiasaan yang layak dibangun: mulai setiap file dengan blok komentar pendek
yang menjelaskan untuk apa file itu. Dirimu di masa depan akan berterima kasih
kepada dirimu sekarang.

```go
/*
Greeting program.
Asks for nothing; just prints a friendly welcome banner.
Written while learning Chapter 08.
*/

package main

import "fmt"

func main() {
	fmt.Println("Welcome!")
}
```

## PR

File PR ada di `exercises/08/homework/`. Setiap file harus tetap bisa dikompilasi
setelah kamu ubah, jadi biarkan setidaknya satu baris yang memakai `fmt` tetap aktif.

::: homework
### Soal 1 — Beri anotasi pada program

Buka `exercises/08/homework/01-annotate.go`. File ini punya beberapa baris
kode yang berfungsi tanpa komentar. Tambahkan header `/* */` atau `//` yang
menjelaskan apa yang dilakukan file, ditambah minimal dua komentar `//` satu baris
yang menjelaskan *mengapa* sebuah baris ada di sana (bukan *apa* yang dilakukannya).
Output tidak boleh berubah.

### Soal 2 — Temukan bug dengan mengomentari

Buka `exercises/08/homework/02-comment-out.go`. Salah satu baris `fmt.Println`-nya
menghasilkan output yang seharusnya tidak ada. Komentari tepat satu baris
sehingga program hanya mencetak dua baris.

Output:

    start
    end

Lakukan dengan menambahkan `//`, bukan dengan menghapus barisnya.

### Soal 3 — Matikan sebuah blok

Buka `exercises/08/homework/03-block-off.go`. Menggunakan satu blok komentar
`/* */`, matikan tiga baris `fmt.Println` di tengah sehingga hanya baris pertama dan
terakhir yang dicetak. Jalankan untuk memastikan.

### Tantangan — Mengapa, bukan apa

Buka `exercises/08/homework/04-why-not-what.go`. File ini penuh dengan komentar
yang tidak berguna karena hanya mengulang kode. Tulis ulang setiap komentar
agar menjelaskan *mengapa* baris itu ada, atau hapus kalau tidak ada yang
berguna untuk dikatakan. Targetkan komentar yang lebih sedikit tapi lebih baik.
:::

Buntu atau sudah selesai? Buka
[halaman solusi PR](08-comments-solutions.html).
