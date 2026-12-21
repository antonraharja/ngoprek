# 01. Apa itu program

**Program** adalah daftar instruksi yang diikuti komputer persis seperti
tertulis. Komputer tidak menebak maksudmu. Kalau ada langkah yang kurang
atau salah tempat, komputer tetap melakukan tepat apa yang tertulis di
daftar.

Bab ini tidak membutuhkan komputer. Isinya gagasan yang menjadi dasar
semua bab berikutnya: apa yang dikerjakan program, tiga pola yang
menyusun semua program, cara menjalankan program dengan tangan, dan
bagaimana teks yang kamu tulis menjadi sesuatu yang bisa dijalankan
komputer.

## Instruksi itu persis

Minta temanmu "buatkan secangkir teh" dan kamu akan mendapat teh.
Temanmu melengkapi semua yang tidak kamu katakan: ambil cangkir yang
bersih, didihkan airnya dulu, jangan tuang airnya ke meja. Komputer
tidak melengkapi apa pun.

Ini instruksi membuat teh yang ditulis seperti yang dibutuhkan komputer:

    masukkan kantong teh ke cangkir
    tuang air ke cangkir
    didihkan air
    tunggu tiga menit

Orang yang membaca ini akan melihat bahwa airnya dituang sebelum
didihkan, lalu menukar kedua baris itu tanpa berpikir. Komputer
menuang air dingin, lalu mendidihkan sisa air di ketel, dan hasilnya
teh dingin. Komputer melakukan tepat apa yang tertulis di daftar.
Kesalahannya ada di daftar itu.

Dua fakta lain tentang komputer menentukan cara program ditulis:

- **Setiap langkahnya sangat kecil.** Prosesor bisa menjumlahkan dua
  angka, membandingkan dua angka, menyalin angka dari satu tempat ke
  tempat lain, dan melompat ke instruksi lain. Semua yang lain, dari
  menampilkan gambar sampai memutar video, disusun dari jutaan langkah
  kecil seperti ini.
- **Langkahnya sangat cepat.** Prosesor modern mengerjakan miliaran
  langkah setiap detik. Karena itulah program bisa mengerjakan begitu
  banyak hal walaupun setiap langkahnya kecil sekali.

Memprogram sebagian besar adalah pekerjaan memecah tugas menjadi
langkah-langkah yang cukup kecil dan cukup persis untuk komputer.
Bahasa pemrograman seperti C++ membuatmu bisa menulis langkah-langkah
itu dalam bentuk yang lebih mudah bagi manusia daripada instruksi
prosesor sendiri, tetapi tetap persis.

## Input, kerja, output

Kebanyakan program punya kerangka yang sama:

1. Ambil **input**: ketikan keyboard, file, sensor, klik.
2. Lakukan **kerja** dengan input itu.
3. Hasilkan **output**: teks, gambar, suara, file yang disimpan.

| Program | Input | Kerja | Output |
|---|---|---|---|
| Kalkulator | dua angka dan `+` | menjumlahkannya | hasil penjumlahan |
| Pemeriksa ejaan | sebuah teks | membandingkan setiap kata dengan kamus | kata yang tidak ditemukan |
| Game | tombol yang ditekan | menggerakkan pemain, memeriksa tabrakan | gambar berikutnya |

Saat merencanakan program, mulailah dengan menuliskan ketiga hal ini.

Menuliskannya lebih dulu memberi tahu apa yang harus diberikan kepada
program dan apa yang harus dihasilkannya, sebelum kamu memikirkan
caranya. Ini juga menangkap rencana yang tidak mungkin berhasil.
Program yang diminta menampilkan nilai rata-rata seorang siswa
membutuhkan nilai-nilainya sebagai input. Kalau kamu sadar bahwa tidak
ada yang memberikan nilai-nilai itu, rencananya kurang satu langkah,
dan jauh lebih murah melihatnya di kertas daripada setelah satu jam
menulis kode.

Beberapa program mengulang kerangka ini berkali-kali. Game mengambil
tombol yang ditekan, menghitung posisi baru semua benda, lalu
menggambar gambar berikutnya, sekitar enam puluh kali setiap detik,
sampai kamu keluar. Setiap putaran adalah input, kerja, output.

