# 08. Console Asterisk

Kamu sudah memakai console untuk mengamati panggilan. Console bisa lebih dari
itu: menampilkan siapa yang tersambung, panggilan mana yang sedang berjalan,
menjelaskan setiap aplikasi, dan mengatur seberapa banyak yang ditampilkannya.

## Dua cara masuk

```bash
sudo asterisk -rvvv
```

membuka console dan tetap di sana sampai kamu mengetik `exit`.

```bash
sudo asterisk -rx "pjsip show contacts"
```

menjalankan satu perintah lalu kembali. Bentuk ini cocok untuk script dan untuk
melihat sekilas. Di dalam console kamu hanya mengetik bagian di antara tanda
kutip.

`-r` berarti *sambungkan ke Asterisk yang sudah berjalan*. `-x` berarti
*jalankan perintah ini*. Setiap `v` setelah `-r` meminta lebih banyak detail.

::: note
Keluar dari console tidak menghentikan Asterisk. Perintah yang menghentikannya
adalah `core stop now`. Kamu tidak membutuhkannya: pakai `systemctl`.
:::

## Tombol-tombolnya

- **Tab** melengkapi sebuah perintah. Kalau ditekan dua kali, Tab
  menampilkan apa saja yang bisa mengikutinya. Ketik `pjsip show ` lalu
  tekan Tab dua kali.
- **Panah atas** memunculkan lagi perintah-perintah sebelumnya.
- `help pjsip show` menampilkan daftar perintah yang dimulai dengan
  kata-kata itu, dengan penjelasan singkat.
- `!` menjalankan perintah shell Linux, misalnya `!ls /etc/asterisk`.

## Apa yang tersambung?

| Perintah | Yang ditampilkan |
|---|---|
| `pjsip show endpoints` | Setiap akun, dan apakah ada telepon yang tersambung. |
| `pjsip show contacts` | Alamat setiap telepon yang tersambung. |
| `pjsip show endpoint 101` | Semua pengaturan satu akun. |
| `pjsip show registrations` | Akun-akun yang dimiliki server ini di server lain (Bab 18). |

`pjsip show endpoint 101` mencetak lebih dari seratus pengaturan. Sebagian
besar tidak pernah kamu tulis: itu adalah nilai default. Kalau sebuah telepon
tidak berperilaku seperti yang tertulis di `pjsip.conf`, bandingkan file itu
dengan output ini. Output ini menunjukkan apa yang *dipakai* Asterisk, bukan
apa yang kamu kira sudah kamu ketik.

## Apa yang sedang terjadi sekarang?

Saat 101 sedang berbicara dengan 102:

```bash
sudo asterisk -rx "core show channels"
```

Output:

    Channel              Location             State   Application(Data)
    PJSIP/102-00000003   (None)               Up      AppDial((Outgoing Line))
    PJSIP/101-00000002   102@office:1         Up      Dial(PJSIP/102,20)
    2 active channels
    1 active call
    2 calls processed

Satu panggilan, dua channel. `Location` menunjukkan di baris dialplan mana
sebuah channel berada: 101 masih di langkah 1, yaitu `Dial`. 102 adalah pihak
yang dipanggil, jadi ia tidak berada di extension mana pun.

`core show channel PJSIP/101-00000002` menampilkan semua hal tentang satu
channel. `channel request hangup PJSIP/101-00000002` mengakhirinya. Pakai Tab
untuk nama-nama yang panjang.

::: try-this
Hubungi 1000 dan cepat-cepat ketik `core show channels` selagi pesannya
diputar. Berapa channel yang kamu lihat, dan mengapa?
:::

## Apa yang dibacanya dari file-fileku?

```bash
sudo asterisk -rx "dialplan show store"
```

Output:

    [ Context 'store' created by 'pbx_config' ]
      '101' =>          1. Dial(PJSIP/101,20)              [extensions.conf:27]
                        2. Hangup()                        [extensions.conf:28]

    -= 1 extension (2 priorities) in 1 context. =-

Kolom kanan menunjukkan file dan barisnya. Kalau file-nya banyak, ini cara
tercepat untuk mencari tahu dari mana sesuatu berasal.

## Manual bawaan

Asterisk berisi penjelasan tentang semua yang bisa kamu tulis di dialplan:

| Perintah | Yang dijelaskan |
|---|---|
| `core show applications` | Daftar semua aplikasi. |
| `core show application Playback` | Satu aplikasi, misalnya `Playback` atau `Dial`. |
| `core show functions` | Daftar semua fungsi, misalnya `CALLERID`. |
| `core show function CALLERID` | Satu fungsi. |
| `config show help res_pjsip endpoint` | Semua pengaturan sebuah endpoint di `pjsip.conf`. |

```bash
sudo asterisk -rx "core show application Playback"
```

Output:

    ...
    [Synopsis]
    Play a file.
    ...
    [Syntax]
    Playback(filename[&filename2[&...]][,options])

Kurung siku berarti *opsional*. Jadi `Playback` membutuhkan satu nama file,
bisa memutar beberapa file berurutan kalau digabung dengan `&`, dan menerima
opsi setelah koma. Penjelasan ini selalu cocok dengan versimu. Halaman-halaman
di internet sering tidak.

## Output lebih banyak atau lebih sedikit

Level **verbose** menentukan seberapa banyak console bercerita tentang
panggilan:

Input:

```text
core set verbose 3
core set verbose 0
```

Level 3 menampilkan setiap langkah dari setiap panggilan, dan itulah yang
dipakai buku ini. Di server yang sibuk, kembalikan ke 0 setelah selesai. Selain
pesan verbose ada *notice*, *warning*, dan *error*. Ketiganya muncul di level
mana pun.

## Reload

| Yang kamu ubah | Perintah |
|---|---|
| `extensions.conf` dan file-file yang di-include-nya | `dialplan reload` |
| `pjsip.conf` dan file-file yang di-include-nya | `pjsip reload` |
| file lain | `module reload NAME`, misalnya `module reload app_queue` |
| port dan transport | `core restart now` |
| tidak ada, tapi kamu ingin restart setelah panggilan terakhir berakhir | `core restart when convenient` |

Reload setelah setiap perubahan. Salah ketik menghasilkan peringatan saat itu
juga, dan kamu masih ingat apa yang baru saja kamu ubah. Tapi `asterisk -rx`
tidak menampilkan peringatan itu: bisa saja tertulis `reloaded successfully`
padahal separuh telepon sudah hilang. Jadi biarkan sebuah console terbuka di
jendela kedua, atau periksa setiap kali setelah reload:

```bash
sudo tail /var/log/asterisk/messages.log
```

## PR

::: homework
### Soal 1 — Tiga pertanyaan

Jawab pertanyaan ini dengan perintah console:

1. Alamat mana yang dipakai telepon 101 sekarang?
2. Codec apa saja yang boleh dipakai telepon 102?
3. Berapa panggilan yang sudah ditangani Asterisk sejak dijalankan, dan
   kapan Asterisk dijalankan?

### Soal 2 — Baca manualnya

Pakai `core show application` untuk mencari tahu:

1. Apa perbedaan antara `Wait` dan `WaitExten`?
2. Bagaimana cara membuat `Dial` memutar musik tunggu untuk penelepon,
   bukan nada dering?

### Tantangan — Monitor kecil

Tulis satu baris untuk shell Linux yang menampilkan jumlah panggilan aktif
setiap dua detik. `watch` mengulang sebuah perintah, `grep` memilih satu baris.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](08-asterisk-console-solutions.html).
