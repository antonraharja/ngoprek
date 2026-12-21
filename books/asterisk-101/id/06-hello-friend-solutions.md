# 06. Halo, Teman — Solusi PR

Coba setiap soal sendiri dulu. Biarkan console terbuka selama kamu
mengerjakannya: `sudo asterisk -rvvv`. Sebagian besar jawabannya tercetak di
sana.

## Soal 1 — Sengaja dirusak

**Soal.** Buat tiga kesalahan dan catat pesan masing-masing.

**Cara berpikir.** Dua yang pertama gagal sebelum dialplan dibaca, karena
Asterisk tidak menerima teleponnya. Yang ketiga gagal *di dalam* dialplan. Jadi
kamu akan melihat dua jenis pesan yang berbeda.

**Solusi yang dikerjakan.**

1. Password salah:

        NOTICE: ... Request 'REGISTER' from '<sip:101@192.168.1.12>' failed for
        '192.168.1.101:5060' ... - Failed to authenticate

2. Username tidak dikenal:

        NOTICE: ... Request 'REGISTER' from '<sip:110@192.168.1.12>' failed for
        '192.168.1.101:5060' ... - No matching endpoint found

   Pesan ini muncul dua kali. Lalu ada baris ketiga dengan `Failed to
   authenticate`. Yang berguna adalah pesan yang pertama.

3. Extension tidak dikenal:

        NOTICE: ... 101: Call (UDP:192.168.1.101:5060) to extension '1005' rejected
        because extension not found in context 'office'.

**Kesalahan umum.** Mengira telepon akan memberitahukan perbedaannya.
Kebanyakan telepon menampilkan teks yang sama untuk nomor 1 dan 2. Itu memang
disengaja: orang asing tidak boleh tahu username mana yang ada. Penyebabnya
hanya tercatat di log server.

## Soal 2 — Buat 1000 mengucapkan tiga hal

**Soal.** Putar `hello-world`, tunggu satu detik, lalu putar `demo-thanks` dan
`vm-goodbye`.

**Cara berpikir.** Setiap langkah adalah satu baris. Langkah-langkah dijalankan
dari atas ke bawah, jadi tambahkan baris baru di antara `Playback` yang pertama
dan `Hangup`.

**Solusi yang dikerjakan.**

```ini
[office]
exten = 1000,1,Answer()
    same = n,Wait(1)
    same = n,Playback(hello-world)
    same = n,Wait(1)
    same = n,Playback(demo-thanks)
    same = n,Playback(vm-goodbye)
    same = n,Hangup()
```

Lalu baca lagi dialplan-nya:

```bash
sudo asterisk -rx "dialplan reload"
```

**Kesalahan umum.**

- Lupa me-reload. Asterisk terus memakai versi lama tanpa pesan apa
  pun.
- Menulis baris baru setelah `Hangup()`. Baris-baris itu tidak pernah
  tercapai.

## Tantangan — Pilih suaramu sendiri

**Soal.** Buat 1000 memutar suara pilihanmu, juga yang ada di subdirektori.

**Cara berpikir.** `Playback` mencari file di
`/usr/share/asterisk/sounds/en`. Nama yang kamu berikan adalah path yang
dihitung dari sana.

**Solusi yang dikerjakan.** Tulis namanya tanpa akhiran `.gsm`, dengan
subdirektori di depannya:

    same = n,Playback(digits/7)

**Kesalahan umum.** Menulis `digits/7.gsm`. Asterisk menambahkan akhirannya
sendiri dan mencari `7.gsm.gsm`. Console menampilkan
`File digits/7.gsm does not exist in any format`.

## Selesai?

Server-mu sudah menjawab panggilan. Di [Bab 7](07-phone-to-phone-calls.html),
server itu menghubungkan dua telepon.
