# 03. Tiga blok bangunan

Bab sebelumnya menunjukkan diagram alir dengan aksi, pertanyaan, dan loop.
Bab ini melihat lebih luas dan memberi ketiga pola itu nama yang sebenarnya.
Begitu kamu bisa melihatnya, setiap program di sisa buku ini akan tersusun dari
pola-pola itu, dan hanya dari pola-pola itu.

Ya, setiap program. Tidak ada pola keempat. Orang sudah mempelajari ini selama
enam puluh tahun dan jawabannya selalu sama: setiap program dibangun dari tiga
pola.

## Tiga polanya

Namanya:

1. **Urutan** (*sequence*): kerjakan ini, lalu ini, lalu ini.
2. **Keputusan** (*decision*): kalau sesuatu benar, kerjakan A; kalau tidak,
   kerjakan B.
3. **Pengulangan** (*repetition*): kerjakan sesuatu berulang-ulang sampai suatu
   kondisi menyuruh berhenti.

Itu seluruh daftarnya. Baca sekali lagi. Sisa bab ini menunjukkan seperti apa
masing-masing, dengan contoh sehari-hari.

## 1. Urutan

Urutan adalah daftar aksi yang berurutan. Diagram alirnya berupa garis lurus ke
bawah halaman; setiap kotak terjadi sekali.

```flowchart
N start oval 0 0 Mulai
N a action 1 0 Masukkan roti ke pemanggang
N b action 2 0 Tekan tuasnya ke bawah
N c action 3 0 Tunggu dua menit
N d action 4 0 Keluarkan rotinya
N done oval 5 0 Selesai
E start a
E a b
E b c
E c d
E d done
```

Kamu sudah memakai urutan dalam diagram alir sikat gigi di Bab 02. Ini pola yang
paling sederhana dan paling mudah ditulis. Ini juga satu-satunya pola dalam
proyek kode pertama buku ini, Banner Nama ASCII, yang isinya hanya deretan
panjang panggilan `printf`.

**Kamu akan menulis ini dalam kode di Bab 7.** Urutan dalam C hanyalah satu
baris setelah baris lainnya:

```c
printf("Masukkan roti ke pemanggang\n");
printf("Tekan tuasnya ke bawah\n");
printf("Tunggu dua menit\n");
printf("Keluarkan rotinya\n");
```

Itulah diagram alir urutan, dalam bentuk tulisan. Setiap baris diakhiri titik
koma `;`, yang menandai akhir satu langkah. `\n` di dalam tanda kutip memulai
baris baru di output; Bab 7 menjelaskannya.

## 2. Keputusan

Keputusan mengajukan pertanyaan ya/tidak dan menjalankan aksi yang berbeda
tergantung jawabannya. Diagram alirnya memakai belah ketupat dengan dua panah
yang keluar darinya.

```flowchart
N start oval 0 1 Mulai
N q decision 1 1 Pintunya terkunci?
N key action 2 0 Cari kuncinya
N open action 2 2 Buka pintunya
N unlock action 3 0 Buka kuncinya
N walk oval 4 1 Masuk
E start q
E q key label=ya
E q open label=tidak
E key unlock
E unlock walk
E open walk
```

Keputusan membuat program bisa bereaksi. Tanpa keputusan, program berjalan dengan
cara yang sama setiap kali, apa pun yang terjadi. Tambahkan satu keputusan, dan
program bisa mengambil jalur berbeda di hari yang berbeda.

Kamu sudah memakai keputusan dalam PR mau-menonton-apa dan mau-pakai-baju-apa.
Program nyata memakainya untuk segala jenis "kalau". *Kalau skor pemain lebih
dari 100, beri bonus. Kalau file belum ada, buat file itu. Kalau pengunjung
mengosongkan kotak nama, minta lagi.*

**Kamu akan menulis ini dalam kode di Bab 16.** Keputusan dalam C terlihat
seperti ini:

```c
if (door_is_locked) {
    find_the_key();
    unlock_it();
} else {
    open_it();
}
```

Bentuknya sama: pertanyaan di atas, dua jalur, bergabung di akhir. Pertanyaannya
diapit tanda kurung `( )`, dan kurung kurawal `{ }` menandai awal dan akhir setiap
jalur.

## 3. Pengulangan

Pengulangan adalah mengerjakan hal yang sejenis berulang-ulang sampai suatu
kondisi menyuruh berhenti. Diagram alirnya memakai panah yang menunjuk *kembali*
ke langkah yang sudah kamu lewati.

```flowchart
N start oval 0 1 Mulai
N setc action 1 1 Atur hitungan ke 0
N q decision 2 1 Hitungan sudah 10?
N done oval 2 2 Selesai
N push action 3 1 Lakukan satu push-up
N addc action 4 1 Tambah 1 ke hitungan
E start setc
E setc q
E q done label=ya
E q push label=tidak
E push addc
E addc q route=back
```