Sebagian input dan output tidak diketik atau dilihat oleh manusia.
Program bisa membaca file yang ditulis program lain, atau menyimpan
file yang nanti dibaca program lain. Program-program pertama di buku
ini mencetak teks di **terminal**, jendela tempat kamu mengetik perintah
(Bab 2 menyiapkannya), dan mulai Bagian 2 program itu juga membaca apa
yang kamu ketik.

::: try-this
Pilih satu aplikasi di HP-mu. Tuliskan input, kerja, dan output-nya.
Lalu pilih satu tombol di aplikasi itu dan lakukan hal yang sama untuk
tombol itu saja.
:::

## Tiga bahan dasar

Kerja di bagian tengah disusun dari tiga pola:

- **Urutan**: lakukan ini, lalu itu.
- **Keputusan**: kalau sesuatu benar lakukan satu hal, kalau tidak
  lakukan hal lain.
- **Pengulangan**: lakukan sesuatu lagi selama sebuah kondisi terpenuhi.

Setiap program yang akan kamu tulis di buku ini, dan setiap program di
komputermu, tersusun dari ketiga pola ini yang diletakkan di dalam satu
sama lain. Keputusan bisa berisi urutan. Pengulangan bisa berisi
keputusan. Tidak ada pola keempat yang perlu dipelajari.

### Urutan

Urutan adalah daftar langkah yang dikerjakan berurutan, masing-masing
satu kali. Instruksi membuat teh di atas adalah urutan, dan instruksi
itu menunjukkan kenapa urutannya penting: empat langkah yang sama dalam
urutan lain memberi hasil yang lain.

### Keputusan

Keputusan mengajukan pertanyaan yang jawabannya ya atau tidak, lalu
memilih apa yang dikerjakan berikutnya berdasarkan jawaban itu.
Flowchart menggambarkannya sebagai belah ketupat. Di flowchart, oval
adalah awal dan akhir, kotak adalah tindakan, dan belah ketupat adalah
pertanyaan:

```flowchart
N start oval 0 1 Mulai
N rain decision 1 1 Apakah|hujan?
N umb action 2 2 Bawa|payung
N walk action 3 1 Jalan ke sekolah
N done oval 4 1 Selesai
E start rain
E rain walk label=tidak
E rain umb label=ya
E umb walk route=down
E walk done
```

Kedua jalur berakhir di "Jalan ke sekolah". Keputusan tidak harus
menuju dua akhir yang berbeda. Sering kali satu jalur hanya menambah
satu langkah, lalu kedua jalur bertemu lagi.

Pertanyaannya harus punya jawaban yang jelas pada saat diajukan.
"Apakah hujan?" itu jelas. "Apakah nanti akan hujan?" tidak, karena
tidak ada apa pun di dalam program yang bisa mengetahuinya. Saat kamu
menulis keputusan, tanyakan pada dirimu fakta apa yang dimiliki program
untuk menjawab pertanyaan itu.

### Pengulangan

Pengulangan mengerjakan beberapa langkah lagi, dan setiap kali
mengajukan pertanyaan untuk memutuskan apakah akan lanjut. Pertanyaan
itu penting. Kalau jawabannya tidak pernah berubah, langkah-langkahnya
berulang selamanya, dan programnya tidak pernah selesai.

### Ketiganya bersama

Flowchart ini adalah permainan tebak angka:

```flowchart
N start oval 0 1 Mulai
N pick action 1 1 Pilih angka rahasia
N ask action 2 1 Minta tebakan
N same decision 3 1 Tebakannya|benar?
N hint action 4 1 Katakan "terlalu besar"|atau "terlalu kecil"
N win action 3 2 Katakan|"benar"
N done oval 4 2 Selesai
E start pick
E pick ask
E ask same
E same win label=ya
E same hint label=tidak
E hint ask route=back
E win done
```

Langkah-langkah dari atas ke bawah adalah urutan. Belah ketupat adalah
keputusan. Panah yang kembali ke atas adalah pengulangan, yang biasanya
disebut **loop**.

