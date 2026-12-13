# 09. Menulis dialplan

Dialplan menentukan apa yang terjadi pada setiap panggilan. Kamu sudah memakai
dua dialplan kecil. Bab ini menjelaskan bentuk sebuah baris, menambahkan
langkah yang bergantung pada bagaimana sebuah panggilan berakhir, dan memecah
dialplan menjadi beberapa file.

## Satu baris, kata demi kata

    exten = 1000,1,Answer()
        same = n,Wait(1)

| Bagian | Nama | Arti |
|---|---|---|
| `exten =` | | Di sini sebuah extension dimulai. |
| `1000` | extension | Nomor yang ditekan. |
| `1` | priority | Nomor langkah. Yang pertama harus 1. |
| `Answer()` | aplikasi | Apa yang harus dilakukan. |
| `same =` | | Extension yang sama dengan baris di atasnya. |
| `n` | priority | *next*: nomor sebelumnya ditambah satu. |
| `Wait(1)` | | Aplikasi dengan argumen di dalam tanda kurung. |

Kamu juga akan melihat `exten =>` sebagai ganti `exten =`. Keduanya sama.
Indentasinya untuk pembaca, Asterisk mengabaikannya.

Langkah-langkahnya dijalankan berurutan, 1, 2, 3, sampai panggilan berakhir
atau tidak ada langkah berikutnya.

## Aplikasi yang sudah dipakai sejauh ini

| Aplikasi | Yang dilakukan |
|---|---|
| `Answer()` | Menjawab panggilan. Sebelum itu, panggilannya belum tersambung. |
| `Wait(1)` | Menunggu satu detik. Setelah `Answer`, ini memberi waktu bagi suara untuk mulai mengalir, supaya kata pertama tidak terpotong. |
| `Playback(name)` | Memutar file suara. |
| `Dial(PJSIP/101,20)` | Memanggil sebuah endpoint dan menghubungkannya, dengan waktu berdering paling lama 20 detik. |
| `Echo()` | Mengirim semuanya kembali ke penelepon. |
| `Busy(10)` | Memutar nada sibuk, sampai 10 detik. |
| `Hangup()` | Mengakhiri panggilan. |
| `NoOp(text)` | Tidak melakukan apa-apa. Teksnya muncul di console, dan itu berguna untuk mencari masalah. |

## Bagaimana panggilannya berakhir?

Di Bab 7, penelepon tidak mendengar apa-apa saat 102 sibuk. `Dial` menyimpan
hasilnya di variabel `DIALSTATUS`:

| Nilai | Arti |
|---|---|
| `ANSWER` | Panggilan dijawab. |
| `BUSY` | Telepon sedang sibuk. |
| `NOANSWER` | Telepon berdering sampai waktunya habis. |
| `CHANUNAVAIL` | Telepon tidak tersambung, atau menolak panggilan. |
| `CONGESTION` | Panggilan tidak bisa tersambung. |
| `CANCEL` | Penelepon menutup telepon saat masih berdering. |

Apa yang terjadi saat seseorang *menolak* panggilan tergantung teleponnya.
Sebagian menjawab "busy here", yang menghasilkan `BUSY`. Yang lain menjawab
"declined", yang menghasilkan `CHANUNAVAIL`.

Saat sebuah panggilan dijawab lalu berakhir, Asterisk mengakhiri kedua leg dan
tidak lanjut ke langkah berikutnya. Langkah-langkah setelah `Dial`
hanya dijalankan kalau tidak ada yang menjawab:

```ini
exten = 102,1,NoOp(Call from ${CALLERID(num)} to 102)
    same = n,Dial(PJSIP/102,20)
    same = n,NoOp(Dial ended with ${DIALSTATUS})
    same = n,GotoIf($["${DIALSTATUS}" = "BUSY"]?busy)
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()
    same = n(busy),Busy(10)
    same = n,Hangup()
```

`${NAME}` diganti dengan nilai sebuah variabel. `GotoIf` melompat saat sebuah
kondisi benar:

    GotoIf(condition?label)

Kondisinya ditulis sebagai `$[ ... ]`. Di sini kondisi itu membandingkan dua
teks, keduanya di dalam tanda kutip supaya nilai kosong tidak merusak barisnya.
`(busy)` setelah sebuah priority adalah **label**, yaitu nama untuk langkah
ini. Kalau tidak ada lompatan, panggilan lanjut saja ke baris berikutnya.

