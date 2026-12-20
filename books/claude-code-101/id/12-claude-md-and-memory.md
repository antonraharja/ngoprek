# 12. CLAUDE.md dan memori

Setiap session dimulai kosong. Claude tidak ingat percakapan kemarin,
perintah yang kamu pakai untuk menjalankan test, atau bahwa kamu sudah
tiga kali melarangnya menambahkan nilai default. Yang ia terima di awal
setiap session adalah isi file memorinya. File utamanya adalah
`CLAUDE.md`.

## Apa itu CLAUDE.md

`CLAUDE.md` adalah file Markdown yang dibaca Claude Code di awal session
dan ditambahkan ke context. Isinya instruksi biasa, ditulis olehmu (atau
oleh Claude, dengan review darimu), untuk siapa pun yang bekerja di
proyek itu:

- cara build, test, dan menjalankannya,
- bagaimana kodenya disusun,
- konvensi dan aturannya,
- apa yang tidak boleh dilakukan.

Informasinya sama dengan yang diberikan `README` yang baik kepada rekan
kerja baru, ditujukan kepada orang yang akan membuat perubahan hari ini.

## Letak file-nya

Ada beberapa level. Semua yang berlaku dimuat bersama; level yang lebih
rendah tidak menggantikan level di atasnya, tetapi menambahinya.

| File | Berlaku untuk | Dibagikan? |
|---|---|---|
| `~/.claude/CLAUDE.md` | Semua proyekmu | Tidak, ada di home directory-mu |
| `./CLAUDE.md` atau `./.claude/CLAUDE.md` | Proyek ini | Ya, di-commit ke git |
| `./CLAUDE.local.md` | Proyek ini, hanya kamu | Tidak: tambahkan ke `.gitignore` |
| `sub/dir/CLAUDE.md` | File di bawah `sub/dir/` | Ya |

File di folder tempat kamu menjalankan Claude dan di folder-folder di
atasnya dimuat saat start. `CLAUDE.md` di subfolder dimuat belakangan,
saat Claude membaca atau mengedit file di subfolder itu. Repository besar
bisa memanfaatkan ini untuk menaruh instruksi di dekat kode yang
dibahasnya: `web/CLAUDE.md` untuk aturan frontend, `db/CLAUDE.md` untuk
aturan migrasi.

File level user untuk aturan pribadimu, yang kamu mau berlaku di setiap
proyek: bahasa yang kamu pilih untuk komentar, "do not commit unless I
ask", "no emoji in log messages". File proyek untuk aturan proyek, yang
harus diikuti semua orang yang mengerjakannya.

Kalau sebuah repository punya file `AGENTS.md` dan tidak punya
`CLAUDE.md`, Claude Code membaca `AGENTS.md`. Beberapa coding tool lain
memakai nama itu.

## /init

Di proyek yang sudah punya kode tetapi belum punya `CLAUDE.md`,
jalankan:

```text
/init
```

Claude membaca repository-nya (file build, susunan folder, README,
konfigurasi yang ada) dan menulis `CLAUDE.md` awal. Perlakukan sebagai
draf. Isinya menggambarkan apa yang ada; ia belum tahu aturanmu sampai
kamu menuliskannya. Baca, hapus yang sudah jelas dari kode, dan tambahkan
keputusan yang tidak terlihat.

## Apa yang dimasukkan

Ujian untuk setiap baris: *apakah Claude akan berbuat salah tanpa baris
ini?* Kalau tidak, baris itu memakan context dan tidak menambah apa-apa.

Isi yang baik:

- **Perintah.** Perintah build, test, lint, dan run yang persis, termasuk
  flag-nya. `go test -race ./...`, bukan "jalankan test".
- **Aturan yang tidak terlihat di kode.** Hal yang kamu putuskan dan
  tidak ditunjukkan oleh kode:
  - "Configuration values have no defaults. If a value is not given,
    ask; do not invent one."
  - "Load everything locally. No CDN links for CSS, fonts or scripts."
  - "Log security events (logins, failed logins, permission denials)
    with `log/slog`, event name in the `event` attribute."
  - "Standard library only, plus `modernc.org/sqlite`. Ask before adding
    a dependency."
