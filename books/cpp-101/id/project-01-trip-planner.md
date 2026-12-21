# Mini-proyek Bagian 2: Perencana Perjalanan

Buat program yang bertanya tentang perjalanan dengan mobil, lalu mencetak
waktu tempuh dan biaya bahan bakar per orang. Program ini memakai
variabel, aritmetika, input, dan `std::format`.

## Apa yang harus dibuat

Input:

```text
Yogyakarta
430
70
12
10000
4
```

Output:

    Destination: Yogyakarta
    Distance (km): 430
    Average speed (km/h): 70
    Fuel use (km per litre): 12
    Fuel price per litre: 10000
    People: 4

    Trip to Yogyakarta
    ------------------------------
    Driving time        6 h 09 min
    Fuel (litres)             35.8
    Fuel cost               358333
    Per person               89583

Persyaratan:

- Tujuan boleh mengandung spasi.
- Jarak, kecepatan, pemakaian bahan bakar, dan harga bahan bakar boleh
  berupa angka desimal.
- Waktu ditampilkan dalam jam dan menit, dengan dua digit untuk menit.
- Hasilnya rapi dalam dua kolom.

## File

`projects/01-trip-planner/` berisi `starter.cpp`, yang membaca tujuan dan
menyerahkan sisanya kepadamu, dan `finished.cpp`.

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o trip-planner projects/01-trip-planner/starter.cpp
./trip-planner
```

Cobalah menyelesaikan program dari starter sebelum kamu membuka
`finished.cpp`. Kalau kamu macet, buka file itu hanya untuk satu
langkah, lalu tutup lagi.

## Rencanakan dulu

Tulis rumusnya sebelum kodenya:

- waktu dalam jam = jarak / kecepatan
- liter = jarak / kilometer per liter
- biaya = liter * harga
- bagian per orang = biaya / jumlah orang

Lalu hitung contohnya dengan tangan, supaya kamu punya angka pembanding.
Untuk perjalanan ke Yogyakarta:

| Nilai | Perhitungan | Hasil |
|---|---|---|
| waktu dalam jam | 430 / 70 | 6.142857... |
| waktu dalam menit | 6.142857... * 60 | 368.57..., dibulatkan 369 |
| jam dan menit | 369 / 60 dan 369 % 60 | 6 h 9 min |
| liter | 430 / 12 | 35.833... |
| biaya | 35.833... * 10000 | 358333.33... |
| bagian per orang | 358333.33... / 4 | 89583.33... |

Inilah angka-angka yang harus dicetak programmu, dibulatkan seperti yang
ditampilkan di output. Kalau hasilmu berbeda, kamu tahu baris tabel mana
yang perlu diperiksa.

Lalu tentukan tipe setiap nilai, seperti di Bab 5:

| Nilai | Tipe | Alasan |
|---|---|---|
| tujuan | `std::string` | teks, boleh mengandung spasi |
| jarak, kecepatan, pemakaian bahan bakar, harga bahan bakar | `double` | hasil ukur, boleh punya desimal |
| jumlah orang | `int` | dihitung satu per satu |
| menit per jam | `constexpr int` | tetap, tidak pernah berubah |
| total menit, jam, menit | `int` | bilangan bulat untuk `/` dan `%` |
| liter, biaya, bagian per orang | `double` | hasil perhitungan `double` |

## Bangun secara bertahap

Jangan menulis seluruh program lalu meng-compile-nya untuk pertama kali.
Tambahkan satu tahap, compile, jalankan, dan bandingkan dengan tabel di
atas. Kalau ada yang salah, kesalahannya ada di beberapa baris yang baru
saja kamu tambahkan.

### Tahap 1: baca semuanya

Starter membaca tujuan dengan `std::getline`. Itu pembacaan pertama di
program, jadi belum ada baris baru yang menunggu, dan `std::ws` tidak
dibutuhkan. Semua nilai sesudahnya adalah angka tunggal, yang dibaca
dengan `>>`.

Tambahkan variabelnya, satu pertanyaan dan satu `>>` untuk setiap nilai.
Beri setiap variabel nilai awal 0. Lalu cetak kembali setiap nilai, satu
per baris, sebelum melakukan perhitungan apa pun.

**Uji:** ketik contoh Yogyakarta. Keenam nilai harus kembali persis
seperti yang kamu ketik. Coba juga tujuan yang mengandung spasi, seperti
`Banda Aceh`. Kalau yang kembali hanya `Banda`, berarti tujuannya dibaca
dengan `>>`.

### Tahap 2: waktu tempuh

Hitung waktu dalam menit sebagai `double`, bulatkan dengan `std::round`,
lalu konversikan ke `int` dengan `static_cast`. Kemudian pecah dengan
`/` dan `%`, seperti di PR Bab 6. Cetak jam dan menit dalam satu baris,
masih tanpa format. `std::round` ada di `<cmath>`, yang belum
di-include oleh starter: tambahkan `#include <cmath>` di bagian atas.

