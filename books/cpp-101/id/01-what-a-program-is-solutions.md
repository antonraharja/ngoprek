# 01. Apa itu program — Solusi PR

## Soal 1 — Input, kerja, output

**Cara memikirkannya.** Mulailah dari output, karena untuk itulah
program itu ada. Lalu tanyakan apa yang harus diberikan kepada program
supaya bisa menghasilkannya: itulah input-nya. Kerjanya adalah apa pun
yang mengubah yang satu menjadi yang lain. Kalau kamu tidak bisa
menjelaskan bagaimana output didapat dari input, ada yang kurang di
salah satu kolom.

| Program | Input | Kerja | Output |
|---|---|---|---|
| Mesin penjual otomatis | koin, sebuah tombol | membandingkan uang dengan harga, menghitung kembalian | minuman, kembalian |
| Pemutar musik | file lagu, tombol putar | men-decode file | suara |
| Halaman login | username dan password | mencari pengguna, membandingkan password | halaman akun atau error |

Kata-katamu pasti berbeda. Pastikan tidak ada apa pun di output yang tidak
bisa dihasilkan dari input.

Mesin penjual otomatis juga membutuhkan harga setiap minuman. Harga itu
tidak diketik oleh pembeli, tetapi program tetap harus mendapatkannya
dari suatu tempat: seseorang sudah menyimpannya di mesin. Informasi
yang disimpan program, seperti harga atau daftar pengguna, juga
termasuk input. Hanya saja input itu datang dari tempat lain.

Halaman login menunjukkan bahwa output bisa berupa salah satu dari
beberapa hal. Kerjanya berisi keputusan: kalau password-nya cocok,
tampilkan halaman akun, kalau tidak, tampilkan error. Kalau kamu hanya
menulis "halaman akun", separuh dari apa yang dikerjakan program
terlewat.

**Kesalahan umum.**

- Menulis kerja sebagai output: "memeriksa password" adalah sesuatu
  yang dikerjakan program, bukan sesuatu yang dihasilkannya.
- Melupakan kasus error. Mesin penjual otomatis juga harus menangani
  uang yang kurang, dan halaman login harus menangani password yang
  salah.

## Soal 2 — Telusuri

**Cara memikirkannya.** Di dalam loop ada dua langkah, dan urutannya
penting: `a` berubah lebih dulu, lalu `a` yang baru ditambahkan ke `b`.
Setelah setiap putaran, ajukan lagi pertanyaannya dengan nilai `a` yang
baru.

| Langkah | `a` | `b` | Apakah `a` lebih besar dari 4? |
|---|---|---|---|
| awal | 10 | 0 | ya |
| setelah putaran 1 | 8 | 8 | ya |
| setelah putaran 2 | 6 | 14 | ya |
| setelah putaran 3 | 4 | 18 | tidak, berhenti |

Yang ditampilkan adalah **18**.

Periksa hasilnya dengan cara lain: nilai yang ditambahkan ke `b` adalah
8, 6, dan 4, dan 8 + 6 + 4 = 18.

**Penelusuran yang salah.** Ini penelusuran yang didapat seseorang yang
menambahkan `a` sebelum mengurangi, kebalikan dari yang tertulis di
pseudocode:

| Langkah | `a` | `b` | Apakah `a` lebih besar dari 4? |
|---|---|---|---|
| awal | 10 | 0 | ya |
| setelah putaran 1 | 8 | 10 | ya |
| setelah putaran 2 | 6 | 18 | ya |
| setelah putaran 3 | 4 | 24 | tidak, berhenti |

Hasilnya 24. Jumlah putarannya sama, jadi kesalahannya tidak terlihat
dari bentuk tabelnya. Hanya urutan kedua langkah itu yang berbeda.
Karena itulah penelusuran harus mengikuti baris-barisnya sesuai urutan
tulisannya.

**Kesalahan umum.**

- Menambahkan `a` yang lama. Pengurangan dikerjakan lebih dulu, jadi angka
  pertama yang ditambahkan adalah 8, bukan 10.
- Melakukan putaran keempat. 4 tidak lebih besar dari 4.

## Soal 3 — Mesin tiket

**Cara memikirkannya.** Ada dua keputusan yang terpisah, yaitu umur dan
hari. "Lebih murah dari harga biasanya" memberi tahu urutannya: hitung
harga biasanya lebih dulu.

    tanyakan umur
    tanyakan hari
    price = 40000
    kalau umur kurang dari 12:
        price = 20000
    kalau hari adalah Senin:
        kurangi price dengan 5000
    tampilkan price

Kedua baris "kalau", yang di C++ nanti ditulis dengan `if`, tidak
berada di dalam satu sama lain. Masing-masing selalu ditanyakan, apa
pun jawaban yang lain. Itulah yang membuat anak-anak pada hari Senin
mendapat kedua potongan.

Periksa keempat kasusnya. Dengan dua pertanyaan ya-atau-tidak ada tepat
empat kombinasi, jadi sebuah tabel bisa mencakup semuanya:

| Umur di bawah 12? | Senin? | `price` setelah aturan umur | `price` yang ditampilkan |
|---|---|---|---|
| tidak | tidak | 40000 | 40000 |
| ya | tidak | 20000 | 20000 |
| tidak | ya | 40000 | 35000 |
| ya | ya | 20000 | 15000 |

