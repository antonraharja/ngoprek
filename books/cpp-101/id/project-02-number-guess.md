# Mini-proyek Bagian 3: Tebak Angka

Ini game dari flowchart di Bab 1, dengan dua tambahan: batas tujuh
tebakan, dan pertanyaan apakah mau bermain lagi. Program memilih sebuah
angka, dan pemain punya tujuh tebakan untuk menemukannya.

Proyek ini memakai semua yang ada di Bagian 3: keputusan untuk
petunjuknya, loop untuk tebakannya, loop kedua yang membungkus seluruh
permainan, pemeriksaan input dari Bab 10, dan angka acak dari Bab 11.
Proyek ini cukup kecil untuk diselesaikan dalam satu sore, dan cukup
besar sehingga membangun semuanya sekaligus lalu baru menguji biasanya
gagal. Bangun secara bertahap.

## Apa yang harus dibuat

Satu permainan bisa terlihat seperti ini, dengan input seperti `abc`
ditangani dengan benar.

Input:

```text
50
abc
25
37
n
```

Output:

    I picked a number from 1 to 100. You have 7 guesses.
    Guess 1: 50
    Too high.
    Guess 2: abc
    That is not a number.
    Guess 2: 25
    Too low.
    Guess 3: 37
    Correct, in 3 guesses.
    Again? (y/n): n

Persyaratan:

- Angka acak dari 1 sampai 100 untuk setiap permainan.
- Petunjuk setelah setiap tebakan yang salah.
- Paling banyak tujuh tebakan. Setelah itu angkanya ditampilkan.
- Input yang tidak valid dan angka di luar rentang tidak mengurangi
  jatah tebakan.
- Pemain bisa bermain lagi.

## File

