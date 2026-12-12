# 05. Menginstal Asterisk

Ubuntu 26.04 sudah menyertakan Asterisk 22, jadi untuk menginstalnya cukup
satu perintah. Di bab ini kamu menginstalnya, mencari file-filenya, dan
menyiapkannya untuk sisa buku ini.

## Versi

Asterisk merilis versi mayor baru setiap tahun. Satu dari setiap dua versi
adalah rilis **LTS** (long-term support, dukungan jangka panjang). Asterisk 22
adalah rilis LTS: versi ini menerima perbaikan bug sampai Oktober 2028 dan
perbaikan keamanan selama satu tahun setelahnya. Untuk sistem telepon yang
harus berjalan bertahun-tahun, pilih rilis LTS.

Versi di Ubuntu bukan versi 22 yang paling baru, tapi Ubuntu mengujinya
bersama bagian sistem yang lain dan `apt upgrade` memperbaruinya. Paketnya
ada di bagian Ubuntu yang bernama *universe*, yang dirawat oleh komunitas,
jadi perbaikan keamanannya bisa datang lebih lambat daripada untuk bagian
sistem yang lain. Bab 30 membahasnya lagi. Buku-buku lama meng-compile Asterisk dari kode sumber. Itu hanya perlu kalau kamu ingin
versi yang lebih baru atau bagian yang tidak disertakan dalam paketnya.

## Pasang

    $ sudo apt update
    $ sudo apt install asterisk
    $ systemctl status asterisk

Output-nya harus berisi dua hal ini:

    Loaded: loaded (/usr/lib/systemd/system/asterisk.service; enabled; preset: enabled)
    Active: active (running) since ...

`enabled` berarti Asterisk ikut menyala bersama server. `active (running)`
berarti Asterisk sedang berjalan sekarang. Tekan `q` untuk keluar dari layar
status.

Tanyakan versinya ke Asterisk sendiri:

    $ sudo asterisk -rx "core show version"
    Asterisk 22.5.2~dfsg+~cs6.15.60671435-1 built by nobody @ buildd.debian.org ...

`asterisk -rx "..."` mengirim satu perintah ke Asterisk yang sedang berjalan
dan mencetak jawabannya. Kamu akan sering sekali memakainya.

## Apa ada di mana

Paket tadi membuat pengguna bernama `asterisk`. Programnya berjalan sebagai
pengguna itu, bukan sebagai root, supaya celah keamanan di Asterisk tidak
memberi seseorang kendali atas seluruh server.

| Path | Isi |
|---|---|
| `/etc/asterisk` | sekitar 100 file konfigurasi |
| `/var/log/asterisk/messages.log` | peringatan dan error |
| `/var/lib/asterisk` | data, misalnya rekamanmu sendiri |
| `/var/spool/asterisk` | voicemail dan rekaman panggilan |
| `/usr/share/asterisk/sounds/en` | pesan-pesan suara |

Dua file mengerjakan sebagian besar tugasnya:

- **`pjsip.conf`** mendeskripsikan telepon dan sambungan ke server lain.
- **`extensions.conf`** adalah dialplan.

## Simpan salinan file aslinya

File konfigurasi bawaan penuh dengan contoh dan penjelasan. Sebagian akan kamu
ganti, jadi salin dulu direktorinya:

    $ sudo cp -a /etc/asterisk /etc/asterisk.original

Saat kamu ingin membaca tentang sebuah opsi, lihat di file aslinya:

    $ sudo less /etc/asterisk.original/pjsip.conf

## Tempat untuk file-filemu sendiri

Mulai Bab 9, konfigurasi dipecah menjadi file-file kecil di dalam dua
direktori. Buat keduanya sekarang:

    $ sudo install -d -o asterisk -g asterisk -m 750 /etc/asterisk/pjsip.d
    $ sudo install -d -o asterisk -g asterisk -m 750 /etc/asterisk/extensions.d

`install -d` membuat direktori dengan pemilik dan izin yang kamu tentukan.
Asterisk berjalan sebagai pengguna `asterisk` dan harus bisa membaca
file-filenya. Yang lain tidak boleh, karena file-file itu berisi password.

Di bab-bab berikutnya kamu akan berulang kali menyalin file dari direktori
home ke `/etc/asterisk`, selalu dengan pemilik dan izin yang sama:

    $ sudo install -o asterisk -g asterisk -m 640 FILE /etc/asterisk/

## Cara menulis sebuah file

Semua file di `/etc/asterisk` punya bentuk yang sama:

    ; a comment
    [section]
    name=value
    name=value

Sebuah bagian (section) dimulai dengan nama dalam kurung siku dan berakhir di
tempat bagian berikutnya dimulai. Titik koma memulai komentar. Baris
`name = value` dan `name=value` artinya sama.

Setelah kamu mengubah sebuah file, Asterisk harus membacanya lagi. Asterisk
tidak menyadari perubahan itu sendiri. Ada tiga cara:

| Perintah | Yang dilakukan | Memutus panggilan? |
|---|---|---|
| `dialplan reload` | Membaca dialplan. | tidak |
| `pjsip reload` | Membaca telepon dan trunk. | tidak |
| `core restart now` | Menjalankan ulang Asterisk. | ya |

Beberapa pengaturan, misalnya port jaringan, hanya dibaca saat Asterisk mulai
berjalan.

::: try-this
Hitung file konfigurasinya dengan `ls /etc/asterisk | wc -l`. Lalu buka dua
file yang namanya tidak kamu mengerti, dan cari tahu kegunaannya dari komentar
di bagian atas.
:::

## Kalau tidak berhasil

| Yang kamu lihat | Yang perlu dilakukan |
|---|---|
| `Unable to locate package asterisk` | Jalankan `sudo apt update` dulu. Kalau pesannya tetap muncul, repositori *universe* tidak aktif: `sudo add-apt-repository universe`. |
| `Unable to connect to remote asterisk (does /var/run/asterisk/asterisk.ctl exist?)` | Asterisk tidak berjalan, atau kamu lupa menulis `sudo`. |
| `status` menampilkan `failed` | Baca penyebabnya: `journalctl -u asterisk -n 50`. |

## PR

Bab ini tidak punya halaman solusi.

::: homework
### Soal 1 — Hentikan dan jalankan

Hentikan Asterisk, periksa statusnya, coba `sudo asterisk -rx "core show
uptime"`, jalankan Asterisk, lalu coba lagi. Baca pesan error yang muncul saat
Asterisk berhenti. Suatu hari nanti kamu akan melihatnya lagi.

### Soal 2 — Setelah restart

Restart seluruh server dengan `sudo reboot`. Login dan periksa apakah Asterisk
berjalan tanpa bantuanmu.

### Tantangan — Apa yang sedang mendengarkan?

Cari tahu di port jaringan mana saja Asterisk menunggu lalu lintas data:
`sudo ss -lntup | grep asterisk`. Simpan output-nya. Di Bab 30 kamu akan
menutup port yang tidak kamu pakai, lalu membandingkannya.
:::

Lanjut ke [Bab 6](06-hello-friend.html).
