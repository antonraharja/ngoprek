# 23. Tampilan — Solusi PR

File solusi ada di `exercises/23/homework/solutions/`: template yang sudah
diubah, stylesheet, sebuah screenshot, dan `readme.txt` yang mendaftar
perubahannya.

## Soal 1 — Audit template-nya

**Cara berpikir.** Telusuri setiap template sekali untuk setiap jenis
pengguna: orang dengan ponsel 320 px, orang yang hanya memakai keyboard,
orang dengan screen reader, orang yang membaca setiap kata di teksnya.

**Solusi yang dikerjakan.** Nomor baris mengacu pada
`projects/04-snipbox-v2/finished/templates/`.

| Di mana | Masalah | Siapa yang terdampak | Perbaikan |
|---|---|---|---|
| `register.html:8` | Label mengatakan "10 to 72 characters", server menghitung byte | Siapa saja yang punya huruf beraksen di password-nya | Sebut byte, atau hitung karakter di server dengan batas terpisah 72 byte |
| `base.html:29` | Daftar error tidak diumumkan dan tidak terhubung dengan form | Pengguna screen reader | `role="alert"` pada blok error, `aria-describedby` pada form |
| `base.html:12`, `home.html:20` | Dua elemen `<nav>` tanpa nama | Pengguna screen reader | `aria-label="Account"` dan `aria-label="Pages"` |
| `home.html:13`, `view.html:4` | Waktu dalam UTC dan tidak dinyatakan | Semua orang di luar UTC | `<time datetime="...">` dengan "UTC" di teksnya |
| `static/style.css`, header | Header tidak membungkus; di 320 px dengan nama panjang, Log out berada di luar layar | Pengguna ponsel | `flex-wrap: wrap` pada header dan nav di dalamnya |
| `view.html` | Delete langsung bertindak, tanpa konfirmasi dan tanpa undo | Semua orang | Langkah konfirmasi (lihat Tantangan) |
| `new.html:7` | `maxlength="100"` menghitung code unit UTF-16; server menghitung karakter. Emoji memakai dua unit, jadi browser berhenti di 50 emoji padahal server akan menerima 100 | Pengguna emoji dan beberapa aksara | Hapus `maxlength` dan andalkan pesan dari server, atau terima perbedaannya dan biarkan sebagai petunjuk |
| `new.html:10` | "Public" tanpa penjelasan apa arti private | Pengguna baru | Petunjuk singkat: "Private snippets are visible only to you" |

**Kesalahan umum.** Hanya mendaftar masalah visual. Dua baris pertama sama
sekali tidak terlihat di screenshot.

## Soal 2 — Perbaiki header-nya

**Cara berpikir.** Header-nya adalah baris flex dengan
`justify-content: space-between`. Header itu butuh izin untuk membungkus,
begitu juga nav di dalamnya, yang berisi tiga item saat seseorang login.

**Solusi yang dikerjakan.** Sebuah prompt:

```text
@exercises/23/header-320.png This is the snippet page at 320 px wide,
logged in as a user with a 21-character name. The Log out button is
off screen. Fix static/style.css so the header fits at 320 px without
horizontal scrolling. Do not change the templates. Then tell me how to
check the result at 320, 768 and 1280 px.
```

Perubahan di `exercises/23/homework/solutions/static/style.css`:

```diff
-header { display: flex; justify-content: space-between; align-items: center; gap: 1rem; padding: .75rem 1.5rem; background: #fff; border-bottom: 1px solid #ddd; }
-header nav { display: flex; align-items: center; gap: 1rem; }
+header { display: flex; flex-wrap: wrap; justify-content: space-between; align-items: center; gap: 1rem; padding: .75rem 1.5rem; background: #fff; border-bottom: 1px solid #ddd; }
+header nav { display: flex; flex-wrap: wrap; row-gap: .25rem; align-items: center; gap: 1rem; }
```

Screenshot dengan perbaikan itu, saat login dan saat logout:

```bash
CHROME=google-chrome ./screenshots.sh http://localhost:4000 budi.jar /snippets/1 fixshots/in
CHROME=google-chrome ./screenshots.sh http://localhost:4000 empty.jar / fixshots/out
```

