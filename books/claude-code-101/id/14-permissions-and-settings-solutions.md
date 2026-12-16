# 14. Permission dan settings — Solusi PR

File solusinya ada di `exercises/14/homework/solutions/`.

## Soal 1 — Baca aturannya

**Cara berpikir.** Baca setiap aturan sebagai "apa yang bisa terjadi
tanpa ada yang ditanya?" Lalu lihat aturan-aturan itu bersama-sama: dua
aturan yang tidak berbahaya bisa bergabung menjadi satu yang berbahaya.

**Solusi yang dikerjakan.** File `exercises/14/homework/01-settings.json`:

- `defaultMode: acceptEdits`: edit file di proyek jalan tanpa prompt.
  Masuk akal di bawah git.
- Mengizinkan `Bash`: **semua** perintah shell, tanpa prompt. Ini membuat
  `Bash(go test *)` tidak ada gunanya, dan menjadikan deny rule di bawah
  satu-satunya pemeriksaan untuk shell.
- Mengizinkan `WebFetch`: pengambilan dari domain mana pun.
- Mengizinkan `Read(~/.aws/**)`: membaca credential AWS-mu.
- Menolak `Bash(rm -rf *)`: hanya penulisan persis itu. `rm -r -f`,
  `rm -fr`, `find . -delete`, dan script yang menghapus semuanya masih
  diizinkan, karena `Bash` diizinkan.
- Menolak `Read(./.env)`.

Dua aturan yang tidak boleh diterima: `Bash` dan `Read(~/.aws/**)`.
Masing-masing saja sudah masalah; digabung dengan `WebFetch` dan `Bash`
tanpa batas, keduanya membuka jalan untuk membaca credential cloud dan
mengirimnya keluar tanpa prompt sama sekali. Instruksi yang disisipkan
ke file yang dibaca session tidak butuh apa-apa lagi
([Bab 14](14-permissions-and-settings.html), prompt injection).

**Kesalahan umum.**

- Menganggap `Bash(rm -rf *)` di daftar deny sebagai perlindungan. Daftar
  deny berisi penulisan-penulisan berbahaya tidak mungkin lengkap. Lebih
  baik jaga daftar allow tetap sempit.

## Soal 2 — Muncul prompt atau tidak?

**Solusi yang dikerjakan.**

| # | Tindakan | Hasil | Aturan |
|---|---|---|---|
| 1 | `go test ./...` | Jalan | `Bash(go test *)` |
| 2 | `go test -race -run TestHome ./...` | Jalan | `Bash(go test *)` |
| 3 | `go vet ./...` | Jalan | `Bash(go vet *)` |
| 4 | `git status` | Jalan | `Bash(git status)` |
| 5 | `git status --short` | Prompt | Hanya `git status` persis yang diizinkan |
| 6 | `git commit -m "Add search"` | Prompt | Aturan `ask` |
| 7 | `git push origin main` | Ditolak | `Bash(git push *)` |
| 8 | `git push` | Ditolak | `Bash(git push)` |
| 9 | `sqlite3 snipbox.db ...` | Prompt | Tidak ada aturan untuk `sqlite3`. `Read(./**/*.db)` adalah aturan untuk tool Read, bukan untuk perintah shell |
| 10 | Membaca `.env.local` | Ditolak | `Read(./.env.*)` |
| 11 | Mengedit `handlers.go` | Prompt | Mode `default` bertanya sebelum edit |
| 12 | `go mod tidy` | Jalan | `Bash(go mod tidy)` |
| 13 | `go get golang.org/x/crypto` | Prompt | Tidak diizinkan; menambah dependency harus menjadi keputusan |

**Kesalahan umum.**

- Nomor 5: menganggap `Bash(git status)` mencakup flag. Kalau kamu mau
  itu, tambahkan `Bash(git status *)`.
- Nomor 9: menganggap deny rule untuk `.db` memblokir `sqlite3`. Tidak;
  aturan itu memblokir tool Read. Prompt-nya adalah kesempatanmu untuk
  memutuskan.

## Soal 3 — Tulis aturannya

**Solusi yang dikerjakan.** `exercises/14/homework/solutions/03-settings.json`:

```json
{
  "permissions": {
    "allow": [
      "Bash(npm test)",
      "Bash(npm run lint)"
    ],
    "ask": [
      "Bash(npm install)",
      "Bash(npm install *)"
    ],
    "deny": [
      "Read(./config/production.json)",
      "Edit(./config/production.json)",
      "Bash(npm publish)",
      "Bash(npm publish *)"
    ]
  }
}
```

Setiap perintah muncul dua kali kalau bisa dijalankan dengan atau tanpa
argumen. Deny untuk `Edit` tidak diminta di soal, tetapi file yang tidak
boleh dibaca Claude biasanya juga file yang tidak boleh ia timpa.

**Kesalahan umum.**

- Hanya `Bash(npm install *)`: `npm install` tanpa argumen lalu kembali
  ke perilaku default. Di mode `default` itu juga memunculkan prompt,
  tetapi di mode yang lebih longgar mungkin tidak. Aturan `ask` membuatnya
  eksplisit.
- Koma setelah item terakhir. JSON tidak mengizinkannya, dan
  `python3 -m json.tool` melaporkannya.

## Tantangan — Dari mana aturan itu?

Hasil yang umum: sebagian besar aturan allow ada di
`.claude/settings.local.json`, ditulis oleh "do not ask again", dan
banyak yang lebih spesifik dari yang perlu
(`Bash(go test -run TestHome ./...)`) atau lebih luas dari yang
dimaksud (`Bash(curl *)`). Ganti yang spesifik dengan satu pola di
`.claude/settings.json` bersama kalau tim setuju, dan hapus yang luas.
