# 01. Apa itu pemrograman? — Solusi PR

PR Bagian 1 tidak punya file `.go`. Pembahasan di bawah ini menunjukkan
contoh jawaban; jawabanmu akan berbeda. Yang penting kamu menemukan hal-hal
yang sejenis.

## Soal 1 — Temukan langkah yang kabur

**Soal.** Temukan tiga langkah yang kabur dalam resep teh.

**Cara berpikir.** Di setiap langkah, tanyakan *apa yang tidak diketahui
komputer?* Komputer tidak bisa menebak jumlah, lama waktu, atau selera.

**Contoh jawaban.**

- **Langkah 1: "Didihkan sedikit air."** *Sedikit* itu kabur. Berapa banyak?
  Satu gelas? Satu liter?
- **Langkah 4: "Buat sampai kekuatannya pas."** *Pas* itu kabur. Berapa lama
  kantong teh dibiarkan? Tiga puluh detik? Tiga menit?
- **Langkah 5: "Tambahkan susu kalau mau."** *Kalau mau* itu kabur. Komputer
  tidak punya keinginan. Ia butuh pertanyaan ya/tidak, seperti *apakah susu
  ada dalam daftar permintaan?*

Tiga yang mana saja boleh. Langkah 2 ("Ambil kantong teh") dan 3 ("Masukkan
ke dalam cangkir") lebih jelas, tetapi kamu bisa menyebutnya kabur juga
(kantong teh *yang mana*, cangkir *yang mana*) dan kamu tidak salah.

## Soal 2 — Jadilah komputer

**Soal.** Ubah "Rapikan kamarmu" menjadi 5-10 langkah spesifik.

**Cara berpikir.** Kamu mengubah satu tujuan yang kabur menjadi banyak
langkah kecil yang jelas. Setelah setiap langkah, tanyakan *bisakah komputer
mengerjakannya tanpa bertanya?* Kalau tidak, langkah itu masih terlalu besar.

**Contoh jawaban.**

    1. Ambil setiap pakaian dari lantai.
    2. Pisahkan pakaian menjadi dua tumpukan: kotor dan bersih.
    3. Masukkan setiap pakaian kotor ke keranjang cucian.
    4. Lipat setiap pakaian bersih dan masukkan ke lemari.
    5. Ambil setiap buku dari lantai.
    6. Letakkan setiap buku di rak buku.
    7. Buang setiap kertas yang bukan buku sekolah.
    8. Lap meja dengan kain.
    9. Sedot debu di lantai satu kali.
    10. Buka tirai.

Setiap langkah dimulai dengan kata kerja (ambil, pisahkan, masukkan, lipat,
lap, sedot, buka), dan itu kebiasaan yang baik. Kata benda yang kabur seperti
*kerapian* sama sekali bukan langkah.

## Soal 3 — Di mana ia akan gagal?

**Soal.** Apakah "tuangkan setengah mangkuk" masih berfungsi kalau resepnya
digandakan?

**Cara berpikir.** *Setengah mangkuk* bukan jumlah yang tetap. Jumlahnya
tergantung seberapa penuh mangkuknya. Dua kali lebih penuh berarti *setengah*
itu dua kali lebih banyak.

**Contoh jawaban.**

Langkah itu tetap menuangkan setengah mangkuk, tetapi setengah itu sekarang
berisi adonan dua kali lebih banyak. Wajannya kepenuhan, dan pancake-nya
tumpah atau jadi terlalu besar.

Langkah yang tidak bergantung pada isi mangkuk akan berbunyi *tuangkan 200 ml
adonan ke dalam wajan*. Menggandakan resep berarti lebih banyak pancake dari
satu mangkuk, dan jumlah adonan per pancake tetap benar.

Idenya sama dengan variabel. *Setengah mangkuk* bergantung pada nilai yang
bisa berubah; *200 ml* tidak. Yang pertama lebih fleksibel, yang kedua lebih
bisa diprediksi.

## Tantangan — Lembar sandwich

**Soal.** Tulis enam langkah untuk sandwich yang tetap berhasil walaupun ada orang
yang mengikuti setiap langkah dengan cara paling konyol.

**Cara berpikir.** Setiap kata yang bisa dibaca dengan dua cara adalah bug.
*Roti* bisa roti apa saja, *oleskan* bisa setebal apa saja, *sandwich* bisa
berbentuk apa saja. Tulis sespesifik mungkin, lalu test.

**Contoh jawaban.**

    1. Ambil dua lembar roti putih dari kemasan di meja dapur.
    2. Letakkan kedua lembar mendatar, berdampingan, di atas piring bersih.
    3. Dengan pisau mentega, oleskan satu sendok makan selai kacang
       di seluruh permukaan atas lembar KIRI.
    4. Dengan pisau mentega yang lain, oleskan satu sendok makan
       selai stroberi di seluruh permukaan atas lembar KANAN.
    5. Ambil lembar kanan dan letakkan, sisi selai menghadap KE BAWAH,
       tepat di atas lembar kiri, sehingga kedua permukaan berselai bertemu.
    6. Letakkan sandwich yang sudah jadi di atas serbet bersih dan berikan
       kepada saya.

Berikan ini kepada seseorang dan ia masih akan menemukan celah ("kamu tidak
bilang meja yang mana"). Tersenyumlah dan tambahkan langkah yang kurang. Kode
juga begitu: versi pertama hampir tidak pernah cukup ketat.

## Selesai?

Bab berikutnya memperkenalkan **diagram alir**, cara berbasis gambar untuk
merencanakan langkah-langkahmu sebelum menuliskannya.
