# 10a. Pola prompt — Solusi PR

File solusinya ada di `exercises/10/homework/solutions/`. Untuk Soal 1
dan 2 ada lebih dari satu jawaban yang benar; yang penting polanya cocok
dengan situasinya dan prompt-nya berakhir dengan pemeriksaan.

## Soal 1 — Pola yang mana

**Cara berpikir.** Ajukan dua pertanyaan. Apakah hasil yang diharapkan
sudah diketahui? Kalau ya, sebuah test bisa menggambarkannya (pola 1 dan
2). Kalau tidak, tugasnya butuh keputusan dulu (pola 3, 4, 5). Dua pola
sisanya terkait momen dalam pekerjaan, bukan jenis tugas: sebelum commit
(6) dan di akhir session (7).

**Solusi yang dikerjakan.** Lihat `solutions/10a-01-situations.txt`.
Ringkasnya:

| Situasi | Pola |
|---|---|
| 1. Judul 100 karakter ditolak | Reproduksi, lalu perbaiki |
| 2. Rate limiting, tiga cara yang mungkin | Pilihan sebelum kode, lalu plan |
| 3. Proyek asing, tambah field | Jelajahi, lalu buat plan |
| 4. Context penuh pukul 18.00 | Catatan serah terima, lalu session baru |
| 5. Pagination menyentuh tujuh file | Review diff-ku |
| 6. "Semacam folder" | Wawancara |

Situasi 1 adalah bug batas, dan test-nya harus mencakup kedua sisi batas:
100 diterima, 101 ditolak. Test untuk 100 saja akan lulus setelah
"perbaikan" yang menghapus batasnya.

Situasi 6 adalah tempat menulis kode terlalu cepat paling merugikan. Apa
pun yang dibangun Claude untuk "semacam folder" otomatis menjadi
desainnya, karena sudah ada.

**Kesalahan umum.** Memilih "test lebih dulu" untuk situasi 2. Test
menggambarkan perilaku yang sudah kamu putuskan; untuk rate limiting,
perilakunya (berapa kali percobaan, per apa, berapa lama) justru
keputusannya.

## Soal 2 — Laporan bug

**Cara berpikir.** Laporannya berisi pengamatan (di satu browser
diunduh, di browser lain ditampilkan sebagai teks) dan tebakan penyebab
(path Windows). Prompt-nya harus meneruskan pengamatannya dan menguji
tebakannya, bukan mengambilnya begitu saja. Prompt-nya juga harus
berhenti sebelum perbaikan: dengan dua browser yang berperilaku berbeda,
penyebabnya mungkin ada di header, bukan di cara Snipbox menangani
backslash, dan kamu ingin melihat buktinya dulu.

**Solusi yang dikerjakan.** `solutions/10a-02-prompt.txt`:

```text
Bug report from a user: the raw view of a snippet whose body contains
Windows paths such as C:\Users\ana\notes.txt is offered as a download in
one browser and shown as text in another. Snippet id 41 on the server.

1. Before changing code, find out what the raw handler sends: write a
   handler test that creates a snippet with the body
   C:\Users\ana\notes.txt, requests /snippets/{id}/raw, and checks the
   status, the exact body, and the Content-Type header. Run it and show
   the output.
2. Tell me what the test shows and what you think causes the download.
   Do not change code until I answer.

Done when: the cause is explained with the test output as evidence.
```

Ini variasi dari polanya: reproduksi, lalu *jelaskan*, lalu perbaiki di
prompt kedua. Pakai variasi ini kalau bug-nya mungkin sama sekali tidak
ada di kode.

**Kesalahan umum.** Menyalin snippet id 41 ke test. Test berjalan di
database test yang kosong; id 41 hanya bermakna di server. Juga: meminta
Claude melihat database di server. Prompt-nya tidak boleh mengarahkan
Claude ke data production untuk mereproduksi bug.

## Soal 3 — Bukti atau klaim

**Cara berpikir.** Bukti adalah sesuatu di session yang bisa kamu periksa
tanpa harus memercayai penulisnya: output perintah, diff, run test.
Selain itu klaim, seberapa pun mungkinnya.

**Solusi yang dikerjakan.**

| # | Putusan | Alasan |
|---|---|---|
| 1 | Klaim | Diff-nya yang akan menunjukkan |
| 2 | Klaim | Nama bukan run |
| 3 | Klaim | Tidak ada output |
| 4 | Klaim | Hanya test dengan input multi-byte yang menunjukkannya |
| 5 | Bukti, tetapi untuk hal lain | `go vet` tidak menjalankan test |
| 6 | Klaim | Itu penilaianmu, bukan penilaian Claude |

Prompt lanjutan:

```text
Run go test -run TestCreateTitleTooLong -v ./... and go test ./... and
show both outputs. Add a case to the test with a title of 100 characters
of "é" (200 bytes) that must be accepted, and one of 101 that must be
rejected, and show that run too. Then show git diff.
```

Kalimat 5 yang paling mudah terlewat. Kelihatannya bukti, dan memang
bukti, tetapi untuk pertanyaan yang berbeda.

## Tantangan — Polamu sendiri

Tidak ada jawaban pasti. Dua contoh yang sering ditulis pembaca:

- **Upgrade dependency**: saat advisory keamanan menyebut module yang
  kamu pakai. Prompt: baca changelog di antara kedua versi, daftar
  perubahan yang merusak dan memengaruhi kode ini, upgrade, jalankan test
  dan `govulncheck`. Gagal kalau upgrade-nya menarik module lain yang
  tidak diperiksa siapa pun, atau kalau test disesuaikan dengan perilaku
  baru tanpa ada yang memutuskan bahwa perilaku baru itu benar.
- **Menjelaskan kegagalan di CI**: tempel log-nya, minta error pertama
  dan penyebabnya sebelum ada perbaikan. Gagal kalau perbaikannya
  menyasar error terakhir di log, yang biasanya akibat dari error
  pertama.
