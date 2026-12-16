# Mini-proyek Bagian 5: Snipbox v2

Proyek ini mengubah Snipbox v1 menjadi v2: review atas v1, refactor dengan
test lebih dulu, akun pengguna dengan snippet public dan private, delete,
pagination, perbaikan tampilan, dan pengukuran query halaman depan. Bab-bab
di Bagian 5 sudah menunjukkan setiap bagian sekali. Di sini kamu
mengerjakan semuanya dalam satu repository, dalam commit-commit kecil yang
sudah di-review.

## Apa yang dibuat

App yang dijelaskan di `projects/04-snipbox-v2/finished/spec.md`:

- Semua yang ada di v1, dengan perubahan yang didaftar spec.
- Register, login, logout. bcrypt untuk password; session di SQLite,
  dengan hanya hash token yang disimpan; cookie `HttpOnly`, `SameSite=Lax`;
  flag `-secure-cookies`.
- Setiap snippet punya pemilik. Snippet private hanya terlihat oleh
  pemiliknya; orang lain mendapat 404, di halaman snippet dan di `/raw`.
- Pemilik bisa menghapus snippet-nya.
- 20 snippet per halaman dengan link Newer dan Older.
- Acceptance criteria 14 sampai 19 dari spec, dan criteria v1 yang sudah
  diubah.

## File

Di `projects/04-snipbox-v2/`:

- [`prompts.txt`](../projects/04-snipbox-v2/prompts.txt): lima belas
  langkah, dengan perintah yang kamu jalankan sendiri ditandai `(you)`.
- `starter/`: sebuah [`readme.md`](../projects/04-snipbox-v2/starter/readme.md)
  yang menyiapkan repository dari v1 referensi, kalau kamu tidak punya
  repository sendiri dari Bagian 4.
- `finished/`: Snipbox v2 referensi, dengan `spec.md`, `CLAUDE.md` dan
  [`readme.md`](../projects/04-snipbox-v2/finished/readme.md)-nya. Spec-nya
  berisi keputusan dari wawancara di [Bab 22](22-adding-accounts.html),
  acceptance criteria baru, dan daftar apa yang sengaja tidak ada di v2.
  `CLAUDE.md` punya aturan baru untuk visibilitas, kepemilikan, password,
  dan session.

## Langkah

1. Mulai dari v1 yang bersih.
2. Review v1 dan perbaiki temuan yang kamu terima, test dulu
   ([Bab 20](20-reviewing-code.html)).
3. Test sebelum refactoring; lalu paling banyak satu refactor yang menurutmu
   dibutuhkan v1 ([Bab 21](21-refactoring.html)).
4. Wawancara, dituliskan ke spec, di-commit tersendiri
   ([Bab 22](22-adding-accounts.html)).
5. Plan-nya, dipotong menjadi commit-commit.
6. sampai 10. Satu commit dari plan per langkah, masing-masing di-review
   sebelum yang berikutnya.
11. Test yang terlewat oleh plan.
12. Pagination.
13. Audit tampilan dan perbaikan yang kamu pilih
    ([Bab 23](23-the-interface.html)).
14. Pengukuran, dan keputusan tentang query halaman depan
    ([Bab 24](24-performance.html)).
15. Pemeriksaan penerimaan terhadap spec.

## Aturan proyek ini

- **Spec dulu.** Keputusan yang dibuat selama pengerjaan (batas, status
  code, default) masuk ke `spec.md` di commit tersendiri sebelum kode yang
  bergantung padanya.
- **Belum ada hardening.** Perlindungan request lintas situs, rate limit,
  timeout, security header, dan log keamanan didaftar di bawah "Not in v2".
  Kalau Claude menambahkan salah satunya sebagai bagian dari langkah lain,
  keluarkan dari diff itu. Bagian 6 menambahkannya dengan sengaja, beserta
  test-nya.
- **Kode keamanan mendapat test-nya di commit yang sama.** Setiap commit
  dari plan akun menambahkan test untuk apa yang ditambahkannya. Aturan
  visibilitas di-test untuk halaman snippet dan `/raw`, untuk pengunjung
  dan untuk pengguna lain.
- **Ukur sebelum mengoptimasi.** Tidak ada index, cache, atau penulisan
  ulang query tanpa angka dari sebelum dan sesudahnya.

## Petunjuk

- Urutan langkah 6 sampai 10 tidak sepenting ukurannya. Kalau sebuah
  commit dari plan keluar lebih dari beberapa ratus baris, minta Claude
  memecahnya sebelum kamu me-review-nya.
- Logout adalah tempat kesalahan umum bersembunyi: menghapus cookie di
  browser tetapi membiarkan session di database. Uji dengan cookie lama
  (Bab 22, Soal 1).
- Jalankan satu pemeriksaan manual per commit dengan `curl` dan satu file
  cookie per pengguna (`-c ana.jar`, `-b ana.jar`). Ini menangkap apa yang
  tidak dicakup test, dan menunjukkan header yang sebenarnya.
- Untuk langkah 14, jalankan benchmark di salinan, jangan pernah dengan
  `-db snipbox.db`. Benchmark-nya mengisi database sendiri di direktori
  sementara.
- File database v1 yang sudah ada tidak bisa dibuka dengan v2. Jalankan
  server dengan nama file baru, atau migrasikan (Bab 22, Tantangan).

## Yang belum bisa kamu pakai

Tidak ada apa pun dari Bagian 6: tidak ada `http.CrossOriginProtection`,
tidak ada rate limiter, tidak ada `log/slog`, tidak ada security header. v2
benar untuk pengguna yang jujur di jaringan tim, dan spec-nya mengatakan
itu.

## Selesai?

```bash
go vet ./...
go test -race ./...         # or go test ./... without a C compiler
git log --oneline --graph
```

Lalu bandingkan dengan referensinya, perilaku dulu. Jalankan keduanya
dengan file database baru, buat pengguna dan snippet yang sama dengan
`curl`, dan periksa acceptance criteria-nya. Kodemu akan berbeda dari
`finished/`; status code, cookie, dan aturan visibilitasnya tidak boleh
berbeda.

Lihat history-mu. Setiap commit seharusnya punya satu tujuan, perubahan
spec seharusnya datang sebelum kodenya, dan tidak ada commit yang
mencampur refactor dengan fitur.

Lanjutkan ke [Bab 25](25-stability-scan.html), yang memulai Bagian 6
dengan memindai app untuk mencari masalah stabilitas.
