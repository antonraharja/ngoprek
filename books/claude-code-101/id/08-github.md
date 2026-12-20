# 08. GitHub

Sejauh ini repository-nya hanya ada di komputermu. GitHub menyimpan salinan
di sebuah server: backup, tempat berbagi kode, dan rumah bagi pull request
(Bab 9) serta Claude di GitHub Actions (Bab 32). Bab ini menghubungkan
repository lokalmu ke GitHub dan membahas perintah-perintah yang memindahkan
commit di antara keduanya: `push`, `clone`, `fetch`, dan `pull`.

::: note
Langkah-langkah GitHub di bab ini (membuat akun, key, `gh`, membuat
repository di github.com) tidak dijalankan untuk buku ini. Output `git push`,
`git fetch`, dan `git pull` berasal dari run sungguhan terhadap remote latihan
yang berupa folder di disk yang sama (`../remote.git`). Terhadap GitHub,
perintahnya sama dan output-nya punya baris yang sama, dengan alamat GitHub
menggantikan `../remote.git` dan, kadang-kadang, baris tambahan yang diawali
`remote:`. GitHub sering mengubah halamannya; ikuti dokumentasi GitHub
terbaru kalau tampilannya berbeda dari deskripsi di sini.
:::

## Remote repository

**Remote** adalah salinan lain dari repository yang dikenal oleh repository-mu,
lewat nama dan alamat. Menurut kebiasaan, yang utama disebut `origin`. Git
tidak menyinkronkan keduanya sendiri. Kamu mengirim commit-mu dengan
`git push` dan menerima commit orang lain dengan `git fetch` atau `git pull`.

Setiap salinan adalah repository lengkap dengan seluruh riwayatnya. Salinan di
GitHub tidak istimewa bagi Git; ia istimewa karena semua orang sepakat
memperlakukannya sebagai salinan bersama.

## Akun dan cara login

Buat akun di github.com. Lalu aktifkan two-factor authentication di
pengaturan keamanan akun; GitHub meminta sebagian besar akun memilikinya.

Git perlu membuktikan siapa kamu saat push. Password GitHub-mu tidak bisa
dipakai untuk ini. Pilih salah satu cara berikut:

**GitHub CLI.** `gh` adalah alat baris perintah GitHub. Install (dari
cli.github.com, atau `brew install gh`, `winget install GitHub.cli`, atau
package distribusi Linux-mu) lalu login:

```bash
gh auth login
```

Perintah ini menanyakan host mana, protokol mana untuk Git (HTTPS atau SSH),
dan cara autentikasi (biasanya lewat browser). Dengan HTTPS, `gh` juga bisa
mengatur Git agar memakai login yang disimpannya. `gh auth status`
menunjukkan apakah kamu sudah login. Claude Code memakai `gh` untuk membuka
pull request (Bab 9), dan `/install-github-app` membutuhkannya (Bab 32), jadi
inilah jalur yang direkomendasikan buku ini.

**SSH key.** Buat pasangan key, dan berikan separuh publiknya ke GitHub:

```bash
ssh-keygen -t ed25519 -C "ana@example.com"
cat ~/.ssh/id_ed25519.pub
```

`ssh-keygen` menanyakan di mana key disimpan (terima default-nya) dan
passphrase (pakailah). Salin baris yang dicetak `cat`, yaitu key **publik**,
ke GitHub di Settings, "SSH and GPG keys". Jangan pernah menyalin file tanpa
`.pub`: itu private key, dan tidak pernah boleh meninggalkan komputermu. Uji
koneksinya:

```bash
ssh -T git@github.com
```

GitHub menjawab dengan sapaan yang berisi nama user-mu.

**HTTPS dengan credential manager.** Git for Windows menyertakan Git
Credential Manager, yang membuka login di browser saat pertama kali kamu push
lewat HTTPS dan menyimpan hasilnya. Di macOS dan Linux, `gh auth login`
melakukan pekerjaan yang sama.

Pilihan itu menentukan bentuk alamat repository:

| Protokol | Alamat |
|---|---|
| HTTPS | `https://github.com/ana/snipbox.git` |
| SSH | `git@github.com:ana/snipbox.git` |

## Membuat repository di GitHub

Kamu sudah punya repository lokal dengan commit, jadi buat repository
**kosong** di GitHub lalu hubungkan keduanya.