`projects/02-number-guess/` berisi `starter.cpp`, yang memilih angkanya,
dan `finished.cpp`.

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o number-guess projects/02-number-guess/starter.cpp
./number-guess
```

Starter-nya sudah membuat generator dan memilih `secret`. Starter itu
juga mencetak angka rahasianya, supaya kamu bisa menguji petunjukmu.
Hapus baris itu kalau game-nya sudah bekerja.

## Rencanakan dulu

Sebelum mengetik, tuliskan variabel apa saja yang dibutuhkan game ini
dan di mana masing-masing dibuat. Itu sudah menentukan banyak hal dari
strukturnya:

| Variabel | Berisi | Dibuat |
|---|---|---|
| `secret` | angka yang harus ditemukan | di awal setiap permainan |
| `guess` | angka yang baru saja diketik | di setiap putaran |
| `used` | berapa tebakan yang sudah terhitung | di awal setiap permainan |
| `found` | apakah angkanya sudah ditemukan | di awal setiap permainan |
| `again` | apakah ada permainan berikutnya | sekali, sebelum loop luar, sebagai `true` |
| `answer` | kata yang diketik sesudah "Again?" | di akhir setiap permainan |

Aturan dari Bab 11 berlaku: variabel yang harus mulai dari awal di
setiap permainan dibuat di dalam loop luar, di bagian atasnya. Kalau
`used` dibuat sekali saja, sebelum loop luar, permainan kedua akan
dimulai dengan jatah tebakan yang sudah terpakai oleh permainan
pertama.

Generator dan distribusinya dibuat sekali, sebelum kedua loop. Setiap
permainan hanya meminta angka baru dari keduanya. Bab 11 sudah
menunjukkan apa yang terjadi kalau generator dibuat di dalam loop.

## Buat selangkah demi selangkah

Compile dan uji setelah setiap langkah:

1. Satu tebakan, dengan "correct", "too low", atau "too high".
2. Loop yang berulang sampai tebakannya benar.
3. Penghitung, dan batas tujuh tebakan.
4. Pemeriksaan input dari Bab 10.
5. Loop kedua yang membungkus semuanya, untuk "Again?".

### Langkah 1: satu tebakan

Baca satu angka dan bandingkan dengan `secret`. Itu berarti `if`,
`else if`, dan `else`, seperti di Bab 9. Perbandingan mana yang
diletakkan pertama tidak berpengaruh di sini, karena ketiga kasusnya
tidak tumpang-tindih: sebuah angka itu sama, lebih kecil, atau lebih
besar, tidak pernah dua di antaranya.

Uji tiga kali: sekali dengan angka rahasianya sendiri, sekali dengan
angka yang lebih kecil, sekali dengan angka yang lebih besar. Angka
rahasia yang tercetak memberi tahu apa yang harus kamu ketik.

### Langkah 2: ulangi sampai benar

Masukkan pembacaan dan perbandingannya ke dalam loop. Kamu tidak tahu
berapa putaran yang dibutuhkan, jadi ini `while`. Loop-nya berakhir
saat tebakannya benar, jadi kamu butuh sesuatu yang bisa dilihat oleh
kondisinya. `bool found`, yang dibuat sebelum loop dan diubah di cabang
"correct", cocok untuk itu.

Uji dengan mengetik beberapa angka yang salah lalu angka yang benar.
Loop-nya harus berakhir sesudah angka yang benar, dan tidak sebelumnya.

### Langkah 3: hitung dan batasi

Tambahkan `used`, mulai dari 0, dan tambah 1 sesudah setiap tebakan.
Sekarang ada dua hal yang bisa mengakhiri loop. Tulis keduanya di
kondisi, dan sesudah loop, periksa `found` untuk tahu yang mana dari
keduanya yang terjadi.

Uji kedua akhirnya: temukan angkanya dalam beberapa tebakan, dan juga
sengaja ketik tujuh angka yang salah. Sesudah yang ketujuh, game-nya
harus berhenti dan menampilkan angkanya. Periksa juga tepinya: tebakan
ketujuh yang benar harus dihitung sebagai ditemukan, bukan "jatah
tebakan habis".

### Langkah 4: input yang buruk

Ketik `abc` di game dari langkah 3. Tanpa pemeriksaan, pembacaannya
gagal, dan setiap pembacaan berikutnya langsung gagal, jadi loop-nya
menghabiskan jatah tebakan tanpa menunggumu. Salin perbaikan dari Bab
10: uji pembacaannya, `clear`, `ignore`, dan tangani akhir input.

Pembacaan yang gagal tidak boleh dihitung sebagai tebakan, begitu juga
angka di luar 1 sampai 100. `continue` berguna di sini: ia langsung
kembali ke bagian atas loop dan melewati kode yang menambah 1 ke
`used`. Karena itulah penghitungnya sebaiknya dinaikkan sesudah
pemeriksaan, bukan sebelumnya.

Uji dengan `abc`, dengan `0`, dengan `101`, dengan `1` dan `100` (tepi
yang valid), dan dengan Ctrl + D, yang harus mengakhiri program dengan
rapi alih-alih berputar terus.

### Langkah 5: main lagi

Masukkan seluruh permainan ke dalam loop luar yang berjalan selama
`again` bernilai true. Mulai `again` sebagai `true`, supaya permainan
pertama dimainkan. Semua yang menjadi milik satu permainan pindah ke
dalamnya: angka rahasia yang baru, `used`, `found`, dan loop dalam.
Tanyakan "Again?" di bagian paling akhir loop luar.

Baca jawabannya ke dalam `std::string`, bukan `char`. Sebuah `char`
hanya mengambil satu karakter: sesudah `yes`, huruf `y` memulai
permainan baru dan `es` tersisa, jadi tebakan pertama permainan itu
membaca `es` dan mencetak "That is not a number". Dengan string, seluruh
katanya terbaca. Lalu lihat karakter pertamanya, supaya `y`, `Y`, dan
`yes` semuanya berarti ya, dan buang sisa barisnya dengan `ignore`,
seperti di langkah 4. Pembacaan itu juga bisa gagal saat input berakhir.
Tangani seperti di loop tebakan: cetak `No more input.` dan akhiri
programnya.

Uji dua permainan berturut-turut. Permainan kedua harus punya angka
rahasia baru dan tujuh tebakan yang masih utuh. Jawab `yes` sekali dan
`Y` sekali, lalu `n`, dan coba juga Ctrl + D di pertanyaan "Again?".

## Petunjuk

- Ada dua hal yang bisa mengakhiri loop dalam: angkanya ditemukan, atau
  jatah tebakannya habis. Tulis keduanya di kondisi:
  `while (!found && used < max_guesses)`.
- Setelah loop, `found` memberi tahu yang mana dari keduanya.
- Selama pengujian, cetak angka rahasianya atau pakai seed yang tetap.
- Pakai konstanta bernama untuk 1, 100, dan 7, seperti yang dilakukan
  starter untuk rentangnya. Dengan begitu pesan, pemeriksaan
  rentang, dan batasnya selalu sesuai, dan pengaturan tingkat
  kesulitan nanti hanya mengubah tiga baris.
- Pakai `std::format` dari Bab 8 untuk pesan yang berisi angka, seperti
  "Guess 3: " atau baris pertama setiap permainan, yang berisi tiga
  angka.

## Daftar pengujian

Kalau semua langkah sudah selesai, jalankan daftar ini sekali lagi.
Setiap baris menguji satu persyaratan:

| Input | Harapan |
|---|---|
| angka rahasia di tebakan pertama | benar, sesudah 1 tebakan |
| tujuh angka yang salah | angka rahasia ditampilkan sesudah yang ketujuh |
| tebakan ketujuh yang benar | dihitung sebagai ditemukan |
| `abc` | "not a number", nomor tebakannya tetap sama |
| `0` dan `101` | "out of range", nomor tebakannya tetap sama |
| `1` dan `100` | diterima, dengan petunjuk |
| `y`, `Y`, atau `yes` sesudah permainan | permainan baru dengan angka rahasia baru, dan "Guess 1" menunggu input |
| `n` sesudah permainan | program berakhir |
| Ctrl + D di pertanyaan mana pun | program berakhir tanpa berputar terus |

Baris pertama memperlihatkan cacat kecil yang sengaja dibiarkan di
`finished.cpp`: program itu mencetak `Correct, in 1 guesses.` Perbaiki
di versimu sendiri, dengan operator kondisional dari Bab 9, supaya
tercetak `1 guess`.

## Pikirkan

Tujuh tebakan selalu cukup kalau kamu bermain dengan baik. Mengapa? Tebak
selalu angka di tengah dari yang tersisa, maka rentangnya menjadi
setengahnya: 100, 50, 25, 12, 6, 3, 1. Ini disebut **binary search**
(pencarian biner), dan dengan cara inilah program menemukan satu kata di
antara sejuta kata yang sudah urut dalam sekitar dua puluh langkah.

Setiap tebakan paling sedikit memotong separuh angka yang masih mungkin.
Sesudah enam kali dibagi dua, 100 angka tinggal satu, dan tebakan
ketujuh menyebutkannya. Enam tebakan tidak akan cukup untuk setiap
angka rahasia: enam tebakan paling banyak bisa membedakan 63 angka
(1 + 2 + 4 + 8 + 16 + 32), dan 100 lebih dari itu. Tujuh tebakan
mencakup 127, jadi batas tujuh itu tepat seperti yang
dibutuhkan pemain yang sempurna untuk 1 sampai 100.

Sejuta kira-kira 2 pangkat 20, dan dari situlah "sekitar dua puluh
langkah" berasal. Menggandakan daftarnya menjadi dua juta hanya
menambah satu langkah lagi.

## Ide pengembangan

- Biarkan pemain memilih tingkat kesulitan yang menentukan rentang dan
  jumlah tebakan.
- Simpan skor terbaik dari semua permainan selama program berjalan.
- Tukar perannya: kamu memikirkan sebuah angka dan program yang menebak.
- Beri peringatan kepada pemain yang menebak angka yang sudah
  dikesampingkan oleh petunjuk sebelumnya, misalnya 60 sesudah "Too
  high" untuk 50.

Berikutnya [Bab 12, Fungsi](12-functions.html).
