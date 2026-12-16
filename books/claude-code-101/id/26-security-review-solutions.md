# 26. Security review — Solusi PR

## Soal 1 — Klasifikasikan starter

**Cara memikirkannya.** Telusuri kategorinya satu per satu dan tanyakan,
untuk setiap route app itu, apakah route tersebut masuk ke kategori itu.
Tulis hanya yang sudah kamu buktikan dengan request.

**Contoh solusi.** Daftar lengkapnya, dengan perintah dari bab:

| Temuan | Kategori | Severity | Bukti |
|---|---|---|---|
| Judul di daftar tidak di-escape | Injection (XSS) | High | `curl -s localhost:4000/ \| grep onerror` |
| `sort` disambung ke `ORDER BY` | Injection (SQL) | Critical | request `CASE WHEN ...` mengembalikan `integer overflow` untuk tebakan yang benar |
| `/raw` melewati pemeriksaan visibilitas | Access control (IDOR) | High | `curl -s localhost:4000/snippets/1/raw` tanpa cookie |
| `next` tidak diperiksa | Redirect | Medium | login dengan `next=https://evil.example.net/` menjawab `303 https://evil.example.net/` |
| `/debug/vars` mencetak config dan environment | Information disclosure | High | `curl -s localhost:4000/debug/vars` |
| Export key di source dan di `.env` | Secret | High | `grep -rn sk-fake .` dan request `/export?key=...` |
| Error database di response | Information disclosure | Medium | `curl -s "localhost:4000/?sort=nosuchcol"` |
| Tidak ada pemeriksaan asal pada POST | Cross-site request | Low | `POST /snippets/2/delete` lintas situs dengan cookie menjawab `303` |
| Nama yang tidak dikenal gagal 100 kali lebih cepat | Authentication | Low | login yang diukur waktunya untuk `ana` dan `nobody` |
| Tidak ada batas percobaan login | Authentication | Medium | lima puluh password salah, lima puluh `401` |

Tiga yang terakhir lebih tua dari akhir pekan itu; Soal 2 membahasnya.

Severity adalah penilaian. Aturan yang masuk akal: **critical** memberi
penyerang data atau kendali tanpa bantuan user sama sekali; **high**
melakukan hal yang sama untuk satu kelas data, atau dengan sedikit
bantuan (user yang membuka halaman utama); **medium** butuh user yang
tertipu, atau membocorkan informasi yang membantu serangan lain; **low**
adalah defence in depth.

**Kesalahan umum.** Mencatat XSS dua kali, sekali untuk pencarian dan
sekali untuk judul. Itu satu bug: `template.HTML` di sekitar string yang
dikendalikan user.

## Soal 2 — Lebih tua dari diff

**Cara memikirkannya.** Commit akhir pekan tidak menyentuh login atau
pengaturan server. Baca bagian-bagian v2 itu dengan kategori-kategori
tadi di kepala.

**Contoh solusi.** Jalankan v2 (`projects/04-snipbox-v2/finished/`) di
`localhost:4000` dan register `ana`.

**Tidak ada batas percobaan login.** Dua puluh password salah
berturut-turut:

```bash
for i in $(seq 20); do
  curl -s -o /dev/null -w '%{http_code}\n' -d "name=ana&password=wrong$i" localhost:4000/login
done | sort | uniq -c
```

        20 401

Tidak ada yang memperlambat penebak password kecuali cost bcrypt itu
sendiri.

**Login yang gagal mengungkap nama mana yang ada:**

    ana 401 0.054662s
    nobody 401 0.000422s

**Tidak ada security header:**

```bash
curl -s -I localhost:4000/
```

    HTTP/1.1 200 OK
    Content-Type: text/html; charset=utf-8
    Date: Wed, 16 Dec 2026 05:13:27 GMT
    Content-Length: 652

Tidak ada `Content-Security-Policy` (yang seharusnya memblokir script
inline `onerror` dari XSS akhir pekan), tidak ada `X-Frame-Options` atau
`frame-ancestors` (halamannya bisa dimuat dalam frame oleh situs lain),
tidak ada `X-Content-Type-Options`.

Jawaban lain yang juga diterima: tidak ada timeout server
(`slowheader.py` mencetak `still open after 30s`), yang merupakan temuan
denial-of-service, dan tidak ada pemeriksaan asal pada POST.

## Soal 3 — Satu false positive

**Cara memikirkannya.** Log injection berhasil kalau penyerang bisa
mengakhiri baris log yang sedang ditulis dan memulai baris baru yang
terlihat asli. Itu bergantung pada cara logger menulis nilai.

**Contoh solusi.** Versi finished menulis log dengan
`slog.NewJSONHandler`. Kirim nama dengan newline dan entri palsu:

```bash
curl -s -o /dev/null -w '%{http_code}\n' \
  --data-urlencode $'name=nobody\n{"level":"INFO","msg":"security","event":"login","user":"admin"}' \
  -d "password=x" localhost:4000/login
```

    401

Log-nya punya satu baris untuk request itu:

    {"time":"2026-12-16T12:13:12.792412133+07:00","level":"WARN","msg":"security","event":"login_failed","user":"nobody\n{\"level\":\"INFO\",\"msg\":\"security\",\"event\":\"login\",\"user\":\"admin\"}","ip":"127.0.0.1"}

Handler JSON meng-escape newline dan tanda kutip, jadi seluruh input
tetap berada di dalam nilai `user` dari satu entri. Tool yang membaca
log sebagai JSON melihat login gagal dengan nama yang aneh, bukan login
berhasil dari `admin`. Tidak bisa dieksploitasi di sini.

Ini akan bisa dieksploitasi dengan format teks biasa seperti
`log.Printf("login failed for %s", name)`: newline-nya akan memulai baris
baru di file. Ini alasan untuk tetap memakai structured logging (Bab 29),
dan alasan sebuah review menandai pola itu: baris yang sama di codebase
lain adalah temuan yang nyata.
