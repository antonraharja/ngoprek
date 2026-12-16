# 27. Rahasia dan dependency — Solusi PR

File-nya ada di `exercises/27/homework/solutions/`.

## Soal 1 — Semua yang ada di history

**Cara memikirkannya.** `git grep` mencari di satu tree, secara default
working tree. Rahasia yang dihapus di commit berikutnya sudah tidak ada
di sana, tetapi setiap commit sebelum penghapusan itu masih memuatnya.
Kamu perlu mencari di semua commit, atau bertanya ke Git commit mana yang
mengubah jumlah kemunculannya.

**Contoh solusi.** Di repository audit setelah bab ini (commit `.env`,
commit toolchain, dan "Stop tracking .env"):

```bash
git grep -n sk-fake
```

    extras.go:13:const exportKey = "sk-fake-7c1e9a40b2d84f6e93a5c0d1"

Hanya konstantanya: `.env` sudah tidak dilacak. Commit mana yang
menambah atau menghapus string itu:

```bash
git log --all --oneline -S sk-fake
```

    96c38f3 Stop tracking .env
    9df1b7c Weekend: search highlight, sort, export, debug page, notifications, view counter

Dan commit mana yang memuatnya, di file mana, berapa kali:

```bash
git grep -c sk-fake $(git rev-list --all)
```

    96c38f3b0283e4e45651d06a58bbd1ddbf6268f1:extras.go:1
    5dc5605b82f97759a372b3a790e88d8b3ed6cfa0:.env:2
    5dc5605b82f97759a372b3a790e88d8b3ed6cfa0:extras.go:1
    9df1b7c214748fe5b703d2aa8db740379e8fe584:.env:2
    9df1b7c214748fe5b703d2aa8db740379e8fe584:extras.go:1

`git rev-list --all` mencetak setiap commit yang bisa dicapai dari
branch atau tag mana pun; `git grep` mencari di masing-masing. Commit
toolchain (`5dc5605`) tidak menyentuh `.env`, tetapi tetap memuatnya,
sama seperti setiap commit setelah akhir pekan itu sampai file-nya
dihapus. `git log -S` menunjukkan di mana sebuah rahasia masuk dan
keluar; `git grep` atas semua commit menunjukkan di mana saja ia berada.

**Kesalahan umum.** Hanya mencari di branch saat ini. Pakai `--all`:
rahasia di branch yang tidak pernah di-merge siapa pun tetap ada di
repository.

## Soal 2 — Settings

**Cara memikirkannya.** Deny rule masuk ke daftar `deny` di sebelah
`allow`. Rule untuk file menyebut tool-nya (`Read`) dan path relatif
terhadap proyek dengan `./`. Rule untuk perintah menyebut `Bash` dan
perintahnya, dengan `*` sebagai wildcard.

**Contoh solusi.** `exercises/27/homework/solutions/settings.json`:

```json
{
  "permissions": {
    "allow": [
      "Bash(go build *)",
      "Bash(go test *)",
      "Bash(go vet *)"
    ],
    "deny": [
      "Read(./.env)",
      "Read(./.env.*)",
      "Bash(git push *)",
      "Bash(git push)"
    ]
  }
}
```

Periksa:

```bash
python3 -m json.tool .claude/settings.json > /dev/null && echo valid
```

    valid

`Bash(git push *)` cocok dengan `git push origin main`; `Bash(git push)`
yang polos cocok dengan perintah tanpa argumen. Lalu buka `/permissions`
di sebuah session untuk melihat bahwa rule-nya sudah dimuat.

Rule `.env.*` juga memblokir pembacaan `.env.example`. File itu tidak
berisi rahasia, jadi kamu mungkin ingin mengizinkannya secara eksplisit;
deny rule menang atas allow rule, jadi kamu harus mempersempit deny
rule-nya (misalnya `Read(./.env.local)` dan `Read(./.env.production)`).

## Soal 3 — Toolchain berikutnya

**Cara memikirkannya.** Langkah-langkahnya sama seperti di bab. Yang
membuat perpindahannya aman adalah menjalankan pemeriksaan yang sama
sebelum dan sesudah.

**Contoh solusi.**

1. Cari tahu: `govulncheck ./...` (di CI, di setiap push dan sekali
   seminggu) melaporkan kerentanan beserta versi "Fixed in". Halaman
   release history Go mencantumkan setiap release patch.
2. Sebelum: catat ringkasan `govulncheck` dan jalankan
   `go test -race ./...`.
3. Pindah: `go get toolchain@go1.26.N` dengan versi barunya.
4. Sesudah: `go version` menampilkan versi baru; `govulncheck ./...`
   tidak lagi mencantumkan kerentanan yang diperbaiki di versi itu;
   `go test -race ./...` lolos; build dan jalankan app-nya sekali
   (`/healthz` menjawab `ok`).
5. Commit `go.mod` sendirian, dengan alasannya:
   `Build with Go 1.26.N (fixes GO-2026-XXXX)`.

Perintah yang menunjukkan perpindahan itu memperbaiki sesuatu adalah
`govulncheck`, dijalankan sebelum dan sesudah. Tanpa "sebelum", kamu
hanya tahu bahwa tidak ada yang tersisa, bukan bahwa update itulah
penyebabnya.

## Tantangan — Di mana lagi

**Contoh solusi.** Setelah history ditulis ulang dan di-push dengan
force, key lama masih bisa ada di:

- setiap clone yang dibuat sebelum penulisan ulang: laptop rekan kerja,
  server yang deploy dengan `git pull`, runner CI dengan checkout yang
  tersimpan di cache;
- fork dari repository itu;
- layanan hosting: referensi pull request lama, tampilan commit yang
  tersimpan di cache, sampai semuanya dibersihkan;
- environment server yang sedang berjalan dan file `.env`-nya;
- backup dari mesin-mesin tersebut;
- log: export key dikirim lewat URL, jadi setiap access log dan log proxy
  yang mencatat `/export?key=...`;
- scrollback terminal dan shell history siapa pun yang menjalankan `curl`
  dengan key itu;
- history percakapan, kalau key itu pernah ditempel ke prompt atau
  dicetak oleh sebuah perintah selama session;
- history browser, kalau ada yang membuka URL export-nya.

Daftar ini adalah alasan rotate didahulukan. Tidak satu pun dari
tempat-tempat ini bisa dibersihkan dengan pasti; key yang sudah di-rotate
membuat semuanya tidak berbahaya.
