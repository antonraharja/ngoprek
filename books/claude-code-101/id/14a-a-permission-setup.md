# 14a. Menyusun permission proyek

[Bab 14](14-permissions-and-settings.html) memberi Snipbox file settings
yang pendek: beberapa perintah diizinkan, `git commit` ditanyakan, `.env`
dan `git push` ditolak. Halaman ini membongkar file itu dan menyusun yang
lebih baik, aturan demi aturan, dengan alasan untuk setiap baris. Di
jalan, halaman ini membahas detail yang menentukan apakah sebuah aturan
bekerja seperti yang kamu kira: urutan pemeriksaan aturan, cara perintah
dengan `&&` atau `|` dicocokkan, path di aturan `Read` relatif terhadap
apa, apa yang dilakukan auto mode dengan aturanmu, dan settings sandbox.

Detailnya diperiksa dengan Claude Code 2.1.348 dan dokumentasi di
`https://code.claude.com/docs/en/permissions`. File-file-nya ada di
`exercises/14/practice/`.

## Urutannya: deny, lalu ask, lalu allow

Saat Claude ingin memakai tool, Claude Code memeriksa aturan dalam urutan
tetap: **deny dulu, lalu ask, lalu allow**. Daftar pertama yang punya
aturan cocok yang memutuskan. Seberapa spesifik sebuah aturan tidak
mengubah urutan itu.

Ada dua akibat yang sering mengejutkan.

Deny yang luas mengalahkan allow yang sempit:

```json
{
  "permissions": {
    "allow": ["Bash(git push origin feature-*)"],
    "deny": ["Bash(git push *)"]
  }
}
```

`git push origin feature-search` cocok dengan kedua aturan. Daftar deny
diperiksa lebih dulu, jadi push-nya ditolak. Tidak ada cara menulis
pengecualian di `allow`; persempit deny rule-nya.

Ask yang cocok tetap memunculkan prompt walaupun ada allow yang lebih
spesifik:

```json
{
  "permissions": {
    "allow": ["Bash(git commit -m *)"],
    "ask": ["Bash(git commit *)"]
  }
}
```

`git commit -m "Fix search"` memunculkan prompt. Untuk Snipbox itu memang
yang kita mau: setiap commit diperlihatkan sebelum terjadi.

Daftar dari semua file settings digabung sebelum pemeriksaan ini. Deny di
settings user-mu (`~/.claude/settings.json`) memblokir allow di
`.claude/settings.json` sebuah proyek. Itu berguna: satu baris di file
user-mu, misalnya `"Bash(git push --force *)"`, melindungi setiap proyek
yang kamu buka, apa pun isi settings proyek itu.

## Perintah dengan && dan |

Perintah shell sering berupa beberapa perintah yang digabung. Claude Code
memecah perintah gabungan sebelum mencocokkan: di `&&`, `;`, dan `|`,
serta ke dalam subshell, command substitution, dan isi loop. **Deny atau
ask rule berlaku kalau salah satu bagian cocok.**

| Perintah | Aturan | Hasil |
|---|---|---|
| `go test ./... && git push` | allow `Bash(go test *)`, deny `Bash(git push)` | Ditolak: satu bagian di-deny |
| `cd /tmp && git clean -fdx` | ask `Bash(git clean *)` | Prompt: satu bagian kena ask |
| `go test ./... && git commit -m x` | allow `Bash(go test *)`, ask `Bash(git commit *)` | Prompt |

Jadi perintah yang diizinkan tidak bisa menyelundupkan perintah yang
ditolak hanya dengan berada di depan.

Pemecahan ini punya batas yang lebih penting. Aturan **mencocokkan teks
perintah, bukan program yang berjalan**. Dokumentasi memberi contoh:
`Bash(curl *)` tidak cocok dengan `/usr/bin/curl ...`, dan tidak cocok
dengan `sh -c 'curl ...'`. Begitu juga dengan aturan Snipbox:

| Perintah | Deny rule | Cocok? |
|---|---|---|
| `git push origin main` | `Bash(git push *)` | Ya |
| `/usr/bin/git push origin main` | `Bash(git push *)` | Tidak |
| `rm -rf tmp` | `Bash(rm -rf *)` | Ya |
| `rm -fr tmp` | `Bash(rm -rf *)` | Tidak |

