# Mini-proyek Bagian 6: Audit Snipbox

Bab 25 sampai 29 mengerjakan versi akhir pekan Snipbox satu topik demi
satu topik. Proyek ini adalah audit yang sama dari awal sampai akhir,
sebagai satu pekerjaan utuh, dengan hasil tertulis yang bisa diperiksa
orang lain.

## Yang dikerjakan

1. **Siapkan** repository audit dengan
   `exercises/25/setup-audit-repo.sh`: v2 di `main`, di-push ke `origin`
   lokal; versi akhir pekan di branch `weekend`.
2. **Scan** dengan tool (`go vet`, `staticcheck`, `govulncheck`,
   `go test -race`), lalu dengan Claude: scan stabilitas dan security
   review, di plan mode.
3. **Tulis `findings.md`** di repository: satu tabel, setiap temuan
   dengan status. Verifikasi masing-masing dengan request, test, atau
   perintah, lalu tandai `confirmed` atau `rejected` beserta alasannya.
4. **Tangani rahasianya**: berhenti melacak `.env`, tambahkan ke
   `.gitignore`, catat apa saja yang harus di-rotate. Tulis ulang
   history di sebuah mirror clone, dan periksa dengan `git log --all -S`
   bahwa tidak ada yang tersisa.
5. **Update toolchain** sampai `govulncheck ./...` tidak melaporkan
   kerentanan.
6. **Perbaiki** setiap temuan yang confirmed: regression test dulu, satu
   prompt dan satu commit per temuan. Untuk setiap temuan, catat apakah
   kamu memperbaikinya, menghapus fiturnya, atau menerimanya, dan kenapa.
7. **Tambahkan logging keamanan** dengan `log/slog` dan event-event dari
   Bab 29, serta test bahwa tidak ada password atau cookie yang sampai ke
   log.
8. **Scan lagi**, dan jalankan `exercises/26/requests.sh` terhadap
   hasilnya.

## File

Di `projects/05-snipbox-audit/`:

- `starter/`: versi akhir pekan. `dot-env` adalah file `.env` yang ikut
  di-commit olehnya.
- `prompts.txt`: prompt-prompt audit, berurutan.
- `findings.md`: kunci jawaban, dengan sepuluh temuan, reproduksi, dan
  perbaikannya. Jangan buka sampai `findings.md` milikmu sendiri selesai
  ditulis.
- `finished/`: v3, salah satu hasil yang mungkin, dengan `CLAUDE.md` dan
  `readme.md`-nya.

Dari bab-bab sebelumnya: `exercises/25/` (script untuk kebocoran dan
client lambat), `exercises/26/requests.sh`,
`exercises/28/regression_test.go` dan `exercises/28/fixes.patch.txt`,
`exercises/29/security_log_test.go`.

## Bandingkan dengan kunci jawaban

Saat daftarmu selesai, bandingkan dengan `findings.md`:

- **Temuan yang terlewat.** Untuk masing-masing, cari tahu kenapa:
  kategori yang tidak disebut di prompt-mu, tool yang tidak kamu
  jalankan, klaim yang terlalu cepat kamu tolak. Ubah prompt-mu untuk
  lain kali.
- **Temuan yang tidak ada di kunci jawaban.** Periksa lagi. Kalau tetap
  berlaku, itu adalah temuan; kunci jawabannya juga tidak lengkap.
  Masalah-masalah v2 yang ditemukan di Bab 26 (tidak ada rate limit,
  login gagal yang mengungkap nama, tidak ada security header, tidak ada
  timeout server) tidak ada di tabel kunci jawaban, karena bukan
  perubahan akhir pekan; v3 tetap memperbaikinya.
- **Severity yang berbeda.** Catat alasanmu. Severity adalah penilaian;
  penilaian tanpa penjelasan bukan.

## Petunjuk

- Minta temuan dalam format tetap sejak awal. Menggabungkan tiga balasan
  berformat bebas lebih mahal daripada scan-nya.
- Simpan `findings.md` di repository dan update kolom status di setiap
  commit. Di akhir, `git log` dan `findings.md` menceritakan hal yang
  sama.
- Saat sebuah perbaikan membuat test lolos, periksa juga fiturnya secara
  manual.
- Jangan biarkan Claude menulis ulang history atau push. Jalankan
  `git filter-repo` dan `git push --force` apa pun sendiri.

## Yang belum boleh dipakai

Deployment (Bab 30) dan CI (Bab 32) tidak dibutuhkan. Jalankan semuanya
di mesinmu sendiri, terhadap `localhost`.