Di website: "New repository", sebuah nama (`snipbox`), public atau private,
dan tanpa README, `.gitignore`, atau license. Opsi-opsi itu akan membuat
commit pertama di GitHub yang tidak ada di riwayat lokalmu, dan push pertama
akan ditolak (lihat "Saat push ditolak" di bawah).

Dengan `gh`, dari dalam repository lokal:

```bash
gh repo create snipbox --private --source=. --remote=origin --push
```

Perintah ini membuat repository di GitHub, menambahkannya sebagai remote
`origin`, dan mem-push branch saat ini, dalam satu langkah.

### Public atau private

- **Public**: siapa pun bisa membaca dan clone, dan bisa diindeks mesin
  pencari. Tambahkan license (Bab 31 membahas ini); tanpa license, orang lain
  boleh membaca kodenya tapi tidak punya izin memakainya ulang.
- **Private**: hanya kamu dan orang yang kamu undang. Kamu bisa menjadikannya
  public nanti. Menjadikannya public berarti **seluruh riwayat** jadi public,
  termasuk apa pun di commit lama.

Mulailah dengan private. Snipbox akan berisi eksperimen-eksperimenmu, dan di
Bagian 6 sebuah versi dengan masalah keamanan yang sengaja ditanam.

## Menghubungkan dan push

Kalau kamu membuat repository di website, tambahkan remote sendiri:

```bash
git remote add origin git@github.com:ana/snipbox.git
git remote -v
```

Dengan remote latihan, output-nya:

    origin	../remote.git (fetch)
    origin	../remote.git (push)

`-v` menampilkan alamat untuk fetch dan untuk push; biasanya keduanya sama.

Push `main` dan atur agar melacak `origin/main`:

```bash
git push -u origin main
```

    To ../remote.git
     * [new branch]      main -> main
    branch 'main' set up to track 'origin/main'.

`-u` (bentuk panjangnya `--set-upstream`) hanya perlu pertama kali untuk
setiap branch. Sesudahnya, `git push` dan `git pull` di `main` tahu ke mana
tujuannya, dan `git status` membandingkan branch-mu dengan `origin/main`.

Refresh halaman repository di GitHub: file, commit, dan pesan commit-nya
sudah ada di sana.

## Clone

`git clone` membuat salinan lokal baru dari remote repository, dengan remote
yang sudah diatur sebagai `origin`:

```bash
git clone git@github.com:ana/snipbox.git
```

Dengan remote latihan:

    Cloning into 'laptop2'...
    done.

Pakai clone untuk bekerja di komputer kedua, untuk mengambil project orang
lain, atau untuk memeriksa bahwa salinan baru repository-mu bisa di-build.
Yang terakhir itu ujian yang bagus untuk `.gitignore`-mu: clone baru hanya
berisi yang sudah di-commit, jadi file yang hilang akan muncul sebagai error
build.

## Fetch, pull, dan status

Saat commit datang ke GitHub dari tempat lain (komputermu yang lain, rekan
tim, pull request yang kamu merge di website, Claude di GitHub Actions),
repository lokalmu tidak tahu sampai ia bertanya.

Di setup latihan, clone kedua `laptop2` mem-push commit "Add readme". Di
salinan pertama, `git status` masih menulis "Your branch is up to date with
'origin/main'". Kalimat itu membandingkan dengan apa yang terakhir kali
*didengar* repository-mu dari `origin`, bukan dengan GitHub saat ini.

`git fetch` mengunduh commit baru dan memperbarui `origin/main`, tapi tidak
menyentuh branch-mu atau file-mu:

```bash
git fetch
```

    From ../remote
       65b9f62..f8d20c7  main       -> origin/main

```bash
git status
```

    On branch main
    Your branch is behind 'origin/main' by 1 commit, and can be fast-forwarded.
      (use "git pull" to update your local branch)

    nothing to commit, working tree clean

`git log --oneline main..origin/main` menampilkan commit yang belum kamu
punya; baca dulu sebelum kamu memasukkannya. Lalu:

```bash
git pull
```

    Updating 65b9f62..f8d20c7
    Fast-forward
     readme.md | 1 +
     1 file changed, 1 insertion(+)
     create mode 100644 readme.md

`git pull` adalah `git fetch` diikuti dengan menggabungkan `origin/main` ke
branch-mu. Kalau branch-mu tidak punya commit sendiri, itu adalah
fast-forward.

Biasakan pull sebelum memulai session dengan Claude, supaya Claude bekerja
dengan kode terbaru, bukan kode minggu lalu.

