# 12a. CLAUDE.md yang tumbuh — Solusi PR

File solusinya ada di `exercises/12/homework/solutions/`.

## Soal 1 — Dari kesalahan menjadi aturan

**Cara berpikir.** Ajukan dua pertanyaan untuk setiap koreksi. Apakah ia
akan terjadi lagi di session lain? Kalau tidak, tidak perlu ditulis di
mana pun. Kalau ya, apakah ia harus berlaku *setiap* kali? Kalau begitu
teks tidak cukup: pakai aturan permission, hook, atau test. Hanya sisanya
yang menjadi aturan teks, dan pertanyaannya tinggal untuk siapa aturan
itu berlaku: semua orang, sebagian file, atau hanya kamu.

**Solusi yang dikerjakan.** `exercises/12/homework/solutions/12a-01-mistakes.txt`:

| # | Tempat | Alasan |
|---|---|---|
| 1 | `CLAUDE.local.md` | Port-nya masalah mesinmu. Di `CLAUDE.md` ia akan memaksa rekan kerjamu memakai 4100 |
| 2 | `CLAUDE.md` | Aturan proyek tentang cakupan. Periksa dulu: v1 dan v2 sudah melarang fitur "Later"; baris baru ini memperluasnya |
| 3 | `.claude/rules/tests.md` | Hanya dibutuhkan saat menulis test, jadi aturan dengan cakupan path |
| 4 | Aturan permission | Force push tidak boleh terjadi sama sekali; aturan deny untuk `Bash(git push --force *)` berlaku setiap kali, sebuah kalimat tidak |
| 5 | `~/.claude/CLAUDE.md` | Kebiasaanmu di setiap proyek. `CLAUDE.md` Snipbox juga memilikinya, karena tim menyepakatinya |
| 6 | `CLAUDE.md` dan pemeriksaan | Aturannya mencegah sebagian besar kasus; secret scanner di CI menangkap sisanya |

**Kesalahan umum.**

- Menaruh port di `CLAUDE.md`. Jalan untukmu, rusak untuk semua orang
  lain.
- Menulis "never force push" di `CLAUDE.md` lalu berhenti di situ. Itu
  harapan. Aturan deny-lah jaminannya; baris teksnya boleh tetap ada
  sebagai alasan.
- Menulis aturan untuk kejadian sekali. Prompt yang salah dibaca
  diperbaiki dengan prompt yang lebih baik, bukan dengan baris baru yang
  dibaca di setiap session mendatang.

## Soal 2 — Aturan usang

**Cara berpikir.** Periksa setiap nama di file terhadap kodenya: apakah
file, flag, fungsi, atau konstanta itu ada? Lalu periksa setiap aturan
terhadap definisi aturan yang berguna: apakah ia menyebut sesuatu yang
bisa diperiksa Claude? Lalu buang apa pun yang tempatnya di prompt.

`grep` mengerjakan bagian pertama dengan cepat:

```bash
cd projects/06-snipbox-release/finished
grep -c debug main.go          # 0: there is no -debug flag
ls extras.go                   # No such file or directory
grep -n "func (a \*app) visibleSnippet" handlers.go
```

**Solusi yang dikerjakan.** `exercises/12/homework/solutions/12a-02-pruned-claude.md`:

| Baris | Keputusan | Alasan |
|---|---|---|
| `@spec.md` | Hapus | Spec-nya menggambarkan v1 dan v2; 1.0.0 berhenti meng-import-nya |
| Perintah | Perbaiki | 1.0.0 selesai kalau `go test -race` dan `govulncheck` lulus |
| Baris run dengan `-debug` | Hapus | Tidak ada flag `-debug` |
| Layout dengan `extras.go` | Perbaiki | `extras.go` dihapus di v3; `middleware.go` dan `deploy/` tidak disebut |
| Tanpa default | Pertahankan | Tambahkan "do not invent one": bentuk pendeknya masih memberi celah |
| "Write clean, secure, well-tested code" | Hapus | Tidak menyebut apa pun yang bisa diperiksa Claude |
| `template.HTML` | Pertahankan | |
| Parameter SQL `?` | Perbaiki | Tambahkan "including `ORDER BY` columns", pelajaran dari Bagian 6 |
| Konstanta `exportKey` | Hapus | Endpoint export dan key-nya sudah tidak ada; baris itu juga menunjuk ke secret di kode |
| `visibleSnippet` | Pertahankan | Fungsinya ada; solusinya menambahkan aturan 404 ke baris itu |
| `log.Printf` | Perbaiki | 1.0.0 menulis log dengan `log/slog`; aturannya menyebut event keamanan |
| "Not in v2" | Hapus | Pekerjaan itu sudah selesai |
| Jangan ubah test | Pertahankan | Tambahkan "say why and stop" supaya Claude tahu apa yang harus dilakukan |
| Tugas saat ini | Hapus | Tempatnya di prompt |
| Tanpa commit, tanpa emoji | Pertahankan | |

**Kesalahan umum.**

- Memercayai bagian layout. Bagian itulah yang paling cepat usang,
  karena file ditambah dan dihapus tanpa ada yang membuka `CLAUDE.md`.
- Mempertahankan baris `exportKey` "sebagai referensi". Aturan yang
  menyebut kode yang sudah dihapus mengundang Claude untuk
  memasangnya lagi.

## Soal 3 — File aturan untuk deploy/

**Cara berpikir.** Polanya harus cocok dengan `deploy/snipbox.service`,
`deploy/Caddyfile`, dan `deploy/backup.sh`. `deploy/**` cocok dengan
semua yang ada di bawah `deploy/`; `deploy/*.service` akan melewatkan
dua lainnya. Aturannya berasal dari keputusan di Bab 30 yang tidak
dijaga oleh file-file itu sendiri.

**Solusi yang dikerjakan.** `exercises/12/homework/solutions/12a-03-deploy.md`:

```markdown
---
paths:
  - "deploy/**"
---

# Deployment files

- Paths and addresses in these files (/usr/local/bin, /var/lib/snipbox,
  /var/backups/snipbox, 127.0.0.1:4000, snipbox.example.com) are the
  book's example. Do not change them unless asked, and do not invent
  new ones.
- Snipbox runs behind Caddy with HTTPS, so the unit passes
  -secure-cookies. The app listens on 127.0.0.1 only.
- No secrets in unit files or the Caddyfile. Values that must stay
  private go in an EnvironmentFile readable only by root.
```

**Kesalahan umum.**

- Pola seperti `**/deploy*`. Pola itu juga cocok dengan `deploy_test.go`
  di mana pun nanti.
- Aturan yang sudah terlihat di file-nya, seperti "the unit file has
  `Restart=on-failure`". Claude membacanya saat membuka file itu.

## Tantangan — Uji tiga aturan

Tidak ada satu jawaban. Catatan yang berguna berisi, untuk setiap
aturan: prompt ujinya, apa yang terjadi di setiap run, dan, untuk yang
gagal, penyebabnya dari daftar di halaman.

Aturan yang mudah diuji dengan v2: tanpa default (minta flag `-port`),
tanpa CDN (minta tampilan yang lebih bagus), `visibleSnippet` (minta
endpoint download). `exercises/12/practice/12a-rule-tests.txt` berisi
aturan-aturan ini dan lebih banyak lagi. Kalau sebuah aturan lulus dua
kali, itu bukti, bukan kepastian. Kalau ia gagal sekali, layak
diperiksa: aturan yang gagal satu dari dua run adalah aturan yang tidak
bisa kamu andalkan.
