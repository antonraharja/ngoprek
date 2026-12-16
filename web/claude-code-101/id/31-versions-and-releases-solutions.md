# 31. Versi dan release — Solusi PR

File solusinya ada di `exercises/31/homework/solutions/`.

## Soal 1 — Entri 1.1.0

**Soal.** Pilih versi setelah 1.0.0 dan tulis entri changelog-nya dari
lima commit.

**Cara berpikirnya.** Telusuri commit satu per satu dan ajukan dua
pertanyaan: apakah orang yang menjalankan Snipbox menyadarinya, dan
apakah perubahan itu merusak sesuatu bagi mereka?

| Commit | Terlihat? | Merusak sesuatu? | Bagian |
|---|---|---|---|
| `d7dccd4` Add -trusted-proxy flag | Ya, flag baru | Tidak: tanpa flag tidak ada yang berubah | Added, dan Fixed untuk known issue |
| `29cde75` Fix footer overlapping the pager | Ya | Tidak | Fixed |
| `48062ab` Fix typo in a comment | Tidak | Tidak | Dilewatkan |
| `369d709` Show the number of search results | Ya | Tidak | Added |
| `bdab3d2` Update modernc.org/sqlite | Mungkin | Seharusnya tidak | Changed, kecuali alasannya adalah kerentanan |

Perubahan tertinggi adalah fitur baru yang tidak merusak apa pun:
**1.1.0**.

**Contoh solusi.** `exercises/31/homework/solutions/changelog-1.1.0.md`:

```text
## [1.1.0] - 2026-12-19

### Added

- `-trusted-proxy`: a comma-separated list of networks whose
  `X-Forwarded-For` header is used for the client address. Empty by
  default: no proxy is trusted.
- The number of search results is shown above the list.

### Fixed

- Behind a reverse proxy, the login limit and the security logs now use
  the client's address instead of the proxy's, when `-trusted-proxy` is
  set. This was a known issue in 1.0.0.
- The footer no longer overlaps the page links on small screens.

### Changed

- Updated `modernc.org/sqlite` to v1.64.1.
```

Commit trusted-proxy muncul dua kali, dengan sengaja: flag-nya baru
(Added), dan ia menutup known issue di 1.0.0 (Fixed). Orang yang membaca
"Known issues" di 1.0.0 akan mencarinya di bawah Fixed.

Pembaruan dependency ada di bawah Changed karena commit-nya tidak
menyebutkan alasannya. Kalau pembaruan itu memperbaiki kerentanan di kode
yang dipakai Snipbox, tempatnya di bawah Security, dan itu alasan untuk
segera me-release. Cari tahu sebelum menulis barisnya: tanya orang yang
membuat commit-nya, atau baca release notes dependency itu. Jangan biarkan
Claude menebak alasannya.

**Kesalahan umum.**

- Memilih 2.0.0 karena alamat client "berubah". Alamat itu hanya berubah
  bagi yang mengisi flag baru.
- Mencantumkan perbaikan typo. Itu pekerjaan nyata, tetapi bukan untuk
  pembaca ini.
- Menerima entri dari Claude tanpa memeriksa setiap barisnya terhadap
  sebuah commit.

## Soal 2 — Versi yang mana

Jawabannya ada di `exercises/31/homework/solutions/02-which-version.txt`.
Dua yang perlu dipikirkan:

- **c) Mengganti nama `-db`** adalah 2.0.0. Perubahan kodenya kecil
  sekali, tetapi setiap deployment yang ada gagal pada restart berikutnya.
  Flag adalah bagian dari interface sebuah app.
- **e) Perubahan database satu arah.** Memperbarui bisa, tetapi kembali ke
  versi lama tidak bisa: binary lama tidak bisa membuka database baru.
  Banyak proyek menyebut itu major release. Angka apa pun yang kamu pilih,
  changelog harus menyebutkannya, dan meminta orang membuat backup
  sebelum memperbarui.

Release g) bersama-sama sebagai 1.5.0: jenis perubahan tertinggi yang
menentukan.