Saat 102 sibuk, console menampilkan:

    -- Executing [102@office:2] Dial("PJSIP/101-00000000", "PJSIP/102,20") in new stack
    -- Called PJSIP/102
      == Everyone is busy/congested at this time (1:1/0/0)
    -- Executing [102@office:3] NoOp("PJSIP/101-00000000", "Dial ended with BUSY") in new stack
    -- Executing [102@office:4] GotoIf("PJSIP/101-00000000", "1?busy") in new stack
    -- Goto (office,102,7)
    -- Executing [102@office:7] Busy("PJSIP/101-00000000", "10") in new stack

`1?busy` berarti kondisinya benar. Kondisi yang salah menampilkan `0?busy`.

## Pecah dialplan menjadi beberapa file

Dialplan bertambah panjang. Sebagai ganti satu file panjang, buku ini memakai
file utama yang pendek, `exercises/09/extensions.conf`:

```ini
[general]
static=yes
writeprotect=no
clearglobalvars=no

[globals]

; Everything else is in its own file in /etc/asterisk/extensions.d/
#include "extensions.d/*.conf"
```

`#include` membaca file lain seolah-olah teksnya ada di tempat ini. Path-nya
relatif terhadap `/etc/asterisk`. Di sini `#` tidak memulai komentar.

- `[general]` dan `[globals]` adalah bagian khusus. `[globals]` menyimpan
  variabel untuk seluruh dialplan. Untuk sekarang isinya kosong.
- `static=yes` dan `writeprotect=no` adalah pengaturan yang biasa dipakai.
  `clearglobalvars=no` mempertahankan variabel global saat reload.

Ganti dialplan lama dengan memasang file-file baru:

    $ sudo install -o asterisk -g asterisk -m 640 exercises/09/extensions.conf /etc/asterisk/
    $ sudo install -o asterisk -g asterisk -m 640 exercises/09/extensions.d/09-basics.conf /etc/asterisk/extensions.d/
    $ sudo asterisk -rx "dialplan reload"

::: warn
Harus selalu ada paling sedikit satu file yang cocok dengan
`extensions.d/*.conf`. Kalau direktorinya kosong, Asterisk menolak membaca
seluruh dialplan dan mengatakan bahwa include itu "does not exist".
:::

Context yang sama boleh muncul di beberapa file. Asterisk menggabungkan
bagian-bagiannya. PR memanfaatkan hal itu: setiap file awal menambahkan satu
extension ke `[office]`.

::: try-this
Tekan 1001, tes echo, lalu bicara. Kamu mendengar suaramu sendiri dengan sedikit
jeda. Itulah waktu yang dibutuhkan suaramu untuk pergi ke server dan kembali.
Tekan `#` untuk keluar. Tes echo memberitahumu apakah suara berfungsi di
*kedua* arah, jadi ini hal pertama yang dicoba saat seseorang mengeluhkan suara.
:::

## Membaca dialplan orang lain

Baca seperti sebuah program: cari context teleponnya, cari nomornya, lalu ikuti
langkah-langkahnya dengan jarimu. Saat ada kondisi, tentukan nilainya lalu
lompat. Setelah itu bandingkan dengan console. Kalau keduanya berbeda, lihat
langkah terakhir yang masih sama.

## Lebih lanjut tentang bab ini

Dua halaman membahasnya lebih dalam, dengan contoh dan PR tambahan. Baca setelah
PR di bawah, atau kembali lagi nanti:

- [09a Label, lompatan, dan perulangan](09a-labels-and-loops.html)
- [09b Membaca dialplan langkah demi langkah](09b-reading-step-by-step.html)

## PR

Salin setiap file ke `/etc/asterisk/extensions.d/` dengan nama yang tertulis di
baris-baris pertamanya, lalu reload.

::: homework
### Soal 1 — Jam buka

3091 menjawab, menunggu satu detik, mengucapkan "hours", lalu 8, lalu 17.
`exercises/09/homework/01-shop-hours.conf`.

### Soal 2 — Kesempatan kedua

3092 membunyikan telepon 102 selama sepuluh detik, lalu 101 selama sepuluh
detik. Kalau tidak ada yang menjawab, 3092 memutar `vm-nobodyavail`.
Kalau kamu menelepon dari 101, teleponmu sendiri berdering di paruh kedua. Itu
tidak masalah untuk uji coba.
`exercises/09/homework/02-second-chance.conf`.

### Soal 3 — Perbaiki dialplan-nya

3093 seharusnya mengucapkan "hello world" dan angka 2026. Ada tiga kesalahan di
dalamnya. `exercises/09/homework/03-fix-the-dialplan.conf`.

### Tantangan — Hitung mundur

3094 menghitung dari 5 turun ke 1 lalu berbunyi bip, dengan sebuah label dan
lompatan ke belakang. `exercises/09/homework/04-countdown.conf`.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](09-writing-a-dialplan-solutions.html).
