# Mini-proyek Bagian 2: Backup konfigurasi

Semua yang membuat server ini menjadi sistem telepon *milikmu* ada di
`/etc/asterisk`. Di proyek ini kamu menulis script yang mengemasnya menjadi
satu file, lalu menyalin file itu ke komputer lain.

## Apa yang harus dibuat

Sebuah shell script yang dipanggil dengan nama sebuah folder:

```bash
cd ~/projects/01-config-backup
sudo bash starter.sh /var/backups/asterisk
```

Output:

    wrote /var/backups/asterisk/asterisk-2026-12-12-0830.tar.gz: 109 files, 176K

Persyaratannya:

- Script berhenti dengan pesan error kalau folder-nya tidak ada atau tidak
  disebutkan.
- Nama file-nya berisi tanggal dan jam.
- Arsipnya berisi `etc/asterisk` dengan semua subdirektorinya.
- Hanya root yang bisa membaca arsipnya. Isinya termasuk password.
- Script memeriksa apakah arsipnya bisa dibaca.
- Script menghapus arsip buatannya sendiri yang lebih tua dari 30 hari, dan
  tidak menghapus yang lain.
- Script menulis satu baris tentang hasilnya ke log sistem.

## File

Di `projects/01-config-backup/`:

- `projects/01-config-backup/starter.sh`: bagian awalnya, dengan komentar
  TODO.
- `projects/01-config-backup/finished.sh`: versi yang berfungsi. Lihat
  setelah kamu mencoba.

Buat folder untuk backup dulu:

```bash
sudo install -d -m 700 /var/backups/asterisk
```

## Petunjuk

- `tar -czf FILE -C / etc/asterisk` membuat arsip terkompresi. `-C /`
  berarti: pindah ke `/` dulu, supaya path di dalamnya tidak dimulai dengan
  `/`.
- `tar -tzf FILE` menampilkan daftar isinya. Perintah ini gagal kalau
  file-nya rusak.
- `umask 077` di dekat bagian atas membuat setiap file baru hanya bisa
  dibaca oleh pemiliknya.
- `date +%F-%H%M` mencetak `2026-12-12-0830`.
- `find FOLDER -maxdepth 1 -name 'asterisk-*.tar.gz' -mtime +30`
  menampilkan arsip-arsip lama. Lihat daftarnya sebelum kamu menambahkan
  `-delete`.
- `logger -t asterisk-backup "text"` menulis ke log sistem. Baca dengan
  `journalctl -t asterisk-backup`.

## Jalankan setiap malam

`cron` menjalankan program pada waktu yang tetap. Taruh script di tempatnya dan
buka tabel milik root:

```bash
sudo install -m 700 starter.sh /usr/local/sbin/asterisk-backup
sudo crontab -e
```

Tambahkan satu baris. Artinya: pada menit ke-30 dari jam 2, setiap hari.

    30 2 * * * /usr/local/sbin/asterisk-backup /var/backups/asterisk

## Salin ke tempat lain

Backup di disk yang sama tidak akan selamat kalau disk itu rusak. `budi` tidak
boleh membaca arsipnya, jadi biarkan `sudo` yang membaca file itu, lalu kirim
lewat SSH. Di komputermu sendiri:

    ssh -t pbx "sudo cp /var/backups/asterisk/asterisk-2026-12-12-0830.tar.gz /home/budi/ && sudo chown budi: /home/budi/asterisk-*.tar.gz"
    scp pbx:asterisk-2026-12-12-0830.tar.gz .
    ssh pbx "rm asterisk-*.tar.gz"

File itu berisi password semua telepon. Jangan taruh di folder bersama.

## Uji jalan kembalinya

Sebuah backup baru terbukti setelah kamu me-restore-nya:

```bash
sudo systemctl stop asterisk
sudo mv /etc/asterisk /etc/asterisk.broken
sudo tar -xzf /var/backups/asterisk/asterisk-2026-12-12-0830.tar.gz -C /
sudo systemctl start asterisk
```

Lakukan sebuah panggilan. Kalau berhasil, hapus `/etc/asterisk.broken`.

## Yang belum bisa kamu pakai

Pesan voicemail dan prompt rekaman disimpan di direktori lain. Semuanya belum
ada sekarang. Kembali ke sini setelah Bab 28 dan tambahkan.

## Selesai?

Setelah script-nya berjalan sendiri di malam hari, dan kamu sudah me-restore
sebuah arsip satu kali, lanjutkan ke Bagian 3:
[Bab 9](09-writing-a-dialplan.html).
