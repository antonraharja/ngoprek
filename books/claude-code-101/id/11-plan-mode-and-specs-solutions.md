# 11. Plan mode dan spec — Solusi PR

File solusinya ada di `exercises/11/homework/solutions/`.

## Soal 1 — Review sebuah rencana

**Cara berpikir.** Periksa rencana dengan empat pertanyaan dari bab ini:
apakah rencananya melakukan yang diminta, apakah ia memperhatikan
sesuatu, apakah ia menyentuh lebih banyak dari yang diharapkan, dan
apakah ada verifikasinya?

**Solusi yang dikerjakan.** Tiga masalah
(`exercises/11/homework/solutions/01-plan-problems.txt`):

1. **Nama file-nya adalah judul apa adanya.** Judul bisa berisi tanda
   kutip ganda, baris baru, atau garis miring. Kalau dimasukkan ke header
   `Content-Disposition` tanpa diubah, judul itu bisa merusak header atau
   menyisipkan header lain. Nama tetap seperti `snippet-42.txt`
   menghindari masalah ini.
2. **Langkah 3 adalah tugas lain.** Refactor dan dependency baru
   (`gorilla/mux`) dicampur ke fitur kecil. Router di standard library
   sudah punya parameter path (`r.PathValue("id")`) sejak Go 1.22, dan
   spec Snipbox hanya mengizinkan standard library.
3. **Tidak ada test dan tidak ada verifikasi.** "Selesai" bukan langkah.
   Rencananya harus diakhiri dengan test handler dan `go test ./...`.

Jawaban untuk rencana seperti ini adalah "lanjutkan perencanaan" dengan
tiga poin tadi, bukan menyetujuinya lalu mengoreksi di kode.

**Kesalahan umum.**

- Menyetujui karena setiap langkah terlihat masuk akal kalau dilihat
  sendiri-sendiri. Baca juga apa yang *ditambahkan* (langkah 3), bukan
  hanya apa yang salah.

## Soal 2 — Kriteria

**Cara berpikir.** Untuk setiap kriteria, tuliskan request yang persis
dan hasil yang persis. Kalau kamu tidak bisa menyebut request-nya,
kriteria itu belum bisa dites.

**Solusi yang dikerjakan.** Lihat
`exercises/11/homework/solutions/02-criteria.txt`. Contohnya:

- "Long snippets are handled" menjadi: *isi sepanjang 20000 karakter
  diterima, 20001 dijawab 422 dengan form ditampilkan lagi.* Ini memaksa
  keputusan tentang batasnya dan tentang arti "handled".
- "The app is safe against HTML in snippets" menjadi: *source halaman
  berisi `&lt;script&gt;`.* Satu tindakan di browser (view source)
  memeriksanya.

**Kesalahan umum.**

- Mengetes batas dari satu sisi saja. Periksa nilai terbesar yang masih
  diterima dan nilai terkecil yang ditolak.
- Menulis kriteria tentang implementasi ("uses html/template") alih-alih
  perilaku. Yang kamu periksa adalah perilakunya.

## Soal 3 — Di luar cakupan

**Solusi yang dikerjakan.** Lihat
`exercises/11/homework/solutions/03-later.txt`. Benang merahnya: sebagian
besar fitur bergantung pada akun. Menulis *Nanti* membuat urutan versi
terlihat: akun dulu (v2), lalu semua yang perlu tahu siapa user-nya.

**Kesalahan umum.**

- Daftar *Nanti* tanpa alasan. Alasannya memberi tahu pembaca di masa
  depan (dan Claude) apakah fitur itu ditunda atau ditolak.

## Tantangan — Pencari celah

Pada `exercises/11/homework/04-short-spec.md`, session baru menemukan
celah seperti ini:

- Berapa link yang ditampilkan *Home*? Dalam urutan apa?
- Apakah tag berupa teks bebas atau dari daftar tetap? Dipisahkan koma
  atau spasi? Case-sensitive?
- Apakah URL-nya divalidasi? Skema mana yang boleh (`http`, `https`,
  `javascript:`)?
- Apakah URL ganda boleh?
- Bagaimana tag disimpan: di satu kolom, atau di tabel terpisah?
- Siapa "one team": apakah ada login, atau terbuka untuk siapa pun yang
  bisa menjangkau server-nya?
- "Done" tidak bisa diperiksa.

Masing-masing akan menjadi tebakan saat implementasi. URL `javascript:`
adalah masalah keamanan: link dengan skema itu menjalankan script saat
diklik. Spec yang tidak menyebutkan skema mana yang boleh menyerahkan
keputusan itu ke implementer.
