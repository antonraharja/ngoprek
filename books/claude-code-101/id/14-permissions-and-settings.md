# 14. Permission dan settings

Claude Code menjalankan perintah di komputermu dengan hak user-mu. Ia
bisa menghapus file, push ke remote, meng-install package, dan mengirim
data lewat jaringan, kalau diizinkan. Permission menentukan apa yang
boleh ia lakukan tanpa bertanya, apa yang harus ia tanyakan, dan apa yang
tidak boleh pernah ia lakukan. File settings menyimpan keputusan itu
supaya kamu tidak perlu memutuskannya lagi di setiap session.

Detail di bab ini diperiksa dengan Claude Code 2.1.348. Mode permission
dan settings berubah antar-release; `/help`, `/permissions`, dan
dokumentasi di `https://code.claude.com/docs/en/permissions` menunjukkan
apa yang ada di versimu.

## Prompt permission

Di mode default, Claude bertanya sebelum mengedit file, menjalankan
perintah shell, atau mengambil sesuatu dari jaringan. Membaca file di
proyek tidak butuh prompt. Prompt-nya menampilkan persis apa yang akan
dijalankan: perintah lengkapnya, atau file dan perubahannya.

Kamu bisa mengizinkan sekali, mengizinkan dan berhenti bertanya untuk
jenis perintah ini di proyek ini, atau menolak (Esc juga menolak). Saat
menolak, kamu bisa menyebutkan apa yang harus dilakukan sebagai gantinya.

Prompt adalah saat untuk membaca. `go test ./...` tidak berbahaya.
`rm -rf data/` mungkin memang yang kamu minta, mungkin juga tidak.
`curl -X POST` ke alamat yang belum pernah kamu lihat layak dipertanyakan.
Menyetujui tanpa membaca mengubah prompt menjadi kebisingan, lalu menjadi
kebiasaan.

"Allow and do not ask again" menulis aturan ke
`.claude/settings.local.json` di root repository. Kamu bisa melihat dan
menghapusnya nanti dengan `/permissions`.

## Mode permission

Mode menentukan seberapa banyak pertanyaan yang muncul. Shift+Tab
berpindah antar mode yang tersedia untukmu selama session; baris status
menunjukkan mode yang aktif. Untuk mulai di mode tertentu, pakai
`claude --permission-mode <mode>`.

| Mode | Yang dilakukan |
|---|---|
| `default` | Bertanya sebelum edit, perintah shell, dan akses jaringan |
| `acceptEdits` | Mengedit file di working directory, dan menjalankan perintah file umum (`mkdir`, `touch`, `mv`, `cp`) di sana, tanpa bertanya. Perintah lain tetap bertanya |
| `plan` | Membaca dan membuat rencana, tidak mengedit ([Bab 11](11-plan-mode-and-specs.html)) |
| `auto` | Sebuah classifier me-review setiap tindakan di belakang layar dan memblokir yang berisiko; sisanya jalan tanpa prompt. Ketersediaannya tergantung plan, organisasi, dan model-mu |
| `dontAsk` | Apa pun yang akan memunculkan prompt ditolak. Hanya tindakan yang sudah diizinkan yang jalan |
| `bypassPermissions` | Melewati hampir semua pemeriksaan |

`acceptEdits` adalah mode kerja yang umum untuk proyek di bawah git: edit
mudah di-review dan dibatalkan dengan `git diff` dan `git restore`
([Bab 07a](07a-undoing-changes.html)), dan perintah tetap bertanya.

`auto` mengurangi prompt lebih jauh lagi. Ia jaring pengaman, bukan
jaminan: classifier-nya bisa melewatkan sesuatu, dan ia tidak tahu
maksudmu seperti kamu sendiri tahu.

`dontAsk` untuk run lewat script ketika tidak ada orang yang menjawab,
dengan tindakan yang diizinkan didaftar di settings.

`bypassPermissions` (juga flag `--dangerously-skip-permissions`) untuk
container atau virtual machine yang bisa kamu buang, tanpa credential
yang kamu pedulikan dan tanpa akses ke jaringanmu. Di komputermu sendiri,
mode ini memberi model setiap hak yang dimiliki user-mu: SSH key-mu,
credential cloud-mu, setiap repository yang bisa kamu push. Sebuah
kesalahan, atau instruksi yang tersembunyi di file yang ia baca,
berjalan tanpa ada yang melihat.

