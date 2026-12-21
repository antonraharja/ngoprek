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

```bash
sudo apt update
sudo apt install asterisk
systemctl status asterisk
```

Output-nya harus berisi dua hal ini:

    Loaded: loaded (/usr/lib/systemd/system/asterisk.service; enabled; preset: enabled)
    Active: active (running) since ...

`enabled` berarti Asterisk ikut menyala bersama server. `active (running)`
berarti Asterisk sedang berjalan sekarang. Tekan `q` untuk keluar dari layar
status.

Tanyakan versinya ke Asterisk sendiri:

```bash
sudo asterisk -rx "core show version"
```

Output:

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

```bash
sudo cp -a /etc/asterisk /etc/asterisk.original
```

Saat kamu ingin membaca tentang sebuah opsi, lihat di file aslinya:

```bash
sudo less /etc/asterisk.original/pjsip.conf
```

## Tempat untuk file-filemu sendiri

Mulai Bab 9, konfigurasi dipecah menjadi file-file kecil di dalam dua
direktori. Buat keduanya sekarang:

```bash
sudo install -d -o asterisk -g asterisk -m 750 /etc/asterisk/pjsip.d
sudo install -d -o asterisk -g asterisk -m 750 /etc/asterisk/extensions.d
```

`install -d` membuat direktori dengan pemilik dan izin yang kamu tentukan.
Asterisk berjalan sebagai pengguna `asterisk` dan harus bisa membaca
file-filenya. Yang lain tidak boleh, karena file-file itu berisi password.

Di bab-bab berikutnya kamu akan berulang kali menyalin file dari direktori
home ke `/etc/asterisk`, selalu dengan pemilik dan izin yang sama:

```bash
sudo install -o asterisk -g asterisk -m 640 FILE /etc/asterisk/
```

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

## "Reloaded" belum berarti "diterima"

Coba ini sekarang, selagi belum ada telepon yang bergantung padanya.
`exercises/05/practice/extensions.conf` adalah dialplan dengan satu nomor:

```ini
[test]
exten = 4051,1,Answer()
    same = n,Hangup()
```

Pasang, muat, lalu lihat apa yang dibaca Asterisk:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/05/practice/extensions.conf /etc/asterisk/
sudo asterisk -rx "dialplan reload"
```

Output:

    Dialplan reloaded.

```bash
sudo asterisk -rx "dialplan show test"
```

Output:

    [ Context 'test' created by 'pbx_config' ]
      '4051' =>         1. Answer()                                   [extensions.conf:5]
                        2. Hangup()                                   [extensions.conf:6]
    -= 1 extension (2 priorities) in 1 context. =-

`extensions.conf:5` adalah file dan barisnya. Bab 6 dan 7 menjelaskan apa yang
dilakukan baris-baris itu, dan Bab 6 mengganti file ini.

Sekarang tambahkan nomor kedua ke file di direktori home kamu dengan `nano`:

    exten = 4052,1,Answer()
        same = n,Hangup()

Salin file itu, tapi "lupakan" pemiliknya:

```bash
sudo install -m 640 exercises/05/practice/extensions.conf /etc/asterisk/
sudo asterisk -rx "dialplan reload"
```

Output:

    Dialplan reloaded.

Kelihatannya sama seperti tadi. Tapi `dialplan show test` masih hanya
menampilkan 4051. File itu sekarang milik `root`, Asterisk tidak boleh
membacanya, dan tetap memakai dialplan yang lama. Asterisk tidak menulis pesan
apa pun tentang ini, di log pun tidak. Setelah restart berikutnya tidak ada
dialplan lama yang bisa dipakai, dan perintahnya sendiri ikut hilang:

    No such command 'dialplan reload' (type 'core show help dialplan reload' for other possible commands)

Ulangi baris `install` dengan `-o asterisk -g asterisk`, dan restart
Asterisk kalau tadi kamu sudah me-restart-nya.

Kami membuat kesalahan lain di file yang sama. Setiap kali jawabannya
`Dialplan reloaded.`:

| Kesalahannya | `messages.log` | Yang dipakai Asterisk |
|---|---|---|
| Pemiliknya `root` | tidak ada | dialplan yang lama |
| `[test` tanpa kurung tutup | `parse error: no closing ']', line 4 of ...` | dialplan yang lama |
| `same n,Hangup()` tanpa `=` | `No '=' (equal sign) in line 6 of ...` | yang baru tanpa baris ini |
| `Hangupp()` | tidak ada | yang baru. Kesalahannya baru terlihat saat ada yang menelepon. |

Jadi biasakan tiga langkah: salin, reload, dan **lihat**.

```bash
sudo asterisk -rx "dialplan show test"
sudo tail -n 5 /var/log/asterisk/messages.log
```

Untuk telepon, langkah kedua adalah `pjsip reload` dan langkah ketiga
`pjsip show endpoints`. Di sana, file yang tidak bisa dibaca memang
meninggalkan pesan: `Unable to load config file 'pjsip.conf'`.

::: note
Jangan kaget melihat log dari instalasi baru. Dengan file aslinya, server kami
menulis sekitar 50 peringatan dan error saat pertama kali berjalan, misalnya
tentang database dan kartu yang tidak ada. Lihat baris-baris *terakhir*
setelah sebuah perubahan, bukan semuanya.
:::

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
| `status` menampilkan `failed` | Baca penyebabnya di akhir `/var/log/asterisk/messages.log`, misalnya `'modules.conf' invalid or missing`. `journalctl -u asterisk -n 50` hanya mengatakan bahwa programnya berakhir: service-nya tidak meneruskan pesan Asterisk sendiri ke sana. |
| `No such command 'dialplan reload'` | Saat mulai berjalan, Asterisk tidak bisa membaca `extensions.conf`. Periksa pemiliknya, lalu `sudo systemctl restart asterisk`. |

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
