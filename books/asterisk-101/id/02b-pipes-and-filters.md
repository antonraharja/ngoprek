# 02b. Pipe dan filter

Bab 2 menghitung panggilan dengan satu baris perintah yang panjang. Halaman ini menunjukkan
bagaimana baris seperti itu dibangun, sepotong demi sepotong, dan menambahkan yang sering
kurang: pola pencarian yang tepat, menjumlahkan angka, dan menyimpan hasilnya. Asterisk
menulis semua log-nya sebagai teks, jadi kamu akan memakai ini sampai bab terakhir.

Semua contoh memakai `exercises/02/calls.log`: tanggal dan waktu, penelepon, nomor yang
dihubungi, hasil, detik. Supaya mengetik lebih sedikit, masuk ke direktorinya:

```bash
cd ~/exercises/02
```

## Bangun sepotong demi sepotong

Pertanyaannya: telepon mana dihubungi berapa kali? Mulai dengan bagian yang menemukan
datanya, dan lihat keluarannya sebelum kamu menambahkan perintah berikutnya.

```bash
cut -d';' -f3 calls.log | head -n 4
```

Output:

    5501
    5503
    5501
    5504

Ini kolom yang benar. Hitung baris yang sama:

```bash
cut -d';' -f3 calls.log | uniq -c | head -n 4
```

Output:

          1 5501
          1 5503
          1 5501
          1 5504

5501 muncul dua kali. `uniq` hanya membandingkan sebuah baris dengan baris sebelumnya. Jadi
baris yang sama harus bersebelahan dulu:

```bash
cut -d';' -f3 calls.log | sort | uniq -c
```

Output:

         10 5501
          9 5502
          9 5503
         12 5504

`head -n 4` di akhir baris yang belum selesai membuat keluarannya pendek. Hapus kalau
barisnya sudah benar. Dan lakukan pemeriksaan cepat: 10 + 9 + 9 + 12 adalah 40, dan file-nya
punya 40 baris. Kalau jumlahnya salah, sebuah filter membuang terlalu banyak.

## Cari tepat yang kamu maksud

`grep 5501` menemukan 5501 di mana pun di dalam baris. Tanda-tanda ini membuat pola menjadi
tepat:

| Tanda | Arti | Contoh |
|---|---|---|
| `^` | awal baris | `^2026-12-08` |
| `$` | akhir baris | `;0$` |
| `.` | satu karakter apa saja | `550.` |
| `.*` | apa saja, juga kosong | `;5503;.*BUSY` |
| `[12]` | salah satu dari karakter ini | `550[12]` |

Selalu tulis pola di antara tanda kutip tunggal. Kalau tidak, shell mengganti sebagian tanda
ini sendiri.

```bash
grep -c 5501 calls.log
```

Output:

    19

```bash
grep -c ';5501;55' calls.log
```

Output:

    9

Angka pertama menghitung semua baris dengan 5501. Yang kedua hanya baris di mana ada nomor
lain setelahnya: panggilan *dari* 5501.

Apa yang terjadi pada 8 Desember antara jam sembilan dan sepuluh?

```bash
grep '^2026-12-08 09:' calls.log
```

Output:

    2026-12-08 09:03:45;5503;5501;ANSWERED;100
    2026-12-08 09:13:17;5503;5504;ANSWERED;179
    ...

Dengan dua perintah `grep` berurutan, kedua syaratnya harus benar. `grep -E 'a|b'` berarti
yang satu *atau* yang lain:

```bash
grep '^2026-12-08' calls.log | grep -c ANSWERED
```

Output:

    14

```bash
grep -c -E 'BUSY|NO ANSWER' calls.log
```

Output:

    15

`-B 1` dan `-A 1` juga mencetak satu baris sebelum dan satu baris sesudah yang cocok. Di
sebuah log, alasannya sering ada di sana:

```bash
grep -B 1 -A 1 ';390$' calls.log
```

Output:

    2026-12-08 10:02:38;5502;5501;ANSWERED;198
    2026-12-08 10:14:17;5501;5504;ANSWERED;390
    2026-12-08 10:23:38;5504;5501;NO ANSWER;0

## Potong menurut posisi

Tanggal tidak punya `;` di dalamnya. `cut -c` menghitung karakter, bukan kolom. Jamnya ada di
karakter 12 dan 13:

```bash
cut -c12-13 calls.log | sort | uniq -c
```

Output:

         16 08
         16 09
          8 10

Dan `-f2,3` menyimpan dua kolom. Siapa paling sering menghubungi siapa?

```bash
cut -d';' -f2,3 calls.log | sort | uniq -c | sort -rn | head -n 3
```

Output:

          6 5503;5501
          5 5503;5504
          5 5502;5503