Output:

    wrote fixshots/in/page-320.png
    wrote fixshots/in/page-768.png
    wrote fixshots/in/page-1280.png
    wrote fixshots/out/page-320.png
    wrote fixshots/out/page-768.png
    wrote fixshots/out/page-1280.png

(`empty.jar` adalah file kosong: tanpa cookie, jadi halamannya versi
logout.) Di 320 px saat login, nav pindah ke bawah "Snipbox" dan
item-itemnya bertumpuk: `exercises/23/homework/solutions/header-320-fixed.png`.
Semuanya ada di layar, dan Log out bisa dijangkau. Di 768 dan 1280 px
header-nya satu baris, seperti sebelumnya. Saat logout, header-nya muat
dalam satu baris di ketiga lebar.

**Kesalahan umum.** Menyembunyikan nama pengguna di lebar kecil. Itu
memperbaiki screenshot-nya dan menghapus satu-satunya tanda akun mana yang
sedang login.

## Soal 3 — Error yang diumumkan

**Cara berpikir.** Satu blok bersama, tiga form. Blok itu mendapat `id` dan
`role="alert"`; setiap form menunjuk ke blok itu, tetapi hanya kalau ada
masalah, karena `aria-describedby` harus menyebut elemen yang ada.

**Solusi yang dikerjakan.** Di `base.html`:

```html
{{define "problems"}}{{with .Problems}}<div class="problems" id="problems" role="alert">
<p>Please correct the following:</p>
<ul>{{range .}}<li>{{.}}</li>{{end}}</ul>
</div>{{end}}{{end}}
```

dan di masing-masing dari tiga form:

```html
<form method="post"{{if .Problems}} aria-describedby="problems"{{end}} action="/register">
```

Halaman register setelah percobaan yang gagal:

```bash
curl -s -d "name=ab&password=short" localhost:4000/register | sed -n '/<main>/,/<\/main>/p'
```

Output:

```html
<main>

<h1>Register</h1>
<div class="problems" id="problems" role="alert">
<p>Please correct the following:</p>
<ul><li>Name must be 3 to 32 characters: a-z, 0-9, _ or -.</li><li>Password must be 10 to 72 bytes long.</li></ul>
</div>
<form method="post" aria-describedby="problems" action="/register">
  <label for="name">Name</label>
  <input id="name" name="name" autocomplete="username" required value="ab">
  <label for="password">Password (10 to 72 bytes; a letter such as é counts as 2)</label>
  <input id="password" name="password" type="password" autocomplete="new-password" required>
  <button type="submit">Register</button>
</form>

</main>
```

`go test ./...` masih lulus dengan template baru: test-nya mencari teks dan
status code, bukan markup lama.

## Tantangan — Delete tanpa kesempatan kedua

**Cara berpikir.** Konfirmasi harus terjadi sebelum `POST` yang menghapus.
Di mana pertanyaannya berada: di browser, atau di halaman yang dikirim
server?

**Solusi yang dikerjakan.**

- **Dengan JavaScript**: `onsubmit="return confirm('Delete?')"` pada form.
  Ini melanggar dua aturan bab ini: tanpa JavaScript kecuali diminta, dan
  handler inline yang diblokir Content Security Policy yang ketat (Bagian 6
  menambahkannya). Cara ini juga tidak melakukan apa pun di browser dengan
  JavaScript dimatikan.
- **Tanpa JavaScript**: tombol Delete di halaman snippet menjadi link ke
  `GET /snippets/{id}/delete`, yang menampilkan halaman "Delete *judul*?"
  dengan form `POST` dan link Cancel untuk kembali. Handler untuk `GET`
  memakai pemeriksaan `visibleSnippet` yang sama dan juga memeriksa
  kepemilikan; handler itu tidak mengubah apa pun. `POST`-nya tetap seperti
  semula. Ini butuh satu route, satu handler, satu template, dan dua test
  (pengguna lain mendapat 404 di halaman konfirmasi; halaman konfirmasi
  tidak menghapus).

Yang kedua sesuai dengan aturannya. Pilihan ketiga adalah tetap langsung
menghapus dan menawarkan undo, dengan menandai baris sebagai terhapus untuk
sementara alih-alih menghapusnya. Itu mengubah schema dan setiap query,
yang merupakan fitur tersendiri, bukan perbaikan tampilan.
