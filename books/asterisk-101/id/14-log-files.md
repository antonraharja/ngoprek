# 14. File log

"Kemarin jam setengah tiga saya menelepon toko dan tidak ada yang menjawab."
Kemarin kamu tidak sedang membuka console. Asterisk menulis informasi yang
sama ke file, kalau kamu menyuruhnya. Di bab ini kamu menentukan apa yang
masuk ke file mana, menjaga supaya file-file itu tidak memenuhi disk, dan
mencari di dalamnya.

## Apa yang bisa ditulis Asterisk

Setiap pesan punya level:

| Level | Isi |
|---|---|
| `error` | Sesuatu tidak jalan. |
| `warning` | Sesuatu kemungkinan salah. |
| `notice` | Sesuatu yang perlu diketahui, misalnya login yang ditolak. |
| `verbose` | Setiap langkah dari setiap panggilan. |
| `dtmf` | Setiap tombol yang ditekan penelepon. |
| `security` | Setiap login, berhasil atau tidak. |
| `debug` | Detail untuk developer. Sangat besar. |

Setelah instalasi, yang ditulis hanya notice, warning, dan error, ke
`/var/log/asterisk/messages.log`. File itu tidak memuat apa pun tentang
panggilan yang gagal diam-diam, dan tidak memuat apa pun tentang login yang
berhasil.

## Tiga file

`exercises/14/logger.conf`:

```ini
[general]
dateformat=%F %T
appendhostname=no

[logfiles]
; The console you open with "asterisk -r".
console => notice,warning,error

; Problems only. Short enough to read from start to end.
messages.log => notice,warning,error

; Every dialplan step of every call, plus the keys callers press.
full.log => notice,warning,error,verbose(3),dtmf

; Logins and refused requests. Kept in its own file for Chapter 32.
security.log => security
```

Setiap baris di bawah `[logfiles]` adalah nama file dan level yang masuk ke
dalamnya. `verbose(3)` berarti pesan verbose sampai level 3, sama seperti
`-vvv` di console.

- `messages.log` pendek. Baca kalau ada yang tidak jalan.
- `full.log` berisi semua hal tentang setiap panggilan. Cari di dalamnya,
  jangan dibaca seluruhnya.
- `security.log` mencatat siapa yang login dan siapa yang ditolak. Bab 32
  memakainya untuk memblokir penyerang.

