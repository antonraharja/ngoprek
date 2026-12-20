# 22. Menambahkan akun

Snipbox v1 tidak punya pengguna. Siapa pun yang bisa menjangkaunya bisa
membaca dan menulis semuanya. Versi 2 menambahkan akun: orang mendaftar dan
login, setiap snippet punya pemilik, sebuah snippet bisa private, dan
pemilik bisa menghapus snippet miliknya sendiri.

Ini perubahan terbesar di buku ini. Perubahan ini menyentuh schema, setiap
handler, template, dan test, dan ini kode keamanan: kesalahan di sini tidak
muncul sebagai halaman rusak, melainkan sebagai seseorang yang membaca apa
yang tidak seharusnya ia baca. Itu membuatnya contoh yang baik tentang cara
menjalankan fitur besar bersama Claude: wawancara, spec, plan, lalu
commit-commit kecil, masing-masing dengan test-nya.

Hasil akhirnya adalah `projects/04-snipbox-v2/finished/`. Bab ini menelusuri
bagaimana hasil itu dibangun, dan kode yang dihasilkannya.

## Wawancara sebelum plan

Prompt seperti "add user accounts" membiarkan puluhan keputusan terbuka,
dan Claude mengisi setiap celah dengan tebakan yang masuk akal. Sebagian
tebakan itu adalah keputusan keamanan. Minta pertanyaannya dulu:

```text
We are adding accounts to Snipbox (see spec.md and CLAUDE.md). Before
any plan, interview me. Ask one question at a time about every decision
this feature needs: data, rules, security, what happens to existing
data, and what is out of scope. Do not suggest answers unless I ask.
When you have no more questions, write the decisions into spec.md
under "v2: accounts" and stop.
```

Pertanyaan yang penting, dengan jawaban yang dipakai Snipbox v2:

| Pertanyaan | Keputusan di v2 |
|---|---|
| Apa nama pengguna yang valid? | 3 sampai 32 karakter: `a-z`, `0-9`, `_`, `-` |
| Aturan password? | 10 sampai 72 byte. bcrypt membaca paling banyak 72 byte, jadi password yang lebih panjang akan terpotong diam-diam |
| Bagaimana password disimpan? | bcrypt, `bcrypt.DefaultCost`, dari `golang.org/x/crypto/bcrypt` |
| Di mana session disimpan? | Tabel `sessions`. Cookie berisi token acak; tabel hanya berisi hash SHA-256-nya |
| Berapa lama session berlaku? | 7 hari |
| Flag cookie? | `HttpOnly`, `SameSite=Lax`, `Path=/`; `Secure` kalau flag baru `-secure-cookies` dipasang |
| Snippet baru public atau private? | Private kecuali kotak "Public" dicentang |
| Apa yang dilihat pengunjung untuk snippet private milik orang lain? | 404, sama seperti snippet yang tidak ada |
| Siapa yang boleh menghapus? | Hanya pemiliknya |
| Data v1 yang sudah ada? | Tidak dimigrasikan: v2 butuh file database baru |
| Di luar scope untuk sekarang | Perlindungan request lintas origin, batas percobaan login, timeout server, security header, log kejadian keamanan. Semua itu di Bagian 6 |

Setiap baris adalah keputusan yang dibuat seseorang, dan dituliskan. Tanpa
wawancara, sebagian dari ini tetap akan ada di kode, sebagai tebakan yang
tidak dilihat siapa pun. Batas 72 byte adalah contoh khas: itu sifat bcrypt
yang tidak diperiksa oleh implementasi yang dibuat terburu-buru.

Dua baris terakhir perlu penjelasan. Membuka database v1 dengan v2 gagal
saat start:

    2026/12/16 12:14:35 apply schema: SQL logic error: no such column: owner_id (1)

Tabel `snippets` dari v1 sudah ada, jadi `CREATE TABLE IF NOT EXISTS`
melewatinya, dan index pada kolom `owner_id` yang tidak ada itu gagal. Itu
hasil yang bisa diterima untuk buku ini, karena kegagalannya jelas terlihat
dan keputusannya tertulis di spec. App dengan pengguna sungguhan butuh
migrasi; PR menulis satu.

