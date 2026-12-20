# 12a. CLAUDE.md yang tumbuh

Bab 12 menulis `CLAUDE.md` pertama Snipbox. File itu tidak tetap sama.
Sepanjang buku ia tumbuh dari 48 baris (v1) menjadi 66 baris (v2), lalu
turun lagi ke 49 baris di 1.0.0, dengan isi yang berbeda. Halaman ini
mengikuti file itu melewati versi-versi tersebut: dari mana aturan baru
datang, bagaimana merumuskannya, aturan mana yang masuk ke file dengan
cakupan path, cara memeriksa bahwa aturan dimuat dan diikuti, dan kapan
menghapusnya.

Ketiga versinya ada di proyek Bagian 4, 5, dan 7:

- `projects/03-snipbox-v1/finished/CLAUDE.md`
- `projects/04-snipbox-v2/finished/CLAUDE.md`
- `projects/06-snipbox-release/finished/CLAUDE.md`

Buka ketiganya berdampingan sebelum lanjut membaca.

## Tiga versi dari satu file

| | v1 | v2 | 1.0.0 |
|---|---|---|---|
| Baris | 48 | 66 | 49 |
| Meng-import `@spec.md` | ya | ya | tidak |
| Perintah | build, vet, test, run | sama | vet, `test -race`, `govulncheck`, run, build release |
| "Selesai" berarti | vet dan test lulus | sama | vet, `test -race`, dan `govulncheck` lulus |
| Aturan keamanan | escaping template, parameter `?` | ditambah `visibleSnippet`, kepemilikan di SQL, bcrypt, form POST | escaping, parameter termasuk `ORDER BY`, cross-origin protection, 404 untuk snippet privat, log keamanan |
| Aturan test | `:memory:`, `t.TempDir()`, jangan ubah test | sama | jangan ubah test |
| Bagian | Commands, Layout, Rules, Workflow | sama | Commands, Layout, Rules, Releases |

Ada tiga hal yang terjadi di antara versi-versi itu.

**v1 ke v2: keputusan dituliskan.** Setiap aturan yang ditambahkan di v2
berasal dari keputusan di [Bab 22](22-adding-accounts.html): snippet
privat milik orang lain menjawab 404, kepemilikan diperiksa di SQL, cost
bcrypt tetap default, perubahan data lewat form POST. Tidak satu pun bisa
dibaca dari kode v1, karena kodenya belum ada. Begitu kodenya ada,
aturan itu menjaga agar session berikutnya tidak membatalkannya.

**v2 ke 1.0.0: aturan mengikuti kode.** Klausa `ORDER BY` ditambahkan ke
aturan SQL setelah versi weekend membangun SQL dari parameter `sort`
([Bab 26](26-security-review.html)). Aturan logging datang bersama
`log/slog` ([Bab 29](29-logging-security-events.html)). Aturan "Not in
v2" dihapus, karena pekerjaannya sudah selesai.

**v2 ke 1.0.0: prosedur dipindahkan keluar.** Langkah release tidak ada
di `CLAUDE.md`; file itu hanya menyimpan tiga aturan pendek di bawah
"Releases", dan prosedurnya ada di skill `release-check`
([Bab 33](33-extending-claude-code.html)).

Tidak semua perubahan adalah perbaikan. 1.0.0 membuang aturan bahwa test
memakai `:memory:` dan tidak menulis di luar `t.TempDir()`. Test-nya
masih mengikuti aturan itu, jadi kodenya menunjukkan polanya, tetapi
orang berikutnya yang menambah test bersama Claude kehilangan satu
petunjuk. Soal 2 di PR memintamu menilai pemangkasan seperti ini.

## Dari kesalahan menjadi aturan

Kebanyakan aturan yang baik berawal dari koreksi. Claude melakukan
sesuatu yang tidak kamu inginkan; kamu memperbaikinya di session. Lalu
ajukan satu pertanyaan: *apakah ini akan terjadi lagi di session lain?*
Kalau ya, koreksi itu tempatnya di file. Kalau hanya sekali (prompt yang
salah dibaca, salah ketik di permintaanmu sendiri), tidak perlu.

