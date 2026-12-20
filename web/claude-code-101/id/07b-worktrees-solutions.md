# 07b. Worktree — Solusi PR

## Soal 1 — Branch yang sudah ada

**Solusi.** Jangan pakai `-b`, karena branch-nya sudah ada:

```bash
bash make-conflict.sh p1
cd p1
git worktree add ../p1-friendly friendly
git worktree list
git branch -d friendly
```

    Preparing worktree (checking out 'friendly')
    error: cannot delete branch 'friendly' used by worktree at '/home/ana/p1-friendly'

(Dua dari baris output-nya ditampilkan.) Branch yang sedang di-checkout di
suatu tempat tidak bisa dihapus: foldernya akan kehilangan branch-nya. Hapus
worktree-nya dulu.

**Kesalahan yang sering terjadi.**

- Menambahkan `-b friendly`. Git menjawab bahwa branch dengan nama itu sudah
  ada.

## Soal 2 — Pilih

**Solusi.**

1. Worktree. Pindah branch atau stash akan mengubah file di bawah session
   Claude.
2. Branch. Tidak ada yang perlu dilindungi, dan satu folder lebih sederhana.
3. Clone. Worktree memakai repository dan setting milikmu; clone hanya berisi
   yang sudah di-commit, seperti folder pengguna baru.
4. Worktree, dengan server kedua di port lain.

## Soal 3 — Bersihkan

**Cara memikirkannya.** Folder yang dihapus meninggalkan catatan, jadi `prune`
lebih dulu. File barunya belum ada di commit mana pun, jadi harus disimpan
sebelum worktree-nya dihapus.

**Solusi.**

```bash
git worktree add ../p1-fix -b fix
echo "note" > ../p1-fix/new.txt
rm -r ../p1-friendly

git worktree prune
git -C ../p1-fix add new.txt
git -C ../p1-fix commit -m "Add a note"
git worktree remove ../p1-fix
git merge fix
git branch -d fix
git branch -D friendly
git worktree list
```

`-D` diperlukan untuk `friendly`, karena commit-nya tidak pernah di-merge.
Soalnya meminta hanya `main` yang tersisa, jadi ini keputusan untuk membuang
commit itu. `git merge` membuat file baru menjadi bagian dari `main`.

**Kesalahan yang sering terjadi.**

- `git worktree remove --force ../p1-fix` karena Git menolak. Penolakan itu
  tentang file yang justru harus kamu simpan.