Perintah yang tidak cocok dengan aturan mana pun kembali ke mode. Di mode
default ia memunculkan prompt, jadi kamu tetap melihatnya. Di mode yang
menjalankan perintah tanpa bertanya, ia jalan. Deny rule adalah penjaga
untuk perintah yang biasa diketik Claude; ia bukan batas keamanan di
sekeliling sebuah program. Batas untuk perintah shell adalah sandbox,
dibahas di bagian bawah halaman ini.

Satu catatan sintaks: aturan seperti `Bash(command:rm *)` adalah bentuk
lama. Aturan itu diabaikan dengan peringatan. Tulis `Bash(rm *)`.

## Path di aturan Read dan Edit

Aturan `Read` dan `Edit` memakai sintaks pola `.gitignore`. Awal pola
menentukan relatif terhadap apa:

| Pola | Relatif terhadap | Contoh |
|---|---|---|
| `//path` | Root file system | `Read(//etc/ssl/private/**)` |
| `~/path` | Folder home-mu | `Read(~/.aws/**)` |
| `/path` | Sumber file settings: untuk settings proyek, root proyek | `Edit(/.github/**)` |
| `./path` atau `path` | Direktori saat ini | `Read(./secrets/**)` |
| nama saja | Cocok di kedalaman mana pun | `Read(.env)`, sama dengan `Read(**/.env)` |

Di dalam pola, `*` cocok di dalam satu segmen path dan `**` cocok
melintasi direktori. Pola yang diawali `!` adalah negasi: ia mengeluarkan
file dari pola-pola sebelumnya.

Dua hal ini penting untuk file proyek bersama:

- **`/` dibanding `./`.** Di `.claude/settings.json`, `Edit(/go.mod)`
  selalu berarti `go.mod` di root proyek. `Edit(./go.mod)` berarti
  `go.mod` di direktori tempat Claude dijalankan, yang bukan root kalau
  seseorang menjalankan Claude di `deploy/`. Untuk path dari root proyek,
  pakai `/`.
- **Nama saja.** `Read(.env)` mencakup `.env` di setiap folder proyek,
  termasuk `config/.env` yang ditambahkan orang tahun depan. Bab 14
  menulis `Read(./.env)`, yang hanya mencakup satu tempat.

Dengan negasi, deny rule untuk file environment menjadi:

```json
"deny": [
  "Read(.env)",
  "Read(.env.*)",
  "Read(!.env.example)"
]
```

`.env`, `.env.local`, dan `.env.production` ditolak di mana pun di proyek;
`.env.example`, yang tidak berisi secret dan mendokumentasikan
variabel-variabelnya ([Bab 27](27-secrets-and-dependencies.html)), boleh
dibaca.

Di macOS dan Linux, deny rule juga berlaku untuk lokasi asli file di
balik symbolic link, jadi link bernama `notes.txt` yang menunjuk ke `.env`
tidak bisa mengakali `Read(.env)`.

## Apa yang dicakup aturan Read

Deny `Read` berlaku untuk tool `Read` milik Claude, untuk tool pencarian
`Grep` dan `Glob` (dokumentasi menyebutnya best effort), dan untuk file
yang kamu sebut dengan `@`. Aturan yang memakai nama tool pencarian,
seperti `Grep(docs/**)`, tidak membatasi pencarian; tulis
`Read(docs/**)`.

Perintah shell adalah tool lain. `cat .env` adalah panggilan `Bash` dan
diatur oleh aturan `Bash` dan oleh sandbox, bukan oleh aturan `Read`.
Jadi aturan `Read` menjauhkan secret dari jalur yang umum, dan tiga hal
lain menjauhkannya dari jangkauan: tidak menyimpan secret asli di folder
proyek, daftar allow yang sempit supaya perintah shell yang tidak biasa
memunculkan prompt, dan sandbox.

## Folder tambahan

Snipbox kadang butuh file dari luar folder-nya, misalnya catatan desain
di folder sebelahnya. Ada dua cara memberi akses:

- `permissions.additionalDirectories` di file settings memberi akses file
  ke folder yang didaftar, tidak lebih.
- `--add-dir <folder>` di command line, atau `/add-dir` di session,
  memberi akses dan juga memuat `CLAUDE.md`, rule, dan skill dari folder
  itu.

Entri di file settings proyek baru berlaku setelah kamu mempercayai
folder itu (prompt workspace trust di
[Bab 03](03-install-and-first-session.html)).

## Mode default di settings

`permissions.defaultMode` mengatur mode awal session. Dua batasan:

- File proyek (`.claude/settings.json` dan `.claude/settings.local.json`)
  tidak bisa mengatur `auto` atau `bypassPermissions`. Repository yang
  kamu clone tidak bisa menaruhmu di mode yang menjalankan perintah tanpa
  bertanya.
- `bypassPermissions` hanya berlaku kalau session dimulai dengan mode itu
  tersedia (flag-nya, atau `defaultMode` di settings user-mu, file
  `--settings`, atau managed settings). Claude Code tidak pernah
  menyimpannya sendiri sebagai `defaultMode`.

Mode adalah pilihan pribadi, jadi file bersama Snipbox tidak mengaturnya.
Kalau kamu suka `acceptEdits`, taruh di `.claude/settings.local.json`-mu.

## Auto mode dan aturanmu

Di auto mode ([Bab 14](14-permissions-and-settings.html)) sebuah
classifier me-review aksi di latar belakang. Urutan pemeriksaannya:

1. Aturan allow, ask, dan deny-mu, seperti di atas.
2. Aksi read-only dan edit file di direktori kerja disetujui tanpa review
   (penulisan ke path yang dilindungi tetap di-review).
3. Sisanya masuk ke classifier.

Classifier melihat pesanmu, isi `CLAUDE.md`, dan panggilan tool. Secara
default ia mengizinkan, antara lain, operasi file di direktori kerja,
meng-install dependency dari lock file atau manifest, request web
read-only, dan push ke branch repository saat ini yang namanya tidak
seperti target deploy. Secara default ia memblokir, antara lain,
`curl ... | bash`, mengirim data sensitif ke host luar, deploy dan
migrasi production, force push, `git reset --hard`, `terraform destroy`,
dan merge pull request yang belum disetujui. `claude auto-mode defaults`
mencetak aturan bawaan versimu.

Tiga detail untuk Snipbox:

- **Aturanmu didahulukan.** Auto mode akan mengizinkan push ke branch
  fitur; deny Snipbox untuk `git push` tetap menolaknya. Simpan deny rule
  untuk hal yang ingin kamu lakukan sendiri.
- **Allow rule yang luas dibuang.** Saat session masuk auto mode, allow
  rule seperti `Bash(*)` tidak berlaku lagi; yang sempit seperti
  `Bash(go test *)` tetap.
- **Ia kembali bertanya.** Setelah 3 aksi diblokir berturut-turut, atau
  20 dalam satu session, auto mode berhenti sejenak dan menanyaimu lagi.
  Session yang terus terkena blokir adalah session yang perlu kamu baca.

Settings untuk classifier (`autoMode.environment` untuk infrastruktur
yang kamu percaya, `autoMode.allow` untuk pengecualian) dijelaskan di
halaman dokumentasi konfigurasi auto mode.

## Settings sandbox

`/sandbox` menyalakan sandbox untuk proyek dan menulis setting-nya ke
`.claude/settings.local.json`. Key yang sama bisa ditulis tangan. Di Linux
dan WSL 2 sandbox butuh `bubblewrap` dan `socat`
(`sudo apt-get install bubblewrap socat` di Ubuntu); macOS tidak butuh
apa-apa lagi; Windows native tidak didukung.