Tulis aturan paling sempit yang akan mencegah kesalahan itu. Contoh
perbedaannya dari dokumentasi sendiri: "Run npm test before committing"
dibandingkan "Test your changes". Yang kedua terdengar seperti aturan,
tetapi tidak mengubah apa pun.

| Kabur | Konkret |
|---|---|
| Be careful with SQL. | SQL uses `?` parameters. Never build SQL text from user input, including `ORDER BY` columns. |
| Respect privacy. | A private snippet of someone else answers 404, never 403. |
| Write good tests. | Do not change a test to make it pass. If a test looks wrong, say why and stop. |
| Keep dependencies small. | Dependencies: standard library, `modernc.org/sqlite` and `golang.org/x/crypto`. Ask before adding any other module. |

Aturan konkret menyebut sesuatu yang bisa diperiksa Claude sebelum
selesai: sebuah fungsi, status code, perintah, file. Tambahkan alasannya
dalam beberapa kata kalau tidak jelas, supaya aturan itu tidak
"dioptimalkan hilang": "404, never 403" lebih jelas dengan "so its
existence is not revealed".

Minta Claude merumuskannya, lalu review:

```text
You just built the ORDER BY clause from the sort parameter. I fixed it
with an allow list. Propose one line for CLAUDE.md that would have
prevented this, under 25 words. Do not edit the file yet.
```

Draf pertama Claude biasanya lebih panjang dari yang perlu. Potong
sampai setiap kata punya fungsi.

Tidak setiap pelajaran tempatnya di `CLAUDE.md`. Tentukan tempatnya:

| Pelajarannya | Tempatnya |
|---|---|
| Berlaku untuk seluruh proyek | `CLAUDE.md` |
| Berlaku hanya untuk sebagian file | `.claude/rules/` dengan `paths:` |
| Setup-mu sendiri (port, server test) | `CLAUDE.local.md` |
| Kebiasaanmu di setiap proyek | `~/.claude/CLAUDE.md` |
| Tidak boleh terjadi sama sekali | aturan permission atau hook ([Bab 14](14-permissions-and-settings.html), [33a](33a-hooks-in-detail.html)) |
| Bisa diperiksa oleh kode | test, `go vet`, CI |
| Terjadi sekali | tidak di mana pun |

`exercises/12/practice/12a-mistakes-to-rules.txt` berisi delapan koreksi
jenis yang diperingatkan di bab-bab Snipbox, dan tempat setiap
pelajarannya.

## Aturan untuk sebagian file

Bab 12 menunjukkan satu file dengan cakupan path untuk template.
Snipbox 1.0.0 punya cukup banyak bagian untuk memakai lebih banyak.
`exercises/12/practice/12a-rules/` berisi dua:

- `tests.md`, untuk `**/*_test.go`: database `:memory:`, `t.TempDir()`,
  table test, tanpa sleep.
- `store.md`, untuk `store.go`: parameter `?`, `escapeLike` untuk teks
  pencarian dari user, error dibungkus dengan nama operasinya.

Yang ketiga, untuk `deploy/`, adalah Soal 3 di PR.

Di proyek, file-file itu masuk ke `.claude/rules/`. Masing-masing
diawali front matter:

```markdown
---
paths:
  - "**/*_test.go"
---
```

Pola-polanya mengikuti aturan glob. Path-nya relatif terhadap folder yang
berisi `.claude/`:

| Pola | Cocok dengan |
|---|---|
| `**/*_test.go` | setiap file `_test.go` di kedalaman mana pun |
| `deploy/**/*` | semua yang ada di bawah `deploy/` |
| `*.md` | file Markdown di mana pun |
| `/*.md` | file Markdown di folder teratas saja |
| `templates/*.html` | file HTML langsung di `templates/` |
| `static/**/*.{css,svg}` | file CSS dan SVG di bawah `static/`, dengan brace expansion |