## Soal 3 — Tag dan describe

Setelah commit release dan `git tag -a v1.1.0 -m "Snipbox 1.1.0"`:

```bash
git describe --tags
```

Output:

    v1.1.0

Tidak ada bagian `-N-g...` karena `HEAD` *adalah* commit yang diberi tag:
nol commit sejak tag. Setelah satu commit lagi:

    v1.1.0-1-g8e048bb

Satu commit setelah `v1.1.0`, di commit yang hash-nya diawali `8e048bb`.
Hash-mu berbeda, karena teks changelog-mu berbeda dari yang ini, dan hash
mencakup isinya.

## Tantangan — Memeriksa release dari luar

**Contoh solusi.** Clone repository-nya ke folder baru, checkout tag-nya,
lalu build ke folder di luar clone itu:

```bash
git clone <your repository> check && cd check
git checkout v1.0.0
<path to>/build-release.sh ../check-out
diff ../check-out/SHA256SUMS <your release folder>/SHA256SUMS
```

`diff` tidak mencetak apa pun: release-nya reproducible dari tag-nya.

**Apa yang salah pada percobaan pertama.** Versi pertama
`build-release.sh` belum punya pemeriksaan `.gitignore`. Dijalankan dengan
`dist-check` sebagai folder output di dalam clone, `diff` mencetak:

    1c1
    < 516a81b92a9b6c7310721c50c39f016072b92b40359dd9a99fa04d76ab00984b  snipbox-1.0.0-darwin-arm64
    ---
    > 652d428a4d881fc6a2e9bb09458abaf8134b90e72152b0e792d755ee12d65b8e  snipbox-1.0.0-darwin-arm64
    3,4c3,4
    < d046a7268d558b455cb11a8b4b083d28f828667439548a763e15c87f16226c46  snipbox-1.0.0-linux-arm64
    < 4c9997596a18428f83e6eb420e7f0f4197f25ea6f113131c7c77b4a684e42ee0  snipbox-1.0.0-windows-amd64.exe
    ---
    > 03ea9838e66b4dd1d5efe219008f26b264d20dd0c088ec2666b4e79e2683eb99  snipbox-1.0.0-linux-arm64
    > 5b3d3a9e38ed793cf0fa16082949196e190df345e3d7034d6ce4e1a750285f2f  snipbox-1.0.0-windows-amd64.exe

Tiga dari empat berbeda; `linux-amd64`, yang pertama di-build, cocok.
`go version -m` pada kedua binary `linux-arm64` menunjukkan perbedaannya:

    < 	mod	example.com/snipbox	v1.0.0+dirty
    ---
    > 	mod	example.com/snipbox	v1.0.0
    ...
    < 	build	vcs.modified=true
    ---
    > 	build	vcs.modified=false

`dist-check/` tidak ada di `.gitignore`. Setelah binary pertama ditulis ke
sana, Git melihat sebuah file untracked, jadi Go menandai setiap binary
berikutnya sebagai hasil build dari tree yang dimodifikasi. Folder release
`dist/` diabaikan, jadi release aslinya bersih. Sekarang script berhenti
kalau folder output ada di dalam repository dan tidak diabaikan:

    build-release.sh: dist-check is inside the repository and not ignored; add it to .gitignore

Masalah seperti inilah yang menjadi alasan adanya pemeriksaan
reproducibility: binary-nya berjalan dan mencetak versi yang benar, dan
hanya byte-nya yang menunjukkan bahwa binary itu tidak sesuai dengan yang
dinyatakan tag-nya.

**Penyebab lain checksum berbeda.** Bandingkan `go version -m` dari kedua
binary. Versi patch Go yang berbeda (misalnya `go1.26.8` dibanding
`go1.26.12`) menghasilkan byte yang berbeda; tulis versi Go di release
notes, supaya pemeriksaan seperti ini bisa memakai versi yang sama. Build
tanpa `-trimpath` menanamkan path folder tempat ia di-build.