Pasang dan reload logger-nya:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/14/logger.conf /etc/asterisk/
sudo asterisk -rx "logger reload"
sudo asterisk -rx "logger show channels"
```

Perintah terakhir menampilkan daftar file dan level-nya. Buat sebuah
panggilan, lalu lihat:

```bash
sudo tail /var/log/asterisk/full.log
```

::: warn
`full.log` memuat siapa menelepon siapa, jam berapa, dan setiap tombol yang
ditekan, termasuk PIN. Beri izin baca hanya kepada orang yang
membutuhkannya. Hapus `dtmf` dari baris itu kalau kamu sudah tidak
memerlukannya.
:::

## Jangan sampai disk penuh

`full.log` bertambah besar dengan setiap panggilan. `logrotate` memulai file
baru setiap hari dan menghapus yang lama. Paket Asterisk membawa aturan yang
menyimpan empat minggu, satu file per minggu. Ganti dengan aturan yang
merotasi setiap hari:

```ini
/var/log/asterisk/*.log /var/log/asterisk/*_log {
	su asterisk asterisk
	daily
	rotate 30
	missingok
	notifempty
	compress
	delaycompress
	dateext
	sharedscripts
	postrotate
		/usr/sbin/asterisk -rx 'logger reload' > /dev/null 2>&1 || true
	endscript
}
```

Setelah mengganti nama file-file itu, aturan ini menyuruh Asterisk membuka
file baru. Kalau tidak, Asterisk akan terus menulis ke file lama.

```bash
sudo install -m 644 exercises/14/asterisk.logrotate /etc/logrotate.d/asterisk
sudo logrotate --force /etc/logrotate.d/asterisk
ls /var/log/asterisk
```

Kamu seharusnya melihat `full.log` dan, di sebelahnya, satu file dengan
tanggal. `install -m 644` itu penting: `logrotate` mengabaikan aturan yang
boleh ditulis oleh semua orang.

Berapa lama kamu boleh, atau harus, menyimpan data seperti ini tergantung pada
hukum dan organisasimu. Cari tahu sebelum kamu mengatur `rotate`.

## Membaca satu baris

    [2026-12-12 08:24:39] VERBOSE[7600][C-00000003] pbx.c: Executing [s@dial-out:3] ...

| Bagian | Arti |
|---|---|
| `2026-12-12 08:24:39` | Tanggal dan jam. |
| `VERBOSE` | Level-nya. |
| `7600` | Nomor thread. Tidak dibutuhkan di sini. |
| `C-00000003` | **Panggilannya**. Semua baris dari satu panggilan punya nomor yang sama. |
| `pbx.c` | Bagian Asterisk yang menulis baris itu. |

Nomor panggilan inilah yang membuat file-nya berguna. Kalau beberapa panggilan
berjalan bersamaan, baris-barisnya bercampur. Satu `grep` memisahkannya lagi.

## Menemukan satu panggilan

`exercises/14/sample-full.log` berasal dari server yang dialplan-nya sudah
lengkap sesuai buku ini, jadi beberapa context di dalamnya masih baru bagimu.
Seseorang berkata: "Saya menelepon nomor luar jam 08:24 dan mendapat nada
sibuk. Extension saya 5502."

Pertama, temukan satu baris dari panggilan itu:

```bash
grep 5502 exercises/14/sample-full.log | head -n 1
```

Output:

    [2026-12-12 08:24:39] VERBOSE[7600][C-00000003] pbx.c: Executing [s@dial-out:1]
    NoOp("PJSIP/102-00000003", "Outside call from 5502 to 02100009999") in new stack

Lalu ambil seluruh panggilannya:

```bash
grep C-00000003 exercises/14/sample-full.log
```

Menjelang akhir tertulis:

    app_dial.c: Called PJSIP/02100009999@provider
    app_dial.c: Everyone is busy/congested at this time (1:1/0/0)

Server kita mengirim panggilan ke provider, dan jawabannya "busy". Nomor yang
dihubungi memang sedang sibuk. Sistem teleponnya bekerja sebagaimana mestinya.

Inilah sebabnya dialplan di buku ini dimulai dengan `NoOp` yang berisi
penelepon dan nomornya: itulah baris yang kamu cari nanti.

## Mengikuti sebuah file

```bash
sudo tail -f /var/log/asterisk/full.log | grep --line-buffered 5503
```

menampilkan baris-baris baru yang berisi 5503 saat baris itu ditulis. Ctrl+C
menghentikannya.

::: try-this
Minta seseorang meneleponmu sementara kamu mengamati `full.log`. Bisakah kamu
tahu dari file itu saja siapa yang lebih dulu menutup telepon?
:::

## Lebih lanjut tentang bab ini

Satu halaman membahasnya lebih dalam, dengan contoh dan PR tambahan:

- [14a Lima keluhan dan satu log](14a-complaints-and-the-log.html)

## PR

Pakai `exercises/14/sample-full.log`.

::: homework
### Soal 1 — Berapa panggilan?

Ada berapa panggilan berbeda di dalam file? `grep -o` hanya mencetak bagian
yang cocok.

### Soal 2 — Ditolak

Panggilan mana yang ditolak oleh dialplan? Temukan penelepon dan nomor untuk
masing-masing.

### Soal 3 — Apa yang dilakukan pelanggan?

Satu panggilan datang dari luar. Dari nomor berapa? Apa yang pertama kali
didengar penelepon, dan kapan?

### Tantangan — Tabel panggilan

Cetak satu baris untuk setiap panggilan, berisi waktu dan hal pertama yang
dilakukannya. Langkah pertama setiap panggilan punya priority 1 di context
untuk telepon atau untuk provider.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](14-log-files-solutions.html).