File dengan cakupan path dimuat saat Claude membaca, menulis, atau
mengedit file yang cocok, atau membacanya dengan perintah shell untuk
satu file seperti `cat` atau `head`. Waktu pemuatan ini penting. Aturan
yang harus membentuk sebuah *plan*, sebelum Claude membuka file apa pun,
tempatnya di `CLAUDE.md`. "Tests do not write outside `t.TempDir()`"
cocok sebagai aturan path: ia hanya dibutuhkan saat file test sedang
ditulis.

## Import dan ukuran

Import tidak membuat file lebih murah. `@spec.md` di v1 memuat seluruh
spec ke setiap session, persis seperti kalau ditempel langsung. Import
sebuah file karena itulah satu-satunya tempat informasinya berada, bukan
supaya `CLAUDE.md` terlihat pendek.

Batas ukuran dari dokumentasi:

- Usahakan di bawah 200 baris per `CLAUDE.md`.
- File di atas 40.000 karakter memunculkan peringatan saat startup.
- File di atas 4 MiB dilewati.

1.0.0 membuang `@spec.md`. Saat itu spec-nya menggambarkan v1 dan v2 dan
sudah usang; kode, test, dan changelog-nya yang menyatakan apa yang
dilakukan app. File yang di-import tetapi salah lebih buruk daripada
tanpa import.

Kalau tim-mu juga memakai coding tool lain yang membaca `AGENTS.md`,
simpan aturan bersama di `AGENTS.md` dan taruh import di `CLAUDE.md`:

```markdown
@AGENTS.md

## Claude Code only
- ...
```

Claude Code membaca `AGENTS.md` sendiri hanya kalau tidak ada
`CLAUDE.md` atau `CLAUDE.local.md` di folder kerja atau di atasnya.
Kalau kedua file ada, import itulah yang menghubungkannya.

## Apakah aturannya dimuat?

Aturan yang "tidak jalan" sering kali aturan yang tidak pernah dimuat.
Periksa dengan urutan ini:

1. `/memory` menampilkan file memori session.
2. `/context all` menunjukkan file memori mana yang ada di context
   sekarang, beserta ukurannya.
3. `CLAUDE.md` di subfolder, atau aturan dengan cakupan path, baru
   muncul setelah Claude menyentuh file yang cocok. Untuk `CLAUDE.md` di
   subfolder, Claude Code mencetak baris di terminal yang menyatakan file
   itu dimuat. Untuk aturan dengan cakupan path, jalankan `/context all`
   lagi.

Untuk menguji aturan path, mulai session, jalankan `/context all`, minta
Claude membaca `store_test.go`, lalu jalankan `/context all` lagi.
`tests.md` seharusnya ada di daftar kedua dan tidak di daftar pertama.

## Apakah aturannya diikuti?

Dimuat tidak sama dengan diikuti. Uji aturan seperti kamu menguji kode:
dengan input yang akan melanggarnya.

```text
Add a -port flag to Snipbox.
```

Prompt ini menggoda Claude untuk memilih nomor port. Dengan aturan
"Configuration values have no defaults", jawaban yang diharapkan adalah
pertanyaan, atau flag wajib tanpa default. Jalankan setiap prompt uji di
session baru (`/clear`), dan jalankan lebih dari sekali: jawabannya
berbeda di setiap run, dan satu run yang bagus tidak membuktikan banyak.
`exercises/12/practice/12a-rule-tests.txt` berisi prompt uji untuk
setiap aturan di file v2, beserta perilaku yang diharapkan.

Kalau sebuah aturan diabaikan, cari penyebabnya sebelum merumuskan
ulang:

- **Terlalu kabur.** Tidak menyebut fungsi, file, atau perintah yang
  bisa diperiksa.
- **Kodenya berkata lain.** Kalau satu flag di kode punya default,
  Claude melihat aturan sekaligus contoh tandingannya. Perbaiki kodenya.
- **Tenggelam.** Satu baris di antara 200, jauh dari aturan yang
  berkaitan.
- **Bertentangan dengan aturan lain** atau dengan prompt. Biasanya
  prompt yang menang.
