# 01. Apa itu Claude Code — Solusi PR

Sebagian besar soal ini tidak punya satu jawaban benar. Yang penting
adalah alasan di balik setiap jawaban.

## Soal 1 — Cocok atau tidak

**Cara berpikir.** Ajukan tiga pertanyaan untuk setiap tugas. Apakah
jelas apa arti "selesai"? Bisakah hasilnya diperiksa, lewat build, test,
atau dengan membacanya? Apakah mudah dibatalkan kalau salah? Tugas yang
lolos ketiganya cocok diberikan apa adanya. Tugas yang gagal di
pertanyaan pertama butuh informasi tambahan. Tugas yang gagal di
pertanyaan ketiga, atau yang butuh keputusan yang hanya bisa kamu ambil,
tetap kamu kerjakan sendiri.

**Solusi yang dikerjakan.** Satu jawaban yang mungkin ada di
`exercises/01/homework/solutions/01-tasks.txt`. Singkatnya:

| Tugas | Jawaban | Alasan utama |
|---|---|---|
| 1 Jelaskan sebuah package | A | Hanya membaca, tidak ada yang perlu dibatalkan |
| 2 "Buat lebih cepat" | B | Tidak ada tujuan, tidak ada pengukuran |
| 3 Tambah `/healthz` seperti yang lain | A | Ada pola untuk diikuti, mudah diperiksa |
| 4 PostgreSQL atau SQLite | C | Keputusan yang butuh fakta tentang tim dan beban kerjamu |
| 5 Ganti nama di semua tempat | A | Mekanis, diperiksa oleh build |
| 6 Cari tahu kenapa test gagal | A | Ia bisa menjalankan test dan membaca riwayatnya |
| 7 Password ke `config.go` | C | Rahasia tidak masuk ke file source atau prompt |
| 8 Validasi form pendaftaran | B | Aturan yang mana? Kalau tidak disebut, aturannya dikarang |
| 9 Test untuk `Slugify` | A | Terdefinisi jelas; lebih baik dengan daftar kasus |
| 10 Hapus dan release ke production | C | Sulit dibatalkan, menyentuh production |

**Kesalahan umum.** Memberi tugas 2 nilai A. Claude akan membuat
*sesuatu* lebih cepat dan melaporkan berhasil, tapi kamu tidak tahu
apakah itu bagian yang penting. Memberi tugas 4 nilai A karena "ia bisa
membandingkan database". Ia bisa menyusun daftar untung-rugi, dan daftar
itu bisa jadi masukan berguna, tapi keputusannya butuh fakta yang tidak
ada di repository.

## Soal 2 — Sebutkan langkahnya

**Cara berpikir.** Membaca mengumpulkan informasi dan tidak mengubah
apa pun. Merencanakan adalah keputusan, sering ditulis sebagai satu
kalimat. Bertindak mengubah file atau menjalankan sesuatu yang mengubah
keadaan. Memeriksa menjalankan sesuatu untuk mengetahui apakah perubahan
berhasil.

**Solusi yang dikerjakan.**

| Baris | Langkah |
|---|---|
| 1 Menampilkan daftar file | Baca |
| 2 Membuka dua file | Baca |
| 3 "I will sort by id instead" | Rencanakan |
| 4 Mengubah `store.go` | Bertindak |
| 5 Menjalankan `go test` | Periksa (menjalankan perintah juga sebuah tindakan, tapi tujuannya di sini memeriksa) |
| 6 Membaca output | Periksa |

**Kesalahan umum.** Menyebut baris 5 "bertindak". Menjalankan perintah
adalah pemakaian tool, jadi memang butuh izin, tapi dalam loop ia adalah
langkah periksa. Bedanya penting nanti: di plan mode (Bab 11), Claude
boleh membaca dan menjalankan perintah yang hanya membaca, tapi tidak
boleh mengubah file.

## Soal 3 — Vibe atau bukan

**Cara berpikir.** Ambil pola kegagalan di bagian "Vibe coding" dan
ubah masing-masing menjadi pertanyaan yang tidak bisa dijawab dengan
sekadar mengklik.

**Solusi yang dikerjakan.** Tiga mana saja dari ini, atau yang serupa:

1. Siapa di tim yang sudah membaca kodenya, dan bisa memperbaikinya
   tengah malam saat rusak?
2. Apa yang terjadi kalau dua orang mem-booking slot yang sama pada saat
   yang sama?
3. Adakah yang mencegah seorang pelanggan melihat atau membatalkan
   booking pelanggan lain?
4. Di mana datanya disimpan, dan apakah ada backup?
5. Apakah kodenya ada di version control, dan bisakah kita kembali ke
   versi kemarin?
6. Apakah ada test? Kasus apa saja yang dicakup?
7. Adakah form yang menyusun SQL dari apa yang diketik pengguna?

**Kesalahan umum.** Hanya bertanya soal fitur ("apakah ia mengirim email
konfirmasi?"). Fitur terlihat di layar. Pertanyaan yang penting di sini
adalah tentang hal yang *tidak* terlihat.

## Tantangan — Aturanmu sendiri

**Cara berpikir.** Aturan tim yang baik bisa diperiksa. "Tulis kode yang
bagus" bukan aturan; "setiap pull request punya test untuk perilaku yang
diubah" adalah aturan.

**Contoh jawaban.** Aturan yang ditambahkan:

- Claude tidak menjalankan perintah terhadap production. Deploy lewat CI.
- Tidak ada dependency baru tanpa catatan singkat di pull request yang
  menjelaskan alasannya.
- Setiap deskripsi pull request menyebut bagian mana yang ditulis dengan
  agent dan bagian mana yang di-review baris per baris.

Aturan yang mungkin terlalu ketat untuk prototipe: "rencana sebelum
perubahan besar". Untuk percobaan satu hari yang akan dibuang, menulis
dan menyetujui rencana bisa lebih lama daripada percobaannya sendiri.
Aturan lain, terutama git, tetap berlaku: percobaan yang ada di version
control bisa dibuang dengan bersih, atau disimpan.
