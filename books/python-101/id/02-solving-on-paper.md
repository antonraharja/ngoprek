# 02. Memecahkan masalah di atas kertas

Kebanyakan orang langsung loncat ke keyboard. Mereka mengetik
sesuatu, menghapusnya, mengetik sesuatu lagi, mentok, frustrasi,
dan memutuskan bahwa pemrograman itu susah. Mereka benar bahwa itu memang susah — tapi
bagian yang susah bukan mengetiknya. Melainkan *berpikir*.

Kabar baiknya: berpikir bisa dilakukan di atas kertas, di mana tidak ada yang bisa
salah. Coretan pensil bisa dihapus gratis; program yang melakukan hal yang salah
butuh berjam-jam untuk diperbaiki. Bab ini menunjukkan bahasa gambar sederhana yang disebut
**flowchart** untuk membuat sketsa program sebelum kamu menulisnya.

## Mengapa repot-repot pakai kertas?

Tiga alasan:

1. **Berubah pikiran itu gratis.** Coret sebuah kotak, gambar yang baru.
   Di komputer, perubahan itu mungkin membutuhkan sepuluh menit pengetikan ulang.
2. **Kamu melihat keseluruhan bentuk sekaligus.** Program di layar
   bisa di-scroll — kamu tidak bisa melihat baris 1 dan 20 bersamaan. Flowchart muat
   di satu halaman.
3. **Kamu berpikir lebih lambat.** Kedengarannya buruk, tapi itu membantu. Sebagian besar
   bug berasal dari melewati bagian yang belum kamu pikirkan.
   Pensil lebih lambat dari mengetik, yang memaksamu memperhatikan ketika kamu
   tidak tahu apa yang harus datang berikutnya.

Programmer profesional tidak selalu menggunakan flowchart, tapi setiap orang
punya cara untuk memperlambat diri sebelum mengetik. Untuk program pertamamu,
kertas adalah alat yang tepat.

## Empat bentuk flowchart

Buku ini hanya memakai sedikit bentuk. Buku teks punya lebih banyak; kamu tidak
membutuhkannya.

| Bentuk            | Arti                                   |
|-------------------|----------------------------------------|
| Oval bulat        | Awal atau akhir program.               |
| Persegi panjang   | Sebuah aksi — sesuatu terjadi.         |
| Belah ketupat     | Sebuah pertanyaan dengan jawaban ya/tidak. |
| Panah             | Apa yang datang berikutnya. Ikuti panahnya. |

Di layar, keempat bentuk terlihat seperti ini — **awal/akhir** oval bulat, sebuah
**aksi** persegi panjang, sebuah **pertanyaan** belah ketupat, dan **panah** yang
menghubungkan mereka:

```flowchart
N a oval 0 0 Awal atau akhir
N b action 1 0 Sebuah aksi
N c decision 2 0 Sebuah pertanyaan?
E a b
E b c
```

Di kertas kamu akan menggambar oval, persegi panjang, dan belah ketupat yang sama
dengan tangan. Dua-duanya boleh.

## Contoh yang dikerjakan: membuat sandwich

Sebuah flowchart untuk "membuat sandwich selai kacang dan selai buah":

```flowchart
N s oval 0 0 Mulai
N a action 1 0 Ambil dua lembar roti
N b action 2 0 Letakkan datar di atas piring
N c action 3 0 Oleskan selai kacang|di atas irisan 1
N d action 4 0 Oleskan selai di atas irisan 2
N e action 5 0 Letakkan irisan 2|di atas irisan 1
N f oval 6 0 Selesai
E s a
E a b
E b c
E c d
E d e
E e f
```

Baca dari atas ke bawah. Setiap panah berarti *sekarang lakukan ini*. Tidak ada
pertanyaan di sini — setiap langkah terjadi, berurutan, setiap saat. Seluruhnya
membentuk satu garis lurus ke bawah halaman.

## Membacakan flowchart dengan suara keras

Tes yang bagus adalah membacakan flowchart dengan suara keras sambil menelusuri
panahnya dengan jari. Untuk flowchart sandwich:

> *Mulai. Ambil dua lembar roti. Lalu letakkan datar di atas piring.
> Lalu oleskan selai kacang di atas irisan 1. Lalu oleskan selai di atas irisan 2.
> Lalu letakkan irisan 2 di atas irisan 1. Selesai.*

Jika terdengar alami saat dibaca keras, flowchart-nya mungkin sudah benar. Jika
terdengar seperti ada yang hilang, kemungkinan memang ada yang hilang.

## Flowchart dengan pertanyaan