Baris di luar scope adalah alasan Bagian 6 ada. v2 belum siap untuk
internet, dan spec mengatakannya. Fitur yang sengaja ditinggalkan dan
dituliskan berbeda dengan fitur yang terlupakan.

## Plan-nya

Setelah spec diperbarui, minta plan di plan mode
([Bab 11](11-plan-mode-and-specs.html)), dan minta plan itu dipotong menjadi
commit-commit:

```text
/plan Implement "v2: accounts" from spec.md. Split the work into
commits that each build, pass go vet and go test, and add their own
tests. For each commit list the files, the functions and the tests.
```

Contoh jawaban yang dipersingkat:

```text
Commit 1: schema and store
  store.go: tables users, sessions; snippets gets owner_id, public;
  indexes; CreateUser, UserByName, CreateSession, SessionUser,
  DeleteSession; ListSnippets(viewerID, query, limit, offset);
  ErrDuplicate.
  store_test.go: duplicate user, visibility per viewer.
Commit 2: register, login, logout
  auth.go: hashToken, startSession, loadSession, currentUser,
  register, login, logout; templates register.html, login.html.
  handlers_test.go: register sets a cookie, wrong password gives 401.
Commit 3: ownership and private snippets
  requireLogin on GET /snippets/new and POST /snippets; owner set
  from the session; checkbox Public; visibleSnippet returns 404 for
  someone else's private snippet, on the page and on /raw.
  handlers_test.go: create needs login, private hidden from others.
Commit 4: delete
  POST /snippets/{id}/delete, owner only; DeleteSnippet with
  owner_id in the WHERE clause.
  store_test.go: only the owner can delete.
Commit 5: navigation and pages
  base.html shows log in / register or the user name and log out.
```

Baca plan itu dibandingkan dengan spec. Setiap keputusan dari tabel harus
ada di suatu tempat di dalamnya. Periksa satu detail khususnya: commit 3
menyebut `/raw` secara eksplisit. `/raw` adalah endpoint yang paling mudah
terlupa, karena tidak me-render template; plan yang hanya menyebut "halaman
snippet" membiarkan snippet private bisa dibaca sebagai teks biasa.

Setujui plan-nya, lalu biarkan Claude bekerja satu commit setiap kali.
Setelah setiap commit, lakukan review dari [Bab 20](20-reviewing-code.html)
sebelum commit berikutnya dimulai:

```text
Do commit 1 of the plan only. Stop after go vet and go test pass,
and show git diff --stat.
```

## Kode yang dihasilkan

Sisa bab ini adalah kode v2: apa yang dilakukan setiap bagian, dan kenapa
ditulis seperti itu. Pakai sebagai tolok ukur untuk apa yang ditulis Claude
untukmu.

### Password

```go
hash, err := bcrypt.GenerateFromPassword([]byte(password), bcrypt.DefaultCost)
```

dan saat login:

```go
if errors.Is(err, ErrNotFound) || bcrypt.CompareHashAndPassword(u.PasswordHash, []byte(password)) != nil {
	a.render(w, r, http.StatusUnauthorized, "login.html",
		map[string]any{"Problems": []string{"Wrong name or password."}, "Name": name})
	return
}
```

bcrypt menambahkan salt acak dan sengaja lambat, jadi tabel hash yang
dicuri mahal untuk diserang. Pesan error-nya sama untuk nama yang tidak
dikenal dan password yang salah, jadi form login tidak memberi tahu
pengunjung nama mana yang ada. (Form itu masih menjawab lebih cepat untuk
nama yang tidak dikenal, karena tidak ada hash yang dibandingkan. Bagian 6
menutup celah itu.)

### Session

```go
func (a *app) startSession(w http.ResponseWriter, userID int64) error {
	b := make([]byte, 32)
	if _, err := rand.Read(b); err != nil {
		return err
	}
	token := base64.RawURLEncoding.EncodeToString(b)
	expires := time.Now().Add(sessionLifetime)
	if err := a.store.CreateSession(hashToken(token), userID, expires); err != nil {
		return err
	}
	http.SetCookie(w, &http.Cookie{
		Name:     sessionCookie,
		Value:    token,
		Path:     "/",
		Expires:  expires,
		HttpOnly: true,
		Secure:   a.secureCookies,
		SameSite: http.SameSiteLaxMode,
	})
	return nil
}
```