Setiap kali pemain salah menebak, permainan berputar sekali lagi di
loop itu. Setiap putaran ada yang berubah: pemain mendapat petunjuk,
jadi tebakan berikutnya lebih baik. Satu-satunya jalan keluar dari loop
adalah lewat sisi "ya" dari belah ketupat.

Rencana yang sama bisa ditulis sebagai **pseudocode**, yaitu bahasa biasa
yang disusun seperti kode:

    pilih angka rahasia
    ulangi:
        minta tebakan
        kalau tebakan sama dengan angka rahasia:
            katakan "benar" dan berhenti
        kalau tidak:
            katakan "terlalu besar" atau "terlalu kecil"

Indentasi, yaitu spasi di awal baris, menunjukkan bagian mana milik
bagian mana. Semua yang menjorok di bawah `ulangi:` diulang. Baris di
bawah `kalau tidak:` hanya terjadi kalau tebakannya salah. Pseudocode
tidak punya aturan baku, tetapi menjaga susunan ini membuatnya mudah
diubah menjadi C++ nanti, karena kode C++ disusun dengan cara yang sama.

Flowchart bagus untuk melihat bentuk sebuah rencana. Pseudocode lebih
cepat ditulis dan lebih dekat ke kode sungguhan. Buku ini memakai
keduanya.

Kamu akan menulis permainan ini dalam C++ di akhir Bagian 3.

## Nilai yang punya nama

Program harus mengingat sesuatu selama bekerja: angka rahasia, tebakan
terakhir, total sementara. Di pseudocode kamu memberi setiap nilai
sebuah **nama** dan menulis `nama = nilai` untuk menyimpannya:

    total = 0
    tambahkan 5 ke total
    total = 2

Setelah baris pertama `total` berisi 0, setelah baris kedua berisi 5,
dan setelah baris ketiga berisi 2. Satu nama menyimpan satu nilai pada
satu waktu. Menyimpan nilai baru menggantikan nilai lama, dan nilai
lama itu hilang.

Baca `=` sebagai "simpan", bukan "sama dengan". `total = 2` adalah
perintah: taruh 2 di `total`. Baris itu tidak menyatakan bahwa `total`
dan 2 tadinya sama.

Nama-nama inilah yang membuat penelusuran bisa dilakukan, seperti yang
ditunjukkan bagian berikutnya. Di C++ nilai bernama ini disebut
**variabel**, dan Bab 5 menunjukkan cara membuatnya.

::: try-this
Kembali ke pseudocode permainan tebak angka tadi dan ubah supaya pemain
hanya mendapat lima tebakan. Pakai nilai bernama untuk menghitung
tebakannya. Baris apa yang kamu tambahkan, dan di mana letaknya?
:::

## Menelusuri program

**Menelusuri** (*tracing*) berarti menjalankan program dengan tangan. Kamu
membuat tabel berisi nilai-nilainya dan memperbaruinya selangkah demi
selangkah. Ambil pseudocode ini:

    total = 0
    number = 1
    selama number paling banyak 3:
        tambahkan number ke total
        tambahkan 1 ke number
    tampilkan total

| Langkah | `number` | `total` | Apakah `number` paling banyak 3? |
|---|---|---|---|
| awal | 1 | 0 | ya |
| setelah putaran 1 | 2 | 1 | ya |
| setelah putaran 2 | 3 | 3 | ya |
| setelah putaran 3 | 4 | 6 | tidak, berhenti |

Hasil yang ditampilkan adalah 6. Menelusuri itu lambat, tetapi bisa
menemukan kesalahan yang tidak terlihat kalau kamu hanya memandangi
kodenya. Saat sebuah program memberi jawaban yang salah, telusuri.

Beberapa aturan membuat penelusuran bisa diandalkan:

- **Satu kolom untuk setiap nama**, ditambah satu kolom untuk
  pertanyaan yang diajukan loop.
- **Satu baris awal, lalu satu baris untuk setiap putaran loop.**
  Baris awal berisi nilai-nilai sebelum loop dimulai. Untuk setiap
  putaran, tulis nilai-nilainya seperti di akhir putaran itu, lalu
  jawab pertanyaannya dengan nilai-nilai itu.
