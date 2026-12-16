# 16. Fitur pertama — Solusi PR

File untuk soal-soal ini ada di `exercises/16/homework/`.

## Soal 1 — Tampilan raw

**Soal.** Tulis prompt untuk `GET /snippets/{id}/raw`.

**Cara berpikir.** Salin faktanya dari spec, bukan dari ingatan: content
type, "body persis seperti yang disimpan", dan aturan 404 yang sama dengan
halaman snippet. Lalu sebutkan kode mana yang dipakai ulang, dan bagaimana
hasilnya akan diperiksa.

**Solusi yang dikerjakan.**

```text
Add GET /snippets/{id}/raw as described in spec.md: the body exactly
as stored, Content-Type text/plain; charset=utf-8, and 404 for the
same cases as GET /snippets/{id}. Reuse the id parsing and lookup of
viewSnippet instead of copying it. Add a "raw" link on the snippet
page. Done when go vet ./... passes and curl shows a snippet whose body
contains <b> unchanged, with the text/plain content type.
```

Dua detail penting. "Pakai ulang, jangan salin" mencegah salinan kedua
dari parsing id yang bisa menyimpang dari yang pertama (di Bagian 6,
lookup hasil salinan yang melewatkan satu pemeriksaan menjadi temuan
keamanan). Dan pemeriksaannya memakai body yang berisi `<b>`, karena
tampilan raw yang tanpa sengaja meng-escape HTML akan lolos pemeriksaan
dengan teks biasa.

**Kesalahan umum.** Meminta `text/plain` tanpa charset. Tanpa itu,
browser menebak encoding-nya, dan teks non-ASCII bisa tampil salah.

## Soal 2 — Review sebuah diff

**Soal.** Temukan setidaknya empat masalah di
`exercises/16/homework/02-diff.txt`.

**Cara berpikir.** Telusuri checklist handler dari bab ini (aturan spec,
return setelah error, apa yang sampai ke client) dan checklist store
(parameter, error), lalu template-nya.

**Solusi yang dikerjakan.**

1. **Stored XSS.** `template.HTML(strings.ReplaceAll(sn.Body, "\n",
   "<br>"))` memberi tahu `html/template` bahwa body adalah HTML yang
   aman. Body yang berisi `<script>` dikirim ke browser sebagai script.
   Tujuannya (mempertahankan baris baru) sama sekali tidak butuh HTML:
   `<pre>` sudah mempertahankannya. `CLAUDE.md` melarang `template.HTML`
   untuk input pengguna karena alasan ini.
2. **SQL injection.** Id dari URL ditempelkan ke teks SQL dengan
   `fmt.Sprintf`. Request untuk `/snippets/1 OR 1=1` (di-encode sebagai
   URL) mengubah query-nya. Pakai parameter `?`, dan parse id sebagai
   angka dulu.
3. **Status yang salah untuk id buruk, dan semua error disembunyikan
   sebagai 404.** Setiap error dari `scanSnippet` menjadi 404, termasuk
   kegagalan database, yang seharusnya menjadi 500 di log. Dan handler
   melewati store (`a.store.db` langsung), jadi penanganan `ErrNotFound`
   milik store tidak dipakai.
4. **`return` hilang setelah `http.Error`.** Kalau `ParseForm` gagal,
   handler menulis 400 lalu tetap lanjut.
5. **Byte, bukan karakter.** `len(title)` menghitung byte. Judul 60
   karakter Jepang bisa lebih dari 100 byte dan ditolak secara keliru.
   Pakai `utf8.RuneCountInString`.
6. **Validasi tidak cocok dengan spec.** Body yang hanya berisi spasi
   diterima; halaman 422 mendapat `nil`, jadi tidak ada pesan dan nilai
   yang diisi hilang.
7. **Detail error dikirim ke client.** `http.Error(w, err.Error(), 500)`
   menampilkan teks error database ke pengunjung. Spec bilang detailnya
   hanya masuk ke log.
8. **302, bukan 303.** Setelah POST, 303 See Other menyatakan secara
   eksplisit bahwa request berikutnya adalah GET. Dalam praktiknya browser
   memperlakukan 302 dengan cara yang sama, tetapi spec bilang 303.

Item 1 dan 2 adalah yang paling penting, dan keduanya tidak terlihat
ketika kamu mencoba fitur di browser dengan input normal. Itulah sebabnya
diff-nya dibaca, bukan hanya hasilnya.

**Kesalahan umum.** Menemukan 1 dan 2 lalu berhenti, seolah sisanya hanya
soal gaya. Item 3, 4, dan 7 juga bug.