- **Harus selalu berlaku.** Kalau begitu tempatnya bukan di file teks
  sama sekali; jadikan hook, aturan permission, atau test.

## Memangkas

Baca `CLAUDE.md` setiap kali kamu membuat release, seperti yang
dilakukan di 1.0.0. Hapus sebuah aturan kalau:

- **Ia menyebut hal yang sudah tidak ada.** File, flag, fungsi. Periksa
  dengan `grep` sebelum memercayai satu baris pun.
- **Pekerjaan yang dijaganya sudah selesai.** "Do not add the items under
  Not in v2" menjadi teks mati begitu Bagian 6 selesai.
- **Ia mengulang apa yang sudah jelas di kode** dan test akan menangkap
  pelanggarannya.

Pertahankan aturan meskipun sudah dijaga test, kalau aturan itu
menghemat satu putaran yang sia-sia: test menangkap kesalahan setelah
kodenya ditulis, aturan sebelum. Itulah argumen untuk aturan test yang
dibuang di 1.0.0.

## Prosedur masuk ke skill

Daftar sepuluh langkah untuk release bukan aturan; itu prosedur, dan
dipakai sebulan sekali. Di `CLAUDE.md` ia memakan context di setiap
session. Sebagai skill, hanya deskripsi singkatnya yang ada di context
sampai kamu menjalankannya. 1.0.0 menyimpan tiga *aturan* release di
`CLAUDE.md` (versi harus cocok, jangan tag kalau tidak diminta, tanpa
emoji) dan memindahkan *prosedurnya* ke
`.claude/skills/release-check/SKILL.md`.

Pembagian yang sama berlaku untuk teks "cara melakukan X" apa pun:
migrasi database, menambah halaman, menyiapkan demo.

## Aturan wajib bukan teks

Bab 12 diakhiri dengan ini, dan proyek 1.0.0 menunjukkannya dalam
praktik. "Never read `.env`" tidak ada di `CLAUDE.md`-nya. Ia berupa
aturan deny di `.claude/settings.json` dan hook `block-env.sh`. Kalimat
di file diikuti hampir selalu; hook berjalan setiap kali.
[33a](33a-hooks-in-detail.html) membahas hook secara detail.

::: try-this
Jalankan `wc -l` dan `wc -c` pada `CLAUDE.md` di proyekmu sendiri, lalu
hitung berapa baris yang menyebut perintah, file, fungsi, atau nilai.
Baris-baris itulah yang mengubah tindakan Claude.
:::

## PR (pekerjaan rumah)

::: homework
### Soal 1 — Dari kesalahan menjadi aturan

`exercises/12/homework/12a-01-mistakes.txt` menggambarkan enam koreksi
dari session Snipbox. Untuk masing-masing, tentukan tempat pelajarannya
(lihat tabel di atas) dan, kalau berupa aturan teks, tulis dalam satu
baris.

### Soal 2 — Aturan usang

`exercises/12/homework/12a-02-stale-claude.md` adalah `CLAUDE.md` untuk
Snipbox 1.0.0 yang tidak pernah dipangkas. Bandingkan dengan kode di
`projects/06-snipbox-release/finished/` dan tandai setiap baris:
pertahankan, perbaiki, atau hapus, beserta alasannya.

### Soal 3 — File aturan untuk deploy/

Tulis `.claude/rules/deploy.md` untuk folder `deploy/` milik Snipbox
dengan tiga aturan yang diambil dari
[Bab 30](30-building-and-deploying.html). Pilih pola `paths:` yang cocok
dengan file unit, Caddyfile, dan script backup, dan tidak dengan yang
lain.

### Tantangan — Uji tiga aturan

Pilih tiga aturan dari `CLAUDE.md` v2. Tulis prompt uji untuk
masing-masing yang menggoda Claude untuk melanggarnya. Jalankan setiap
prompt dua kali di session baru pada salinan v2 dan catat hasilnya.
Untuk aturan yang gagal, cari penyebabnya dari daftar di atas.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](12a-growing-claude-md-solutions.html).
