# 02. Baris perintah Linux

Server Asterisk tidak punya desktop dan tidak punya mouse. Kamu mengetik
perintah, dan kamu mengubah file teks. Bab ini membahas perintah-perintah
yang dipakai di buku ini. Kamu tidak perlu menghafal semuanya: kembali ke
sini saat kamu membutuhkannya.

Kamu bisa berlatih di terminal Linux mana pun. Kalau belum punya, baca bab
ini sekali lalu lanjutkan. Kembali untuk mengerjakan PR-nya setelah Bab 4, saat
server sudah siap dan file latihannya sudah ada di sana.

Perintah ada di blok yang bisa kamu salin dan tempel apa adanya. Yang
dicetak perintah itu ada di bawah **Output:**. Yang kamu ketik ke program
yang sudah berjalan, misalnya console Asterisk, ada di bawah **Input:**.

## File dan direktori

| Perintah | Yang dilakukan |
|---|---|
| `pwd` | Mencetak direktori tempat kamu berada. |
| `ls` | Menampilkan daftar file. `ls -l` menambahkan pemilik, ukuran, dan tanggal. |
| `cd name` | Masuk ke direktori `name`. `cd ..` naik satu tingkat, `cd` kembali ke direktori home. |
| `mkdir name` | Membuat direktori. `mkdir -p a/b` membuat setiap tingkat yang belum ada. |
| `cp a b` | Menyalin file. `cp -r` menyalin direktori. |
| `mv a b` | Memindahkan atau mengganti nama. |
| `rm a` | Menghapus file. `rm -r` menghapus direktori beserta semua isinya. |
| `cat a` | Mencetak seluruh isi file. |
| `less a` | Menampilkan file per halaman. Tombol panah menggulir, `/` mencari, `q` keluar. |

Path yang diawali `/` dihitung dari puncak sistem. Path lainnya dihitung dari
direktori tempat kamu berada. `~` adalah direktori home kamu.

Direktori berikut penting di server Asterisk:

| Direktori | Isi |
|---|---|
| `/etc/asterisk` | File konfigurasi. Kamu akan paling sering bekerja di sini. |
| `/var/log/asterisk` | File log dan catatan panggilan. |
| `/var/lib/asterisk` | Database internal yang kecil, rekaman dan musikmu sendiri. |
| `/var/spool/asterisk` | Pesan voicemail dan rekaman panggilan. |
| `/usr/share/asterisk/sounds` | Pesan suara bawaan Asterisk. |

::: warn
Linux tidak punya recycle bin. File yang dihapus dengan `rm` hilang untuk
seterusnya. Sebelum `rm -r`, jalankan `ls` dengan path yang sama dan lihat
apa yang akan kamu hapus.
:::

## Bekerja sebagai administrator

Pengguna biasa tidak boleh mengubah sistem. Taruh `sudo` di depan perintah
untuk menjalankannya sebagai administrator, yang disebut **root**:

```bash
sudo systemctl restart asterisk
```

Pertama kali, kamu diminta password-mu sendiri. Pakai `sudo` hanya untuk
perintah yang membutuhkannya.

Setiap file punya pemilik, grup, dan izin:

```bash
ls -l /etc/asterisk/pjsip.conf
```

Output:

    -rw-r----- 1 asterisk root 90196 Aug 29  2025 /etc/asterisk/pjsip.conf

Baca kolom pertama per tiga karakter, setelah karakter pertamanya. Pemilik
(`asterisk`) boleh membaca dan menulis, `rw-`. Grup boleh membaca, `r--`.
Semua yang lain tidak boleh apa-apa, `---`. Ini tepat untuk file yang akan
berisi password.

- `sudo chown asterisk:asterisk file` mengubah pemilik dan grup.
- `sudo chmod 640 file` mengatur izin seperti di atas: 6 berarti baca dan
  tulis, 4 berarti baca, 0 berarti tidak ada izin.
- `sudo install -o asterisk -g asterisk -m 640 a b` menyalin `a` ke `b` dan
  mengatur pemilik, grup, dan izin dalam satu langkah. Buku ini sering
  memakainya.

## Mengedit file

`nano` adalah editor kecil yang menampilkan daftar tombolnya di bagian bawah
layar:

```bash
sudo nano /etc/asterisk/pjsip.conf
```

| Tombol | Yang dilakukan |
|---|---|
| Ctrl+O, Enter | Menyimpan. |
| Ctrl+X | Keluar. |
| Ctrl+W | Mencari. |
| Ctrl+K, Ctrl+U | Memotong satu baris, menempelkannya. |
| Alt+U | Membatalkan perubahan terakhir. |

Kalau kamu sudah bisa memakai `vim`, pakai saja itu.

## Menyaring teks

File log punya ribuan baris. Perintah-perintah ini mengambil baris yang kamu
butuhkan:

| Perintah | Yang dilakukan |
|---|---|
| `grep word file` | Mencetak baris yang berisi `word`. `-i` mengabaikan huruf besar dan kecil, `-v` mencetak baris yang *tidak* berisi kata itu, `-c` menghitung. |
| `head -n 20 file` | Mencetak 20 baris pertama. |
| `tail -n 20 file` | Mencetak 20 baris terakhir. |
| `tail -f file` | Terus mencetak baris baru begitu ditulis. Ctrl+C menghentikannya. |
| `cut -d';' -f2` | Mencetak kolom 2, dengan `;` sebagai pemisah kolom. |
| `sort` | Mengurutkan baris. `-n` menurut angka, `-r` dibalik. |
| `uniq -c` | Menghitung baris sama yang berurutan. |
| `wc -l` | Menghitung jumlah baris. |

**Pipe**, `|`, mengirim output satu perintah ke perintah berikutnya. `>`
menulis output ke file dan menggantikan isi sebelumnya. `>>` menambahkan ke
isi yang sudah ada.

File `exercises/02/calls.log` punya satu baris per panggilan: tanggal dan
jam, penelepon, nomor yang dihubungi, hasil, dan lama bicara dalam detik,
dipisahkan dengan `;`.

```bash
head -n 3 exercises/02/calls.log
```

Output:

    2026-12-07 08:03:23;5502;5501;BUSY;0
    2026-12-07 08:12:00;5502;5503;ANSWERED;383
    2026-12-07 08:24:07;5503;5501;ANSWERED;142

Berapa panggilan yang dijawab?

```bash
grep -c ANSWERED exercises/02/calls.log
```

Output:

    25

Siapa yang paling banyak menelepon?

```bash
cut -d';' -f2 exercises/02/calls.log | sort | uniq -c | sort -rn
```

Output:

         14 5503
         12 5502
          9 5501
          5 5504

Baca perintah itu dari kiri ke kanan: ambil kolom 2, urutkan supaya nomor
yang sama berdampingan, hitung, lalu urutkan hasil hitungannya dari besar ke
kecil. Pola ini menjawab banyak pertanyaan tentang file log.

::: try-this
Ubah kolom di perintah terakhir supaya menampilkan nomor mana yang paling
sering *dihubungi*. Lalu ubah lagi untuk menghitung hasil panggilannya.
:::

## Program yang berjalan di latar belakang

Asterisk adalah sebuah **service**: program ini mulai bersama server dan
berjalan tanpa jendela. `systemctl` mengendalikan service:

| Perintah | Yang dilakukan |
|---|---|
| `systemctl status asterisk` | Menampilkan apakah Asterisk berjalan. `q` keluar. |
| `sudo systemctl restart asterisk` | Menghentikan lalu menjalankannya lagi. Memutus semua panggilan. |
| `sudo systemctl stop asterisk` | Menghentikannya. |
| `sudo systemctl enable asterisk` | Mulai sekarang menjalankannya setiap kali server menyala. |
| `journalctl -u asterisk` | Menampilkan apa yang dicatat pengelola service tentang Asterisk. |

## Menginstal software

```bash
sudo apt update
sudo apt install unzip
```

`apt update` mengunduh daftar paket terbaru. `apt install` menginstal sebuah
paket. `sudo apt upgrade` menginstal versi lebih baru dari semua yang sudah
terinstal, termasuk perbaikan keamanan.

## Mencari bantuan

`man grep` membuka manual `grep`. Kebanyakan perintah juga menjelaskan
dirinya sendiri dengan `--help`.

Tiga tombol menghemat banyak ketikan. **Tab** melengkapi nama file atau
perintah. **Panah atas** memunculkan lagi perintah sebelumnya. **Ctrl+C**
menghentikan perintah yang sedang berjalan.

## Lebih lanjut tentang bab ini

Dua halaman membahasnya lebih dalam, dengan lebih banyak contoh dan PR. Baca
setelah PR di bawah, atau kembali lagi nanti:

- [02a Permission dan sudo](02a-permissions-and-sudo.html)
- [02b Pipe dan filter](02b-pipes-and-filters.html)

## PR

Pakai `exercises/02/calls.log` untuk semua soal. Setiap soal bisa
diselesaikan dengan satu baris perintah.

::: homework
### Soal 1 — Panggilan tak terjawab

Cetak hanya panggilan yang tidak dijawab (`NO ANSWER`). Ada berapa?

### Soal 2 — Satu telepon

Berapa panggilan yang *dibuat* 5503? Hati-hati: 5503 juga muncul sebagai
nomor yang dihubungi.

### Soal 3 — Hari yang ramai

Hitung jumlah panggilan untuk setiap tanggal.

### Tantangan — Panggilan terlama

Cetak baris panggilan dengan waktu bicara paling lama. `sort` bisa
mengurutkan menurut kolom: `-t';'` menentukan pemisah dan `-k5` kolomnya.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](02-linux-command-line-solutions.html).