- **Susunan** dalam beberapa baris, kalau tidak jelas dari nama file.
- **Jebakan.** "Templates are embedded: restart the server after editing
  them." "Tests use `:memory:` databases; do not write files in tests."
- **Alur kerja.** "Do not commit unless asked." "One feature per commit."
  "Run `go vet ./...` before saying a task is done."

Isi yang tidak pada tempatnya:

- Hal yang bisa dibaca Claude dari kode dalam sedetik: "Kami memakai Go."
  "Handler-nya ada di `handlers.go`."
- Penjelasan panjang tentang cara kerja sebuah library.
- Secret. `CLAUDE.md` di-commit dan dikirim ke model. Password, token, dan
  key tidak boleh ada di sini.
- Aturan yang tidak diikuti siapa pun. Kalau kodenya melakukan hal lain,
  Claude melihat keduanya dan harus menebak mana yang benar.
- Isi yang berubah setiap hari, misalnya tugas yang sedang dikerjakan.
  Itu tempatnya di prompt, atau di catatan serah terima
  ([Bab 13](13-the-context-window.html)).

Jaga file proyek tetap pendek. Dokumentasinya menyarankan di bawah 200
baris per file. File yang panjang memakan context di setiap session dan
membuat setiap aturan makin kurang berbobot.

`exercises/12/CLAUDE.md` adalah file yang dipakai Snipbox mulai Bagian 4.
Baca sekarang; panjangnya sekitar empat puluh baris.

::: try-this
Buka salah satu proyekmu sendiri dan tulis tiga aturan yang paling sering
harus kamu ulangi ke rekan kerja baru. Apakah Claude akan tahu
aturan-aturan itu hanya dari kode?
:::

## Import

`CLAUDE.md` bisa menyertakan file lain dengan `@` dan sebuah path:

```markdown
See @spec.md for what the app does.

## Commands
...
```

Path-nya relatif terhadap file yang berisi import tersebut. File yang
di-import bisa meng-import file lain, sampai empat level. `@path` di
dalam code span atau blok kode tidak diperluas, jadi kamu tetap bisa
menulis tentang path di contoh. Di Windows, tulis path dengan garis miring
biasa (`/`).

Pakai import untuk menunjuk dokumen yang sudah ada (spec, panduan gaya)
alih-alih menyalinnya. Hati-hati dengan ukurannya: file yang di-import
dimuat utuh, di setiap session.

## Aturan untuk sebagian kode

Untuk aturan yang hanya berlaku pada sebagian file, pakai
`.claude/rules/`. Setiap file Markdown di sana adalah satu kumpulan
aturan. File dengan daftar `paths:` di front matter-nya hanya dimuat saat
Claude bekerja dengan file yang cocok:

```markdown
---
paths:
  - "templates/**/*.html"
---

# Templates

- Use html/template escaping. Never convert user input to template.HTML.
- No inline <script> or style attributes: the Content-Security-Policy
  allows only files from /static/.
- No CDN links. CSS and images go in static/.
```

File ini adalah `exercises/12/dot-claude/rules/templates.md`; di sebuah
proyek, letaknya di `.claude/rules/templates.md`. Aturan tanpa `paths:`
dimuat di setiap session, seperti `CLAUDE.md`. Aturan pribadi untuk semua
proyek diletakkan di `~/.claude/rules/`.

## Catatan proyek pribadi: CLAUDE.local.md

`CLAUDE.local.md` diletakkan di samping `CLAUDE.md` dan berisi catatan
tentang proyek ini yang hanya kamu butuhkan: alamat server test-mu, atau
fakta bahwa kamu memakai port lain karena port 4000 dipakai program lain.
Tambahkan ke `.gitignore`. File ini dimuat seperti `CLAUDE.md`.

## Auto memory

Selain file yang kamu tulis, Claude Code bisa menyimpan catatannya
sendiri: hal-hal yang ia pelajari selama bekerja denganmu, misalnya
koreksi yang sudah dua kali kamu berikan. Ini disebut **auto memory**.
Catatannya disimpan per proyek, di bawah
`~/.claude/projects/<project>/memory/`, dengan file indeks `MEMORY.md`.
Bagian awal indeks itu (200 baris pertama atau 25 KB) dimuat di awal
setiap session.