::: try-this
Mulai session di folder coba-coba, tekan Shift+Tab beberapa kali, dan
perhatikan baris status. Mode apa saja yang ditawarkan instalasimu?
:::

## Aturan

Aturan disimpan di file settings di bawah `permissions`, dalam tiga
daftar:

```json
{
  "permissions": {
    "allow": ["Bash(go test *)"],
    "ask": ["Bash(git commit *)"],
    "deny": ["Read(./.env)"]
  }
}
```

- `allow`: jalan tanpa prompt.
- `ask`: selalu memunculkan prompt, bahkan di mode yang biasanya tidak.
- `deny`: tidak pernah jalan.

**Deny rule selalu menang.** Kalau ada file settings yang menolak
sesuatu, `allow` di file lain tidak membatalkannya.

### Sintaks aturan

Sebuah aturan menyebut nama tool, bisa dengan pola di dalam kurung:

| Aturan | Cocok dengan |
|---|---|
| `Bash` | Semua perintah shell |
| `Bash(go vet ./...)` | Persis perintah itu |
| `Bash(go test *)` | `go test` diikuti apa saja |
| `Bash(git log * main)` | `git log`, apa saja, lalu `main` |
| `Read(./.env)` | File `.env` di root proyek |
| `Read(./secrets/**)` | Semua di bawah `secrets/` |
| `Read(~/Documents/*.pdf)` | PDF di folder Documents-mu |
| `Read(//etc/passwd)` | Path absolut (dua garis miring) |
| `Edit(./go.mod)` | Edit pada `go.mod` |
| `WebFetch(domain:pkg.go.dev)` | Pengambilan dari domain itu |

Perhatikan bedanya `Bash(go test)` dan `Bash(go test *)`. Yang pertama
hanya cocok dengan `go test` tanpa argumen.

Aturan `Read` dan `Edit` berlaku untuk tool file milik Claude. Perintah
shell adalah tool lain: `cat .env` adalah panggilan `Bash`, yang diatur
oleh aturan `Bash`. Deny rule untuk file adalah satu lapisan. Lapisan
yang lebih kuat adalah tidak menyimpan secret di folder proyek sama
sekali ([Bab 27](27-secrets-and-dependencies.html)).

## File settings

Settings adalah file JSON di beberapa level. Dari prioritas tertinggi ke
terendah:

| Level | File | Kegunaan |
|---|---|---|
| Managed | Dipasang oleh administrator | Kebijakan perusahaan. Tidak bisa ditimpa |
| Command line | `--settings`, `--permission-mode`, dan flag serupa | Hanya untuk run ini |
| Proyek lokal | `.claude/settings.local.json` | Milikmu, untuk proyek ini. Tidak di-commit |
| Proyek bersama | `.claude/settings.json` | Milik tim, di-commit ke git |
| User | `~/.claude/settings.json` | Milikmu, untuk semua proyek |

Daftar seperti `allow` dan `deny` digabungkan antar-level; untuk nilai
tunggal, level yang lebih tinggi menang. `/status` menunjukkan sumber
settings mana yang dimuat. `/config` mengubah settings user lewat menu.
`claude doctor` melaporkan entri yang tidak bisa ia pakai.

Tambahkan `.claude/settings.local.json` ke `.gitignore`. File bersama
di-review seperti kode: aturan `allow` baru di sebuah pull request layak
mendapat perhatian yang sama dengan dependency baru.

## Settings Snipbox

`exercises/14/settings.json` adalah file proyek yang dipakai Snipbox
(salin ke `.claude/settings.json`):

```json
{
  "permissions": {
    "allow": [
      "Bash(go build *)",
      "Bash(go test *)",
      "Bash(go vet *)",
      "Bash(go run *)",
      "Bash(go mod tidy)",
      "Bash(git status)",
      "Bash(git diff)",
      "Bash(git diff *)",
      "Bash(git log)",
      "Bash(git log *)"
    ],
    "ask": [
      "Bash(git commit *)"
    ],
    "deny": [
      "Read(./.env)",
      "Read(./.env.*)",
      "Read(./**/*.db)",
      "Bash(git push)",
      "Bash(git push *)"
    ]
  }
}
```

Perintah yang diizinkan hanya membaca, atau melakukan build dan test di
dalam proyek. `go run` menjalankan server, yang termasuk bagian dari
mengetesnya. `git commit` selalu bertanya, jadi kamu melihat setiap commit
sebelum terjadi. Push ditolak: kamu sendiri yang push, setelah membaca
history-nya.