Pertanyaan ya/tidak menggunakan belah ketupat. Dua panah keluar darinya — satu berlabel
`ya`, satu `tidak` — mengarah ke aksi yang berbeda, dan setelahnya kedua
jalur biasanya bergabung kembali.

Sebuah flowchart untuk "haruskah saya membawa payung?":

```flowchart
N s oval 0 1 Mulai
N q decision 1 1 Apakah hujan?
N up action 2 0 Ambil payung
N lv action 2 2 Tinggalkan payung
N w oval 3 1 Berjalan ke sekolah
E s q
E q up label=ya
E q lv label=tidak
E up w
E lv w
```

Sekarang ada dua jalur yang mungkin. Suatu hari program menjalankan sisi kiri, hari lain sisi kanan. Pertanyaannya yang menentukan mana.

::: try-this
Di atas kertas, gambar flowchart untuk *perlukah saya mengisi daya ponsel malam ini?*
dengan satu belah ketupat. Pertanyaannya adalah "apakah baterainya di bawah setengah?".
Dua hasilnya adalah "colokkan charger" dan "biarkan di meja". Keduanya
bergabung kembali di "pergi tidur".
:::

## Flowchart dengan loop

Bentuk flowchart ketiga adalah **melakukan hal yang sama berulang-ulang** sampai
sesuatu berubah. Dalam flowchart, itu adalah panah yang menunjuk *kembali* ke
langkah yang sudah kamu lewati.

Sebuah flowchart untuk "cuci piring kotor":

```flowchart
N s oval 0 1 Mulai
N q decision 1 1 Apakah ada|piring kotor?
N d oval 1 2 Selesai
N w action 2 1 Cuci satu piring
E s q
E q d label=tidak
E q w label=ya
E w q route=back
```

Bacakan dengan suara keras:

> *Mulai. Apakah ada piring kotor? Jika tidak, selesai. Jika ya, cuci satu
> piring. Lalu kembali ke atas dan tanyakan pertanyaannya lagi.*

Setiap loop punya dua bagian: sebuah **pertanyaan** (kapan kita berhenti?) dan sebuah
**aksi** (apa yang kita lakukan setiap kali?). Jika kamu tidak bisa mengucapkan keduanya dengan keras, itu
belum selesai.

## Kapan TIDAK menggunakan flowchart

Flowchart adalah alat untuk berpikir, bukan aturan. Program tiga baris
tidak membutuhkannya. Program dengan sepuluh atau dua puluh langkah biasanya sebanding dengan waktu
yang dibutuhkan untuk menggambarnya.

Aturan bagus untuk sekarang: jika kamu tidak bisa membayangkan seluruh program dalam kepalamu
sekaligus, gambar flowchart dulu.

## Pekerjaan Rumah

Pekerjaan rumah di atas kertas, tidak perlu komputer. Sobek halaman dari buku catatan lama
jika perlu.

::: homework
### Soal 1 — Sikat gigi

Gambar flowchart untuk rutinitas sikat gigi pagi. Gunakan hanya
aksi (persegi panjang) — tidak ada pertanyaan, tidak ada loop. Lima hingga tujuh langkah sudah
tepat. Mulai dari *ambil sikat gigi* dan akhiri dengan *kembalikan sikat gigi*.

### Soal 2 — Apa yang akan ditonton

Gambar flowchart untuk *pilih sesuatu untuk ditonton*. Sertakan tepat satu
belah ketupat dengan pertanyaan *sudahkah saya menonton episode ini sebelumnya?*. Jika ya,
loop kembali dan pilih lagi. Jika tidak, akhiri dengan *tekan play*.

### Soal 3 — Apa yang akan dipakai

Gambar flowchart untuk *putuskan apa yang akan dipakai hari ini*. Sertakan setidaknya
dua belah ketupat. Pertanyaan yang disarankan: *apakah dingin?* dan *apakah hujan?*.
Setiap pertanyaan mengarah ke aksi yang berbeda (atau sepasang aksi). Di
akhir, jalur-jalur bergabung kembali dan berakhir dengan *kenakan dan pergi*.

### Tantangan — Loop dengan penghitung

Gambar flowchart untuk *lakukan sepuluh push-up*. Harus menggunakan loop — sebuah
panah yang menunjuk kembali ke langkah sebelumnya — dan berhenti setelah tepat sepuluh,
bukan sembilan dan bukan sebelas. Petunjuk: kamu akan membutuhkan angka yang naik satu
setiap kali dan pertanyaan yang memeriksa apakah sudah mencapai sepuluh.
:::

Bingung atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](02-solving-on-paper-solutions.html).