Periksa juga batas aturan umurnya. Anak berumur 12 tahun tidak "di
bawah 12", jadi membayar 40000. Kalau bioskop bermaksud anak 12 tahun
juga membayar setengah, pertanyaannya menjadi "paling banyak 12". Ini
jenis keputusan yang sama dengan "paling banyak" dan "kurang dari" di
contoh off-by-one di bab ini.

**Kesalahan umum.**

- Menulis aturan hari Senin sebagai "kalau tidak" dari aturan umur.
  Akibatnya, anak-anak tidak pernah mendapat potongan hari Senin.
- Menaruh aturan hari Senin sebelum aturan umur. `price = 20000` lalu
  menggantikan harga yang sudah dikurangi, sehingga anak membayar 20000
  pada hari Senin, bukan 15000.
- Menulis `price = 35000` untuk hari Senin, bukan mengurangi. Itu benar
  untuk orang dewasa dan salah untuk anak-anak, yang jadi membayar
  35000.

## Tantangan — Cari yang terbesar

**Cara memikirkannya.** Kamu hanya bisa mengingat satu hal: kartu terbesar
yang sudah terlihat sejauh ini. Setiap kartu baru bisa mengalahkannya atau
tidak.

    largest = kartu pertama
    selama masih ada kartu:
        ambil kartu berikutnya
        kalau kartu itu lebih besar dari largest:
            largest = kartu itu
    tampilkan largest

Dengan 4, 9, 2:

| Langkah | kartu | `largest` | Masih ada kartu? |
|---|---|---|---|
| awal | 4 | 4 | ya |
| putaran 1 | 9 | 9 | ya |
| putaran 2 | 2 | 9 | tidak, berhenti |

Dengan -5, -3:

| Langkah | kartu | `largest` | Masih ada kartu? |
|---|---|---|---|
| awal | -5 | -5 | ya |
| putaran 1 | -3 | -3 | tidak, berhenti |

Hasilnya 9, lalu -3.

**Percobaan yang salah.** Memulai dari 0 terasa wajar, karena hitungan
sering dimulai dari 0:

    largest = 0
    selama masih ada kartu:
        ambil kartu berikutnya
        kalau kartu itu lebih besar dari largest:
            largest = kartu itu
    tampilkan largest

| Langkah | kartu | `largest` | Masih ada kartu? |
|---|---|---|---|
| awal | | 0 | ya |
| putaran 1 | -5 | 0 | ya |
| putaran 2 | -3 | 0 | tidak, berhenti |

Hasilnya 0, angka yang tidak ada di kartu mana pun. Dengan 4, 9, 2
rencana yang sama menampilkan 9, yang benar. Rencana yang berhasil
untuk satu kumpulan input tetap bisa salah, dan kamu baru tahu dengan
mencoba input yang jenisnya berbeda. Bilangan negatif, satu kartu saja,
dan semua kartu sama adalah input yang bagus untuk dicoba.

**Kesalahan umum.**

- Memulai dengan `largest = 0`. Cara ini berhasil untuk tumpukan pertama
  dan gagal untuk yang kedua, karena tidak ada kartu yang mengalahkan 0.
  Mulailah dari kartu yang sebenarnya.
- Tidak memikirkan tumpukan kosong. Tanpa kartu, tidak ada kartu
  pertama dan tidak ada angka terbesar. Rencana yang lengkap menyebutkan
  apa yang dilakukan dalam kasus itu, misalnya "katakan bahwa
  tumpukannya kosong".

## Jawaban kotak Coba ini

Kotak Coba ini di bab-bab berikutnya dijawab dengan meng-compile dan
menjalankan program yang sudah diubah. Kotak di bab ini dikerjakan di
kertas, jadi berikut contoh jawabannya.

**Sebuah aplikasi dan sebuah tombol.** Aplikasi apa pun bisa dipakai.
Untuk pemutar musik, input-nya adalah lagu-lagu yang tersimpan di HP
dan ketukanmu, kerjanya adalah mencari lagu yang dipilih dan mengubah
file-nya menjadi suara, dan output-nya adalah suara serta judul lagu di
layar. Untuk tombol play saja, input-nya adalah satu ketukan dan lagu
yang sedang dipilih, kerjanya adalah memulai lagu itu, dan output-nya
adalah suara ditambah tombol yang berubah menjadi tombol pause. Satu
tombol adalah program kecil dengan garis besar yang sama seperti
seluruh aplikasinya.

**Lima tebakan.** Tambahkan nilai bernama `guesses` yang menghitung
tebakan, mulai dari 0, tambahkan 1 setiap kali ada tebakan, dan
berhenti saat hitungannya mencapai 5:

    pilih angka rahasia
    guesses = 0
    ulangi:
        minta tebakan
        tambahkan 1 ke guesses
        kalau tebakan sama dengan angka rahasia:
            katakan "benar" dan berhenti
        kalau tidak:
            katakan "terlalu besar" atau "terlalu kecil"
            kalau guesses sama dengan 5:
                katakan "tebakan habis" dan berhenti

Hitungannya hanya diperiksa di sisi "kalau tidak", jadi tebakan kelima
yang benar tetap menang.

**Paling banyak 5.** Loop-nya berjalan lima putaran dan menampilkan 15,
yaitu 1 + 2 + 3 + 4 + 5. Baris terakhir penelusurannya adalah `number`
6, `total` 15.
