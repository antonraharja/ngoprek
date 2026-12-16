# 08. GitHub — Solusi PR

## Soal 1 — Hubungkan

**Cara memikirkannya.** Tiga hal terpisah harus berjalan: login-mu (Git bisa
membuktikan siapa kamu), remote-nya (repository-mu tahu alamatnya), dan
push-nya (commit-commit sampai di sana).

**Solusi.** Dengan `gh`:

```bash
gh auth login
gh auth status
cd snipbox
gh repo create snipbox --private --source=. --remote=origin --push
git remote -v
```

Dengan SSH key dan repository yang dibuat di website:

```bash
ssh-keygen -t ed25519 -C "ana@example.com"
cat ~/.ssh/id_ed25519.pub      # paste into GitHub, Settings, SSH and GPG keys
ssh -T git@github.com          # proves the key works
git remote add origin git@github.com:ana/snipbox.git
git push -u origin main
```

Lalu buka halaman repository dan periksa bahwa commit-commit dari Bab 6 ada di
sana, beserta pesannya.

**Kesalahan yang sering terjadi.**

- Membuat repository GitHub dengan README. Push pertama lalu ditolak, karena
  salinan di GitHub punya commit yang tidak dimiliki salinanmu. Perbaiki
  dengan `git pull --rebase origin main` lalu push lagi, atau hapus dan buat
  ulang repository kosongnya.
- Menempelkan private key (`id_ed25519`, tanpa `.pub`) ke GitHub. Kalau itu
  terjadi, hapus key dari GitHub, hapus kedua file-nya, dan buat pasangan
  baru.

## Soal 2 — Baca status-nya

**Solusi.**

1. **Ahead by 2.** Kamu punya dua commit yang tidak dimiliki `origin`.
   Berikutnya: `git push`, setelah memeriksanya dengan
   `git log origin/main..main`.
2. **Behind by 1, can be fast-forwarded.** `origin` punya satu commit yang
   tidak kamu punya, dan kamu tidak punya commit yang tidak dimilikinya.
   Berikutnya: `git log main..origin/main` untuk membacanya, lalu `git pull`.
3. **Diverged, 2 and 1.** Kamu punya dua commit yang tidak dimiliki `origin`,
   dan `origin` punya satu yang tidak kamu punya. Berikutnya:
   `git pull --rebase` (atau `--no-rebase` untuk merge commit), selesaikan
   conflict kalau ada, lalu `git push`.
4. **Up to date, padahal rekan tim sudah push.** `git status` membandingkan
   dengan yang terakhir di-fetch repository-mu, bukan dengan GitHub saat ini.
   Berikutnya: `git fetch`, lalu `git status` lagi.

## Soal 3 — Key yang sudah di-push

**Cara memikirkannya.** Key itu sudah public sejak saat push. Hanya tindakan
di penyedia pembayaran yang melindungimu; semua yang di repository hanyalah
bersih-bersih.

**Solusi.**

1. Cabut key di penyedia pembayaran (dan terbitkan yang baru).
2. Periksa log penyedia untuk pemakaian key itu sejak kemarin.
3. Pindahkan key ke environment variable; commit dan push perubahan kodenya.
4. Tulis ulang riwayat dengan `git filter-repo` lalu force-push: opsional.
   Langkah ini menghapus key dari clone di masa depan; ia tidak membuat key
   itu kembali rahasia.

Coret:

- **Hapus repository lalu buat lagi.** Ini tidak menjangkau clone, fork, dan
  cache yang sudah punya key itu, dan menghilangkan issue serta pull request.
  Yang membantu adalah mencabut key-nya.
- **Tambahkan `config.go` ke `.gitignore`.** `config.go` adalah source code yang
  dibutuhkan program; masalahnya satu baris di dalamnya, bukan file-nya. Dan
  `.gitignore` tidak berpengaruh pada file yang sudah dilacak.

## Soal 4 — Ditolak

**Solusi.**

```bash
git fetch
git log --oneline main..origin/main     # what the others pushed
git pull --rebase                       # replay your commits on top
git push
```

Kalau rebase berhenti karena conflict: perbaiki file-nya, `git add`, lalu
`git rebase --continue`. `git rebase --abort` mengembalikanmu ke keadaan
sebelum pull.

**Kesalahan yang sering terjadi.**

- `git push --force`. Cara ini "berhasil" dengan menghapus commit-commit lain
  dari remote.

## Tantangan — Ganti protokol

**Solusi.**

```bash
git remote set-url origin git@github.com:ana/snipbox.git
git remote -v
```

    origin	git@github.com:ana/snipbox.git (fetch)
    origin	git@github.com:ana/snipbox.git (push)

Lalu `git fetch` untuk memeriksa bahwa login SSH berjalan. Tidak ada yang lain
berubah: riwayat, branch-branch, dan `origin/main` sama, hanya alamat yang
dipakai untuk menjangkaunya yang baru.