| Key | Arti |
|---|---|
| `sandbox.enabled` | Jalankan perintah shell di sandbox |
| `sandbox.autoAllowBashIfSandboxed` | Setujui perintah di sandbox tanpa prompt (mode auto-allow dari `/sandbox`) |
| `sandbox.filesystem.allowWrite` | Folder tambahan tempat perintah boleh menulis; di Linux, buat dulu folder-nya |
| `sandbox.network.allowedDomains` | Host yang boleh dihubungi perintah; `*.example.com` mencakup subdomain |
| `sandbox.network.strictAllowlist` | `true`: host lain ditolak tanpa prompt |
| `sandbox.credentials.files`, `sandbox.credentials.envVars` | File dan environment variable yang disembunyikan dari perintah |
| `sandbox.excludedCommands` | Perintah yang jalan di luar sandbox, misalnya `docker compose *` |
| `sandbox.allowUnsandboxedCommands` | `false`: perintah yang gagal di sandbox tidak dicoba ulang di luarnya |
| `sandbox.failIfUnavailable` | `true`: menolak start kalau sandbox tidak bisa jalan |

Go menulis di luar folder proyek: build cache dan module cache.
Lokasinya tergantung mesin:

```bash
go env GOCACHE GOMODCACHE GOPROXY GOSUMDB
```

Output di mesin yang dipakai untuk buku ini, dengan folder home
ditampilkan sebagai `/home/ana`:

    /home/ana/.cache/go-build
    /home/ana/go/pkg/mod
    https://proxy.golang.org,direct
    sum.golang.org

Nilai-nilai itu masuk ke bagian sandbox. Karena path-nya milik satu
mesin, bagian ini masuk ke `.claude/settings.local.json`, bukan ke file
bersama. `exercises/14/practice/14a-settings.local.json`:

```json
{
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
    "credentials": {
      "files": [
        { "path": "~/.netrc", "mode": "deny" }
      ],
      "envVars": [
        { "name": "GITHUB_TOKEN", "mode": "deny" }
      ]
    },
    "allowUnsandboxedCommands": false
  }
}
```

Go bisa men-download module dari proxy dan checksum database, dan tidak
dari tempat lain. Perintah tidak bisa membaca `~/.netrc` atau melihat
`GITHUB_TOKEN`. Perintah yang gagal di sandbox tidak dijalankan lagi di
luarnya. Pemeriksaan dari dokumentasi sendiri: `touch ~/sandbox-probe`
harus gagal (di luar folder yang diizinkan) dan
`curl --noproxy '*' https://example.com` harus ditolak atau ditanyakan.

## Managed settings

Di perusahaan, administrator bisa memasang managed settings. Prioritasnya
paling tinggi dan tidak bisa ditimpa file lain atau `--settings`. Beberapa
key hanya ada untuk tingkat itu: misalnya `allowManagedPermissionRulesOnly`
(hanya aturan administrator yang berlaku), `disableBypassPermissionsMode`,
dan `permissions.disableAutoMode`. Kalau aturan yang kamu tulis tidak ada
efeknya, `/status` menunjukkan apakah managed settings dimuat.

## File permission Snipbox

`exercises/14/practice/14a-settings.json`, yaitu `.claude/settings.json`
bersama:

```json
{
  "permissions": {
    "allow": [
      "Bash(go build *)",
      "Bash(go test *)",
      "Bash(go vet *)",
      "Bash(go run *)",
      "Bash(go mod tidy)",
      "Bash(gofmt -l *)",
      "Bash(git status)",
      "Bash(git status *)",
      "Bash(git diff)",
      "Bash(git diff *)",
      "Bash(git log)",
      "Bash(git log *)",
      "Bash(git show *)"
    ],
    "ask": [
      "Bash(git commit *)",
      "Bash(git tag *)",
      "Bash(go get *)",
      "Bash(sqlite3 *)",
      "Edit(/.claude/**)",
      "Edit(/.github/**)",
      "Edit(/go.mod)"
    ],
    "deny": [
      "Read(.env)",
      "Read(.env.*)",
      "Read(!.env.example)",
      "Read(*.db)",
      "Read(*.db-*)",
      "Bash(git push)",
      "Bash(git push *)",
      "Bash(git reset --hard *)",
      "Bash(rm -rf *)"
    ]
  }
}
```

Baris demi baris:

- **allow**: build, test, vet, dan menjalankan app, merapikan module,
  mendaftar file yang belum diformat dengan `gofmt -l` (tidak mengubah
  apa pun), dan perintah git yang hanya membaca. Setiap aturan menyebut
  perintahnya dan membiarkan argumennya terbuka, jadi
  `go test -race -run TestHome ./...` tercakup. Tidak ada `Bash` saja dan
  tidak ada `git *`.
- **ask, perintah**: commit atau tag diperlihatkan sebelum terjadi;
  dependency baru (`go get`) adalah sebuah keputusan
  ([Bab 27](27-secrets-and-dependencies.html)); `sqlite3` bisa mengubah
  atau menghapus data.
- **ask, edit**: Claude boleh mengedit app dengan bebas di mode
  `acceptEdits`, tapi perubahan pada settings dan hook-nya sendiri
  (`/.claude/`), pada CI (`/.github/`), dan pada file module selalu
  memunculkan prompt, bahkan di mode itu. Garis miring di depan mengikat
  setiap path ke root proyek.
- **deny, file**: file environment di mana pun kecuali contohnya,
  database, serta file `-wal` dan `-shm`-nya.
- **deny, perintah**: push dan `git reset --hard` adalah tugasmu setelah
  membaca history; `rm -rf` ditolak dalam bentuk umumnya. Penulisan lain
  memunculkan prompt, seperti yang ditunjukkan tabel di atas.

Yang bisa diharapkan, dari `exercises/14/practice/14a-tests.txt`:

| Aksi | Hasil | Alasan |
|---|---|---|
| `go test ./...` | jalan | allow |
| `go test ./... && git push` | ditolak | deny cocok dengan satu bagian |
| `git commit -m "Add search"` | prompt | ask |
| `/usr/bin/git push origin main` | prompt | teksnya bukan `git push` |
| `rm -fr tmp` | prompt | teksnya bukan `rm -rf` |
| Read `config/.env` | ditolak | nama saja cocok di kedalaman mana pun |
| Read `.env.example` | jalan | negasi |
| Edit `store.go` di `acceptEdits` | jalan | mode-nya |
| Edit `.claude/settings.json` di `acceptEdits` | prompt | ask pada `/.claude/**` |

Hasil-hasil ini mengikuti aturan yang terdokumentasi; tidak direkam dari
sebuah session. Periksa di session-mu: minta Claude melakukan setiap aksi,
dan buka `/permissions` untuk melihat aturan mana yang cocok dengan
sebuah penolakan.

::: try-this
Salin `14a-settings.json` ke `.claude/settings.json` di checkout Snipbox,
mulai session di mode default, dan minta Claude menjalankan
`go test ./... && git push`. Lalu minta `/usr/bin/git push origin main`
dan tolak prompt-nya. Aturan mana yang menghentikan yang pertama, dan
kenapa yang kedua sampai kepadamu sebagai prompt?
:::

## PR (pekerjaan rumah)

::: homework
### Soal 1 — Aturan mana yang memutuskan

`exercises/14/homework/14a-01-order.txt` berisi enam set aturan,
masing-masing dengan satu aksi. Sebutkan apakah aksinya jalan, memunculkan
prompt, atau ditolak di mode default, dan aturan mana yang memutuskan.

### Soal 2 — Path

`exercises/14/homework/14a-02-paths.txt` berisi enam aturan `Read` dan
lima file. File mana yang cocok dengan setiap aturan? Jawaban mana yang
berubah kalau Claude dijalankan di subfolder?

### Soal 3 — Sandbox-mu

Tulis `.claude/settings.local.json` untuk Snipbox di mesinmu sendiri:
sandbox menyala, cache Go dari `go env` bisa ditulis, hanya proxy Go dan
checksum database yang bisa dihubungi, tidak ada percobaan ulang di luar
sandbox, dan `acceptEdits` sebagai mode default-mu. Periksa dengan
`python3 -m json.tool`.

### Tantangan — Mengakali rm -rf

Daftar lima perintah yang menghapus folder `tmp` dan tidak cocok dengan
`Bash(rm -rf *)`. Lalu sebutkan apa yang sebenarnya melindungi Snipbox
dari penghapusan yang tidak diinginkan, dan dalam urutan apa kamu akan
mengandalkannya.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](14a-a-permission-setup-solutions.html).
