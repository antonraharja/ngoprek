# 02a. Permission dan sudo

`Permission denied` adalah pesan yang paling sering kamu temui di sebuah server. Bab 2
menunjukkan cara membaca `-rw-r-----`. Halaman ini menunjukkan bagaimana Linux
memutuskan, kenapa sebuah perintah gagal walaupun kamu mengetik `sudo`, dan bagaimana
memberi sebuah program tepat file yang ia butuhkan.

Kamu bisa mencoba semuanya di sistem Ubuntu mana pun. Asterisk belum diperlukan.

## Siapa kamu?

```bash
id
```

Output:

    uid=1000(budi) gid=1000(budi) groups=1000(budi),27(sudo)

`budi` adalah seorang user dan juga sebuah group dengan nama yang sama. Group `sudo`
adalah alasan kamu boleh memakai `sudo`. Daftarmu mungkin berisi lebih banyak group.

Program juga punya user. Ubuntu punya `www-data` untuk web server, dan Asterisk akan
membawa user-nya sendiri, `asterisk`. Tidak ada orang yang login dengan nama-nama ini.
Mereka ada supaya sebuah program hanya bisa membuka file miliknya sendiri. Kalau
penyerang menguasai Asterisk, penyerang itu adalah `asterisk`, bukan root.

## Bagaimana Linux memutuskan

Setiap file punya pemilik (owner) dan group. Linux mengajukan dua pertanyaan dan berhenti
di "ya" yang pertama:

```flowchart
N a decision 0 0 Kamu|pemiliknya?
N b decision 1 0 Kamu di|group-nya?
N c action 2 0 tiga terakhir|---
N d action 0 2 tiga pertama|rw-
N e action 1 2 tiga di tengah|r--
E a d label=ya
E a b label=tidak
E b e label=ya
E b c label=tidak
```

Hanya satu kelompok tiga huruf yang berlaku. Pemilik dengan `---` tidak bisa membaca
file-nya, walaupun group-nya boleh. Root tidak ditanya sama sekali.

Ketiga angka `chmod` adalah penjumlahan: membaca 4, menulis 2, menjalankan 1.

| Angka | Huruf | Biasanya untuk |
|---|---|---|
| `644` | `rw-r--r--` | file yang boleh dibaca semua orang |
| `640` | `rw-r-----` | konfigurasi yang berisi password |
| `600` | `rw-------` | private key |
| `755` | `rwxr-xr-x` | program, atau direktori yang terbuka |
| `750` | `rwxr-x---` | direktori untuk satu program |

Kamu juga bisa mengubah satu hal dan membiarkan sisanya: `chmod g+w file` menambahkan hak
menulis untuk group, `chmod o-r file` mencabut hak membaca dari semua orang lain.

## Sebuah file untuk user lain

Buat sebuah direktori di luar home-mu, dan salin log panggilannya ke sana. Lalu lihat
sebagai user lain. `sudo -u www-data` menjalankan satu perintah sebagai `www-data`:

```bash
sudo mkdir /srv/office
sudo install -o budi -g www-data -m 640 exercises/02/calls.log /srv/office/
ls -l /srv/office
```

Output:

    -rw-r----- 1 budi www-data 1668 Dec 12 19:04 calls.log

```bash
sudo -u www-data wc -l /srv/office/calls.log
```

Output:

    40 /srv/office/calls.log

```bash
sudo -u nobody wc -l /srv/office/calls.log
```

Output:

    wc: /srv/office/calls.log: Permission denied

`www-data` ada di group-nya dan boleh membaca. `nobody` adalah orang lain. Pengujian ini
pantas diingat. Setelah Bab 5, perintah berikut memberi tahu apakah Asterisk bisa membaca
sebuah file:

```bash
sudo -u asterisk cat /etc/asterisk/pjsip.conf
```

Kalau isi file-nya tercetak, masalahnya bukan di permission.

## Direktori berbeda

Untuk direktori, huruf-hurufnya berarti lain:

| Huruf | Pada file | Pada direktori |
|---|---|---|
| `r` | membacanya | menampilkan nama-nama di dalamnya |
| `w` | mengubahnya | membuat, mengganti nama, dan menghapus file di dalamnya |
| `x` | menjalankannya sebagai program | melewatinya untuk sampai ke file di dalamnya |

Jadi hak untuk *menghapus* sebuah file berasal dari direktorinya, bukan dari file-nya. Dan
tanpa `x`, tidak ada yang bisa sampai ke file-filenya. Kami mencabutnya:

```bash
sudo chgrp www-data /srv/office
sudo chmod 640 /srv/office
sudo -u www-data cat /srv/office/calls.log
```

Output:

    cat: /srv/office/calls.log: Permission denied

File-nya sendiri masih punya permission yang benar. Kalau sebuah file terlihat benar tapi
tidak bisa dibuka, periksa setiap direktori di atasnya. `namei` melakukannya dengan satu
perintah:

```bash
sudo chmod 750 /srv/office
namei -l ~/exercises/02/calls.log
```

