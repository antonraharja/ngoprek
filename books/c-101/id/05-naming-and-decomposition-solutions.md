# 05. Penamaan dan dekomposisi — Solusi PR

Soal-soal ini punya lebih dari satu jawaban yang benar. Jawabanmu tidak harus sama
persis; usahakan nama dan langkah yang bisa dipahami orang asing. Anggap ini sebagai
tolok ukur, bukan kunci jawaban.

## Soal 1 — Ganti nama misterius

**Soal.** Ganti empat nama yang tidak berguna supaya program terbaca dengan jelas.

**Cara berpikir.** Baca hitungannya. `a` dikali `b` terlihat seperti jumlah dikali
harga; menambah 100 terlihat seperti biaya tetap. Beri nama setiap nilai sesuai artinya.

**Penulisan ulang yang baik.**

```c
int quantity = 3;
int price_each = 250;
int subtotal = quantity * price_each;
int total = subtotal + 100;
printf("%d\n", total);
```

Program ini mencetak `850`: harga 3 barang masing-masing 250, ditambah biaya tetap 100.

**Kesalahan umum.**

- Memberi nama berdasarkan tipe, seperti `number_a` dan `number_b`. Itu tidak lebih baik
  daripada `a` dan `b`. Beri nama berdasarkan *arti*.
- Mengganti sebagian saja. Kalau satu nama saja tetap misterius, pembaca masih harus
  menebak.

## Soal 2 — Pecah pekerjaannya

**Soal.** Pecah pekerjaan besar menjadi lima sampai delapan langkah pendek bernama.

**Contoh jawaban** untuk *bersiap ke sekolah*:

1. Bangun dari tempat tidur.
2. Cuci muka dan sikat gigi.
3. Berpakaian.
4. Sarapan.
5. Kemas tas sekolah.
6. Pakai sepatu dan jaket.
7. Keluar rumah.

**Apa yang membuatnya baik.** Kamu bisa membayangkan setiap baris dalam satu detik. Tidak
ada yang berbunyi "urus kegiatan pagi", yang terlalu besar untuk dipercaya.

## Soal 3 — Namai langkah seperti fungsi

**Soal.** Ubah tiga langkahmu menjadi nama berbentuk `word_word`.

**Contoh jawaban**, memakai tiga langkah di atas:

- *Sarapan* → `eat_breakfast`
- *Kemas tas sekolah* → `pack_bag`
- *Pakai sepatu dan jaket* → `put_on_shoes`

**Apa yang membuatnya baik.** Setiap nama adalah kata kerja dan benda yang pendek. Kalau
sebuah langkah butuh jauh lebih banyak kata untuk dinamai, kemungkinan itu lebih dari satu
langkah.

## Tantangan — Pemecahan dua tingkat

**Soal.** Pecah pekerjaan menjadi empat langkah besar, lalu pecah salah satunya menjadi
tiga langkah yang lebih kecil.

**Contoh jawaban** untuk *menyelenggarakan pesta ulang tahun kecil*:

- **Sebelum**
- **Makanan**
    - Tata piring dan gelas.
    - Keluarkan camilan gurih.
    - Keluarkan kue pada saat yang tepat.
- **Permainan**
- **Sesudah**

**Apa yang membuatnya baik.** Tiga sub-langkah itu berada di bawah *Makanan*, bukan di
bawah seluruh pesta. Susunan bertingkat itu, langkah besar yang terdiri dari langkah kecil,
adalah bentuk setiap program nyata: keseluruhan yang terdiri dari bagian-bagian, dan setiap
bagian terdiri dari bagian yang lebih kecil.

## Selesai?

Itulah akhir Bagian 1. Kamu sudah belajar apa itu program, cara merencanakannya di atas
kertas, tiga pola yang membentuk setiap program, cara menelusuri kode secara manual, dan
cara menamai dan memecah masalah. Mini-proyek Bagian 1 menyatukan keterampilan perencanaan
ini dalam satu diagram alir. Setelah itu, kamu akhirnya menginstal GCC dan menulis kode
sungguhan.
