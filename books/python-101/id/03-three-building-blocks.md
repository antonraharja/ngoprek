# 03. Tiga blok bangunan

Bab sebelumnya menunjukkan kepadamu flowchart dengan aksi, pertanyaan,
dan loop. Bab ini memperbesar tampilan dan memberi tiga pola tersebut
nama resminya. Begitu kamu bisa melihatnya, kamu akan menemukannya
di setiap program dalam sisa buku ini.

Program langkah-demi-langkah apa pun bisa dibangun dari tiga pola ini.
Bahasa pemrograman menambahkan alat di atasnya, misalnya fungsi
(Bab 21), yang memberi nama pada sekelompok langkah. Alat-alat itu
membantumu mengatur tiga pola tersebut; mereka tidak menggantikannya.

## Tiga polanya

Namanya adalah:

1. **Urutan (sequence)** — lakukan ini, lalu ini, lalu ini.
2. **Keputusan (decision)** — jika sesuatu benar, lakukan A; jika tidak, lakukan B.
3. **Pengulangan (repetition)** — lakukan sesuatu berulang-ulang sampai kondisi
   mengatakan berhenti.

Itu seluruh daftarnya. Baca ulang. Sisa bab menunjukkan
seperti apa masing-masing, dengan contoh sehari-hari.

## 1. Urutan

Urutan adalah daftar aksi yang berurutan. Flowchart adalah
garis lurus ke bawah halaman; setiap kotak terjadi sekali.

```flowchart
N start oval 0 0 Mulai
N a action 1 0 Masukkan roti ke pemanggang
N b action 2 0 Tekan tuas ke bawah
N c action 3 0 Tunggu dua menit
N d action 4 0 Keluarkan rotinya
N done oval 5 0 Selesai
E start a
E a b
E b c
E c d
E d done
```

Kamu menggunakan urutan dalam flowchart sikat gigi di Bab 2.
Ini adalah pola paling sederhana dan paling mudah untuk ditulis. Ini juga
satu-satunya pola dalam proyek kode pertama buku ini, Banner Nama di
Bagian 2. Banner itu adalah **ASCII art**: gambar yang dibuat dari
karakter **ASCII**, yaitu kumpulan karakter dasar di keyboard: huruf,
angka, dan simbol seperti `+`, `-` dan `|`. Banner itu tidak lain
hanyalah urutan panjang panggilan `print`, satu baris gambar untuk
setiap panggilan.

**Kamu akan menulis ini dalam kode di Bab 7.** Urutan dalam Python
hanyalah satu baris setelah baris lainnya:

```python
print("Put bread in toaster")
print("Push the lever down")
print("Wait two minutes")
print("Take the bread out")
```

Itu benar-benar flowchart urutan yang dituliskan.

## 2. Keputusan

Keputusan mengajukan pertanyaan ya/tidak dan menjalankan aksi yang berbeda
tergantung pada jawabannya. Flowchart menggunakan belah ketupat dengan dua
panah keluar darinya.

```flowchart
N start oval 0 1 Mulai
N q decision 1 1 Apakah pintu terkunci?
N key action 2 0 Cari kuncinya
N open action 2 2 Buka pintunya
N unlock action 3 0 Buka kuncinya
N walk oval 4 1 Berjalan masuk
E start q
E q key label=ya
E q open label=tidak
E key unlock
E unlock walk
E open walk
```

Keputusanlah yang membuat program bisa bereaksi. Tanpa keputusan, sebuah
program berjalan dengan cara yang sama setiap kali, tidak peduli apa yang terjadi. Tambahkan
satu keputusan dan program bisa mengambil jalur yang berbeda di hari yang berbeda.

Kamu menggunakan keputusan dalam pekerjaan rumah apa-yang-akan-ditonton dan apa-yang-akan-dipakai.
Program nyata menggunakannya untuk setiap jenis "if". *Jika skor pemain
lebih dari 100, beri mereka bonus. Jika file tidak
ada, buat file-nya. Jika pemain mencapai koin, tambah 1 ke skor.*

**Kamu akan menulis ini dalam kode di Bab 16.** Keputusan dalam Python
terlihat seperti ini:

```python
if door_is_locked:
    find_the_key()
    unlock_it()
else:
    open_it()
```

Nama yang diikuti `()`, seperti `find_the_key()`, adalah langkah yang
didefinisikan di tempat lain (fungsi, Bab 21); bacalah sebagai bahasa
Inggris biasa. Bentuk yang sama: pertanyaan di atas, dua jalur,
bergabung di akhir.

## 3. Pengulangan

Pengulangan adalah melakukan jenis hal yang sama berulang-ulang sampai sebuah
kondisi mengatakan berhenti. Flowchart menggunakan panah yang menunjuk *kembali* ke
langkah yang sudah kamu lewati.

```flowchart
N start oval 0 1 Mulai
N setc action 1 1 Set penghitung ke 0
N q decision 2 1 Apakah penghitung 10?
N done oval 2 2 Selesai
N push action 3 1 Lakukan satu push-up
N addc action 4 1 Tambah 1 ke penghitung
E start setc
E setc q
E q done label=ya
E q push label=tidak
E push addc
E addc q route=back
```