- **Kerjakan tepat apa yang tertulis di baris itu**, sesuai urutan
  tulisannya, walaupun kamu merasa tahu apa maksud sebenarnya. Komputer
  juga tidak tahu apa maksud sebenarnya.

### Penelusuran yang menemukan kesalahan

Rencana di atas dimaksudkan untuk menjumlahkan 1 + 2 + 3. Misalkan
rencana itu ditulis dengan pertanyaan yang berbeda:

    total = 0
    number = 1
    selama number kurang dari 3:
        tambahkan number ke total
        tambahkan 1 ke number
    tampilkan total

| Langkah | `number` | `total` | Apakah `number` kurang dari 3? |
|---|---|---|---|
| awal | 1 | 0 | ya |
| setelah putaran 1 | 2 | 1 | ya |
| setelah putaran 2 | 3 | 3 | tidak, berhenti |

Hasilnya 3, bukan 6. Loop-nya berhenti satu putaran terlalu cepat,
karena 3 tidak kurang dari 3. Saat membaca baris "selama number kurang
dari 3", mudah sekali percaya bahwa rencananya sudah benar. Tabelnya
menunjukkan baris persis di mana loop berhenti terlalu cepat.

Ini kesalahan paling umum dalam loop, dan kesalahan ini punya nama:
**off-by-one error**. Loop berjalan satu kali terlalu banyak atau satu
kali terlalu sedikit. "Paling banyak" dan "kurang dari", atau "tidak
kurang dari" dan "lebih besar dari", berbeda tepat satu putaran. Saat hasil
sebuah loop sedikit meleset, periksa pertanyaannya lebih dulu.

::: try-this
Telusuri lagi versi pertama dengan "selama number paling banyak 5". Apa
yang ditampilkannya? Sebelum menelusuri, tebak jawabannya. Apakah
tebakanmu benar?
:::

## Dari source code ke program yang berjalan

Prosesor hanya mengerti kode mesin, yang berupa angka. Manusia menulis
**source code**, yang berupa teks. Harus ada yang menerjemahkan.

Di C++ itu dikerjakan oleh **compiler**:

```flowchart
N src action 0 1 Kamu menulis hello.cpp
N comp action 1 1 Compiler membacanya
N ok decision 2 1 Kodenya|valid?
N err action 3 1 Pesan error,|kamu perbaiki file-nya
N exe action 2 2 Program|hello
N run action 3 2 Kamu menjalankannya
E src comp
E comp ok
E ok exe label=ya
E ok err label=tidak
E err comp route=back
E exe run
```

Compiler membaca seluruh source file dan memeriksa bahwa file itu
mengikuti aturan C++. Kalau ya, compiler menulis file baru, yaitu
**program** (disebut juga **executable**), yang berisi kode mesin untuk
prosesormu. Kalau tidak, compiler tidak menulis program. Sebagai
gantinya compiler mencetak pesan error yang menyebutkan di mana
aturannya dilanggar.

Program adalah file yang terpisah dari source code. Setelah program itu
ada, kamu bisa menjalankannya sesering yang kamu mau tanpa compiler dan
tanpa source file. Begitulah program biasanya dibagikan: kamu mengunduh
programnya, bukan source-nya.

Ada dua akibat yang penting sejak hari pertama:

- **Compile dulu, baru jalankan.** Setelah mengubah source file, kamu
  harus meng-compile lagi. Kalau tidak, yang kamu jalankan adalah program
  lama.
- **Compiler memeriksa pekerjaanmu lebih dulu.** Banyak kesalahan
  dilaporkan sebelum programnya pernah berjalan. Pesan error adalah cara
  compiler memberi tahu di mana kamu harus melihat.

Compiler memeriksa aturan bahasa, bukan niatmu. Kalau source-nya
menyuruh menjumlahkan padahal maksudmu mengalikan, program mengikuti
source-nya, dan jawabannya salah. Kesalahan seperti ini disebut
**bug**. Bug ditemukan dengan menjalankan program, membandingkan
output-nya dengan yang kamu harapkan, dan menelusurinya. Bab 4
menunjukkan kedua jenis kesalahan itu.

