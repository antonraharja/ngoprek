# 23. Tampilan

Snipbox adalah app web yang di-render di server: template Go menghasilkan
HTML, satu stylesheet lokal mengatur tampilannya, dan tidak ada JavaScript.
Itu membuat tampilannya cukup kecil untuk di-review baris per baris, dan
itulah inti bab ini. Claude menulis template dan CSS dengan cepat. Apakah
hasilnya bisa dipakai orang di ponsel, dengan keyboard, atau dengan screen
reader adalah hal yang kamu periksa.

Bab ini memakai template Snipbox v2 di
`projects/04-snipbox-v2/finished/templates/` dan menemukan masalah di
dalamnya dengan tiga alat: membaca markup, melihat halaman di beberapa
lebar layar, dan memberi Claude screenshot.

## Bagaimana template-template itu tersusun

`base.html` mendefinisikan kerangka halaman: `<head>`, header dengan
navigasi, dan `<main>`. Setiap template halaman (`home.html`, `new.html`,
`view.html`, `login.html`, `register.html`, `notfound.html`) mendefinisikan
dua blok, `title` dan `main`, yang dipanggil oleh kerangkanya:

```html
{{define "title"}}New snippet{{end}}
{{define "main"}}
<h1>New snippet</h1>
{{template "problems" .}}
<form method="post" action="/snippets">
  ...
</form>
{{end}}
```

`parsePages` di `app.go` mem-parse `base.html` bersama setiap halaman, dan
`render` mengeksekusi template `base` dengan sebuah map berisi data.
Template-template itu di-embed ke dalam binary dengan `//go:embed`, begitu
juga `static/style.css`. App yang sudah jadi berupa satu file tanpa request
eksternal.

`html/template` meng-escape setiap nilai sesuai tempat munculnya: teks
HTML, atribut, URL. Body snippet yang berisi `<script>` tampil sebagai teks.
`TestBodyIsEscaped` memeriksa ini. Dua hal membatalkan perlindungan itu:
mengubah string menjadi `template.HTML`, dan membangun HTML dengan fungsi
string di Go. Kalau Claude menyarankan salah satunya "supaya baris barunya
tampil" atau "untuk menyorot kata yang dicari", jawabannya tidak. Bagian 6
menunjukkan apa yang terjadi kalau seseorang menjawab ya
([Bab 26](26-security-review.html)).

## Aturan untuk prompt tampilan

Masukkan aturan yang berlaku untuk setiap halaman ke `CLAUDE.md`, supaya
setiap prompt tidak perlu mengulanginya:

```text
## Interface
- Server-rendered html/template pages only. No JavaScript unless asked.
- One local stylesheet, static/style.css. No CDN, no external fonts,
  no icon libraries, no CSS framework.
- Every input has a <label for>. Every form shows its errors above the
  form and keeps what the user typed, except passwords.
- Actions that change data are POST forms with a <button>, never links.
- Never use template.HTML or build HTML in Go.
```

Aturan tentang POST adalah alasan "Log out" di Snipbox berupa form kecil
dengan tombol, bukan link. Link adalah GET, dan browser, pratinjau link,
dan prefetcher mengambil URL GET tanpa bertanya kepada siapa pun.

Prompt untuk perubahan halaman lalu menggambarkan halamannya, bukan
teknologinya:

```text
On the snippet page, show the owner's name and the date on one line
under the title, then a link "raw" to the plain-text version. Only the
owner sees a Delete button below the body.
Check the page at 320 px width.
```

## Form

Form adalah tempat sebagian besar masalah tampilan berada. Lihat halaman
register v2 setelah percobaan yang gagal:

```bash
curl -s -d "name=ab&password=short" localhost:4000/register | sed -n '/<main>/,/<\/main>/p'
```

Output:

```html
<main>

<h1>Register</h1>
<ul class="problems"><li>Name must be 3 to 32 characters: a-z, 0-9, _ or -.</li><li>Password must be 10 to 72 bytes long.</li></ul>
<form method="post" action="/register">
  <label for="name">Name</label>
  <input id="name" name="name" autocomplete="username" required value="ab">
  <label for="password">Password (10 to 72 characters)</label>
  <input id="password" name="password" type="password" autocomplete="new-password" required>
  <button type="submit">Register</button>
</form>

</main>
```

Yang baik: setiap input punya label yang terhubung dengan `for` dan `id`,
nama yang diketik tetap ada, password tidak, `autocomplete` memberi tahu
password manager apa isi setiap field, dan status code-nya 422.

Yang kurang baik:

- Label mengatakan "10 to 72 characters", pesan error mengatakan "bytes",
  dan server menghitung byte. Password berisi sepuluh karakter `é` adalah
  dua puluh byte, jadi keduanya cocok untuk kasus itu; password berisi lima
  `é` adalah sepuluh byte dan diterima (server menjawab 303 dan membuat
  akunnya), walaupun label mengatakan password itu terlalu pendek. Label
  harus mengatakan apa yang diperiksa server.
- Daftar error tidak terhubung dengan form. Pengguna screen reader yang
  mengirim form akan kembali ke halaman yang sama dan tidak mendengar apa
  pun tentang error-nya kecuali ia mencarinya. `role="alert"` pada blok
  error membuat screen reader mengumumkannya, dan `aria-describedby` pada
  form menghubungkan keduanya.

## Markup yang menyatakan apa dirinya

Screen reader dan pengguna keyboard menelusuri halaman berdasarkan
strukturnya: heading, landmark (`header`, `nav`, `main`), list, tombol.
Snipbox v2 sebagian besar sudah benar karena template-nya memakai elemen
HTML biasa. Dua detail kurang:

- Halaman punya dua elemen `<nav>`: link akun di header dan link "Newer /
  Older" di halaman depan. Screen reader menampilkan keduanya sebagai
  "navigation" tanpa cara membedakannya. Masing-masing butuh `aria-label`.
- Waktu ditampilkan sebagai `16 Dec 2026 05:06`. Itu UTC, dan halamannya
  tidak mengatakannya. Elemen `<time datetime="...">` dengan "UTC" di
  teksnya memperbaiki bagian yang dibaca mesin sekaligus bagian yang
  dibaca manusia.

Minta Claude melakukan audit sebelum meminta perbaikan:

```text
Do not change any files. Review the templates in templates/ and
static/style.css for accessibility and usability problems: labels,
error messages, landmarks, headings, keyboard use, color contrast,
text that does not match what the server checks, and anything that
breaks at 320 px. For each problem give the file and line, who is
affected, and the smallest fix.
```

Lalu pilih apa yang diperbaiki, seperti review lainnya
([Bab 20](20-reviewing-code.html)).

## Beberapa lebar layar

Halaman rusak di lebar yang tidak pernah dicoba siapa pun. Buka developer
tools di browser, beralih ke tampilan responsive atau device, dan coba
lebar 320, 768 dan 1280 piksel. Lakukan dalam keadaan logout dan login:
header-nya punya isi yang berbeda di masing-masing keadaan.

Pemeriksaan yang sama bisa dibuat skrip dengan Chrome atau Chromium
headless. `exercises/23/screenshots.sh` mengambil satu halaman dengan file
cookie dari [Bab 22](22-adding-accounts.html), dan menyimpan screenshot di
tiga lebar:

```bash
CHROME=google-chrome ./screenshots.sh http://localhost:4000 budi.jar /snippets/1 shots
```

Output:

    wrote shots/page-320.png
    wrote shots/page-768.png
    wrote shots/page-1280.png

`CHROME` menyebut binary browser di sistemmu: `google-chrome`, `chromium`,
atau path lengkap ke Chrome di macOS dan Windows.

