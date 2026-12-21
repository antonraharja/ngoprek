# 05. Penamaan dan dekomposisi

Ini bab kertas terakhir. Isinya dua kebiasaan yang membedakan kode yang
menyiksa dari kode yang hampir bisa dibaca seperti kalimat: **nama** yang
baik, dan memecah pekerjaan besar menjadi **langkah-langkah** kecil.
Keduanya tidak membutuhkan komputer, dan keduanya membuat sisa buku ini
lebih mudah ditulis dan diperbaiki.

## Nama adalah pesan untuk pembaca berikutnya

Komputer tidak peduli apa nama yang kamu berikan. `x`, `q7`, dan
`monsters_left` sama-sama berfungsi. Nama ditujukan untuk orang berikutnya
yang membaca kode itu — biasanya *kamu sendiri*, seminggu kemudian, saat
sudah lupa semuanya.

Baca dua program ini. Keduanya melakukan hal yang persis sama.

```python
x = 60
y = 8
z = x * y
print(z)
```

```python
minutes_per_hour = 60
hours = 8
total_minutes = minutes_per_hour * hours
print(total_minutes)
```

Keduanya mencetak `480`, tapi hanya yang kedua yang memberitahumu *apa arti
480*. Yang pertama membuatmu menjadi detektif; yang kedua, cukup menjadi
pembaca. Ketikan tambahan itu langsung terbayar saat pertama kali kamu
kembali ke kode itu dan langsung memahaminya.

## Apa yang membuat nama menjadi baik

- **Sebutkan apa yang disimpannya, bukan tipenya.** `player_name` lebih baik
  daripada `string1`; `coins_left` lebih baik daripada `number_thing`.
- **Lebih panjang tidak apa-apa jika lebih jelas.** `seconds_until_respawn`
  adalah nama yang bagus. Tidak ada yang pernah mengeluh karena kode terlalu
  mudah dibaca.
- **Sesuaikan dengan besar tugasnya.** Penghitung yang hanya dipakai dua baris
  boleh bernama `i`. Nilai yang dipakai di seluruh program layak mendapat nama
  yang sungguhan.
- **Konsistenlah.** Jika satu skor bernama `player_score`, jangan namai yang
  berikutnya `enemyScore`. Pilih satu gaya dan pakai terus di dalam satu file.

Kamu belum perlu aturan Python tentang nama — itu datang di Bab 11.
Untuk sekarang, bangun kebiasaannya: sebelum menulis sebuah nama, tanyakan
*apakah orang lain akan tahu apa yang disimpan nama ini?*

## Dekomposisi: pekerjaan besar menjadi langkah kecil

Menghadapi seluruh program sekaligus itu menakutkan. Menghadapi daftar
langkah kecil tidak. Memecah tugas besar menjadi potongan-potongan kecil yang
bisa dipahami satu per satu disebut **dekomposisi**, dan begitulah setiap
program nyata dibangun.

Kamu sudah melakukannya di Bab 2 tanpa istilah keren itu: flowchart *adalah*
tugas besar yang dipecah menjadi langkah-langkah satu kotak. Berikut versi
tulisannya. Misalkan pekerjaannya adalah "sapa pemain dan tampilkan
statistiknya":

1. Tanyakan nama pemain.
2. Tanyakan level pemain.
3. Tentukan gelar dari level itu (misalnya "Novice" atau "Hero").
4. Cetak baris sapaan.
5. Cetak baris statistik.

Setiap langkah cukup kecil untuk dibayangkan seluruhnya. Tidak ada yang
berupa "seluruh program", hal menakutkan yang tadi menjadi titik awalmu.
Nanti, beberapa langkah ini masing-masing akan menjadi **fungsi** pendek
dengan namanya sendiri — dan langkah yang namanya bagus sudah setengah jalan
menuju fungsi yang namanya bagus.

## Memberi nama pada langkah

