# 04. Akses jarak jauh dengan SSH

Jendela mesin virtual itu kecil dan tidak bisa salin-tempel. Server sungguhan
mungkin ada di ruangan terkunci, atau di kota lain. **SSH** (Secure Shell)
memberimu baris perintah server di sebuah jendela di komputermu sendiri.
Semua yang lewat di antara keduanya terenkripsi.

## Login

Windows 10 dan 11, macOS, dan Linux semuanya menyertakan perintah `ssh`. Di
Windows, buka **Terminal** atau **PowerShell** dan ketik:

    $ ssh budi@192.168.1.12

`budi` adalah username di server, 192.168.1.12 alamatnya. Pertama kali,
kamu ditanya apakah kamu memercayai server ini:

    The authenticity of host '192.168.1.12 (192.168.1.12)' can't be established.
    ED25519 key fingerprint is SHA256:...
    Are you sure you want to continue connecting (yes/no/[fingerprint])?

Ketik `yes`. Komputermu mengingat fingerprint itu, dan memperingatkanmu kalau
nanti ada server lain yang menjawab di alamat ini. Lalu ketik password-mu.
Prompt berubah menjadi `budi@pbx`: sekarang perintah berjalan di server.
`exit` menutup koneksi.

::: note
Kalau kamu menginstal ulang server, fingerprint-nya berubah dan `ssh` menolak
terhubung. Hapus yang lama dengan `ssh-keygen -R 192.168.1.12`.
:::

Mulai sekarang, `$ ` di buku ini berarti: diketik di server, lewat SSH.

## Key sebagai pengganti password

Password bisa ditebak. Server di internet menerima percobaan login sepanjang
hari. **Key pair**, sepasang kunci, lebih kuat dan lebih nyaman:

- **Private key** tetap di komputermu. Jangan pernah memberikannya kepada
  siapa pun.
- **Public key** ditaruh di server. Ini bukan rahasia.

Server mengizinkan masuk siapa pun yang bisa membuktikan bahwa dia punya
private key-nya. Buat sepasang key di komputermu sendiri:

    ssh-keygen -t ed25519

Tekan Enter untuk menerima nama file-nya. Lalu ketik **passphrase**, password
yang melindungi key itu kalau ada yang menyalin file-nya.

Taruh public key di server. Di Windows, di PowerShell:

    type $env:USERPROFILE\.ssh\id_ed25519.pub | ssh budi@192.168.1.12 "mkdir -p .ssh && cat >> .ssh/authorized_keys && chmod 700 .ssh && chmod 600 .ssh/authorized_keys"

Di macOS dan Linux:

    ssh-copy-id budi@192.168.1.12

Login lagi. Sekarang `ssh` meminta passphrase milik key, bukan password
server.

## Nama pendek

Kamu tidak perlu mengetik alamatnya setiap kali. Di komputermu sendiri, buat
file `config` (tanpa ekstensi) di folder `.ssh` di dalam folder home kamu,
dengan isi dari `exercises/04/ssh-config.txt` ini:

    Host pbx
        HostName 192.168.1.12
        User budi
        IdentityFile ~/.ssh/id_ed25519

Sekarang `ssh pbx` sudah cukup.

::: warn
Notepad suka menyimpan file itu sebagai `config.txt`, yang diabaikan `ssh`.
Di dialog penyimpanan, pilih *All files* sebagai tipenya.
:::

## Menyalin file

`scp` menyalin file lewat SSH. Bagian sebelum titik dua adalah server, bagian
setelahnya adalah path di sana. Jalankan ini di komputermu sendiri:

    scp pjsip.conf pbx:              (dari komputermu ke server)
    scp pbx:/etc/hostname .          (dari server ke komputermu)
    scp -r exercises pbx:            (satu folder penuh)

Unduh file latihan buku ini dari [halaman pertama](../index.html), ekstrak
file zip-nya, buka terminal di folder itu, dan salin semuanya ke server:

    scp -r exercises projects pbx:

Di server, `ls` sekarang seharusnya menampilkan `exercises` dan `projects`.
Perintah di bab-bab berikutnya dimulai dari direktori home kamu dan memakai
folder-folder ini.

`scp` login sebagai `budi`, yang tidak boleh menulis ke `/etc/asterisk`.
Karena itu file masuk ke direktori home dulu, lalu dari situ dipasang ke
tempatnya dengan `sudo install`.

## Matikan login dengan password

Kalau key sudah berfungsi, password tidak diperlukan lagi. File
`exercises/04/10-keys-only.conf` mematikannya:

```ini
PasswordAuthentication no
KbdInteractiveAuthentication no
PermitRootLogin no
```

Di server:

    $ sudo install -m 644 exercises/04/10-keys-only.conf /etc/ssh/sshd_config.d/
    $ sudo sshd -t
    $ sudo systemctl reload ssh

`sshd -t` memeriksa konfigurasinya. Tidak ada output berarti tidak ada error.

::: warn
Biarkan jendela ini terbuka. Buka jendela kedua dan periksa apakah `ssh pbx`
masih berfungsi. Kalau tidak, pakai jendela pertama untuk menghapus file itu
dan reload lagi. Dengan mesin virtual, kamu selalu bisa login di layarnya
sendiri. Dengan server di kota lain, tidak bisa.
:::

## Lihat siapa yang mencoba masuk

Setiap login dicatat:

    $ journalctl -u ssh | grep -E 'Accepted|Failed|Invalid'

Jalankan perintah itu, lalu coba login dengan username yang salah dan
jalankan lagi. Kamu juga akan membaca log seperti ini untuk Asterisk, di
Bab 14 dan Bab 32.

## PR

Bab ini tidak punya halaman solusi. Kamu tahu hasilnya benar kalau sudah
berfungsi.

::: homework
### Soal 1 — Pergi dan pulang

Tulis file teks di komputermu, salin ke server, tambahkan satu baris di sana
dengan `nano`, lalu salin kembali.

### Soal 2 — Key cadanganmu

Apa yang terjadi kalau komputermu rusak dan key-nya hilang? Cari jalan untuk
kembali masuk ke server *sebelum* kamu membutuhkannya, dan catat caranya.

### Tantangan — Login dari ponselmu

Instal aplikasi SSH di ponselmu, buat key *di aplikasi itu*, dan tambahkan
public key-nya ke `.ssh/authorized_keys` di server. File itu berisi satu key
per baris. Jangan menyalin private key komputermu ke ponsel: kalau ponselnya
hilang, kamu ingin cukup menghapus satu baris, bukan mengganti semua key.
:::

Lanjutkan ke [proyek Bagian 1](project-00-office-plan.html).