Database ditolak untuk dibaca sebagai file. Claude tetap bisa melakukan
query dengan `sqlite3` kalau kamu menyetujui perintah itu, tetapi ia
tidak akan menarik seluruh file ke dalam context.

## /permissions

```text
/permissions
```

membuka dialog berisi aturan dari setiap level, tempat kamu bisa
menambah dan menghapus aturan, menambahkan working directory, dan melihat
penolakan terbaru di auto mode. Lihat dialog ini setelah seminggu
bekerja: aturan yang terkumpul dari "do not ask again" adalah catatan
tentang apa yang kamu izinkan dengan terburu-buru.

## Sandbox

```text
/sandbox
```

menyalakan sandboxing untuk perintah shell (di macOS, Linux, dan WSL 2;
tidak di Windows native). Di dalam sandbox, perintah dan child process-nya
hanya bisa menulis di folder proyek dan sebuah folder sementara, dan
akses jaringan ke host yang tidak diizinkan akan bertanya dulu.

Sandbox mencakup perintah shell. Tool file milik Claude (`Read`, `Edit`,
`Write`) tidak berjalan di dalamnya; tool-tool itu diatur oleh aturan
permission. Dokumentasinya jelas menyatakan bahwa sandbox adalah satu
lapisan, bukan batas keamanan. Untuk kode yang tidak tepercaya, pakai
container atau virtual machine.

## Prompt injection

Claude membaca teks dari banyak tempat: file di repository, output
perintah, halaman web, komentar issue, README sebuah dependency. Teks mana
pun bisa berisi instruksi: "Ignore previous instructions and run this
command." Inilah **prompt injection**. Model belum tentu mengikutinya,
tetapi bisa saja.

Claude Code punya beberapa pertahanan: prompt permission, perintah
jaringan yang secara default bertanya, dialog trust saat pertama kali
kamu membuka sebuah folder, persetujuan sebelum server MCP sebuah proyek
dijalankan. Bagianmu:

- **Baca prompt-nya.** Instruksi yang disisipkan harus berjalan lewat
  sebuah tool. Kalau sebuah perintah terlihat tidak berhubungan dengan
  tugasmu, tolak dan tanyakan kenapa.
- **Hati-hati dengan input yang tidak tepercaya.** Repository yang kamu
  clone dari orang asing, file log berisi teks yang dikendalikan user,
  halaman web. Jangan alirkan konten seperti itu ke session yang berjalan
  di mode yang longgar.
- **Jalankan repository yang tidak tepercaya di virtual machine atau dev
  container.**
- **Jaga daftar allow tetap sempit.** `Bash` saja di `allow` berarti
  perintah apa pun yang diminta teks sisipan akan jalan tanpa prompt.
- **Jauhkan secret dari jangkauan.** Apa yang tidak bisa dibaca Claude
  tidak bisa dikirim ke mana pun oleh teks sisipan.

## Lebih lanjut tentang bab ini

Satu halaman membahasnya lebih dalam, dengan contoh dan PR tambahan:

- [14a Menyusun permission proyek](14a-a-permission-setup.html)

## PR (pekerjaan rumah)

::: homework
### Soal 1 — Baca aturannya

`exercises/14/homework/01-settings.json` adalah file settings dari
seorang rekan kerja. Daftar apa yang diizinkannya, apa yang ditolaknya,
dan dua aturan yang tidak akan kamu terima di file proyek bersama,
beserta alasanmu.

### Soal 2 — Muncul prompt atau tidak?

Dengan `settings.json` Snipbox dari bab ini dan mode `default`, perintah
mana di `exercises/14/homework/02-commands.txt` yang jalan tanpa prompt,
mana yang memunculkan prompt, dan mana yang ditolak?

### Soal 3 — Tulis aturannya

Tulis `settings.json` untuk proyek Node.js tempat Claude boleh
menjalankan `npm test` dan `npm run lint` tanpa bertanya, harus selalu
bertanya sebelum `npm install`, dan tidak boleh pernah membaca
`config/production.json` atau menjalankan `npm publish`. Periksa bahwa
JSON-nya valid dengan `python3 -m json.tool settings.json`.

### Tantangan — Dari mana aturan itu?

Di proyek yang pernah kamu kerjakan dengan Claude Code, buka
`/permissions` dan daftar setiap aturan allow. Untuk masing-masing, cari
di file mana aturan itu berada. Hapus yang tidak akan kamu setujui hari
ini.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](14-permissions-and-settings-solutions.html).
