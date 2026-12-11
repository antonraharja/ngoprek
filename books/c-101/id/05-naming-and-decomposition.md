# 05. Penamaan dan dekomposisi

Ini bab kertas terakhir. Bab ini membahas dua kebiasaan yang membedakan kode yang
menyiksa dari kode yang hampir terbaca dengan sendirinya: **nama** yang baik, dan
memecah pekerjaan besar menjadi **langkah** kecil. Keduanya tidak butuh komputer, dan
keduanya membuat sisa buku ini lebih mudah ditulis dan diperbaiki.

## Nama adalah pesan untuk pembaca berikutnya

Komputer tidak peduli apa namanya. `x`, `q7`, dan `monsters_left` sama saja baginya.
Nama ditujukan untuk orang berikutnya yang membaca kode, dan biasanya orang itu
*kamu sendiri*, seminggu kemudian, setelah lupa semuanya.

Baca dua program ini. Keduanya melakukan hal yang persis sama.

```c
int x = 60;
int y = 8;
int z = x * y;
printf("%d\n", z);
```

```c
int minutes_per_hour = 60;
int hours = 8;
int total_minutes = minutes_per_hour * hours;
printf("%d\n", total_minutes);
```

Keduanya mencetak `480`, tetapi hanya yang kedua memberi tahu *apa arti 480*. Yang
pertama membuatmu jadi detektif; yang kedua, pembaca. Ketikan tambahan itu terbayar
saat pertama kali kamu kembali dan langsung paham.

## Apa yang membuat nama itu baik

- **Sebutkan apa isinya, bukan tipenya.** `player_name` lebih baik daripada `string1`;
  `coins_left` lebih baik daripada `number_thing`.
- **Lebih panjang tidak apa-apa kalau lebih jelas.** `seconds_until_respawn` adalah nama
  yang bagus. Tidak ada yang pernah mengeluh karena kode terlalu mudah dibaca.
- **Sesuaikan dengan besar tugasnya.** Penghitung yang hanya hidup dua baris boleh
  bernama `i`. Nilai yang dipakai di seluruh program layak mendapat nama sungguhan.
- **Konsisten.** Programmer C umumnya menulis nama variabel dan fungsi dalam
  **snake_case**: kata-kata huruf kecil yang disambung dengan garis bawah, seperti
  `player_score`. Kalau satu skor bernama `player_score`, jangan menamai yang berikutnya
  `enemyScore`. Compiler menerima `enemyScore`, tetapi mencampur dua gaya dalam satu
  program membuat setiap nama lebih sulit ditebak.

Kamu belum perlu aturan C tentang nama; aturannya ada di bab variabel (Bab 11). Dua hal
yang perlu kamu tahu sekarang: C membedakan huruf besar dan huruf kecil, jadi `score` dan
`Score` adalah dua nama yang berbeda; dan nama yang seluruhnya huruf kapital, seperti
`MAX_PLAYERS`, menurut kebiasaan dipakai untuk konstanta, yaitu nilai yang tidak pernah
berubah. Untuk sekarang, bangun kebiasaannya: sebelum menulis nama, tanyakan *apakah orang
asing akan tahu apa isinya?*

## Dekomposisi: pekerjaan besar menjadi langkah kecil

Seluruh program sekaligus itu menakutkan. Daftar langkah kecil tidak. Memecah tugas
besar menjadi potongan kecil yang bisa dipahami satu per satu disebut **dekomposisi**,
dan begitulah setiap program nyata dibuat.

Kamu sudah melakukannya di Bab 02 tanpa istilah itu: diagram alir *adalah* tugas besar
yang dipecah menjadi langkah satu kotak. Berikut contohnya dalam tulisan biasa.
Misalkan tugasnya "sapa pemain dan tampilkan statistiknya":

1. Tanyakan nama pemain.
2. Tanyakan level pemain.
3. Tentukan gelar dari level (misalnya "Novice" atau "Hero").
4. Cetak baris sapaan.
5. Cetak baris statistik.