- Token-nya 32 byte dari `crypto/rand`, bukan `math/rand`. Token yang bisa
  ditebak adalah session yang bisa ditebak siapa saja.
- Hanya `hashToken(token)`, sebuah hash SHA-256, yang disimpan. Orang yang
  punya salinan database mendapat hash, yang tidak bisa dipakai sebagai
  cookie.
- `HttpOnly` menjauhkan cookie dari JavaScript; `SameSite=Lax` mencegah
  browser mengirimnya bersama sebagian besar request yang dimulai oleh
  situs lain.

`loadSession` berjalan sebelum setiap handler. Fungsi ini mencari hash
cookie-nya dan, kalau session-nya ada dan belum kedaluwarsa, memasukkan
pengguna ke context request. `currentUser(r)` membacanya kembali, dan
`requireLogin` mengalihkan ke `/login` kalau tidak ada pengguna.

### Siapa boleh melihat apa

```go
u := currentUser(r)
if !sn.Public && (u == nil || u.ID != sn.OwnerID) {
	a.notFound(w, r)
	return Snippet{}, false
}
```

Pemeriksaan ini ada di `visibleSnippet`, yang dipakai halaman snippet dan
`/raw`. Jawabannya 404, bukan 403: 403 akan memastikan bahwa snippet dengan
nomor itu ada. Query daftar menerapkan aturan yang sama di SQL:

```sql
WHERE (s.public = 1 OR s.owner_id = ?)
```

Id penonton adalah 0 untuk pengunjung, dan tidak ada pengguna dengan id 0.

Delete memasukkan pemilik ke klausa `WHERE`, jadi database menegakkan
aturannya bahkan kalau sebuah handler lupa:

```go
res, err := s.db.Exec(`DELETE FROM snippets WHERE id = ? AND owner_id = ?`, id, ownerID)
```

Nol baris yang terpengaruh menjadi `ErrNotFound`, dan handler menjawab 404.

## Periksa

Test dulu:

```bash
cd projects/04-snipbox-v2/finished
go test -count=1 -v ./... | grep -E '^(--- |ok)'
```

Output:

    --- PASS: TestHomeEmpty (0.00s)
    --- PASS: TestCreateNeedsLogin (0.00s)
    --- PASS: TestBodyIsEscaped (0.07s)
    --- PASS: TestPrivateSnippetHiddenFromOthers (0.14s)
    --- PASS: TestCreateUserDuplicate (0.00s)
    --- PASS: TestListSnippetsVisibility (0.00s)
    --- PASS: TestListSnippetsSearchEscapesWildcards (0.00s)
    --- PASS: TestDeleteSnippetOnlyOwner (0.00s)
    ok  	example.com/snipbox	0.224s

Lalu dengan tangan, memakai `curl` dan satu file cookie per pengguna.
Jalankan v2 dengan file database baru:

```bash
go run . -addr localhost:4000 -db snipbox-v2.db
```

Di terminal kedua, daftarkan `ana` dan lihat cookie-nya:

```bash
curl -s -i -c ana.jar -d "name=ana&password=correct horse battery" localhost:4000/register | grep -iE '^(HTTP|location|set-cookie)'
```

Output:

    HTTP/1.1 303 See Other
    Location: /
    Set-Cookie: snipbox_session=11vT0tv4BBYIx2GcgvXKwf6M4QmDc7LY47lUJkHqgKQ; Path=/; Expires=Wed, 23 Dec 2026 05:15:53 GMT; HttpOnly; SameSite=Lax

`Secure` tidak ada karena server berjalan tanpa `-secure-cookies`, dan itu
benar untuk `http://localhost`. Di server sungguhan di balik HTTPS, flag itu
harus dipasang ([Bab 30](30-building-and-deploying.html)).

Ana membuat snippet private; lalu Ana, seorang pengunjung, dan pengguna
kedua `budi` mencoba membacanya, dan Budi mencoba menghapusnya:

```bash
curl -s -o /dev/null -w "%{http_code} %{redirect_url}\n" -b ana.jar -d "title=Server notes&body=only for ana" localhost:4000/snippets
curl -s -o /dev/null -w "%{http_code}\n" -b ana.jar localhost:4000/snippets/1
curl -s -o /dev/null -w "%{http_code}\n" localhost:4000/snippets/1
curl -s -o /dev/null -c budi.jar -d "name=budi&password=another fake password" localhost:4000/register
curl -s -o /dev/null -w "%{http_code}\n" -b budi.jar localhost:4000/snippets/1/raw
curl -s -o /dev/null -w "%{http_code}\n" -b budi.jar -X POST localhost:4000/snippets/1/delete
```

Output:

    303 http://localhost:4000/snippets/1
    200
    404
    404
    404

Isi database-nya:

```bash
sqlite3 snipbox-v2.db "SELECT id, name, substr(password_hash,1,7)||'...' FROM users"
sqlite3 snipbox-v2.db "SELECT hex(substr(token_hash,1,8))||'...', user_id, expires FROM sessions"
```

Output:

    1|ana|$2a$10$...
    2|budi|$2a$10$...
    EB3655B9A6FFDE18...|1|2026-12-23 05:15:53
    AE16CD0E34DFBF0E...|2|2026-12-23 05:15:53

`$2a$10$` adalah awal hash bcrypt dengan cost 10. Tabel session berisi
hash, bukan token dari cookie.

::: try-this
Login sebagai `ana` dengan password yang salah dan periksa status code-nya.
Lalu daftarkan `ana` untuk kedua kalinya. Status code apa yang kamu dapat,
dan dari bagian mana di `auth.go` masing-masing berasal?
:::

## Apa yang belum dilakukan v2

v2 benar untuk pengguna yang jujur. v2 belum diperkuat untuk menghadapi
pengguna yang berniat jahat. Hal-hal ini sudah diketahui dan sengaja
ditinggalkan untuk Bagian 6:

- Tidak ada perlindungan terhadap request lintas situs: situs lain bisa
  membuat browser pengguna yang sedang login mengirim `POST` ke Snipbox
  ([Bab 26](26-security-review.html)).
- Tidak ada batas percobaan login.
- Login lebih cepat untuk nama yang tidak dikenal daripada untuk password
  yang salah.
- Tidak ada timeout di server HTTP dan tidak ada batas ukuran body request
  ([Bab 25](25-stability-scan.html)).
- Tidak ada security header.
- Tidak ada log login, kegagalan login, dan request yang ditolak
  ([Bab 29](29-logging-security-events.html)).

Tulis daftar seperti ini untuk setiap fitur yang relevan dengan keamanan
dan belum selesai. Scan di Bagian 6 akan menemukan semua ini; gunanya daftar
itu adalah kamu sudah tahu sebelum scan-nya tahu.

## PR (pekerjaan rumah)

File untuk PR ada di `exercises/22/`.

::: homework
### Soal 1 — Test yang terlewat oleh plan

Test v2 tidak memeriksa login yang gagal, flag cookie, logout, atau delete
lewat HTTP. Tulis test-nya (atau prompt untuknya), sebagai file baru di
samping test yang sudah ada, memakai helper `testClient` di
`handlers_test.go`. Setiap test harus gagal kalau perilaku yang diperiksanya
dihapus.

### Soal 2 — Kenapa token di-hash?

Salinan `snipbox-v2.db` bocor. Jelaskan apa yang bisa dan tidak bisa
dilakukan penyerang dengan tabel `users` dan dengan tabel `sessions`. Lalu
jelaskan apa yang akan berubah kalau tabel session menyimpan token itu
sendiri.

### Soal 3 — 404 atau 403?

Untuk masing-masing berikut, sebutkan apakah Snipbox v2 menjawab 404, 403,
303, atau yang lain, dan kenapa: pengunjung membuka snippet private; Budi
membuka snippet private milik Ana; Budi menghapus snippet public milik Ana;
pengunjung mengirim POST ke `/snippets`. Periksa jawabanmu dengan `curl`.

### Tantangan — Migrasikan data v1

Tulis migrasi yang mengubah database v1 ke schema v2, dengan mempertahankan
setiap snippet. Putuskan siapa pemilik snippet lama dan apakah snippet itu
public, dan pastikan tidak ada yang bisa login sebagai pemilik itu. Uji di
salinan database v1 dan jalankan v2 pada hasilnya.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](22-adding-accounts-solutions.html).