## Menghitung dengan awk

Perintah-perintah sejauh ini bisa menghitung baris, tapi tidak bisa menjumlahkan detik. `awk`
bisa. Ia membaca file baris demi baris dan membagi setiap baris menjadi `$1`, `$2` dan
seterusnya:

```bash
awk -F';' '$5 > 300' calls.log
```

Output:

    2026-12-07 08:12:00;5502;5503;ANSWERED;383
    2026-12-07 08:54:16;5501;5503;ANSWERED;318
    2026-12-07 09:07:17;5502;5504;ANSWERED;346
    2026-12-08 08:18:43;5502;5503;ANSWERED;340
    2026-12-08 10:14:17;5501;5504;ANSWERED;390

`-F';'` adalah pemisahnya. Bagian di dalam tanda kutip adalah sebuah syarat, dan `awk`
mencetak baris yang memenuhinya. Kurung kurawal berisi apa yang dilakukan dengan setiap baris.
Bagian setelah `END` berjalan satu kali, setelah baris terakhir:

```bash
awk -F';' '{ s += $5 } END { print s }' calls.log
```

Output:

    4760

`s += $5` menambahkan kolom 5 ke `s`. Dengan syarat di depannya, hanya sebagian baris yang
dihitung. Jumlah panggilan yang dijawab, detiknya, dan rata-ratanya:

```bash
awk -F';' '$4 == "ANSWERED" { n++; s += $5 } END { print n, s, s/n }' calls.log
```

Output:

    25 4760 190.4

Satu jumlah untuk setiap penelepon membutuhkan sebuah daftar, `s[$2]`, dengan penelepon
sebagai key:

```bash
awk -F';' '{ s[$2] += $5 } END { for (p in s) print p, s[p] }' calls.log | sort
```

Output:

    5501 1340
    5502 1759
    5503 1026
    5504 635

Bab 2 menghitung panggilan terbanyak untuk 5503. Waktu bicara terlama adalah milik 5502. Dua
pertanyaan, dua jawaban.

## Ke mana keluarannya pergi?

Sebuah program punya dua keluaran: satu untuk hasil dan satu untuk pesan kesalahan. `>` hanya
mengambil yang pertama:

```bash
grep BUSY calls.log nosuch.log > busy.txt
```

Output:

    grep: nosuch.log: No such file or directory

| Ditulis | Yang dilakukan |
|---|---|
| `> file` | hasil ke sebuah file, menggantikan isinya |
| `>> file` | hasil ke akhir sebuah file |
| `2> file` | pesan kesalahan ke sebuah file |
| `2> /dev/null` | membuang pesan kesalahan |
| `\| tee file` | ke sebuah file, dan juga ke layar atau perintah berikutnya |

::: warn
Jangan pernah menulis ke file yang sedang kamu baca. `sort calls.log > calls.log`
meninggalkan **file kosong**: shell mengosongkannya sebelum `sort` mulai membaca. Tulis ke
file baru, atau pakai `sort -o calls.log calls.log`, yang membaca semuanya dulu.
:::

## Simpan

Kalau kamu membutuhkan sebuah baris untuk ketiga kalinya, taruh di sebuah file.
`exercises/02/practice/02b-report.sh` berisi empat baris dari halaman ini. `"$1"` mewakili
kata pertama setelah nama script-nya:

```bash
bash practice/02b-report.sh calls.log
```

Output:

    Calls in the file:
    40
    Results:
         25 ANSWERED
          9 NO ANSWER
          6 BUSY
    ...

Tanpa nama file, ia mengatakan cara memakainya lalu berhenti. Baca dengan `less`. Kamu
mengenal setiap perintah di dalamnya.

::: try-this
Cetak tiga panggilan terlama, yang paling lama di atas, dengan `sort` dan `head`. Lalu lakukan
hal yang sama hanya untuk panggilan dari 5502. Di bagian mana `grep`-nya ditempatkan, dan
apakah itu berpengaruh?
:::

## PR

::: homework
### Soal 1 — Satu jam yang buruk

Panggilan mana pada 8 Desember antara 9:00 dan 9:59 yang *tidak* tersambung dengan siapa pun?

### Soal 2 — Sulit dihubungi

Hitung untuk setiap nomor yang *dihubungi* berapa panggilan yang tidak dijawab, angka terbesar
di atas. Siapa yang paling sulit dihubungi?

### Tantangan — Menit per jam

Jumlahkan detik bicara untuk setiap jam dalam sehari. Di `awk`, `substr($1, 12, 2)` mengambil
dua karakter dari kolom pertama, mulai dari yang kedua belas.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](02b-pipes-and-filters-solutions.html).
