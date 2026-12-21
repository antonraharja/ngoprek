# 05. Penamaan dan dekomposisi — Solusi pekerjaan rumah

Soal-soal ini punya lebih dari satu jawaban yang benar. Jawabanmu tidak harus
sama persis kata per kata — usahakan nama dan langkah yang bisa dipahami orang
lain. Anggap ini sebagai tolok ukur, bukan kunci jawaban.

## Soal 1 — Ganti nama misteri

**Soal.** Ganti empat nama yang tidak berguna sehingga programnya jelas dibaca.

**Cara berpikir.** Baca hitungannya. `a` dikali `b` terlihat seperti
jumlah barang dikali harga; menambahkan 100 terlihat seperti biaya tetap. Beri
nama setiap nilai sesuai artinya.

**Penulisan ulang yang baik.**

```python
quantity = 3
price_each = 250
subtotal = quantity * price_each
total = subtotal + 100
print(total)
```

Program ini mencetak `850` — harga 3 barang seharga 250 per barang, ditambah
biaya tetap 100.

**Kesalahan umum.**

- Memberi nama berdasarkan tipe — `number_a`, `number_b`. Tidak lebih baik
  daripada `a` dan `b`. Beri nama berdasarkan *makna*.
- Hanya mengganti sebagian nama. Kalau satu nama saja masih misteri, pembaca
  tetap harus menebak.

## Soal 2 — Pecah tugasnya

**Soal.** Pecah pekerjaan besar menjadi lima sampai delapan langkah pendek
yang punya nama.

**Cara berpikir.** Jalani pekerjaan itu di kepalamu dari awal sampai akhir.
Setiap kali kamu mulai mengerjakan hal baru, itu langkah baru. Beri nama
dengan kata kerja dan bendanya.

**Contoh jawaban** untuk *bersiap ke sekolah*:

1. Bangun dari tempat tidur.
2. Cuci muka dan sikat gigi.
3. Berpakaian.
4. Sarapan.
5. Kemas tas sekolah.
6. Pakai sepatu.
7. Pakai jaket.
8. Berangkat dari rumah.

**Apa yang membuatnya baik.** Kamu bisa membayangkan setiap baris dalam satu
detik. Tidak ada yang berbunyi "urus urusan pagi" — itu terlalu besar untuk
dipercaya.

**Kesalahan umum.**

- Langkah yang sebenarnya masih seluruh pekerjaan dengan kata lain, seperti
  *bersiap-siap*. Kalau sebuah langkah butuh daftarnya sendiri untuk
  dijelaskan, pecah lagi.
- Langkah yang urutannya salah, seperti *pakai sepatu* sebelum
  *berpakaian*. Baca daftarnya dari atas ke bawah dan periksa bahwa setiap
  langkah memang bisa dikerjakan di titik itu.

## Soal 3 — Beri nama langkah sebagai fungsi

**Soal.** Ubah tiga langkahmu menjadi nama huruf kecil yang disambung garis
bawah.

**Cara berpikir.** Pertahankan kata kerja dan bendanya, buang kata kecil
yang tidak perlu. Lalu sambung sisanya dengan garis bawah. Nama di kode
ditulis dalam bahasa Inggris, seperti di seluruh buku ini.

**Contoh jawaban**, menggunakan tiga langkah di atas:

- *Sarapan* → `eat_breakfast`
- *Kemas tas sekolah* → `pack_bag`
- *Pakai sepatu* → `put_on_shoes`

**Apa yang membuatnya baik.** Setiap nama berupa kata kerja plus benda yang
pendek dan menyebut semua yang dilakukan langkahnya. Jika sebuah langkah butuh
empat kata atau lebih untuk diberi nama, kemungkinan itu lebih dari satu
langkah.

**Kesalahan umum.**

- Nama yang menghilangkan sebagian langkah. Langkah *pakai sepatu dan jaket*
  yang diberi nama `put_on_shoes` menyembunyikan jaketnya dari pembaca. Kata
  *dan* adalah petunjuk bahwa itu dua langkah; pisahkan, seperti contoh
  jawaban Soal 2.

## Tantangan — Pemecahan dua tingkat

**Soal.** Pecah sebuah pekerjaan menjadi empat langkah besar, lalu pecah salah
satunya menjadi tiga langkah yang lebih kecil.

**Cara berpikir.** Tulis dulu keempat langkah besar, tanpa yang lain. Lalu
pilih satu dan tanyakan *apa yang benar-benar kukerjakan untuk menyelesaikan
langkah ini?* Jawabannya adalah sub-langkahnya. Setiap sub-langkah harus
menjadi bagian dari langkah induknya, bukan bagian dari pesta secara umum.

**Contoh jawaban** untuk *adakan pesta ulang tahun kecil*:

- **Sebelum**
- **Makanan**
    - Tata piring dan gelas.
    - Sajikan camilan gurih.
    - Sajikan kue setelah camilannya habis.
- **Permainan**
- **Sesudah**

**Apa yang membuatnya baik.** Tiga sub-langkah itu ada di bawah *Makanan*,
bukan di bawah seluruh pesta. Susunan bertingkat itu — langkah besar yang
terdiri dari langkah-langkah yang lebih kecil — adalah bentuk setiap program
nyata: keseluruhan yang terdiri dari bagian-bagian, dan setiap bagian terdiri
dari bagian-bagian yang lebih kecil.

**Kesalahan umum.**

- Memecah keempat langkah besar, bukan hanya satu. Soal ini meminta satu
  pemecahan, supaya tingkat keduanya tetap mudah dilihat.
- Sub-langkah yang tidak termasuk di bawah induknya, seperti *kirim
  undangan* di bawah *Makanan*. Langkah itu termasuk di bawah *Sebelum*.

## Selesai?

Itulah akhir Bagian 1. Kamu sudah belajar apa itu program, cara
merencanakannya di atas kertas, tiga pola yang membentuk setiap program, cara
menelusuri kode dengan tangan, serta cara memberi nama dan memecah masalah.
Mini-proyek Bagian 1 menyatukan keterampilan perencanaan ini dalam satu
flowchart. Setelah itu, kamu akhirnya meng-install Python dan menulis kode
sungguhan.
