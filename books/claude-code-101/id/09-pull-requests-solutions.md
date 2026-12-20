# 09. Pull request — Solusi PR

File solusi ada di `exercises/09/homework/solutions/`.

## Soal 1 — Tulis deskripsinya

**Cara memikirkannya.** Baca commit-commitnya untuk ceritanya dan diff-nya
untuk faktanya. Diff menunjukkan batas 32 karakter, dihitung dengan
`utf8.RuneCountInString`, pesan error, exit status 2, dan test yang
menjalankan program. "Mengapa"-nya tidak ada di diff; deskripsi sungguhan akan
mengambilnya dari issue atau darimu.

**Solusi.** `exercises/09/homework/solutions/01-pr-description.md`:

```markdown
Title: Limit the name argument to 32 characters

## What

`snipbox` now rejects a name longer than 32 characters: it prints
"snipbox: name is longer than 32 characters" to stderr and exits with
status 2.

## Why

Names are shown in a fixed-width column later. A very long name broke
the layout, and nothing stopped it.

## How it was tested

- `go test ./...`: the new `TestLongNameRejected` runs the program with
  a 33-character name and checks the error.
- By hand: `go run . ana` prints `snipbox: ana`; a 32-character name is
  accepted.

## Notes for the reviewer

- The limit counts characters (runes), not bytes, so a name in a
  non-Latin script is not cut off early.
- The test runs `go run`, so it needs the Go toolchain and takes about a
  second. A faster test would call a function; that needs the check to
  move out of `main`, which is left for a later change.
```

Deskripsi pull request di buku ini ditulis dalam bahasa Inggris, seperti
pesan commit-nya.

**Kesalahan yang sering terjadi.**

- Mengulang diff dalam kata-kata ("adds a constant maxName, adds an if
  statement ..."). Reviewer sudah punya diff-nya.
- Melewatkan batasnya: apakah 32 lolos atau gagal? Deskripsi dan test harus
  sepakat, dan reviewer tidak perlu menghitungnya sendiri.

## Soal 2 — Perbaiki pesannya

**Solusi.** `exercises/09/homework/solutions/02-messages.txt` berisi satu
jawaban untuk setiap baris. Pola di baliknya:

- Pesan yang tidak mengatakan apa-apa ("fix", "WIP", "Make it work") perlu
  informasi yang hilang: *apa* yang diperbaiki. Kalau kamu tidak bisa tahu
  dari subjeknya, pembaca riwayat juga tidak bisa.
- Pesan yang menyebut nama file ("Updated handlers.go") sebaiknya menyebut
  perilaku yang berubah.
- Pesan dengan kata "and" sering kali berisi beberapa commit. Pecah, dengan
  `git reset HEAD~1` dan staging per bagian (Bab 07a), sebelum pull request.
- Pesan tentang prosesnya ("changes requested by reviewer") sebaiknya
  menggambarkan perubahannya sendiri; percakapan review ada di GitHub.

Dengan squash merge, hanya judul pull request yang sampai ke `main`, jadi
pesan-pesan di branch kurang penting. Pesan itu tetap penting selama review,
saat reviewer membaca commit demi commit.

## Soal 3 — Aturan untuk main

**Solusi.**

1. **Sendirian, Claude membuka pull request, tanpa CI.** Block force pushes
   dan restrict deletions, supaya riwayat `main` tidak bisa ditulis ulang atau
   hilang. Require a pull request before merging, supaya push oleh Claude
   (atau olehmu, saat terburu-buru) hanya bisa membuat branch. Jangan require
   approvals: kamu tidak bisa menyetujui pull request-mu sendiri, dan itu akan
   memblokir setiap merge. Tanpa status check, karena belum ada CI yang
   melaporkannya.
2. **Tim berisi empat orang dengan CI.** Semua yang di atas, ditambah: require
   satu atau lebih approval, dan require status check CI lulus. Pertimbangkan
   "dismiss stale approvals when new commits are pushed", supaya approval
   mencakup kode yang final. Komentar Claude di GitHub Actions adalah review
   dari bot, bukan approval dari anggota tim; tetap wajibkan approval dari
   manusia.

## Soal 4 — Seluruh alur

**Solusi.**

```bash
git switch main
git pull
git switch -c add-readme
# write readme.md
git add readme.md
git commit -m "Add a readme"
git push -u origin add-readme
gh pr create --base main --fill
# review and merge on GitHub (or: gh pr merge --squash)
git switch main
git pull
git branch -D add-readme            # -D, because the merge was a squash
git push origin --delete add-readme # if GitHub did not delete it
git log --oneline -3
```

**Kesalahan yang sering terjadi.**

- Lupa `git pull` di `main` setelah merge. `main` lokalmu belum berisi
  merge-nya, dan branch berikutnya dimulai dari kode lama.
- Menghapus branch lokal sebelum pull request-nya di-merge.

## Tantangan — Deskripsi buatan Claude

**Cara memikirkannya.** Setiap kalimat di deskripsi adalah sebuah klaim.
Sebagian bisa dicek terhadap diff (apa yang berubah), sebagian hanya dengan
menjalankan sesuatu (test lulus, perilakunya benar), dan sebagian sama sekali
tidak bisa dicek dari repository (mengapa perubahan itu diperlukan).

**Solusi.** Hasil yang umum untuk perubahan kecil:

- Sebagian besar klaim "apa" sudah dicek terhadap diff, dan benar.
- Klaim "tests pass" yang hanya bisa kamu cek dengan menjalankan
  `go test ./...` sendiri di commit terakhir. Kalau Claude menjalankan test
  sebelum edit terakhirnya, klaim itu benar saat itu dan mungkin tidak
  sekarang.
- "Mengapa" yang disimpulkan Claude dari prompt-mu. Kualitasnya hanya
  sebaik apa yang kamu ceritakan kepadanya.

Kebiasaan yang perlu dipertahankan: sebelum kamu membuka pull request yang
ditulis Claude, jalankan test sendiri di commit terakhir, dan tulis ulang
setiap kalimat yang tidak bisa kamu cek.