Auto memory ada di home directory-mu, bukan di repository, jadi tidak
dibagikan ke tim. Anggap saja sebagai kemudahan: kalau sebuah aturan
penting bagi proyek, taruh di `CLAUDE.md`, tempat semua orang melihatnya
dan aturan itu di-review seperti kode.

Kamu bisa mematikan auto memory dengan `/memory`, dengan setting
`"autoMemoryEnabled": false`, atau dengan environment variable
`CLAUDE_CODE_DISABLE_AUTO_MEMORY=1`.

## /memory dan apa yang dimuat

`/memory` menampilkan file memori di session ini dan membuka salah
satunya di editor. Di sana juga ada tombol untuk auto memory.

Untuk melihat file mana yang benar-benar dimuat, dan berapa banyak
context yang dipakainya, jalankan:

```text
/context all
```

Output-nya punya bagian untuk file memori. Kalau aturanmu tidak jalan,
periksa di sini dulu apakah file-nya dimuat sama sekali. `CLAUDE.md` di
subfolder, misalnya, tidak muncul sampai Claude membaca file di folder
itu.

## Meminta Claude memperbarui CLAUDE.md

Saat kamu mengoreksi Claude dan koreksinya berlaku di luar tugas yang
sedang dikerjakan, minta koreksi itu dituliskan:

```text
Add a rule to CLAUDE.md: tests must not write files outside t.TempDir().
Keep the file's existing structure. Show me the diff.
```

Review diff itu seperti diff lainnya. Claude cenderung menulis aturan
lebih panjang dari yang perlu.

## Context, bukan penegakan

`CLAUDE.md` adalah teks di dalam context. Claude mengikutinya hampir
selalu. Itu bukan jaminan: di session yang panjang, dengan banyak
instruksi lain, sebuah aturan bisa terlewat, atau dua aturan bisa
bertentangan lalu Claude memilih salah satunya.

Untuk apa pun yang *selalu* harus terjadi atau *tidak boleh pernah*
terjadi, pakai mekanisme yang tidak bergantung pada model membaca satu
kalimat:

- **Aturan permission** yang menolak tindakan itu
  ([Bab 14](14-permissions-and-settings.html)). "Never read `.env`" adalah
  deny rule, bukan satu baris di `CLAUDE.md`.
- **Hook**, script yang dijalankan Claude Code sebelum atau sesudah
  sebuah tool, dan bisa memblokir tindakannya
  ([Bab 33](33-extending-claude-code.html)).
- **Pemeriksaan di CI** yang menggagalkan build
  ([Bab 32](32-claude-on-github.html)).

`CLAUDE.md` menyatakan apa yang kamu mau dan kenapa. Tiga yang lain
memastikannya.

## Lebih lanjut tentang bab ini

Satu halaman membahasnya lebih dalam, dengan contoh dan PR tambahan:

- [12a CLAUDE.md yang tumbuh](12a-growing-claude-md.html)

## PR (pekerjaan rumah)

::: homework
### Soal 1 — Pangkas

`exercises/12/homework/01-bloated-claude.md` adalah `CLAUDE.md` 70 baris
untuk Snipbox. Pangkas sampai tersisa baris-baris yang mengubah tindakan
Claude. Targetkan di bawah 30 baris.

### Soal 2 — Level mana?

`exercises/12/homework/02-which-level.txt` berisi sepuluh instruksi.
Untuk masing-masing, sebutkan tempatnya: `~/.claude/CLAUDE.md`,
`CLAUDE.md` proyek, `CLAUDE.local.md`, aturan dengan `paths:` di
`.claude/rules/`, aturan permission, atau tidak di mana pun.

### Soal 3 — Aturan untuk test

Tulis file aturan dengan cakupan path untuk file `*_test.go` milik
Snipbox, berisi tiga aturan untuk test. Pakai front matter `paths:`.

### Tantangan — Periksa apa yang dimuat

Di proyek dengan `CLAUDE.md` di root dan satu lagi di subfolder, mulai
session, jalankan `/context all`, minta Claude membaca file di subfolder
itu, lalu jalankan `/context all` lagi. Apa yang berubah?
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](12-claude-md-and-memory-solutions.html).
