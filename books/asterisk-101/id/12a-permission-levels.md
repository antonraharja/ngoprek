# 12a. Tingkat izin untuk kantor yang lebih besar

Tiga kelompok dengan dua atau tiga include mudah dibaca. Dengan sepuluh kelompok
dan delapan include, tidak ada lagi yang bisa mengatakan apa yang boleh dihubungi
telepon di lobi. Halaman ini membangun hal yang sama dari tingkat-tingkat,
menunjukkan kesalahan yang mudah terjadi dengan include bertingkat, dan
memeriksa hasilnya dengan sebuah skrip.

Semuanya ada di `exercises/12/practice/12a-levels.conf`. Belum ada telepon
yang memakainya:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/12/practice/12a-levels.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "dialplan reload"
```

## Mulai dengan sebuah tabel

Tulis siapa boleh menghubungi apa sebelum menulis context apa pun:

| | Meja depan | Rekan kerja | Layanan |
|---|---|---|---|
| Lobi | ya | | |
| Gudang | ya | ya | |
| Toko | ya | ya | selama jam kerja |
| Kantor | ya | ya | ya |

Barisnya adalah kelompok telepon, kolomnya adalah context berisi extension. Di
tabel ini setiap baris punya semua yang dimiliki baris di atasnya, ditambah
sesuatu. Kalau sebuah tabel terlihat seperti ini, kamu bisa memakai **tingkat**.

## Tingkat

```ini
[level-1]
include = front-desk

[level-2]
include = level-1
include = internal

[level-3]
include = level-2
include = services
```

Context yang disertakan boleh punya include sendiri. `level-3` berisi `level-2`,
yang berisi `level-1`. Setiap kelompok lalu membutuhkan satu tingkat dan
`invalid`:

```ini
[big-lobby]
include = level-1
include = invalid

[big-warehouse]
include = level-2
include = invalid

[big-office]
include = level-3
include = invalid
```

Saat menambahkan sebuah layanan, kamu menambahkannya ke satu tingkat, dan setiap
kelompok dengan tingkat itu atau yang lebih tinggi mendapatkannya. Di Bab 12 kamu
harus mencari setiap kelompok satu per satu.

| | Include per kelompok (Bab 12) | Tingkat |
|---|---|---|
| Mudah dibaca | kalau kelompoknya sedikit | kalau kelompoknya banyak |
| Kelompok yang berbeda sendiri | sederhana | butuh include tambahan |
| Layanan baru | di beberapa tempat | di satu tempat |

Tingkat tidak selalu lebih baik. Buku ini tetap memakai bentuk yang sederhana,
karena hanya punya tiga kelompok.

## Satu nomor dari banyak nomor

Lobi hanya boleh menghubungi 5501. `internal` berisi semua telepon, jadi terlalu
banyak. Sebuah context kecil meminjamkan tepat satu nomor:

```ini
[front-desk]
exten = 5501,1,Goto(internal,5501,1)
```

`Goto` melompat ke extension yang sebenarnya. Kalau kamu mengubah cara telepon
berdering di `internal`, di sini ikut berubah. Menyalin baris `Dial`-nya akan
menghasilkan versi kedua yang kelak dilupakan orang.

`Goto` ke sebuah context tidak membuka isi context itu yang lain. Penelepon tidak
bisa menghubungi nomor lain dari sana.

## `invalid` milik kelompok, bukan milik tingkat

Rasanya masuk akal untuk menaruh `invalid` di dalam tingkat, karena setiap
kelompok membutuhkannya:

```ini
[wrong-level]
include = internal
include = invalid

