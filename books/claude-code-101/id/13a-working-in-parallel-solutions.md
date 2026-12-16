# 13a. Bekerja paralel — Solusi PR

File solusinya ada di `exercises/13/homework/solutions/`.

## Soal 1 — Tugas mana yang paralel?

**Cara berpikir.** Untuk setiap tugas, tulis file yang diubahnya dan apa
yang harus sudah ada lebih dulu. Tugas dengan daftar file terpisah dan
tanpa ketergantungan bisa berjalan berdampingan. Tugas yang daftar
file-nya "semuanya" berjalan sendirian. Tugas yang menggambarkan tugas
lain berjalan terakhir.

**Solusi yang dikerjakan.** `exercises/13/homework/solutions/13a-01-tasks.txt`:

| Tugas | Kelompok | Alasan |
|---|---|---|
| F upgrade sqlite | Pertama, sendirian | Mengubah `go.mod` dan `go.sum`; setiap branch lain perlu di-test ulang terhadapnya |
| E rename `visibleSnippet` | Sendirian, sebelum atau sesudah kelompok paralel | Menyentuh setiap file yang memanggilnya, termasuk `handlers.go` |
| A UTC di tanggal | Paralel | Fungsi tanggal di `app.go` dan test-nya |
| B header di 320 px | Paralel | `templates/base.html`, `static/style.css` |
| D route download | Paralel | `handlers.go`, satu baris route di `app.go`, satu test |
| C tombol Copy | Tunggu: pertanyaan dulu | Butuh JavaScript, yang dilarang aturan kecuali diminta, dan Content-Security-Policy memblokir script inline |
| G changelog | Terakhir | Menggambarkan hasil merge dari semua tugas lain |

A dan D sama-sama menyentuh `app.go`, di fungsi yang berbeda. Git
me-merge perubahan di bagian berbeda dari satu file tanpa conflict.
Kalau ingin tanpa risiko sama sekali, jalankan D setelah A; biayanya
kecil.

**Kesalahan umum.**

- Menjalankan upgrade dependency berdampingan dengan tugas lain. Setiap
  branch lulus test dengan versi lama; `main` hasil merge belum pernah
  di-test dengan versi baru.
- Memperlakukan C sebagai tugas biasa. Itu keputusan (boleh JavaScript
  atau tidak) yang menyamar sebagai tugas. Session paralel tidak membuat
  keputusan lebih cepat.

## Soal 2 — Conflict dari dua session

**Cara berpikir.** Git menemukan dua editan di satu baris dan tidak bisa
tahu mana yang kamu mau. Baca keduanya terhadap apa yang benar-benar
dilakukan kodenya.

**Solusi yang dikerjakan.** `exercises/13/homework/solutions/13a-02-conflict.txt`.

1. Handler raw mengirim isi snippet sebagai `text/plain` tanpa header
   download, sehingga browser menampilkannya. "plain text" akurat;
   "download as text" tidak. Kata mana yang dipakai app adalah
   keputusanmu. Claude bisa menunjukkan ketidakakuratannya; ia tidak
   seharusnya memilih diam-diam.
2. Baris hasil penyelesaiannya:

   ```html
     - <a href="/snippets/{{.Snippet.ID}}/raw">plain text</a></p>
   ```

   Lalu `git add templates/view.html`, `git commit`, dan jalankan
   test-nya.
3. Kedua tugas mengubah teks link raw. Kalau didaftar per file sebelum
   mulai, keduanya akan menyebut `templates/view.html`, baris 5. Itu
   satu tugas, bukan dua.

**Kesalahan umum.**

- `git checkout --theirs` atau `--ours` pada seluruh file supaya
  conflict-nya hilang. Untuk conflict satu baris itu berhasil; untuk
  file yang lebih besar ia diam-diam membuang perubahan dari sisi lain.
- Meminta Claude "resolve the conflict" tanpa menyebut teks mana yang
  benar. Ia akan memilih satu, dan keputusannya hilang di dalam diff.

## Soal 3 — Apa yang disalin

**Cara berpikir.** Salin apa yang dibutuhkan worktree baru untuk build,
menjalankan, dan test, dan yang aman berada di lebih banyak folder.
Tinggalkan secret, hasil build, dan catatan pribadi.

**Solusi yang dikerjakan.**

```text
# .worktreeinclude
dev.db
```

| File | Salin? | Alasan |
|---|---|---|
| `.env` | Tidak | API key di folder yang dibuat dan dihapus tanpa review. Set di environment saja |
| `dev.db` | Ya | Data test membuat worktree baru bisa langsung menjalankan server; setiap worktree mendapat salinannya sendiri, jadi tidak berbagi database |
| `notes/handoff.md` | Tidak | Tentang satu tugas; worktree biasanya untuk tugas lain |
| `snipbox` | Tidak | Hasil build; `go build` di worktree membuatnya sendiri dari kode branch itu |
| `coverage.out` | Tidak | Output test dari branch lain |

**Kesalahan umum.**

- Menyalin `.env` "supaya test-nya lulus". Kalau test butuh secret,
  itu masalah test-nya; test Snipbox tidak butuh satu pun.
- Menyalin binary-nya. Binary itu di-build dari branch lain dan tidak
  cocok dengan kode di worktree.

## Tantangan — Dua session

Tidak ada satu jawaban; tergantung tugasnya dan dirimu. Yang perlu
dibandingkan di catatanmu: waktu sejak kedua session dimulai sampai
keduanya selesai, dibandingkan waktu untuk membaca kedua diff, me-merge,
menjalankan test setelah setiap merge, dan menghapus worktree. Session
paralel menguntungkan untuk tugas yang lama bagi Claude dan singkat untuk
kamu review. Kalau review-nya yang lama, penghematannya kecil.