Kode mesin bergantung pada prosesor dan sistem operasi. Program yang
di-compile di PC Linux tidak berjalan sebagai program Windows (di luar
WSL, yang dipasang di Bab 2) atau di HP. Source code yang sama bisa
di-compile ulang di masing-masing tempat itu, dan itu salah satu alasan
untuk menyimpan source-nya.

### Bahasa yang di-compile dan yang diinterpretasi

Beberapa bahasa, seperti Python, melewatkan langkah compile yang
terpisah. Sebuah program yang disebut **interpreter** membaca source
code-mu dan langsung menjalankannya. Tidak ada file program yang
dibagikan; kamu membagikan source-nya, dan orang lain juga membutuhkan
interpreter-nya.

| | Di-compile (C++) | Diinterpretasi (Python) |
|---|---|---|
| Sebelum dijalankan | compile source menjadi program | tidak ada |
| Pelanggaran aturan ditemukan | saat compile, sebelum dijalankan | sebagian saat mulai, sisanya saat program sampai di baris itu |
| Yang dibagikan | file program | source file |
| Kecepatan | cepat, pekerjaan menerjemahkan sudah selesai | biasanya lebih lambat |

Meng-compile lebih dulu adalah salah satu alasan program C++ berjalan
cepat. Itu juga sebabnya C++ dipakai di tempat yang mementingkan
kecepatan: game, browser, database, dan program yang mengendalikan
mesin.

## Arti "C++20"

C++ didefinisikan oleh sebuah dokumen yang disebut **standar**. Sejak
C++11 versi baru terbit setiap tiga tahun, dan angkanya adalah tahunnya:
C++11, C++14, C++17, C++20, C++23, dan yang terbaru, C++26. Versi yang lebih baru menambah fitur
dan mempertahankan hampir semua yang lama. Buku ini memakai C++20.

Bahasanya lebih tua daripada standarnya. Bjarne Stroustrup memulainya
pada tahun 1979 sebagai perluasan dari bahasa yang lebih tua, C, dan
nama C++ dipakai sejak 1983. Standar pertamanya adalah C++98. C++11
mengubah bahasa ini begitu banyak sehingga orang menyebut "C++ modern"
untuk kode yang ditulis dengan gaya itu atau yang lebih baru.

Compiler mengikuti satu versi standar pada satu waktu. Karena itulah
setiap perintah compile di buku ini berisi `-std=c++20`: opsi itu
menyuruh compiler mengikuti C++20 dan menerima fitur-fiturnya.

Kode yang kamu temukan di internet mungkin ditulis untuk versi yang jauh
lebih lama. Biasanya kode itu masih bisa di-compile, tetapi sering lebih
panjang dan lebih mudah salah. Kalau sebuah buku atau situs web
menunjukkan cara yang sangat berbeda untuk sesuatu yang juga dikerjakan
buku ini, periksa tanggalnya.

## PR

PR ini dikerjakan di kertas.

::: homework
### Soal 1 — Input, kerja, output

Tulis input, kerja, dan output untuk: mesin penjual otomatis, pemutar
musik, dan halaman login.

### Soal 2 — Telusuri

Telusuri pseudocode ini dengan tabel. Apa yang ditampilkannya?

    a = 10
    b = 0
    selama a lebih besar dari 4:
        kurangi a dengan 2
        tambahkan a ke b
    tampilkan b

### Soal 3 — Mesin tiket

Tiket bioskop harganya 40000. Anak di bawah 12 tahun membayar setengahnya.
Pada hari Senin semua orang membayar 5000 lebih murah dari harga biasanya.
Tulis pseudocode yang menanyakan umur dan hari, lalu menampilkan harganya.

### Tantangan — Cari yang terbesar

Kamu diberi setumpuk kartu bernomor dan hanya boleh melihat satu kartu
setiap kali. Tulis pseudocode yang mencari angka terbesar. Telusuri dengan
4, 9, 2, lalu dengan -5, -3.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](01-what-a-program-is-solutions.html).