Setiap langkah cukup kecil untuk dibayangkan seluruhnya. Tidak ada yang berupa "seluruh
program", hal menakutkan yang tadi kamu hadapi. Nanti, beberapa langkah ini masing-masing
akan menjadi **fungsi** pendek dengan namanya sendiri (Bab 21), dan langkah yang bernama baik
sudah setengah jalan menuju fungsi yang bernama baik.

## Memberi nama pada langkah

Dekomposisi yang baik dan penamaan yang baik adalah keterampilan yang sama, diarahkan
ke hal yang berbeda. Memberi nama pada langkah sebenarnya memberi nama pada fungsi yang
akan datang. Bandingkan:

- Langkah yang kabur: *"urus angka-angkanya"*.
- Langkah yang bernama: *"hitung total skor"* → nanti, `total_score()`.

Kalau kamu tidak bisa menamai sebuah langkah dengan frasa pendek, kemungkinan itu dua
langkah yang menyamar jadi satu. Pecah sampai setiap langkah punya nama yang jelas dan
pendek.

::: try-this
Pikirkan game kecil yang kamu suka. Di atas kertas, tulis satu kalimat yang
menggambarkan *seluruh* isinya. Lalu pecah kalimat itu menjadi tiga sampai enam langkah
bernama. Perhatikan bahwa setiap langkah mudah dipikirkan, walaupun keseluruhannya tidak.
:::

## Seberapa kecil sudah cukup?

Sebuah langkah cukup kecil kalau kamu bisa memegang seluruh isinya di kepala dan
menamainya dengan jelas. Kalau masih terasa kabur, pecah lagi. Begitu sampai di "tambah
1 ke skor", berhenti; itu sudah cukup. Tujuannya langkah yang bisa kamu percaya, bukan
langkah sebanyak mungkin.

## PR

Ini PR kertas terakhir di buku ini. Setelah ini, kamu menginstal GCC dan menulis kode
sungguhan.

::: homework
### Soal 1 — Ganti nama misterius

Berikut program dengan nama yang sengaja tidak berguna. Kamu belum bisa menjalankannya,
tetapi bisa membacanya. Di atas kertas, tulis ulang keempat nama itu supaya orang asing
mengerti apa isi masing-masing. (Petunjuk: hitungannya adalah total belanja.)

```c
int a = 3;
int b = 250;
int c = a * b;
int d = c + 100;
printf("%d\n", d);
```

Tuliskan keempat nama baru dan satu kalimat tentang apa yang dihitung program ini.

### Soal 2 — Pecah pekerjaannya

Pilih satu pekerjaan besar: *bersiap ke sekolah*, *memanggang kue*, atau *menyiapkan
permainan papan untuk empat pemain*. Pecah menjadi lima sampai delapan langkah kecil,
masing-masing berupa frasa pendek (seperti *"tuang adonan"*, bukan *"kerjakan bagian
tengah"*). Beri nomor sesuai urutan.

### Soal 3 — Namai langkah seperti fungsi

Ambil langkah-langkahmu dari Soal 2. Untuk tiga di antaranya, tuliskan nama pendek
bergaya fungsi untuk langkah itu, dalam bentuk `word_word` (misalnya, *"tuang adonan"* →
`pour_batter`). Kamu tidak sedang menulis kode, hanya berlatih mengubah langkah menjadi
nama.

### Tantangan — Pemecahan dua tingkat

Ambil pekerjaan *menyelenggarakan pesta ulang tahun kecil*. Pecah menjadi empat langkah
besar (*sebelum*, *makanan*, *permainan*, *sesudah*, atau versimu sendiri). Lalu pilih
**satu** dan pecah lagi menjadi tiga langkah yang lebih kecil. Sekarang kamu sudah
melakukan dekomposisi dua kali: pekerjaan besar menjadi beberapa bagian, satu bagian
menjadi bagian yang lebih kecil. Tandai dengan jelas langkah mana berada di bawah
langkah mana. Susunan bertingkat inilah cara program besar diatur.
:::

Bingung atau sudah selesai? Buka
[halaman Solusi PR](05-naming-and-decomposition-solutions.html).