Dekomposisi yang baik dan penamaan yang baik adalah keterampilan yang sama,
hanya diarahkan ke hal yang berbeda. Memberi nama sebuah langkah sebenarnya
berarti memberi nama fungsi yang akan kamu tulis nanti. Bandingkan:

- Langkah yang kabur: *"urus angka-angkanya"*.
- Langkah yang punya nama: *"hitung total skor"* → nanti,
  `calculate_total_score()` (tanda `()` menandai fungsi, Bab 21).

Jika kamu tidak bisa memberi nama sebuah langkah dengan frasa pendek,
kemungkinan itu dua langkah yang menyamar jadi satu. Pecah terus sampai
setiap langkah punya nama yang jelas dan pendek.

::: try-this
Pikirkan sebuah game kecil yang kamu suka. Di atas kertas, tulis satu kalimat
yang menggambarkan *seluruh* hal yang dilakukannya. Lalu pecah kalimat itu
menjadi tiga sampai enam langkah yang punya nama. Perhatikan bahwa setiap
langkah mudah dipikirkan, padahal keseluruhannya tidak.
:::

## Seberapa kecil sudah cukup kecil?

Sebuah langkah sudah cukup kecil ketika kamu bisa membayangkan seluruh isinya
dan memberinya nama yang jelas. Jika masih terasa kabur, pecah lagi. Begitu
kamu sampai di "tambah 1 ke skor", berhenti — itu sudah cukup. Tujuannya
adalah langkah-langkah yang bisa kamu percayai, bukan langkah sebanyak mungkin.

## Pekerjaan Rumah

Ini pekerjaan rumah kertas terakhir di buku ini. Setelah ini dan mini-proyek
Bagian 1, kamu meng-install Python dan menulis kode sungguhan.

::: homework
### Soal 1 — Ganti nama misteri

Berikut program dengan nama-nama yang sengaja dibuat tidak berguna. Kamu
belum bisa menjalankannya, tapi kamu bisa membacanya. Di atas kertas, tulis
ulang keempat nama itu sehingga orang lain akan mengerti apa yang disimpan
masing-masing. (Petunjuk: hitungannya adalah total belanja.)

```python
a = 3
b = 250
c = a * b
d = c + 100
print(d)
```

Tuliskan keempat nama baru dan satu kalimat yang menyebutkan apa yang
dihitung program itu.

### Soal 2 — Pecah tugasnya

Pilih satu pekerjaan besar: *bersiap ke sekolah*, *memanggang kue*, atau
*menyiapkan permainan papan untuk empat pemain*. Pecah menjadi lima sampai
delapan langkah kecil, masing-masing berupa frasa pendek (seperti *"tuang
adonan"*, bukan *"kerjakan bagian tengahnya"*). Beri nomor sesuai urutannya.

### Soal 3 — Beri nama langkah sebagai fungsi

Ambil langkah-langkahmu dari Soal 2. Untuk tiga di antaranya, tuliskan nama
pendek bergaya fungsi untuk langkah itu: kata-kata huruf kecil yang
disambung garis bawah, seperti `pour_batter` untuk *"tuang adonan"* (nama di
kode ditulis dalam bahasa Inggris, seperti di seluruh buku ini). Kamu tidak
sedang menulis kode — hanya berlatih mengubah langkah menjadi nama.

### Tantangan — Pemecahan dua tingkat

Ambil pekerjaan *adakan pesta ulang tahun kecil*. Pecah menjadi empat
langkah besar (*sebelum*, *makanan*, *permainan*, *sesudah*, atau versimu
sendiri). Lalu pilih **satu** dan pecah langkah *itu* menjadi tiga langkah
yang lebih kecil. Sekarang kamu sudah melakukan dekomposisi dua kali —
pekerjaan besar menjadi bagian-bagian, satu bagian menjadi bagian yang lebih
kecil. Tandai dengan jelas langkah mana yang berada di bawah langkah mana.
Susunan bertingkat ini adalah cara program besar diatur.
:::

Bingung atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](05-naming-and-decomposition-solutions.html).