## Saat push ditolak

Kalau seseorang push ke `main` setelah pull terakhirmu, dan kamu juga membuat
commit, push-mu ditolak:

```bash
git push
```

    To ../remote.git
     ! [rejected]        main -> main (fetch first)
    error: failed to push some refs to '../remote.git'
    hint: Updates were rejected because the remote contains work that you do not
    hint: have locally. This is usually caused by another repository pushing to
    hint: the same ref. If you want to integrate the remote changes, use
    hint: 'git pull' before pushing again.
    hint: See the 'Note about fast-forwards' in 'git push --help' for details.

Git menolak menimpa commit di remote yang belum kamu lihat. Branch-mu dan
`origin/main` sudah **diverged**: masing-masing punya commit yang tidak
dimiliki yang lain. `git status` setelah fetch mengatakannya:

    On branch main
    Your branch and 'origin/main' have diverged,
    and have 2 and 1 different commits each, respectively.
      (use "git pull" if you want to integrate the remote branch with yours)

`git pull` biasa dalam keadaan ini berhenti dan memintamu memilih:

    hint: You have divergent branches and need to specify how to reconcile them.
    hint: You can do so by running one of the following commands sometime before
    hint: your next pull:
    hint:
    hint:   git config pull.rebase false  # merge
    hint:   git config pull.rebase true   # rebase
    hint:   git config pull.ff only       # fast-forward only
    ...
    fatal: Need to specify how to reconcile divergent branches.

Dua cara menggabungkannya:

- **Merge** (`git pull --no-rebase`): membuat merge commit, seperti di Bab 7.
- **Rebase** (`git pull --rebase`): menyisihkan commit-mu yang belum di-push,
  mengambil commit dari remote, lalu memutar ulang commit-mu di atasnya,
  sehingga riwayatnya tetap lurus.

```bash
git pull --rebase
git push
```

    From ../remote
       f8d20c7..8909f28  main       -> origin/main
    Successfully rebased and updated refs/heads/main.
    To ../remote.git
       8909f28..b759f07  main -> main

Rebase menulis ulang commit-mu yang *belum di-push* (hash-nya berubah), dan
itu tidak masalah karena tidak ada orang lain yang memilikinya. Conflict
diselesaikan seperti conflict merge, lalu `git rebase --continue`. Untuk
menjadikan salah satunya default, jalankan salah satu baris `git config` dari
petunjuk tadi.

::: warn
`git push --force` menimpa branch di remote dengan branch-mu dan menghapus
commit yang belum kamu lihat, untuk semua orang. Jangan pakai di `main`. Kalau
suatu saat kamu memerlukannya di branch-mu sendiri, lebih baik pakai
`git push --force-with-lease`, yang menolak kalau remote punya commit yang
belum kamu fetch.
:::

## Jangan pernah push rahasia

Bab 6 menyingkirkan `.env` dengan `.gitignore`. Itu melindungi dari
`git add .`; itu tidak melindungi dari key yang diketik ke file Go, fixture
test, file log yang disalin ke repository, atau prompt yang meminta Claude
"taruh saja token-nya di config untuk sementara".

Sebelum push, lihat apa yang akan kamu kirim:

```bash
git log --oneline origin/main..main   # the commits you will push
git diff origin/main..main            # every line in them
```

GitHub juga memindai push untuk format token yang dikenal dan bisa memblokir
push yang berisi token (fitur "push protection"-nya). Anggap itu jaring
terakhir, bukan pemeriksaan utamanya.

### Kalau kamu sudah push rahasia

Anggap rahasia itu sudah bocor. Siapa pun yang sudah clone atau fetch, setiap
fork, dan setiap layanan yang mencerminkan GitHub mungkin memilikinya, bahkan
kalau kamu menghapusnya semenit kemudian. Urutannya:

1. **Cabut atau ganti rahasianya** di tempat rahasia itu diterbitkan: buat API
   key baru, ganti password, cabut token-nya. Hanya langkah ini yang
   benar-benar melindungimu. Lakukan lebih dulu.
2. **Periksa apakah rahasia itu sudah dipakai**, di log layanan pemiliknya.
3. **Hapus dari kode** dan muat dari environment atau secrets manager
   sebagai gantinya. Commit dan push perubahan itu.