## Soal 3 — Acceptance criteria dengan curl

**Soal.** Periksa criteria 7, 8, dan 9 dengan curl.

**Solusi yang dikerjakan.** Dengan server berjalan di `localhost:4000`.

Criterion 7, judul kosong dijawab 422, menampilkan pesan dan
mempertahankan body:

```bash
curl -s -w "\n%{http_code}\n" -d 'title=&body=keep+me' localhost:4000/snippets \
  | sed -n '/<main>/,/<\/main>/p;$p'
```

    <main>

    <h1>New snippet</h1>
    <ul class="problems"><li>Title must be 1 to 100 characters.</li></ul>
    <form method="post" action="/snippets">
      <label for="title">Title</label>
      <input id="title" name="title" maxlength="100" required value="">
      <label for="body">Body</label>
      <textarea id="body" name="body" rows="16" required>keep me</textarea>
      <button type="submit">Save</button>
    </form>

    </main>
    422

Criterion 8, 20000 karakter diterima dan 20001 ditolak. Tulis body-nya ke
file dan biarkan curl meng-encode-nya:

```bash
python3 -c "print('a'*20000,end='')" > b20000.txt
python3 -c "print('a'*20001,end='')" > b20001.txt
curl -s -o /dev/null -w "%{http_code}\n" --data-urlencode title=long \
  --data-urlencode body@b20000.txt localhost:4000/snippets
curl -s -o /dev/null -w "%{http_code}\n" --data-urlencode title=long \
  --data-urlencode body@b20001.txt localhost:4000/snippets
```

    303
    422

Criterion 9, script di body ditampilkan sebagai teks:

```bash
curl -s -o /dev/null -w "%{redirect_url}\n" --data-urlencode title=xss \
  --data-urlencode 'body=<script>alert(1)</script>' localhost:4000/snippets
curl -s localhost:4000/snippets/2 | grep -n script
```

    http://localhost:4000/snippets/2
    20:<pre><code>&lt;script&gt;alert(1)&lt;/script&gt;</code></pre>

(Id-nya tergantung berapa snippet yang sudah kamu buat sebelumnya.)

**Kesalahan umum.** Menguji batas hanya dari sisi yang salah. Pemeriksaan
bahwa 20001 ditolak juga lolos untuk batas 100. Uji kedua sisi setiap
batas: nilai valid terbesar dan nilai tidak valid terkecil.

Perintah-perintah ini layak disimpan. [Bab 18](18-tests.html) mengubah
pemeriksaan seperti ini menjadi test Go yang berjalan di setiap
perubahan.

## Tantangan — Kenapa buffer

**Solusi yang dikerjakan.** Dengan `render` yang mengeksekusi langsung ke
`w` dan `{{.Snippet.Titel}}` di `view.html`, request untuk sebuah snippet
memberi:

    HTTP/1.1 200 OK
    Content-Type: text/html; charset=utf-8
    Date: Wed, 16 Dec 2026 05:08:29 GMT
    Content-Length: 380

    <!DOCTYPE html>
    <html lang="en">
    ...
    <main>

    <h1>Internal Server Error

dan log-nya:

    GET /snippets/1: template: view.html:3:14: executing "main" at <.Snippet.Titel>: can't evaluate field Titel in type interface {}
    http: superfluous response.WriteHeader call from main.(*app).serverError (app.go:89)

Baris demi baris:

- `200 OK`: `render` memanggil `w.WriteHeader(200)` sebelum mengeksekusi
  template. Begitu status terkirim, ia tidak bisa diubah.
- HTML sampai `<h1>`: template menulis semua yang ada sebelum field yang
  rusak, dan `net/http` mengirimnya.
- `Internal Server Error` di tengah halaman: `serverError` memanggil
  `http.Error`, yang menulis teksnya ke response yang sama.
- `superfluous response.WriteHeader call`: `http.Error` mencoba mengatur
  status 500, dan `net/http` melaporkan bahwa status sudah terkirim,
  sambil menyebut pemanggilnya.
- `can't evaluate field Titel in type interface {}`: datanya adalah
  `map[string]any`, jadi `.Snippet` adalah `any` yang berisi `Snippet`;
  pesannya menyebut tipe statisnya. Posisi `view.html:3:14` adalah baris
  3, kolom 14 dari template.

Alat monitoring yang menghitung response 5xx tidak akan melihat error
ini: status-nya 200. Dengan buffer, template gagal sebelum apa pun
ditulis, dan client mendapat 500 yang bersih.

Untuk membatalkan kedua perubahan:

```bash
git restore app.go templates/view.html
```
