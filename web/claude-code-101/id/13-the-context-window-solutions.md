# 13. Context window — Solusi PR

File solusinya ada di `exercises/13/homework/solutions/`.

## Soal 1 — Clear, compact, atau lanjutkan?

**Cara berpikir.** Ajukan dua pertanyaan. Apakah langkah berikutnya
membutuhkan isi percakapan? Apakah isi percakapan itu masih benar dan
berguna?

**Solusi yang dikerjakan.**

| # | Situasi | Pilihan | Alasan |
|---|---|---|---|
| 1 | Pencarian sudah di-commit, berikutnya: format tanggal | `/clear` | Tidak ada dari pencarian yang membantu urusan tanggal. Tugas baru dimulai dari `CLAUDE.md` dan prompt |
| 2 | Setengah jalan di pagination, dilanjutkan besok | Berhenti sekarang, `claude -c` besok | Percakapan itulah keadaan pekerjaannya. Menulis catatan serah terima juga murah dan melindungi dari session yang hilang |
| 3 | Perbaikan kelima mengulangi yang kedua | Catatan serah terima, lalu `/clear` | Percobaan yang gagal ada di context dan menarik jawaban kembali ke sana. Session baru dengan temuannya dan daftar yang sudah gagal |
| 4 | Hampir selesai, context sebagian besar output test | `/compact` dengan instruksi, misalnya "keep the validation rules decided, the files changed, and the names of failing tests; drop test output" | Tugasnya hampir selesai, jadi alurnya penting, tetapi output-nya tidak |
| 5 | Pertanyaan singkat yang tidak berhubungan | `/btw` | Jawabannya tidak ditambahkan ke percakapan |
| 6 | Mengimplementasikan keputusan kemarin | `/resume` session lama, atau session baru dengan keputusan yang dituliskan | Kalau session lama pendek dan memang tentang ini, lanjutkan. Kalau panjang, session baru dengan "We chose server-side sessions in SQLite because ..." lebih bersih. Paling baik: keputusannya sudah ada di `spec.md` |

**Kesalahan umum.**

- Memilih `/compact` untuk situasi 3. Ringkasan tetap menyimpan
  pendekatan yang gagal sebagai "tried X, tried Y", dan penalaran yang
  menuju ke sana tetap ada. Catatan serah terima yang kamu periksa
  sendiri lebih baik.

## Soal 2 — Serah terima

**Cara berpikir.** Pisahkan apa yang *dipelajari* dari apa yang
*dikerjakan*. Baris paling berguna di log ini adalah yang terakhir:
`curl` menunjukkan isi body-nya benar dan header-nya tidak punya charset.
Semua sebelumnya hanya tebakan.

**Solusi yang dikerjakan.** `exercises/13/homework/solutions/02-handoff.md`
(25 baris). Catatan ini menyatakan temuannya lebih dulu (byte-nya benar,
header-nya tidak punya `charset=utf-8`), mendaftar tiga jalan buntu supaya
tidak diulang, dan memberi satu langkah berikutnya beserta test-nya.

**Kesalahan umum.**

- Menceritakan ulang session secara berurutan. Session baru tidak butuh
  ceritanya, ia butuh kesimpulannya.
- Tidak menuliskan jalan buntu. Tanpanya, session baru bisa mengusulkan
  parameter DSN `_encoding` lagi.

## Soal 3 — Output lebih sedikit

**Solusi yang dikerjakan.**

1. "Run `go test ./...` (without `-v`). If something fails, show me
   the failing test names and their messages only."
2. "Use a subagent to read the repository and report the architecture
   in under 30 lines: packages, what each does, how a request flows.
   Do not read the files into this conversation."
3. "Show me the last 50 lines of the log", atau lebih baik: "Search the
   log for lines with `level=ERROR` from the last hour and show those."

Setiap versi meminta kesimpulan atau bagian yang sudah disaring,
bukan bahan mentahnya.

## Tantangan — Ukur

Hasilnya tergantung proyeknya. Pengamatan yang umum: run kedua (setelah
`/clear`) memakai lebih sedikit kuota plan per prompt, karena setiap
prompt tidak membawa percakapan lama. Diff-nya sering lebih fokus, dengan
lebih sedikit perubahan pada kode yang dibahas sebelumnya di session
panjang. Untuk tugas kecil yang terdefinisi jelas, kualitasnya bisa sama;
perbedaannya makin besar seiring panjangnya session sebelumnya.