**Uji:** contohnya harus menghasilkan 6 dan 9. Coba juga perjalanan yang
waktunya kamu ketahui tanpa kalkulator: 120 km dengan 60 km/jam tepat 2
jam, jadi 2 dan 0. 90 km dengan 60 km/jam menjadi 1 dan 30.

### Tahap 3: bahan bakar dan biaya

Tambahkan liter, biaya, dan bagian per orang. Ketiganya baris pendek,
masing-masing memakai baris sebelumnya.

**Uji:** bandingkan ketiganya dengan tabel. 35.833..., 358333.33..., dan
89583.33... mungkin dicetak sebagai `35.8333`, `358333`, dan `89583.3`,
karena `std::cout` menampilkan 6 digit penting. Itu tidak masalah di
tahap ini. Pemformatan dilakukan berikutnya.

### Tahap 4: output

Ganti output uji dengan rencananya. Pakai satu pola untuk keempat baris:
label selebar 16 di kiri, nilai selebar 14 di kanan, total 30. Garisnya
adalah string kosong yang diisi `-` sampai 30 karakter.

- Liter dengan satu desimal: `{:>14.1f}`.
- Uang tanpa desimal: `{:>14.0f}`. Rupiah tidak punya satuan lebih kecil
  yang dipakai sehari-hari, jadi desimal hanya akan mengganggu.
- Waktu terdiri dari dua angka dan sedikit teks, bukan satu nilai.
  Format dulu menjadi string, dengan `{:02}` untuk menitnya, lalu
  masukkan string itu ke kolom selebar 14 yang sama.

**Uji:** output-nya harus sama dengan contoh di awal halaman ini,
karakter demi karakter. Spasi ikut dihitung.

## Pilihan desain

**Bulatkan totalnya, lalu pecah.** Program membulatkan total menit
sekali, lalu memecahnya. Membulatkan bagian-bagiannya secara terpisah
menjadi salah di dekat jam penuh. Ambil contoh 419.9 km dengan 60
km/jam, yaitu 419.9 menit. Memotong jamnya menghasilkan 6, dan
membulatkan sisa 59.9 menit menghasilkan 60, jadi hasilnya akan menjadi
`6 h 60 min`. Membulatkan 419.9 lebih dulu menghasilkan 420, dan
420 / 60 serta 420 % 60 menghasilkan 7 dan 0.

**Simpan nilai lengkapnya, bulatkan saat mencetak.** Liternya disimpan
sebagai 35.833... dan hanya ditampilkan sebagai 35.8. Biayanya dihitung
dari nilai lengkap itu. Kalau liternya dibulatkan dulu menjadi 35.8,
biayanya akan menjadi 358000, bukan 358333. Membulatkan terlalu awal
membuat setiap hasil sesudahnya sedikit salah.

**Uang sebagai `double`.** Bab 6 menyarankan agar uang yang harus
dijumlahkan dengan persis disimpan dalam satuan utuh. Biaya bahan bakar
bukan jumlah seperti itu: nilainya perkiraan yang dihitung dari jarak
yang diukur dan pemakaian bahan bakar rata-rata, dan bagian per orang adalah
pembagian yang jarang habis. Seperti liternya, biaya ini tetap `double`
dengan nilai penuhnya dan baru dibulatkan saat dicetak. Toko atau bank,
tempat setiap rupiah harus cocok, akan memakai bilangan bulat.