Output:

    f: /home/budi/exercises/02/calls.log
    dr-xr-xr-x root root /
    drwxr-xr-x root root home
    drwxr-x--- budi budi budi
    ...

Baris ketiga adalah alasan kenapa Asterisk tidak bisa membaca apa pun di home-mu:
`drwxr-x---` menutupnya untuk semua orang lain. Jangan buka home-mu. Salin file-nya ke
tempat yang semestinya.

## `sudo` berfungsi, dan perintahnya tetap gagal

Tiga keadaan terlihat seperti `sudo` yang rusak. Di semuanya, **shell** mengerjakan
sebagian pekerjaan sebelum `sudo` mulai, dan shell itu masih kamu.

**Menulis dengan `>`.**

```bash
sudo echo hello > /srv/office/note.txt
```

Output:

    -bash: /srv/office/note.txt: Permission denied

`echo` berjalan sebagai root. Tapi file setelah `>` dibuka oleh shell-mu. `tee` menulis apa
yang ia terima ke sebuah file, dan ia bisa berjalan sebagai root:

```bash
echo hello | sudo tee /srv/office/note.txt
```

`sudo tee -a` menambahkan di akhir, seperti `>>`.

**Tanda bintang.** Direktorinya sekarang tertutup untukmu:

```bash
sudo ls /srv/office
```

Output:

    calls.log  note.txt

```bash
sudo ls /srv/office/*.log
```

Output:

    ls: cannot access '/srv/office/*.log': No such file or directory

Shell-mu mengganti `*.log` dengan nama-nama file, tapi ia tidak boleh melihat isi
direktorinya. Jadi ia meneruskan tanda bintangnya begitu saja, dan tidak ada file dengan
nama itu. Berikan seluruh perintahnya kepada shell yang berjalan sebagai root:

```bash
sudo sh -c 'ls /srv/office/*.log'
```

Output:

    /srv/office/calls.log

Kamu akan membutuhkan ini untuk direktori voicemail Asterisk, yang tertutup dengan cara
yang sama.

**`cd`.** `sudo cd /srv/office` tidak bisa membantu: perpindahannya berakhir bersama
perintahnya. Pakai path lengkap.

## Siapa pemilik file yang baru?

File baru menjadi milik siapa pun yang membuatnya. Dengan `sudo`, itu root:

| Perintah | Pemilik hasilnya |
|---|---|
| `cp a /srv/office/` | kamu (kalau kamu boleh menulis di sana) |
| `sudo cp a /srv/office/` | root |
| `sudo cp a b`, dan `b` sudah ada | tidak berubah: pemilik `b` |
| `sudo install -o asterisk -g asterisk -m 640 a b` | `asterisk`, selalu |

Karena itu buku ini memakai `install`. Hasilnya tidak bergantung pada apa yang ada di sana
sebelumnya.

Untuk menemukan file yang tidak cocok, tanya `find`:

```bash
sudo cp exercises/02/calls.log /srv/office/copy.log
sudo find /srv/office -type f ! -group www-data
```

Output:

    /srv/office/note.txt
    /srv/office/copy.log

`!` berarti *bukan*. `-perm /o=r` mencari file yang boleh dibaca semua orang. Untuk
konfigurasi Asterisk, hasilnya seharusnya kosong:

```bash
sudo find /etc/asterisk -type f -perm /o=r
```

::: warn
Di internet, `chmod 777` adalah jawaban yang umum untuk `Permission denied`. Perintah itu
mengizinkan setiap user dan setiap program di server mengubah file-nya. Untuk file yang
berisi password, itu sama dengan membagikan semuanya. Cari tahu user mana yang membutuhkan
file-nya, dan berikan kepada user itu.
:::

::: try-this
Tebak hasilnya sebelum kamu menekan Enter: bisakah kamu menghapus
`/srv/office/calls.log` tanpa `sudo`? File itu milikmu. Perhatikan direktorinya.
:::

## PR

::: homework
### Soal 1 — Membaca dan menulis

1. Berapa `rw-rw-r--`, `rwx------` dan `r--r-----` dalam angka?
2. Sebuah file punya `-rw-r----- 1 root asterisk`. Siapa yang boleh mengubahnya? Bisakah
   Asterisk membacanya?
3. Sebuah file punya `-rw-r--r-- 1 budi budi` dan berada di direktori
   `drwx------ 2 root root`. Siapa yang bisa membacanya?

### Soal 2 — Rencana kantor

Buat `/srv/office/plan.txt` dengan teks apa saja. Kamu boleh membaca dan menulisnya, group
`www-data` hanya boleh membaca, orang lain tidak boleh apa-apa. Buktikan ketiganya dengan
masing-masing satu perintah.

### Tantangan — Rahasia server-mu

Tampilkan semua file di `/etc` yang *tidak* bisa dibaca semua orang. Kenapa file-file ini
tertutup?
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](02a-permissions-and-sudo-solutions.html).
