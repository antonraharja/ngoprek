# 02a. Permission dan sudo — Solusi PR

Coba dulu setiap soal sendiri. Untuk menguji permission, pakai `sudo -u` dan nama seorang
user. Root bisa membaca semuanya, jadi pengujian dengan `sudo` biasa tidak menunjukkan
apa-apa.

## Soal 1 — Membaca dan menulis

**Soal.** Terjemahkan tiga permission, dan nilai dua file.

**Cara berpikir.** Jumlahkan 4, 2 dan 1 di setiap kelompok tiga huruf. Untuk file-nya, cari
tahu dulu kelompok mana yang berlaku untuk user itu. Lalu periksa direktorinya.

**Solusi yang dikerjakan.**

1. `664`, `700` dan `440`.
2. Hanya root yang boleh mengubahnya. Asterisk bisa membacanya kalau ia berjalan sebagai
   user di group `asterisk`. Ia tidak bisa menulisnya.
3. Hanya root. File-nya terbuka, tapi direktorinya tidak membiarkan orang lain lewat, juga
   tidak `budi`, pemilik file-nya.

**Kesalahan umum.** Hanya melihat file-nya di nomor 3.

## Soal 2 — Rencana kantor

**Soal.** Tiga jenis user, tiga hak yang berbeda.

**Cara berpikir.** Pemilik `rw-`, group `r--`, orang lain `---`: itu 640. `install` mengatur
semuanya dalam satu langkah.

**Solusi yang dikerjakan.**

```bash
nano plan.txt
```

```bash
sudo chmod 755 /srv/office
sudo install -o budi -g www-data -m 640 plan.txt /srv/office/plan.txt
echo "my line" >> /srv/office/plan.txt
sudo -u www-data cat /srv/office/plan.txt
echo "one more line" | sudo -u www-data tee -a /srv/office/plan.txt
```

Output:

    /srv/office/plan.txt: Permission denied (os error 13)

```bash
sudo -u nobody cat /srv/office/plan.txt
```

Output:

    cat: /srv/office/plan.txt: Permission denied

Kenapa ada perintah kedua? Setelah contoh-contoh tadi, direktorinya punya
`drwxr-x--- root www-data`. File-nya milikmu, tapi kamu tidak bisa sampai ke sana. Dan
`nobody` akan gagal karena direktorinya, jadi pengujian terakhir tidak mengatakan apa-apa
tentang file-nya.

**Kesalahan umum.** Menguji dengan `sudo -u www-data echo x >> /srv/office/plan.txt`. Yang
menulis di sana adalah shell-mu sendiri, jadi pengujiannya tidak mengatakan apa-apa tentang
`www-data`.

## Tantangan — Rahasia server-mu

**Soal.** Temukan file yang tertutup untuk semua orang lain.

**Cara berpikir.** `-perm /o=r` berarti "bisa dibaca orang lain". Kamu mencari kebalikannya,
dan `!` membalik sebuah syarat.

**Solusi yang dikerjakan.**

```bash
sudo find /etc -type f ! -perm /o=r
```

Output:

    /etc/gshadow
    /etc/shadow
    /etc/sudoers
    ...

`shadow` dan `gshadow` berisi password terenkripsi milik para user, `sudoers` aturan siapa
yang boleh menjadi root. Setelah Bab 5, file-file di `/etc/asterisk` juga ada di daftar ini.

**Kesalahan umum.** Melupakan `sudo`. Maka `find` tidak bisa melihat isi direktori yang
tertutup. Ia menulis `Permission denied` untuk masing-masing, dan file di dalamnya tidak ada
di daftar.

## Selesai?

Bersihkan dengan `sudo rm -r /srv/office`. Halaman berikutnya membedah file log:
[02b](02b-pipes-and-filters.html).