**Beri nama angka 60.** `constexpr int minutes_per_hour = 60;` muncul di
tiga perhitungan. Dengan nama, setiap baris menjelaskan apa yang
dilakukannya.

## Menguji tanpa mengetik

Setiap uji butuh enam jawaban. Seperti yang ditunjukkan Bab 8, `printf`
bisa mengetiknya untukmu. Di sini program yang sudah jadi diuji dengan
dua perjalanan dari pilihan desain dan tahap 2, dengan mengirim
jawabannya lewat pipe:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o trip-planner projects/01-trip-planner/finished.cpp
printf 'Bandung\n120\n60\n12\n10000\n2\n' | ./trip-planner
```

Output:

    Destination: Distance (km): Average speed (km/h): Fuel use (km per litre): Fuel price per litre: People:
    Trip to Bandung
    ------------------------------
    Driving time        2 h 00 min
    Fuel (litres)             10.0
    Fuel cost               100000
    Per person               50000

```bash
printf 'Somewhere\n419.9\n60\n12\n10000\n3\n' | ./trip-planner
```

Output:

    Destination: Distance (km): Average speed (km/h): Fuel use (km per litre): Fuel price per litre: People:
    Trip to Somewhere
    ------------------------------
    Driving time        7 h 00 min
    Fuel (litres)             35.0
    Fuel cost               349917
    Per person              116639

Pertanyaan-pertanyaannya menyambung dalam satu baris, karena jawabannya
tidak diketik sehingga tidak ditampilkan. Yang penting adalah hasilnya.
Perjalanan pertama tepat 2 jam, dengan menit ditampilkan sebagai `00`.
Perjalanan kedua menampilkan `7 h 00 min`, bukan `6 h 60 min`.

Pakai perintah yang sama untuk versimu sendiri. Simpan beberapa baris
seperti itu di sebuah file teks, dan kamu bisa menguji setiap tahap lagi
dengan sekali tempel.

## Petunjuk

- Baca satu nilai dan cetak kembali sebelum kamu menambahkan yang
  berikutnya.
- Untuk waktu, hitung total **menit**, bulatkan dengan `std::round`,
  konversikan ke `int` dengan `static_cast`, lalu pakai `/` dan `%`.
- `{:02}` menampilkan angka dengan dua digit: 9 menjadi `09`.
- Supaya waktu sejajar seperti angka lainnya, format dulu menjadi string,
  lalu taruh string itu di kolom yang lebar.
- Kalau program tidak menunggu jawaban, lihat baris sebelumnya.
  Pembacaan yang gagal, seperti huruf yang diketik untuk jarak, membuat
  setiap pembacaan sesudahnya ikut gagal.

## Coba rusak programnya

Masukkan 0 sebagai jumlah orang. Membagi `double` dengan nol tidak
menghentikan program. Hasilnya `inf`, singkatan dari infinity (tak
hingga). Sebaliknya, membagi `int` dengan nol adalah undefined
behaviour, dan di Linux biasanya menghentikan program, seperti yang
ditunjukkan Bab 6. Bagian 3 mengajarkan cara memeriksa input seperti itu.

```bash
printf 'Bandung\n150\n60\n12\n10000\n0\n' | ./trip-planner
```

Output:

    Destination: Distance (km): Average speed (km/h): Fuel use (km per litre): Fuel price per litre: People:
    Trip to Bandung
    ------------------------------
    Driving time        2 h 30 min
    Fuel (litres)             12.5
    Fuel cost               125000
    Per person                 inf

`cost / people` adalah `double` dibagi `int`, jadi itu pembagian
`double`, dan hasilnya `inf`. Program terus berjalan dan mencetaknya.

Input lain lebih buruk. Kecepatan rata-rata 0 juga membuat waktunya tak
hingga, dan mengonversi `double` yang tak hingga ke `int` dengan
`static_cast` adalah undefined behaviour: waktu yang dicetak tidak bisa
dipercaya. Huruf sebagai pengganti angka membuat setiap pembacaan
sesudahnya gagal, seperti yang ditunjukkan Bab 8. Untuk sekarang,
program ini memercayai penggunanya. Bagian 3 menambahkan
pemeriksaannya.

Berikutnya [Bab 9, Keputusan](09-decisions.html).
