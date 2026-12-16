# 12. CLAUDE.md dan memori — Solusi PR

File solusinya ada di `exercises/12/homework/solutions/`.

## Soal 1 — Pangkas

**Cara berpikir.** Tanyakan untuk setiap baris: apakah Claude akan
berbuat salah tanpa baris ini? Hapus yang bisa ia baca dari kode, yang
berupa nasihat umum, dan yang berubah setiap hari. Keluarkan secret
seluruhnya.

**Solusi yang dikerjakan.**
`exercises/12/homework/solutions/01-trimmed-claude.md` panjangnya 21
baris. Yang dibuang, dan alasannya:

| Bagian | Keputusan |
|---|---|
| About this project | Dihapus. Claude tahu apa itu Go; kalimat tentang proyeknya tempatnya di README atau spec |
| Technology | Dihapus. `go.mod` dan import-nya sudah menyatakan semuanya |
| Files | Dihapus. Nama file-nya sudah menjelaskan. Bagian susunan hanya layak dipertahankan kalau nama file tidak menjelaskan |
| How to work | Dihapus. "Write clean code" dan "be careful" tidak mengubah perilaku; keduanya tidak bisa diperiksa |
| Commands | Dipertahankan, sebagai blok kode |
| Rules | Dipertahankan: masing-masing adalah keputusan yang tidak terlihat di kode |
| Current work | Dihapus. Tempatnya di prompt |
| Database password | Dihapus, dan password-nya harus diganti: sudah ter-commit. Lihat [Bab 27](27-secrets-and-dependencies.html) |
| Misc | Catatan tentang restart dipertahankan sebagai aturan. "Be concise" adalah preferensi pribadi: tempatnya di `~/.claude/CLAUDE.md` |

**Kesalahan umum.**

- Mempertahankan "Make sure the code is secure." Kedengarannya penting,
  tetapi tidak memberi Claude tindakan spesifik apa pun. "SQL uses `?`
  parameters" memberi.
- Memindahkan password ke `CLAUDE.local.md`. File itu tidak di-commit,
  tetapi tetap dikirim ke model di setiap session. Secret tidak boleh ada
  di keduanya.

## Soal 2 — Level mana?

**Solusi yang dikerjakan.**

| # | Instruksi | Tempat |
|---|---|---|
| 1 | Run the tests with `go test ./...` | `CLAUDE.md` proyek |
| 2 | No long summaries | `~/.claude/CLAUDE.md` (preferensi pribadi) |
| 3 | Never read `.env` | Deny rule di permission. Satu baris di `CLAUDE.md` bisa terlewat; aturan permission tidak |
| 4 | My server runs on 4100 | `CLAUDE.local.md` |
| 5 | Migrations must be reversible | `.claude/rules/` dengan `paths: ["db/migrations/**"]` |
| 6 | Snipbox uses Go | Tidak di mana pun: terlihat dari kode |
| 7 | No dependencies without asking | `CLAUDE.md` proyek |
| 8 | The production API key | Tidak di mana pun. Tidak di file apa pun yang dimuat ke context |
| 9 | No emoji in commit messages, every project | `~/.claude/CLAUDE.md` |
| 10 | Today: finish search | Tidak di mana pun: di prompt |

**Kesalahan umum.**

- Menaruh nomor 3 hanya di `CLAUDE.md`. Wajar kalau aturan itu *juga*
  ada di sana, sebagai penjelasan, tetapi yang menegakkannya adalah deny
  rule ([Bab 14](14-permissions-and-settings.html)).

## Soal 3 — Aturan untuk test

**Solusi yang dikerjakan.**
`exercises/12/homework/solutions/03-tests-rule.md`:

```markdown
---
paths:
  - "**/*_test.go"
---

# Tests

- Use OpenStore(":memory:") for a database; never a file in the
  working directory. Files go in t.TempDir().
- Use table-driven tests with t.Run for cases of the same function.
- Handler tests go through the full router with net/http/httptest, so
  middleware is tested too.
```

Di sebuah proyek, letaknya di `.claude/rules/tests.md`. File ini hanya
dimuat saat Claude bekerja dengan file test, jadi session tentang
template tidak ikut membawanya.

**Kesalahan umum.**

- Glob yang tidak cocok: `*_test.go` hanya cocok dengan file di folder
  root; `**/*_test.go` cocok di semua folder.

## Tantangan — Periksa apa yang dimuat

`/context all` yang pertama menampilkan `CLAUDE.md` di root (dan
`~/.claude/CLAUDE.md` milikmu, kalau ada) di bawah file memori. File di
subfolder belum ada di sana. Setelah Claude membaca file di subfolder
itu, `/context all` yang kedua juga menampilkan `CLAUDE.md` subfolder,
dan file memori mengambil sedikit lebih banyak context. Inilah sebabnya
aturan yang "tidak jalan" kadang adalah aturan yang tidak pernah dimuat.
