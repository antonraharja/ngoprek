# 22. Menambahkan akun — Solusi PR

File solusi ada di `exercises/22/homework/solutions/`.

## Soal 1 — Test yang terlewat oleh plan

**Cara berpikir.** Untuk setiap test, sebutkan perilakunya, lalu perubahan
yang akan merusaknya. Test yang masih lulus ketika perilakunya dihapus tidak
memeriksa apa pun.

**Solusi yang dikerjakan.** `exercises/22/homework/solutions/accounts_more_test.go`
menambahkan empat test. Salin ke `projects/04-snipbox-v2/finished/` (atau
v2 milikmu) dan jalankan:

```bash
go test -count=1 -race -run 'Login|Cookie|Logout|Delete' -v ./... | grep -E '^(---|ok)'
```

Output:

    --- PASS: TestLoginWrongPassword (1.31s)
    --- PASS: TestSessionCookieFlags (0.65s)
    --- PASS: TestLogoutEndsSession (0.65s)
    --- PASS: TestDeleteOverHTTP (1.31s)
    --- PASS: TestCreateNeedsLogin (0.01s)
    --- PASS: TestDeleteSnippetOnlyOwner (0.01s)
    ok  	example.com/snipbox	4.943s

(Pola `-run` itu juga cocok dengan dua test yang sudah ada.) Apa yang dijaga
setiap test baru:

- `TestLoginWrongPassword`: 401 dan tanpa cookie. Rusak kalau login yang
  gagal memulai session.
- `TestSessionCookieFlags`: `HttpOnly`, `SameSite=Lax` dan `Path=/` di
  cookie session. Rusak kalau sebuah flag hilang di edit berikutnya.
- `TestLogoutEndsSession`: menyimpan cookie, logout, lalu mengirim cookie
  lama itu lagi dan mengharapkan redirect ke `/login`. Rusak kalau logout
  hanya menghapus cookie di browser dan membiarkan session di database. Ini
  yang paling penting dari keempatnya: menghapus cookie saja adalah
  kesalahan umum, dan test yang hanya memeriksa response `/logout` tidak
  melihatnya.
- `TestDeleteOverHTTP`: pengguna lain mendapat 404, pemilik mendapat 303,
  dan snippet-nya hilang sesudahnya.

Masing-masing test butuh sekitar satu detik karena bcrypt memang sengaja
lambat.

**Kesalahan umum.** Hanya memeriksa bahwa `Set-Cookie` tidak kosong setelah
mendaftar. Cookie tanpa `HttpOnly` atau dengan `SameSite=None` lolos test
itu. Periksa setiap atribut berdasarkan namanya.

## Soal 2 — Kenapa token di-hash?

**Cara berpikir.** Tanyakan apa yang bisa dilakukan penyerang dengan setiap
tabel *saat itu juga*, tanpa kerja tambahan, dan apa yang bisa dilakukannya
dengan banyak waktu komputasi.

**Solusi yang dikerjakan.**

- `users`: nama dan hash bcrypt. Penyerang tidak bisa login dengan hash.
  Penyerang bisa mencoba menebak password secara offline: setiap tebakan
  butuh satu komputasi bcrypt, yang sengaja lambat, dan salt membuat setiap
  pengguna harus diserang secara terpisah. Password yang pendek atau umum
  tetap akan terbongkar, itulah sebabnya ada panjang minimum.
- `sessions`: hash SHA-256 dari token dan id penggunanya. Cookie harus
  berisi token, dan SHA-256 tidak bisa dibalik. Token berisi 32 byte acak,
  jadi menebaknya dari hash tidak mungkin dalam praktik. Penyerang hanya
  tahu siapa yang punya session dan sampai kapan, tidak lebih.
- Kalau tabel itu menyimpan token-nya sendiri, setiap baris akan menjadi
  login yang berfungsi selama 7 hari. Backup yang bocor akan memberi akses
  ke setiap akun yang sedang login tanpa perlu menebak apa pun.

Hash yang cepat seperti SHA-256 cocok untuk token dan salah untuk password.
Token punya 256 bit acak; password punya jauh lebih sedikit, dan hash yang
cepat membuat penyerang bisa mencoba miliaran tebakan per detik.