Di lebar 1280 dan 768 piksel, halaman v2 baik-baik saja. Di 320 piksel,
saat login sebagai pengguna dengan nama panjang, header-nya tidak muat:
`exercises/23/header-320.png` menunjukkannya. "Snipbox" dan "New snippet"
terlihat, nama pengguna melewati tepi kanan, dan tombol "Log out" sama
sekali tidak ada di layar. Halamannya bergulir ke samping, dan pengguna di
ponsel kecil tidak punya cara yang terlihat untuk logout.

Tidak ada yang menulis bug di sini. Header-nya adalah baris flex, dan baris
flex tidak membungkus kecuali diperintahkan. Dengan nama pendek, atau saat
logout, header-nya muat; masalahnya hanya muncul pada satu kombinasi lebar,
keadaan, dan data.

## Memberi Claude screenshot

Claude bisa membaca gambar. Tempel screenshot ke prompt (Ctrl+V; Cmd+V di
iTerm2; Alt+V di Windows dan WSL), seret file-nya masuk, atau berikan
path-nya:

```text
@exercises/23/header-320.png This is the snippet page at 320 px wide,
logged in as a user with a 21-character name. The Log out button is
off screen. Fix static/style.css so the header fits at 320 px without
horizontal scrolling. Do not change the templates. Then tell me how to
check the result at 320, 768 and 1280 px.
```

Screenshot menjawab pertanyaan yang lambat dijelaskan dengan kata-kata: apa
yang meluap, apa yang bertumpuk, apa yang terlalu kecil. Screenshot tidak
menunjukkan apa yang didengar screen reader atau apa yang terjadi saat
focus; untuk itu, sumbernya adalah markup.

Setelah perbaikan, ambil screenshot lagi. Lalu periksa bahwa tidak ada hal
lain yang berubah: jalankan test, dan lihat satu halaman di setiap lebar.

::: try-this
Daftarkan pengguna dengan nama sepanjang 32 karakter, batas maksimumnya.
Ambil screenshot halaman depan dan halaman snippet. Di lebar berapa
header-nya rusak? Lalu coba judul snippet panjang tanpa spasi, seperti
sebuah URL.
:::

## Stylesheet tetap kecil

`static/style.css` di v2 berisi 25 baris. Claude cenderung memperbesar
stylesheet: setiap perbaikan menambah satu aturan, jarang yang menghapus.
Setiap beberapa perubahan, minta pembersihan di commit tersendiri:

```text
Do not change the templates. In static/style.css, remove rules that no
template uses, merge duplicates, and keep everything else as it is.
List what you removed and why.
```

Lalu ambil screenshot lagi. Aturan yang terlihat tidak dipakai mungkin milik
keadaan halaman yang tidak kamu coba, seperti pesan error atau pager.

## PR (pekerjaan rumah)

File untuk PR ada di `exercises/23/`.

::: homework
### Soal 1 — Audit template-nya

Baca template Snipbox v2 dan daftar setidaknya lima masalah tampilan:
aksesibilitas, teks yang salah atau menyesatkan, informasi yang kurang,
atau perilaku yang tidak diharapkan pengguna. Untuk masing-masing,
sebutkan file-nya, siapa yang terdampak, dan perbaikannya.

### Soal 2 — Perbaiki header-nya

Dengan `exercises/23/header-320.png`, tulis prompt yang memperbaiki
header, lalu buat perubahannya (bersama Claude atau dengan tangan) di
salinan v2. Ambil screenshot di 320, 768 dan 1280 piksel, saat login dengan
nama panjang, dan saat logout.

### Soal 3 — Error yang diumumkan

Ubah blok bersama `problems` di `base.html` supaya screen reader
mengumumkannya, dan hubungkan dengan form di halaman register, login, dan
snippet baru. Tunjukkan HTML halaman register setelah percobaan yang gagal.

### Tantangan — Delete tanpa kesempatan kedua

Tombol Delete langsung menghapus snippet. Jelaskan dua cara meminta
konfirmasi lebih dulu: satu yang butuh JavaScript dan satu yang tidak. Mana
yang sesuai dengan aturan di bab ini, dan apa yang dibutuhkan masing-masing
di handler dan template?
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](23-the-interface-solutions.html).
