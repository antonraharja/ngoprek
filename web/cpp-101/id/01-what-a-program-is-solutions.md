# 01. Apa itu program — Solusi PR

## Soal 1 — Input, kerja, output

| Program | Input | Kerja | Output |
|---|---|---|---|
| Mesin penjual otomatis | koin, sebuah tombol | membandingkan uang dengan harga, menghitung kembalian | minuman, kembalian |
| Pemutar musik | file lagu, tombol putar | men-decode file | suara |
| Halaman login | username dan password | mencari pengguna, membandingkan password | halaman akun atau error |

Kata-katamu pasti berbeda. Pastikan tidak ada apa pun di output yang tidak
bisa dihasilkan dari input.

## Soal 2 — Telusuri

| Langkah | `a` | `b` | Apakah `a` lebih besar dari 4? |
|---|---|---|---|
| awal | 10 | 0 | ya |
| setelah putaran 1 | 8 | 8 | ya |
| setelah putaran 2 | 6 | 14 | ya |
| setelah putaran 3 | 4 | 18 | tidak, berhenti |

Yang ditampilkan adalah **18**.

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

Periksa keempat kasusnya: dewasa 40000, anak 20000, dewasa hari Senin
35000, anak hari Senin 15000.

**Kesalahan umum.**

- Menulis aturan hari Senin sebagai "kalau tidak" dari aturan umur.
  Akibatnya, anak-anak tidak pernah mendapat potongan hari Senin.
- Mengurangi sebelum membagi dua, sehingga anak membayar 17500 pada hari
  Senin.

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

Dengan 4, 9, 2 nilai `largest` berubah menjadi 4, 9, 9. Dengan -5, -3
nilainya -5, -3.

**Kesalahan umum.**

- Memulai dengan `largest = 0`. Cara ini berhasil untuk tumpukan pertama
  dan gagal untuk yang kedua, karena tidak ada kartu yang mengalahkan 0.
  Mulailah dari kartu yang sebenarnya.
