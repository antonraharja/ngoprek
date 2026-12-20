# 31. Versi dan release

Release adalah versi app yang kamu beri nama, kamu jelaskan, dan kamu
janjikan bisa di-build ulang. Sampai sekarang Snipbox punya commit;
setelah bab ini ia punya `1.0.0`: sebuah angka di file, satu entri di
changelog, sebuah tag di Git, dan sekumpulan binary dengan checksum.
Keempatnya harus cocok.

Claude berguna untuk bagian release yang membosankan: membaca setiap
commit sejak release terakhir dan mengubahnya menjadi changelog yang bisa
dibaca user. Keputusannya tetap di tanganmu: angka yang mana, apa yang
dihitung sebagai breaking change, dan kapan mempublikasikannya.

## Semantic Versioning untuk app

[Semantic Versioning](https://semver.org) memakai tiga angka,
`MAJOR.MINOR.PATCH`:

- **PATCH** (`1.0.0` ke `1.0.1`): hanya perbaikan bug. Siapa pun bisa
  memperbarui tanpa mengubah apa pun.
- **MINOR** (`1.0.1` ke `1.1.0`): fitur baru yang tidak merusak apa pun
  yang sebelumnya berjalan.
- **MAJOR** (`1.1.0` ke `2.0.0`): perubahan yang bisa merusak sesuatu bagi
  orang yang memperbarui.

Semver ditulis untuk library, di mana "merusak" berarti "kodemu tidak lagi
bisa di-compile atau berperilaku berbeda". App seperti Snipbox tidak punya
pemanggil Go. Interface-nya adalah semua hal yang diandalkan orang yang
menjalankannya:

- flag command-line (`-addr`, `-db`, `-secure-cookies`),
- URL yang ditautkan orang (`/snippets/42`, `/snippets/42/raw`),
- file database: bisakah versi baru membuka file lama, dan bisakah versi
  lama tetap membukanya setelah versi baru berjalan?
- format log, kalau ada yang memasukkan log ke sistem monitoring.

Mengganti nama `-db` menjadi `-database` adalah perubahan major, walaupun
hanya satu baris kode: setiap unit systemd yang menjalankan Snipbox
berhenti bekerja.

`1.0.0` adalah sebuah pernyataan: mulai dari sini, angkanya punya arti.
Sebelum `1.0.0`, versi seperti `0.3.0` berarti "apa pun bisa berubah".
Snipbox belum pernah di-release sebelum bab ini, jadi ia mulai di `1.0.0`.

## Tempat versi disimpan

Snipbox menyimpan versi di tiga tempat, dan proses release menjaga
ketiganya tetap sama:

| Tempat | Contoh | Dipakai oleh |
|---|---|---|
| `VERSION` | `1.0.0` | Build: `-ldflags "-X main.version=$(cat VERSION)"` |
| `changelog.md` | `## [1.0.0] - 2026-12-16` | Orang yang memutuskan apakah akan memperbarui |
| Tag Git | `v1.0.0` | Git, Go, GitHub, dan siapa pun yang butuh source sebuah release |

`CLAUDE.md` proyek ini menuliskannya di bagian "Releases", jadi Claude
menjaga ketiganya selaras ketika menyiapkan release:

```text
- `VERSION`, the top `changelog.md` entry and the tag `vX.Y.Z` always match.
- Do not tag, push or create a GitHub release unless asked.
```

## Changelog

`projects/06-snipbox-release/finished/changelog.md` mengikuti
[Keep a Changelog](https://keepachangelog.com/en/1.1.0/). Setiap release
punya heading berisi versi dan tanggal, dan perubahannya dikelompokkan di
bawah nama bagian yang tetap:

- **Added** untuk fitur baru.
- **Changed** untuk perubahan perilaku yang sudah ada.
- **Deprecated** untuk fitur yang akan dihapus.
- **Removed** untuk fitur yang sudah dihapus.
- **Fixed** untuk perbaikan bug.
- **Security** untuk kerentanan.

Di paling atas ada `## [Unreleased]`. Perubahan masuk ke sana selama kamu
bekerja, lalu dipindah ke bawah heading versi saat release.

Changelog bukan `git log`. `git log` ditulis untuk developer, satu baris
per commit, termasuk "Fix typo in a comment" dan "Address review
comments". Changelog ditulis untuk orang yang menjalankan app: apa yang
berubah bagi mereka, dan apa yang harus mereka lakukan. Entri 1.0.0
Snipbox juga punya bagian yang tidak didefinisikan Keep a Changelog,
"Known issues", untuk alamat client di belakang proxy dari
[Bab 30](30-building-and-deploying.html). Siapa pun yang men-deploy 1.0.0
sebaiknya tahu soal itu sebelumnya, bukan sesudahnya.

## Menyusun draf entri dengan Claude

Untuk release pertama, hanya ada sedikit riwayat yang perlu diringkas.
Untuk setiap release sesudahnya, Claude membaca commit-nya lalu menyusun
draf. Repository latihan di bab ini berisi riwayat release kedua. Buat
dengan script dari `exercises/31/`, di folder yang kamu tentukan:

```bash
exercises/31/make-practice-repo.sh ~/practice-release
cd ~/practice-release
git log --oneline --decorate
```

Output:

    bdab3d2 (HEAD -> main) Update modernc.org/sqlite to v1.64.1
    369d709 Show the number of search results above the list
    48062ab Fix typo in a comment
    29cde75 Fix footer overlapping the pager on small screens
    d7dccd4 Add -trusted-proxy flag; use X-Forwarded-For only from trusted proxies
    0af8224 (tag: v1.0.0) Release 1.0.0

Script itu memakai tanggal tetap dan author `Ana`, jadi hash commit di
mesinmu sama dengan yang di sini.

Commit sejak release terakhir:

```bash
git describe --tags --abbrev=0
git log v1.0.0..HEAD --oneline
```

Output:

    v1.0.0
    bdab3d2 Update modernc.org/sqlite to v1.64.1
    369d709 Show the number of search results above the list
    48062ab Fix typo in a comment
    29cde75 Fix footer overlapping the pager on small screens
    d7dccd4 Add -trusted-proxy flag; use X-Forwarded-For only from trusted proxies

`v1.0.0..HEAD` berarti "commit yang bisa dicapai dari `HEAD` tetapi tidak
dari `v1.0.0`": semua yang terjadi sejak release.

Prompt 1 di `exercises/31/prompts.txt` meminta Claude membaca commit-commit
ini, mengusulkan nomor versi beserta alasannya, dan menyusun draf entri,
tanpa mengedit file apa pun:

```text
We are preparing release X.Y.Z of Snipbox (I will give the number after
you propose one). Run git log --oneline vA.B.C..HEAD, where vA.B.C is the
latest tag, and read each commit's diff with git show --stat and, where
the subject is unclear, the full diff.

Then:
1. Propose the next version number under Semantic Versioning and say
   which commit decides it.
2. Draft the entry for changelog.md in Keep a Changelog format (Added,
   Changed, Deprecated, Removed, Fixed, Security; leave out empty
   sections). Write for someone who runs Snipbox, not for its developers:
   leave out commits that change nothing they can see, and say which ones
   you left out and why.

Do not edit any file yet.
```

Tiga bagian prompt ini yang bekerja:

- **Baca diff-nya, bukan hanya subject-nya.** Baris subject bisa salah atau
  samar. "Update modernc.org/sqlite" tidak mengatakan apa pun soal
  alasannya.
- **Usulkan, lalu tunggu.** Nomor versi adalah keputusanmu. Alasan Claude
  ("`d7dccd4` menambahkan flag, jadi ini minor release") membuatnya mudah
  diperiksa.
- **Sebutkan apa yang dilewatkan.** Kalau tidak, kamu tidak bisa
  membedakan yang terlupa dari yang sengaja diputuskan.

Periksa draf itu terhadap commit-nya. Masalah yang umum: commit yang
digambarkan sebagai fitur padahal perbaikan, refactor internal yang
dicantumkan sebagai perubahan, baris samar seperti "Various
improvements", dan perbaikan keamanan yang disembunyikan di bawah
"Changed". Baris yang tidak bisa kamu jelaskan dari sebuah commit
sebaiknya tidak ada.

Prompt 2 menerapkan entri dan versinya lalu menampilkan `git diff`.
Prompt 3 membuat commit dan tag. Keduanya sengaja dipisah: kamu membaca
diff di antaranya.

::: try-this
Jalankan prompt 1 di repository latihan. Sebelum membaca jawaban Claude,
tulis dulu nomor versimu sendiri dan commit mana yang akan kamu lewatkan.
Lalu bandingkan.
:::

## Tag

Tag adalah nama untuk sebuah commit. Git punya dua jenis:

- **Lightweight**: hanya nama. `git tag v1.0.0`.
- **Annotated**: objek Git dengan tagger, tanggal, dan pesan.
  `git tag -a v1.0.0 -m "Snipbox 1.0.0"`.

Pakai annotated tag untuk release. `git describe` secara default hanya
memakai annotated tag, dan banyak alat melakukan hal yang sama. Di
repository latihan:

```bash
git show v1.0.0 --no-patch
```

Output:

    tag v1.0.0
    Tagger: Ana <ana@example.com>
    Date:   Wed Dec 16 09:00:00 2026 +0000

    Snipbox 1.0.0

    commit 0af82243dd8bd4fcb723771ec5570fd7afa27039
    Author: Ana <ana@example.com>
    Date:   Wed Dec 16 09:00:00 2026 +0000

        Release 1.0.0

Dan `git describe --tags` menggambarkan `HEAD` relatif terhadap tag
terakhir:

    v1.0.0-5-gbdab3d2

Lima commit setelah `v1.0.0`, di commit `bdab3d2`. String itu berguna
sebagai versi untuk build development.

Go juga membaca tag. Binary yang di-build dari commit yang diberi tag dan
bersih menampilkan tag itu sebagai versi module di `go version -m`,
seperti yang terlihat di [Bab 30](30-building-and-deploying.html):

    	mod	example.com/snipbox	v1.0.0

Tag tidak ikut di-push dengan `git push`. Push secara eksplisit ketika
release-nya siap:

```bash
git push origin v1.0.0
```

Jangan memindah atau menghapus tag yang sudah kamu push. Mungkin sudah ada
orang yang mem-build dari situ. Kalau sebuah release salah, release versi
berikutnya.

## Build binary release

`exercises/31/build-release.sh` mem-build Snipbox untuk empat sistem dan
menulis file checksum. Script ini menolak berjalan kalau working tree
punya perubahan yang belum di-commit, kalau tag di `HEAD` tidak cocok
dengan `VERSION`, atau kalau folder output ada di dalam repository dan
tidak diabaikan `.gitignore` (solusi Tantangan bab ini menunjukkan
alasannya). Salin ke repository Snipbox dan jalankan di commit yang
sudah diberi tag:

```bash
./build-release.sh dist
```

Output:

    built dist/snipbox-1.0.0-linux-amd64
    built dist/snipbox-1.0.0-linux-arm64
    built dist/snipbox-1.0.0-darwin-arm64
    built dist/snipbox-1.0.0-windows-amd64.exe
    wrote dist/SHA256SUMS

Dua pemeriksaan di script itu, dengan file yang diubah dan tanpa tag:

    build-release.sh: the working tree has changes; commit or stash them
    build-release.sh: HEAD is tagged '', VERSION says 1.0.0

Siapa pun yang mengunduh binary memeriksanya terhadap `SHA256SUMS`:

```bash
cd dist && sha256sum -c SHA256SUMS
```

Output:

    snipbox-1.0.0-darwin-arm64: OK
    snipbox-1.0.0-linux-amd64: OK
    snipbox-1.0.0-linux-arm64: OK
    snipbox-1.0.0-windows-amd64.exe: OK

### Build yang reproducible

Sebuah build disebut reproducible kalau source yang sama menghasilkan byte
yang sama. Dengan begitu siapa pun bisa mem-build ulang sebuah release dan
memastikan binary yang dipublikasikan berasal dari source yang diberi
tag. Go secara default sudah mendekati ini. Dua hal di script membuatnya
berhasil:

- `-trimpath` menghapus path dari mesinmu (`/home/ana/...`) dari binary.
- Build hanya mencatat commit, waktunya, dan flag `modified`, dan semuanya
  sama untuk commit bersih yang sama.

Build dua kali ke dua folder menghasilkan checksum yang sama:

    652d428a4d881fc6a2e9bb09458abaf8134b90e72152b0e792d755ee12d65b8e  snipbox-1.0.0-darwin-arm64
    0e950262410f4afe3e685cfe0e969d8ae5f184ecd3dfa6679170e5a18f4b271e  snipbox-1.0.0-linux-amd64
    03ea9838e66b4dd1d5efe219008f26b264d20dd0c088ec2666b4e79e2683eb99  snipbox-1.0.0-linux-arm64
    5b3d3a9e38ed793cf0fa16082949196e190df345e3d7034d6ce4e1a750285f2f  snipbox-1.0.0-windows-amd64.exe

`diff` pada kedua file `SHA256SUMS` tidak mencetak apa pun. Versi Go yang
berbeda menghasilkan byte yang berbeda, jadi catat versi Go di release
notes.

## Mempublikasikan di GitHub

GitHub release adalah halaman yang terikat pada sebuah tag, berisi catatan
dan file. Dengan GitHub CLI:

```bash
gh release create v1.0.0 dist/* --title "Snipbox 1.0.0" --notes-file notes.md
```

`notes.md` adalah entri changelog untuk versi ini. `gh` meng-upload
binary dan `SHA256SUMS` lalu membuat halaman release-nya. Tag harus
di-push lebih dulu, kalau tidak `gh` membuatnya di default branch remote,
yang mungkin bukan commit yang kamu build.

::: note
`gh release create` tidak dijalankan untuk buku ini. Periksa
`gh release create --help` untuk opsi di versimu.
:::

Jadi urutan sebuah release:

1. Semua perubahan sudah di-merge ke `main`; CI lolos ([Bab 32](32-claude-on-github.html)).
2. Entri changelog dan `VERSION` diperbarui dalam satu commit.
3. Annotated tag pada commit itu.
4. Binary di-build dari tag, checksum ditulis.
5. Tag di-push, GitHub release dibuat.
6. Server yang sudah di-deploy diperbarui ([Bab 30](30-building-and-deploying.html)).

Claude bisa mengerjakan langkah 2 sampai 4 dalam satu session. Langkah 5
dan 6 mempublikasikan sesuatu; kerjakan sendiri, atau minta Claude
mengerjakannya secara eksplisit, satu per satu.
[Bab 33](33-extending-claude-code.html) mengubah pemeriksaan sebelum
langkah 3 menjadi sebuah skill, `/release-check`.

## PR (pekerjaan rumah)

File PR ada di `exercises/31/homework/`.

::: homework
### Soal 1 — Entri 1.1.0

Buat repository latihan dengan `exercises/31/make-practice-repo.sh`.
Tanpa Claude, tentukan nomor versi berikutnya dan tulis entri
changelog-nya. Lalu pakai prompt 1 dan 2 dari `exercises/31/prompts.txt`
dan bandingkan.

### Soal 2 — Versi yang mana

`exercises/31/homework/02-which-version.txt` mendaftar tujuh perubahan
pada Snipbox 1.4.2. Berikan versi berikutnya untuk masing-masing, beserta
alasannya.

### Soal 3 — Tag dan describe

Di repository latihan, setelah Soal 1: commit `VERSION` dan
`changelog.md`, buat annotated tag untuk versi baru, lalu jalankan
`git describe --tags`. Apa yang dicetaknya, dan kenapa tidak ada bagian
`-N-g...`? Lalu buat satu commit lagi dan jalankan sekali lagi.

### Tantangan — Memeriksa release dari luar

Clone repository Snipbox-mu ke folder baru, checkout tag-nya, jalankan
`build-release.sh`, lalu bandingkan `SHA256SUMS`-nya dengan yang dari
build release-mu sendiri. Kalau berbeda, cari tahu kenapa. (Petunjuk:
`go version`.)
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](31-versions-and-releases-solutions.html).
