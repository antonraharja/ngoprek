# 09a. Pull request selama review — Solusi PR

## Soal 1 — Komentar review

**Cara memikirkannya.** Kesalahannya ada di `name.go`, yang ditambahkan oleh
commit pertama dari dua commit. Commit itu adalah `HEAD~1`.

**Solusi.**

```bash
bash exercises/09/practice/09a-open-pull-request.sh p1
cd p1/snipbox
# edit name.go: return len(s) <= 32
git commit -a --fixup=HEAD~1
git rebase -i --autosquash main
git log --oneline main..limit-name
git show HEAD:name.go
git push --force-with-lease
```

`git log` menampilkan dua commit, dengan hash baru, dan `name.go` berisi
`<= 32`.

**Kesalahan yang sering terjadi.**

- `--fixup=HEAD`. Perbaikannya masuk ke commit readme. Hasil akhirnya sama,
  tapi commit yang menambahkan fungsinya tetap salah.
- `git push` biasa di akhir, lalu setelah ditolak menjalankan `git pull` yang
  disarankan hint-nya. Itu membawa commit-commit lama kembali di samping yang
  baru.

## Soal 2 — Merge atau rebase?

**Solusi.**

1. Rebase. Belum ada yang melihat commit-nya, dan pull request dimulai di atas
   `main` yang terbaru.
2. Merge. Rebase bisa melepaskan komentar dari barisnya, dan reviewer tidak
   bisa melihat apa yang berubah sejak terakhir kali mereka melihat.
3. Merge. Rebase akan mengganti commit yang dimiliki rekan kerjamu.
4. Keduanya bisa. Riwayat branch tidak sampai ke `main`. Merge lebih sederhana,
   karena tidak butuh force push.

## Soal 3 — Pecah

**Solusi.** `exercises/09/homework/solutions/09a-03-split.txt`:

| Pull request | File | Base |
|---|---|---|
| Upgrade dua dependency | `go.mod`, `go.sum` | `main` |
| Pemilik bisa menghapus snippet-nya | store, handler, `app.go`, template, style, test, changelog | `main` |
| Ganti nama variabel di `auth.go` | Tidak disertakan: tidak ada yang memintanya | |

**Kesalahan yang sering terjadi.**

- Memecah menurut jenis file: satu pull request untuk kode, satu untuk test.
  Yang pertama lalu tiba di `main` tanpa test.
- Mempertahankan penggantian nama karena sudah terlanjur dikerjakan. Reviewer
  harus membaca 48 baris kode login yang berubah untuk mengetahui bahwa tidak
  ada yang berubah.

## Tantangan — Review si reviewer

Tidak ada satu jawaban. Temuan yang tidak kamu setujui harus punya alasan yang
merujuk ke kode, misalnya "pemanggilnya sudah memeriksa ini di baris 40".
"Menurutku itu tidak penting" belum merupakan alasan.
