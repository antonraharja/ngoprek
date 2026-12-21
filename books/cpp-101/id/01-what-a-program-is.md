# 01. Apa itu program

**Program** adalah daftar instruksi yang diikuti komputer persis seperti
tertulis. Komputer tidak menebak maksudmu. Kalau ada langkah yang kurang
atau salah tempat, komputer tetap melakukan tepat apa yang tertulis di
daftar.

Bab ini tidak membutuhkan komputer. Isinya gagasan yang menjadi dasar
semua bab berikutnya.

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

## Tiga bahan dasar

Kerja di bagian tengah disusun dari tiga pola:

- **Urutan**: lakukan ini, lalu itu.
- **Keputusan**: kalau sesuatu benar lakukan satu hal, kalau tidak
  lakukan hal lain.
- **Pengulangan**: lakukan sesuatu lagi selama sebuah kondisi terpenuhi.

Flowchart bisa menunjukkan ketiganya. Yang ini adalah permainan tebak
angka. Oval adalah awal dan akhir, kotak adalah tindakan, dan belah
ketupat adalah pertanyaan:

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

Rencana yang sama bisa ditulis sebagai **pseudocode**, yaitu bahasa biasa
yang disusun seperti kode:

    pilih angka rahasia
    ulangi:
        minta tebakan
        kalau tebakan sama dengan angka rahasia:
            katakan "benar" dan berhenti
        kalau tidak:
            katakan "terlalu besar" atau "terlalu kecil"

Kamu akan menulis permainan ini dalam C++ di akhir Bagian 3.

::: try-this
Ubah pseudocode-nya supaya pemain hanya mendapat lima tebakan. Baris apa
yang kamu tambahkan, dan di mana letaknya?
:::

## Menelusuri program

**Menelusuri** (*tracing*) berarti menjalankan program dengan tangan. Kamu
membuat tabel berisi nilai-nilainya dan memperbaruinya selangkah demi
selangkah. Ambil pseudocode ini:

    total = 0
    number = 1
    selama number paling besar 3:
        tambahkan number ke total
        tambahkan 1 ke number
    tampilkan total

| Langkah | `number` | `total` | Apakah `number` paling besar 3? |
|---|---|---|---|
| awal | 1 | 0 | ya |
| setelah putaran 1 | 2 | 1 | ya |
| setelah putaran 2 | 3 | 3 | ya |
| setelah putaran 3 | 4 | 6 | tidak, berhenti |

Hasil yang ditampilkan adalah 6. Menelusuri itu lambat, tetapi bisa
menemukan kesalahan yang tidak terlihat kalau kamu hanya memandangi
kodenya. Saat sebuah program memberi jawaban yang salah, telusuri.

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

Ada dua akibat yang penting sejak hari pertama:

- **Compile dulu, baru jalankan.** Setelah mengubah source file, kamu
  harus meng-compile lagi. Kalau tidak, yang kamu jalankan adalah program
  lama.
- **Compiler memeriksa pekerjaanmu lebih dulu.** Banyak kesalahan
  dilaporkan sebelum programnya pernah berjalan. Pesan error adalah cara
  compiler memberi tahu di mana kamu harus melihat.

Beberapa bahasa, seperti Python, melewatkan langkah compile yang terpisah
dan menerjemahkan sambil berjalan. Meng-compile lebih dulu adalah salah
satu alasan program C++ berjalan cepat.

## Arti "C++20"

C++ didefinisikan oleh sebuah dokumen yang disebut **standar**. Versi baru
terbit setiap tiga tahun, dan angkanya adalah tahunnya: C++11, C++14,
C++17, C++20, C++23. Versi yang lebih baru menambah fitur dan
mempertahankan hampir semua yang lama. Buku ini memakai C++20.

Kode yang kamu temukan di internet mungkin ditulis untuk versi yang jauh
lebih lama. Biasanya kode itu masih bisa di-compile, tetapi sering lebih
panjang dan lebih mudah salah.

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