[wrong-office]
include = wrong-level
include = services
```

Tanyakan 88:

```bash
sudo asterisk -rx "dialplan show 88@wrong-office"
```

Output:

    [ Included context 'invalid' created by 'pbx_config' ]
      '_X.' =>          1. NoOp(${CALLERID(num)} may not dial ${EXTEN}, or it does not exist)
    ...
    [ Included context 'services' created by 'pbx_config' ]
      '88' =>           1. Answer()
    ...

Asterisk menelusuri `wrong-level` **sampai habis**, dengan semua yang
disertakannya, sebelum melihat include berikutnya:

```flowchart
N a action 0 0 wrong-office
N b action 1 0 wrong-level
N c action 1 1 internal|88 tidak ada
N d action 1 2 invalid|cocok, berhenti
N e action 2 0 services|tidak pernah tercapai
E a b
E b c route=down
E c d route=down
E b e
```

Jadi aturan dari Bab 12, "`invalid` terakhir", punya bagian kedua: terakhir **di
context milik telepon**, dan tidak di tempat lain.

## Include dengan waktu

Sebuah include bisa berlaku hanya pada waktu tertentu:

```ini
[big-store]
include = level-2
include = services,08:00-17:00,mon-fri,*,*
include = invalid
```

Keempat bagiannya adalah jam, hari dalam minggu, tanggal, dan bulan. Bab 13
menjelaskan cara menulisnya. Di luar waktu itu, barisnya seolah-olah tidak ada.
Panggilan dari toko ke 88 pada Sabtu malam:

    -- Executing [88@big-store:1] NoOp("PJSIP/104-0000001b", "5504 may not dial 88, or it does not exist") in new stack

`dialplan show 88@big-store` juga memperhatikan jam. Di malam hari perintah itu
hanya menampilkan `invalid`. Kalau sebuah nomor berfungsi di pagi hari dan tidak
di sore hari, cari include yang memakai waktu.

## Periksa rencananya dengan sebuah skrip

Kamu mengubah sebuah tingkat. Apakah lobi masih tertutup? Dengan empat kelompok
dan lima nomor, itu dua puluh panggilan, atau satu skrip. `exercises/12/plan.txt`
berisi tabel dari awal halaman dalam bentuk yang bisa dibaca program:

    # group         number  context that must answer
    big-lobby       5501    front-desk
    big-lobby       5502    invalid
    big-office      88      services
    wrong-office    88      services

`exercises/12/check-plan.sh` bertanya dengan `dialplan show` untuk setiap baris
dan membandingkan context pertama dengan kolom ketiga. Ini bagian yang
mengerjakannya:

```bash
    found=$(asterisk -rx "dialplan show $number@$group" < /dev/null \
        | grep -o "ontext '[^']*'" | head -n 1 | cut -d "'" -f 2) || true
```

`grep -o` menemukan `ontext 'services'`, `head` menyimpan yang pertama, dan `cut`
mengambil teks di antara tanda kutip. Huruf C sengaja tidak ditulis: keluarannya
berisi `Context` dan juga `Included context`.

```bash
sudo bash exercises/12/check-plan.sh exercises/12/plan.txt
```

Output:

    ok     big-lobby 5501 front-desk
    ok     big-lobby 5502 invalid
    ok     big-lobby 88 invalid
    ok     big-warehouse 5501 front-desk
    ok     big-warehouse 5502 internal
    ok     big-warehouse 88 invalid
    ok     big-office 5503 internal
    ok     big-office 88 services
    ok     big-office 12345 invalid
    WRONG  wrong-office 88: expected services, found invalid
    1 wrong

Baris dengan `WRONG` adalah kesalahan dari bagian di atas. Tulis juga nomor-nomor
yang harus **ditolak**. Izin yang kurang akan dilaporkan rekan kerja dalam satu
jam. Izin yang kelebihan dilaporkan oleh tagihan telepon.

::: try-this
Masukkan telepon 104 ke `big-lobby`: ubah `context=` di
`/etc/asterisk/pjsip.d/phones.conf`, lalu jalankan `pjsip reload`. Hubungi 5501,
5502, dan 88. Setelah itu kembalikan ke `warehouse`.
:::

## PR

::: homework
### Soal 1 — Baca tingkatnya

Jawab dari file, lalu periksa dengan `dialplan show`.

1. Context mana saja yang dilalui panggilan dari `big-office` ke 5502, dan dalam
   urutan apa, sampai menemukan kecocokan?
2. `front-desk` dan `internal` sama-sama berisi 5501. Mana yang dipakai
   `big-warehouse`? Apakah penelepon menyadarinya?
3. Kamu menambahkan `include = services` ke `level-1`. Kelompok mana yang
   berubah?

### Soal 2 — Ruang rapat

Telepon di ruang rapat bisa menghubungi semua rekan kerja dan tes echo 86, tapi
tidak layanan lain. `exercises/12/homework/12a-01-meeting-room.conf`.

### Tantangan — Rencanamu sendiri

Tulis sebuah `plan.txt` untuk context yang sebenarnya, `office`, `store`, dan
`warehouse`, dengan minimal satu nomor yang ditolak untuk masing-masing. Biarkan
skripnya memeriksa.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](12a-permission-levels-solutions.html).
