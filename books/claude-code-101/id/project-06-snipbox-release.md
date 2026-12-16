# Proyek akhir: Release Snipbox 1.0.0

Bagian 6 berakhir dengan Snipbox v3: sudah di-test, di-review, temuan
keamanannya sudah diperbaiki. App itu belum pernah keluar dari komputermu.
Proyek ini me-release-nya: nomor versi, file deploy, CI, ekstensi Claude
Code milik proyek sendiri, changelog, tag, binary yang reproducible, dan
server yang berjalan.

Semua di proyek ini sudah dibahas di Bagian 7. Pekerjaannya sebagian besar
dikerjakan Claude; keputusan dan pemeriksaannya milikmu.

Hasil acuannya ada di `projects/06-snipbox-release/finished/`, dan
dipublikasikan di <https://github.com/antonraharja/snipbox>. Bandingkan
setelah kamu selesai, bukan sebelumnya.

## Yang dibangun

Mulai dari repository Snipbox-mu di v3 (atau salinan
`projects/05-snipbox-audit/finished/` yang di-commit ke repository baru):

1. **Versi.** Flag `-version`, variabel `version` yang di-set dengan
   `-ldflags`, `VERSION` berisi `1.0.0`, dan versi di baris log saat start
   ([Bab 30](30-building-and-deploying.html)).
2. **File deploy** di `deploy/`: unit systemd, Caddyfile, dan script
   backup, di-review baris demi baris, ditambah test restore yang
   benar-benar kamu jalankan ([Bab 30](30-building-and-deploying.html)).
3. **CI**: `.github/workflows/ci.yml` dengan format, vet, test dengan race
   detector, dan `govulncheck` ([Bab 32](32-claude-on-github.html)).
4. **Ekstensi**: hook `gofmt` dan `.env`, diuji dengan contoh JSON; skill
   `/release-check`; subagent `security-reviewer` yang read-only
   ([Bab 33](33-extending-claude-code.html)).
5. **Changelog**, dengan bagian "Known issues"
   ([Bab 31](31-versions-and-releases.html)).
6. **Release-nya**: commit release, annotated tag, binary untuk empat
   sistem dengan `SHA256SUMS`, diperiksa dengan build kedua dari clone
   baru ([Bab 31](31-versions-and-releases.html)).
7. **Opsional, kalau kamu punya server dan domain**: GitHub release dan
   deploy-nya.

Kerjakan setiap langkah di branch tersendiri dan merge masing-masing lewat
pull request, supaya CI memeriksa setiap langkah setelah langkah 3.

## File

Di `projects/06-snipbox-release/`:

- `projects/06-snipbox-release/prompts.txt`: satu prompt per langkah.
  Langkah 2 sampai 4 merujuk ke prompt di Bab 30, 32, dan 33.
- `projects/06-snipbox-release/checklist.md`: checklist release. Centang
  setiap baris sendiri.
- `projects/06-snipbox-release/finished/`: Snipbox 1.0.0 seperti yang
  di-release buku ini. `dot-claude/`, `dot-github/`, dan `dot-gitignore`
  adalah `.claude/`, `.github/`, dan `.gitignore`; ganti namanya ketika
  kamu menyalin.

Bandingkan dengan `finished/` setelah kamu menyelesaikan setiap langkah,
bukan sebelumnya. File-mu akan berbeda di detail; checklist-lah yang
menentukan apakah hasilnya benar, bukan diff-nya.

## Petunjuk

- Batasi setiap prompt ke satu langkah. Session yang menulis file deploy,
  workflow CI, dan changelog sekaligus menghasilkan satu diff besar yang
  tidak akan kamu baca dengan teliti.
- Minta Claude mendaftar nilai yang ia pilih tetapi tidak kamu berikan. Di
  file deploy, setiap nilai seperti itu adalah keputusan tentang
  server-mu.
- Test hook sebelum mengaktifkannya. Hook yang gagal diam-diam terlihat
  persis seperti hook yang lolos.
- Jalankan `/release-check 1.0.0` sebelum membuat tag, dan baca bukti-buktinya,
  bukan hanya baris terakhirnya.
- Kalau pemeriksaan reproducibility gagal, jangan publikasikan. Cari tahu
  dulu penyebabnya: [solusi Bab 31](31-versions-and-releases-solutions.html)
  menunjukkan satu penyebab nyata.
- Changelog mencantumkan alamat client di belakang proxy sebagai known
  issue. Kalau kamu mengerjakan Tantangan Bab 30, kamu bisa memperbaikinya,
  lalu me-release-nya sebagai bagian dari 1.0.0, atau nanti sebagai 1.1.0.
  Keduanya boleh; masalah yang tidak diperbaiki dan tidak ditulis, itu
  yang tidak boleh.

## Yang belum bisa kamu pakai

Tidak ada yang kurang. Ini akhir buku.

## Selesai?

Telusuri `checklist.md` baris demi baris. Lalu minta orang lain melakukan
dua hal hanya dengan repository-mu dan `readme.md`-nya: mem-build binary
release dan memeriksa checksum-nya terhadap `SHA256SUMS` milikmu, dan
menjelaskan dari changelog apa yang dilakukan 1.0.0 dan apa yang belum.
Kalau mereka berhasil melakukan keduanya tanpa bertanya padamu, Snipbox
1.0.0 sudah di-release.

Mulai dari sini, setiap perubahan pada Snipbox mengikuti loop yang sama
yang dibangun buku ini: prompt dengan tujuan yang jelas, rencana, diff
yang kamu baca, test, commit, pull request yang diperiksa CI, satu baris
changelog, dan sebuah release.
