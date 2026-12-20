# 08a. Bekerja dengan remote — Solusi PR

## Soal 1 — Baca daftarnya

**Solusi.** `exercises/08/homework/solutions/08a-01-branches.txt`:

| Branch | Keadaan | Berikutnya |
|---|---|---|
| `fix-header` | Dihapus di remote | Periksa bahwa pull request-nya sudah di-merge, lalu hapus |
| `main` | Tertinggal 3 | `git pull` |
| `raw-link` | Belum pernah di-push | `git push -u origin raw-link` |
| `search` | Lebih maju 2 | `git push` |
| `tags` | Bercabang | Lihat `git log tags..origin/tags` dulu |

**Kesalahan yang sering terjadi.**

- Menjawab `tags` langsung dengan `git push --force-with-lease`. Setelah fetch,
  syarat lease sudah terpenuhi, siapa pun pemilik kedua commit itu.

## Soal 2 — Conflict yang sama, dengan merge

**Solusi.**

```bash
git pull --no-rebase
# edit readme.md
git add readme.md
git commit --no-edit
git push
git log --oneline --graph
```

Graph-nya menunjukkan merge commit dengan dua induk, dan commit Ana tetap
punya hash `0ccca2e`. Setelah rebase hasilnya garis lurus dengan hash baru. Di
merge, `HEAD` adalah versi Ana, karena ia berada di branch-nya sendiri dan
me-merge remote ke dalamnya.

**Kesalahan yang sering terjadi.**

- Mengakhiri dengan `git rebase --continue`. Tidak ada rebase yang berjalan;
  merge diakhiri dengan commit.

## Soal 3 — Dipaksa atau tidak?

**Solusi.**

1. `git push --force-with-lease`. Untuk kasus inilah opsi itu dibuat.
2. Jangan push. Orang lain mungkin punya commit lama. Batalkan amend-nya
   (`git reset --soft origin/main`) dan commit selisihnya sebagai commit baru
   di atasnya.
3. Lihat apa yang masuk: `git fetch`, lalu
   `git log <branch>..origin/<branch>`. Kalau isinya pekerjaan yang tidak kamu
   kenal, ambil dengan `git pull --rebase` sebelum push.
4. `git pull --rebase`, lalu `git push` biasa. Tidak ada yang perlu dipaksa.

## Tantangan — Menjaga fork tetap terbaru

**Solusi.** Di folder latihan:

```bash
git clone --bare remote.git fork.git
git clone fork.git mine
git -C mine remote add upstream ../remote.git

cd budi
echo "More" >> readme.md
git commit -am "Add a line"
git push
cd ../mine

git fetch upstream
git merge --ff-only upstream/main
git push origin main
```

`git log --oneline -1 origin/main` dan `git log --oneline -1 upstream/main`
sekarang menyebut commit yang sama.
