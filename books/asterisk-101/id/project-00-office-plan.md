# Mini-proyek Bagian 1: Rencana kantor

Sebelum sistem telepon dipasang, harus ada yang memutuskan apa yang harus
dilakukannya. Proyek ini dikerjakan di atas kertas. Rencana yang kamu tulis
di sini adalah rencana yang kamu bangun di sisa buku ini.

## Apa yang harus dibuat

Rencana untuk sebuah kantor, toko, sekolah, atau rumahmu sendiri, dengan enam
bagian:

1. **Orang dan telepon.** Setiap telepon mendapat satu akun (101, 102, ...)
   dan satu extension (5501, 5502, ...). Minimal empat telepon dalam minimal
   tiga kelompok, misalnya kantor, toko, dan gudang.
2. **Nomor yang bukan telepon**: nomor kantor, nomor uji coba, voicemail,
   ruang rapat.
3. **Siapa boleh menelepon ke mana.** Tabel dengan satu baris per kelompok.
   Tulis ya atau tidak di setiap sel.
4. **Apa yang terjadi pada panggilan dari luar**, langkah demi langkah, pada
   jam kerja dan di luar jam kerja.
5. **Jaringan**: alamat router, server, dan telepon.
6. **Panggilan pada saat yang sama**: perkiraan untuk saat paling sibuk.

## File

Di `projects/00-office-plan/`:

- `projects/00-office-plan/starter.md`: tabel-tabel kosong. Salin dan isi.
- `projects/00-office-plan/finished.md`: rencana toko yang dipakai buku ini
  sebagai contoh. Lihat setelah kamu menulis rencanamu sendiri.

## Petunjuk

- Buat semua extension sama panjang, dan sisakan ruang. Dengan 55XX kamu bisa
  punya seratus nomor.
- Beri extension nomor yang berbeda dari akun. Kalau seseorang mendapat
  telepon baru atau pindah meja, kamu mengubah telepon mana yang berdering
  untuk sebuah extension, bukan nomor yang harus ditekan semua orang.
- Pilih satu angka untuk panggilan ke dunia luar, dan jangan ada extension
  yang diawali angka itu. Buku ini memakai 9.
- Nomor darurat tidak punya "tidak" di kolomnya. Setiap telepon bisa
  menghubunginya.
- Telepon yang bisa dijangkau tamu seharusnya tidak bisa membuat panggilan
  mahal.

## Yang belum bisa kamu pakai

Tidak ada yang kurang. Kalau kamu belum tahu cara Asterisk melakukan sesuatu,
tulis *apa* yang harus terjadi. *Caranya* menyusul nanti.

## Selesai?

Berikan rencana itu kepada orang lain dan ajukan tiga pertanyaan: apa yang
terjadi saat gudang menekan nomor ponsel? Apa yang didengar penelepon pada
hari Minggu? Telepon mana yang berdering untuk 5502? Kalau dia menemukan
jawabannya di rencanamu, rencana itu selesai. Lanjutkan ke
[Bab 5](05-installing-asterisk.html).