4. **Berhenti melacak file-nya** kalau seluruh file ikut di-commit:

   ```bash
   git rm --cached .env
   echo ".env" >> .gitignore
   git add .gitignore
   git commit -m "Stop tracking .env"
   ```

   `git rm --cached` menghapus file dari repository dan menyimpannya di disk.
5. **Kalau mau, tulis ulang riwayatnya** untuk menghapusnya dari commit lama,
   dengan alat seperti `git filter-repo`, lalu force-push. Ini mengubah setiap
   hash commit sesudahnya, dan setiap clone harus diganti. Ini tidak
   membatalkan kebocoran yang ditangani langkah 1, itulah sebabnya langkah 1
   didahulukan.

Langkah 4 saja tidak cukup. Commit lama masih berisi file-nya:

```bash
git log --oneline --all -- .env
git show HEAD~1:.env
```

    81e310e Stop tracking .env
    8bb5dff Add config
    TOKEN=sk-fake-abc

Bab 27 kembali membahas rahasia: bagaimana Snipbox membacanya, dan cara
memindai riwayat repository untuk mencarinya.

## Meminta Claude melakukannya

Dengan `gh` ter-install dan sudah login, Claude bisa menjalankan semua ini:

```text
Create a private GitHub repository called snipbox with gh, set it as
origin, and push main. Show me each command before you run it.
```

```text
Fetch from origin and tell me what commits are on origin/main that I do
not have. Do not pull yet.
```

Perintah yang mengakses jaringan, seperti `git push` dan `gh`, meminta
permission di mode default. Push adalah langkah ketika kodemu meninggalkan
komputermu, jadi itu langkah yang baik untuk tetap dikonfirmasi secara
manual. Bab 14 menunjukkan cara mengizinkan `git status` dan `git diff` tanpa
bertanya, sambil tetap menahan `git push` di balik prompt persetujuan.

Remote juga membuka fitur Claude Code yang membandingkan dengannya. Perintah
`/security-review` di Bab 26, misalnya, me-review branch-mu terhadap default
branch di `origin`.

::: try-this
Push repository latihanmu ke repository private baru di GitHub. Lalu clone ke
folder kedua, commit sebuah perubahan di sana, push, dan bawa ke folder
pertama dengan `git fetch`, `git log main..origin/main`, dan `git pull`.
:::

## Lebih lanjut tentang bab ini

Satu halaman membahasnya lebih dalam, dengan contoh dan PR tambahan:

- [08a Bekerja dengan remote](08a-working-with-remotes.html)

## PR (pekerjaan rumah)

Prompt untuk bab ini ada di `exercises/08/prompts.txt`.

::: homework
### Soal 1 — Hubungkan

Siapkan satu cara autentikasi (`gh auth login` atau SSH key), buat repository
private di GitHub, dan push repository Snipbox dari Bab 6 ke sana. Catat
alamat remote-nya dan perintah yang membuktikan login-mu berhasil.

### Soal 2 — Baca status-nya

Jelaskan setiap pesan dan sebutkan perintah yang akan kamu jalankan
berikutnya:

1. `Your branch is ahead of 'origin/main' by 2 commits.`
2. `Your branch is behind 'origin/main' by 1 commit, and can be fast-forwarded.`
3. `Your branch and 'origin/main' have diverged, and have 2 and 1
   different commits each, respectively.`
4. `Your branch is up to date with 'origin/main'.`, padahal kamu tahu seorang
   rekan tim push sepuluh menit yang lalu.

### Soal 3 — Key yang sudah di-push

Kemarin sebuah commit dengan baris `PAYMENT_KEY=sk-fake-live-0042` di
`config.go` di-push ke repository public. Urutkan langkah-langkah ini, dan
coret yang tidak boleh dilakukan: tulis ulang riwayat dengan
`git filter-repo`; cabut key di penyedia pembayaran; hapus repository lalu
buat lagi; pindahkan key ke environment variable; periksa log penyedia untuk
pemakaian key itu; tambahkan `config.go` ke `.gitignore`.

### Soal 4 — Ditolak

`git push`-mu ditolak dengan `(fetch first)`. Tulis perintah untuk melihat apa
yang ada di remote, menggabungkannya dengan commit-mu sehingga riwayatnya
tetap lurus, lalu push.

### Tantangan — Ganti protokol

Remote-mu adalah `https://github.com/ana/snipbox.git` dan kamu baru saja
menyiapkan SSH key. Ubah remote agar memakai SSH tanpa clone ulang, dan
periksa hasilnya.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](08-github-solutions.html).