Setiap loop punya bagian yang sama:

- sebuah **kondisi awal** (penghitung bernilai 0),
- sebuah **pertanyaan** (apakah penghitung 10?),
- **pekerjaan yang dilakukan setiap putaran** (lakukan push-up),
- sesuatu yang **bergerak menuju berhenti** (tambah 1 ke penghitung).

Jika sebuah loop tidak punya bagian *bergerak menuju berhenti*, ia tidak pernah
berakhir. Itu adalah bug yang disebut **infinite loop**, dan itu adalah bug yang paling
umum dalam program awal. Jika programmu tampak membeku, kemungkinan kamu
membuat infinite loop. Begitu kamu menjalankan program di komputer, kamu bisa
menghentikan program yang macet dengan **Ctrl + C**; Bab 15 menunjukkan
caranya.

Kamu menggunakan pengulangan dalam tantangan push-up di Bab 2. Program
nyata menggunakan loop untuk *melewati setiap item dalam list, menggambar setiap
frame animasi, meminta pengguna lagi sampai mereka mengetik jawaban yang valid*.

**Kamu akan menulis ini dalam kode di Bab 18.** Loop dalam Python terlihat
seperti ini:

```python
for i in range(1, 11):
    print("Push-up " + str(i))
```

`range(1, 11)` menghitung dari 1 sampai 10; Bab 4 menjelaskan mengapa
angka keduanya 11. Sepuluh baris keluaran dari dua baris kode. Loop adalah cara
program melakukan pekerjaan yang terlalu besar untuk ditulis dengan tangan.

## Mencampur ketiganya

Program nyata adalah tiga pola yang saling bersusun:
urutan yang berisi keputusan, keputusan yang berisi loop, loop yang berisi
loop lainnya. Permainan Tebak Angka dari Bagian 4 punya ketiganya:

- Seluruh program adalah sebuah **urutan**: pilih angka, lalu bermain,
  lalu sebutkan berapa kali tebakan yang dibutuhkan.
- Bagian *bermain* adalah sebuah **loop**: minta tebakan sampai salah satu
  benar.
- Setiap putaran loop punya sebuah **keputusan**: apakah tebakannya terlalu
  tinggi, terlalu rendah, atau benar?

Begitu kamu bisa menemukan tiga pola itu, kamu bisa membaca program apa saja dengan
bertanya, di setiap baris, *yang mana ini?*. Sebagian besar baris adalah urutan.
Baris dengan `if` adalah bagian atas keputusan. Baris dengan `while` atau
`for` adalah bagian atas loop (`while` adalah kata loop Python yang lain,
Bab 18). Itulah sebagian besar isi pemrograman.

::: try-this
Di atas kertas, buat sketsa flowchart satu halaman untuk *mainkan satu putaran batu,
gunting, kertas melawan komputer*. Coba gunakan setidaknya satu dari
setiap pola: urutan langkah-langkah untuk mengatur permainan, keputusan untuk
membandingkan dua pilihan, dan (opsional) loop jika kamu ingin bermain
lebih dari satu putaran.
:::

## Pekerjaan Rumah

Masih kertas — kamu baru meng-install Python di Bagian 2.

::: homework
### Soal 1 — Temukan polanya

Untuk setiap skenario, tuliskan **pola mana dari ketiganya** yang
merupakan pola utama. (Beberapa menggunakan lebih dari satu — sebutkan yang paling penting.)

1. Menghitung kelereng dalam toples.
2. Memutuskan apakah kamu bisa membeli game baru.
3. Mengikuti resep tanpa pilihan di dalamnya.
4. Meminta pengguna memasukkan angka sampai mereka mengetik yang valid.
5. Mencetak setiap nama dalam daftar kelas.

### Soal 2 — Hanya urutan

Gambar flowchart untuk *buat semangkuk sereal* menggunakan **hanya** urutan
(tidak ada belah ketupat, tidak ada loop). Lima hingga tujuh kotak.

### Soal 3 — Urutan dan keputusan

Gambar flowchart untuk *pergi tidur* dengan tepat satu keputusan. Pertanyaannya adalah
*apakah ini malam sekolah?*. Jika ya, tambahkan langkah ekstra
(*atur alarm*). Jika tidak, lewati. Kedua jalur berakhir di *matikan
lampu*.

### Tantangan — Ketiga pola

Gambar flowchart untuk *beri makan hewan peliharaan*. Program harus mengandung ketiga
pola:

- **Urutan:** isi mangkuk makanan, lalu isi mangkuk air, lalu
  panggil hewan peliharaan.
- **Loop:** terus memanggil sampai hewan peliharaan datang *atau* sampai kamu sudah
  memanggil lima kali (menyerah setelah lima).
- **Keputusan:** jika hewan peliharaan memang datang, beri hadiah. Jika tidak,
  simpan makanannya.

Beri label setiap pola pada flowchart-mu sehingga pembaca bisa melihat di mana ia
dimulai.
:::

Bingung atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](03-three-building-blocks-solutions.html).