## Soal 3 — 404 atau 403?

**Cara berpikir.** Temukan fungsi yang menjawab setiap request:
`visibleSnippet`, `requireLogin` atau `DeleteSnippet`.

**Solusi yang dikerjakan.** Dengan `ana` dan `budi` terdaftar, snippet
private Ana nomor 1 dan snippet public Ana nomor 2:

| Request | Status | Kenapa |
|---|---|---|
| Pengunjung membuka snippet 1 | 404 | `visibleSnippet`: tidak public, tidak ada pengguna |
| Budi membuka snippet 1 | 404 | `visibleSnippet`: tidak public, bukan pemiliknya |
| Budi menghapus snippet 2 | 404 | `DeleteSnippet` tidak memengaruhi baris mana pun karena `owner_id = ?` |
| Pengunjung mengirim POST ke `/snippets` | 303 ke `/login` | `requireLogin` |

Pemeriksaan `curl` untuk dua yang terakhir:

```bash
curl -s -o /dev/null -w "%{http_code}\n" -b ana.jar -d "title=Public one&body=x&public=on" localhost:4000/snippets
curl -s -o /dev/null -w "%{http_code}\n" -b budi.jar -X POST localhost:4000/snippets/2/delete
curl -s -o /dev/null -w "%{http_code} %{redirect_url}\n" -d "title=x&body=y" localhost:4000/snippets
```

Output:

    303
    404
    303 http://localhost:4000/login

Snipbox tidak pernah menjawab 403 untuk kasus-kasus ini. 403 akan berarti
"ini ada, dan kamu tidak boleh memilikinya", dan untuk snippet private itu
sudah lebih banyak dari yang boleh diketahui pengunjung.

## Tantangan — Migrasikan data v1

**Cara berpikir.** v2 butuh `owner_id` dan `public` di setiap snippet, dan
pemilik harus berupa baris di `users`. SQLite bisa menambah kolom dengan
`ALTER TABLE`, tetapi tidak bisa menambah kolom `NOT NULL REFERENCES` dengan
default yang bukan NULL selagi foreign key aktif. Cara SQLite yang biasa
adalah: buat tabel baru, salin, hapus tabel lama, ganti nama.

**Solusi yang dikerjakan.** `exercises/22/homework/solutions/migrate-v1-to-v2.sql.txt`:

- membuat `users` dengan satu akun, `imported`, yang `password_hash`-nya
  berupa satu byte nol. bcrypt menolaknya sebagai hash, jadi tidak ada
  password yang bisa login;
- menyalin setiap snippet ke tabel baru dengan pemilik itu dan
  `public = 1` (di v1 semuanya terlihat oleh semua orang, jadi menjadikannya
  private akan mengubah apa yang bisa dilihat orang);
- menghapus tabel lama dan mengganti nama tabel baru, semuanya dalam satu
  transaksi.

v2 membuat index dan tabel `sessions` sendiri saat start berikutnya. Pada
salinan database v1 dengan satu snippet:

```bash
sqlite3 snipbox.db ".backup mig.db"
sqlite3 mig.db < migrate-v1-to-v2.sql.txt
sqlite3 mig.db "SELECT s.id, u.name, s.title, s.public FROM snippets s JOIN users u ON u.id = s.owner_id; PRAGMA foreign_key_check;"
```

Output:

    1|imported|Greeting|1

`PRAGMA foreign_key_check` tidak mencetak apa pun: setiap `owner_id`
menunjuk ke seorang pengguna. Saat dijalankan dengan `mig.db`, v2
menampilkan snippet itu sebagai milik `imported`, dan login sebagai
`imported` dijawab 401.

**Kesalahan umum.** Menjalankan migrasi pada satu-satunya salinan. Buat
backup dulu, dan simpan sampai app yang sudah dimigrasikan berjalan
beberapa waktu. Juga: membiarkan Claude menjalankan migrasi terhadap file
database yang sebenarnya selama session. Berikan salinan, dan tolak
penulisan ke file yang sebenarnya di settings project
([Bab 14](14-permissions-and-settings.html)).
