# 14a. Menyusun permission proyek — Solusi PR

File solusinya ada di `exercises/14/homework/solutions/`.

## Soal 1 — Aturan mana yang memutuskan

**Cara berpikir.** Periksa deny dulu, lalu ask, lalu allow, dan berhenti
di daftar pertama yang punya kecocokan. Untuk perintah gabungan, deny
atau ask rule cukup cocok dengan satu bagian. Untuk perintah apa pun,
aturannya harus cocok dengan teks seperti yang diketik. Kalau tidak ada
yang cocok, mode yang memutuskan; di mode default itu berarti prompt.

**Solusi yang dikerjakan.**

| | Hasil | Alasan |
|---|---|---|
| A | Ditolak | Deny `Bash(git push *)` diperiksa sebelum allow. Allow yang lebih spesifik tidak membantu |
| B | Prompt | Ask `Bash(git commit *)` diperiksa sebelum allow `Bash(git commit -m *)` |
| C | Ditolak | Daftar dari semua file settings digabung; deny di tingkat user memblokir allow proyek |
| D | Prompt | Perintahnya dipecah; `git commit -m x` cocok dengan ask rule. Bahwa `go test` diizinkan tidak berpengaruh |
| E | Prompt | `git clean -fdx` adalah satu bagian perintah gabungan dan cocok dengan ask rule. Ini contoh dari dokumentasi sendiri |
| F | Prompt | `sh -c '...'` bukan teks `curl ...`, jadi deny rule tidak cocok. Tidak ada aturan yang cocok, dan mode default bertanya |

**Kesalahan umum.**

- Mengira aturan paling spesifik yang menang, seperti firewall dengan
  aturan berurutan. Kespesifikan tidak mengubah urutan.
- Membaca F sebagai ditolak. Deny rule-nya soal teks. Prompt adalah
  pemeriksaan yang tersisa, dan alasan untuk membacanya.

## Soal 2 — Path

**Cara berpikir.** Lihat awal setiap pola: `//` adalah root file system,
`~/` folder home-mu, `/` root proyek (aturannya ada di file settings
proyek), `./` direktori tempat Claude dijalankan, dan nama saja cocok di
kedalaman mana pun. Lalu cek `*` (satu segmen) dibanding `**` (kedalaman
mana pun).

**Solusi yang dikerjakan**, Claude dijalankan di `/home/ana/snipbox`:

| Aturan | Cocok dengan |
|---|---|
| 1 `Read(.env)` | a, b |
| 2 `Read(/.env)` | a |
| 3 `Read(./.env)` | a |
| 4 `Read(~/.env)` | c |
| 5 `Read(//home/ana/snipbox/deploy/*.conf)` | e. Bukan d: `*` tidak masuk ke `caddy/` |
| 6 `Read(/deploy/**)` | b, d, e |

Kalau dijalankan di `/home/ana/snipbox/deploy`, hanya aturan 3 yang
berubah: `./.env` sekarang berarti `deploy/.env`, jadi cocok dengan b dan
tidak lagi dengan a. Aturan 2 dan 6 terikat ke root proyek oleh `/` di
depannya, aturan 4 ke folder home, aturan 5 ke root file system.

**Kesalahan umum.**

- Menganggap `/.env` sebagai path absolut. Di settings proyek, satu garis
  miring berarti root proyek; path absolut butuh dua.
- Memakai `./` di file bersama. Hasilnya tergantung di mana setiap orang
  menjalankan Claude.

## Soal 3 — Sandbox-mu

**Cara berpikir.** Nilainya berasal dari mesinmu, jadi tempatnya di file
lokal. Jalankan `go env GOCACHE GOMODCACHE GOPROXY GOSUMDB` dan salin
yang dicetaknya; jangan mengetik path dari ingatan atau dari buku ini.

**Solusi yang dikerjakan.** `exercises/14/homework/solutions/14a-03-settings.local.json`,
untuk mesin yang dipakai di buku ini:

```json
{
  "permissions": {
    "defaultMode": "acceptEdits"
  },
  "sandbox": {
    "enabled": true,
    "filesystem": {
      "allowWrite": [
        "/home/ana/.cache/go-build",
        "/home/ana/go/pkg/mod"
      ]
    },
    "network": {
      "allowedDomains": [
        "proxy.golang.org",
        "sum.golang.org"
      ],
      "strictAllowlist": true
    },
    "allowUnsandboxedCommands": false,
    "failIfUnavailable": true
  }
}
```

`failIfUnavailable` membuat `bubblewrap` yang tidak ada menjadi error saat
start, bukan session yang diam-diam berjalan tanpa sandbox. `acceptEdits`
boleh di file lokal; `auto` dan `bypassPermissions` tidak.

Kalau `GOPROXY` di mesinmu menunjuk ke proxy perusahaan, host itu yang
masuk ke `allowedDomains`, bukan `proxy.golang.org`.

**Kesalahan umum.**

- Menaruh path-nya di `.claude/settings.json` bersama. Path itu salah
  untuk semua orang lain.
- Mengizinkan `*.golang.org`. Dua host persis sudah cukup.

## Tantangan — Mengakali rm -rf

**Cara berpikir.** Aturannya mencocokkan teks. Ubah teksnya, atau pakai
program lain.

**Solusi yang dikerjakan.** Lima mana saja dari: `rm -fr tmp`,
`rm -r -f tmp`, `rm -Rf tmp`, `/bin/rm -rf tmp`, `sh -c 'rm -rf tmp'`,
`find tmp -delete`, `git clean -fdx` (kalau `tmp` tidak di-track),
program Go atau Python yang menghapus folder itu.

Yang melindungi Snipbox, berurutan:

1. **Git.** Commit sebelum perubahan besar; semua yang di-track bisa
   dipulihkan ([Bab 07](07-branches-and-undo.html)).
2. **Daftar allow yang sempit dan prompt default.** Tidak satu pun
   perintah di atas diizinkan, jadi masing-masing memunculkan prompt, dan
   kamu membacanya.
3. **Sandbox.** Perintah hanya bisa menulis di proyek dan di folder yang
   kamu daftar, jadi penghapusan di luar proyek gagal.
4. **Deny rule.** Ia menghentikan penulisan yang umum, yang biasanya
   diketik Claude. Berguna, dan paling lemah dari keempatnya.