Setiap loop punya bagian yang sama:

- **kondisi awal** (hitungan 0),
- **pertanyaan** (apakah hitungan sudah 10?),
- **pekerjaan di setiap putaran** (lakukan satu push-up),
- sesuatu yang **bergerak menuju berhenti** (tambah 1 ke hitungan).

Kalau loop tidak punya bagian *bergerak menuju berhenti*, ia tidak pernah
berakhir. Bug ini disebut **infinite loop**, dan ini
bug paling umum dalam program awal. Kalau programmu tampak membeku, kemungkinan
kamu menulis satu. (Tekan **Ctrl + C** di terminal untuk menghentikannya.)

Kamu sudah memakai pengulangan dalam tantangan push-up di Bab 02. Program nyata
memakai loop untuk *menelusuri setiap item dalam daftar, menggambar setiap
frame animasi, meminta pengguna mengetik lagi sampai jawabannya valid*.

**Kamu akan menulis ini dalam kode di Bab 18.** Loop dalam C terlihat
seperti ini:

```c
for (int i = 1; i <= 10; i++) {
    printf("Push-up %d\n", i);
}
```

`%d` menandai tempat di dalam teks tempat nilai `i` dicetak. Sepuluh baris
output dari tiga baris kode. Loop adalah cara program
mengerjakan pekerjaan yang terlalu besar untuk ditulis satu per satu. C punya tiga
kata kunci loop: `for`, `while`, dan `do ... while`. Ketiganya adalah tiga cara
menulis panah kembali yang sama, dan Bab 18 menunjukkan kapan memilih masing-masing.

## Mencampur ketiganya

Program nyata adalah ketiga pola yang saling bersarang: urutan yang berisi
keputusan, keputusan yang berisi loop, loop yang berisi loop
lain. Game Tebak Angka dari Bagian 4 punya ketiganya:

- Seluruh program adalah **urutan**: pilih angka, lalu bermain, lalu umumkan
  hasilnya.
- Bagian *bermain* adalah **loop**: minta tebakan sampai ada yang benar.
- Setiap putaran loop punya **keputusan**: apakah tebakannya terlalu tinggi,
  terlalu rendah, atau benar?

Begitu kamu bisa mengenali ketiga pola itu, kamu bisa membaca program apa saja
dengan bertanya di setiap baris: *yang mana ini?* Sebagian besar baris adalah
urutan. Baris dengan `if` adalah puncak sebuah keputusan. Baris dengan `for` atau
`while` adalah puncak sebuah loop. Itulah sebagian besar isi pemrograman.

::: try-this
Di atas kertas, buat sketsa diagram alir satu halaman untuk *main satu putaran
batu, gunting, kertas melawan komputer*. Coba pakai setidaknya satu dari setiap
pola: urutan langkah untuk menyiapkan permainan, keputusan untuk membandingkan
dua pilihan, dan (opsional) loop kalau kamu ingin bermain lebih dari satu
putaran.
:::

## PR

Masih di kertas. Kamu baru menginstal GCC, compiler C, di Bagian 2.

::: homework
### Soal 1 — Temukan polanya

Untuk setiap skenario, tuliskan **pola mana dari ketiganya** yang menjadi pola
utama. (Beberapa memakai lebih dari satu; sebutkan yang paling penting.)

1. Menghitung kelereng dalam toples.
2. Memutuskan apakah kamu mampu membeli game baru.
3. Mengikuti resep yang tidak punya pilihan.
4. Meminta pengguna memasukkan angka sampai mereka mengetik angka yang valid.
5. Mencetak setiap nama dalam daftar kelas.

### Soal 2 — Hanya urutan

Gambar diagram alir untuk *membuat selembar roti panggang* dengan **hanya** urutan
(tanpa belah ketupat, tanpa loop). Lima sampai tujuh kotak.

### Soal 3 — Urutan dan keputusan

Gambar diagram alir untuk *pergi tidur* dengan tepat satu keputusan. Pertanyaannya
*apakah besok sekolah?*. Kalau ya, tambahkan satu langkah (*pasang alarm*). Kalau
tidak, lewati. Kedua jalur berakhir di *matikan lampu*.

### Tantangan — Ketiga pola

Gambar diagram alir untuk *memberi makan hewan peliharaan*. Programnya harus berisi
ketiga pola:

- **Urutan:** isi mangkuk makanan, lalu isi mangkuk air, lalu panggil hewannya.
- **Loop:** terus panggil sampai hewannya datang *atau* sampai kamu sudah
  memanggil lima kali (menyerah setelah lima).
- **Keputusan:** kalau hewannya datang, beri camilan. Kalau tidak, simpan
  makanannya.

Beri label setiap pola pada diagram alirmu supaya pembaca bisa melihat di mana
pola itu dimulai.
:::

Bingung atau sudah selesai? Buka
[halaman Solusi PR](03-three-building-blocks-solutions.html).
