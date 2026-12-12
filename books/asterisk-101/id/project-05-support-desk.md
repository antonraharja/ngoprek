# Mini-proyek Bagian 6: Meja dukungan

Kamu membangun meja dukungan yang lengkap, dari dering pertama sampai laporan
untuk atasan. Proyek ini menggabungkan hampir semua hal di bagian ini.

## Apa yang harus dibuat

```flowchart
N a oval 0 0 Pelanggan menelepon
N b decision 1 0 Jam|kantor?
N c action 1 1 "Kami sedang tutup"
N d action 2 0 Menu
N e action 3 0 1: queue|paling lama 3 menit
N f action 3 1 Voicemail 5500
N g oval 4 0 Bicara dengan petugas
E a b
E b c label=tidak
E b d label=ya
E c f
E d e
E d f
E e f route=down
E e g
```

Persyaratan:

- Pelanggan menghubungi meja dukungan di 02100001000. Rekan kerja bisa
  mencobanya dengan 2200.
- Di luar jam kerja, penelepon mendengar prompt dan bisa meninggalkan pesan.
- Selama jam kerja, ada menu: 1 untuk queue, 2 untuk meninggalkan pesan. Menu
  diputar paling banyak tiga kali.
- Queue menerima paling banyak empat penelepon, paling lama tiga menit. Kalau
  semua telepon di queue itu mati atau di-pause, penelepon tidak menunggu.
- Kalau tidak ada yang menjawab sampai batas waktunya, penelepon bisa
  meninggalkan pesan.
- Semua pesan masuk ke satu mailbox bersama, 5500.
- Sebuah laporan menunjukkan untuk setiap hari berapa penelepon yang memilih
  queue, berapa di antaranya yang berbicara dengan seseorang, dan berapa lama.
  Daftar kedua menunjukkan siapa yang sampai ke voicemail.

## File

Di `projects/05-support-desk/` kamu menemukan satu solusi:

- `projects/05-support-desk/extensions.d/support.conf`
- `projects/05-support-desk/queues.conf`
- `projects/05-support-desk/voicemail.conf`
- `projects/05-support-desk/report.sql.txt`

Tidak ada file awal. Gambar dulu flowchart-nya dengan nama-nama context-mu.
Lalu tulis dialplan-nya, dan baru setelah itu lihat solusinya.

`queues.conf` dan `voicemail.conf` menggantikan file dari Bab 26 dan 28. Kalau
kamu mau menyimpan queue dari PR dan PIN-mu, salin hanya bagian yang kamu
perlukan ke file-mu sendiri. Supaya pelanggan sampai ke sana, ubah nomor
02100001000 di `/etc/asterisk/extensions.d/incoming.conf`:

        same = n,Goto(support-desk,s,1)

## Petunjuk

- Rekam prompt-nya dulu (Bab 22). File proyek memakai 20 untuk menu, 21 untuk
  "tutup", dan 22 untuk "semua petugas sedang sibuk".
- Taruh semuanya di satu context. Tombol 1 dan 2, `s`, `i`, dan `t` adalah
  extension-nya. Nama extension juga boleh berupa kata, misalnya `message`.
  Tidak ada penelepon yang bisa menekannya.
- Tiga jalur berakhir di voicemail. Tulis sekali saja dan lompat ke sana.
- Untuk mengujinya di malam hari, ubah jamnya sebentar.
- `joinempty=strict` dan `leavewhenempty=strict` mencegah penelepon masuk ke
  queue yang tidak bisa dijawab siapa pun. Dengan `no`, telepon yang mati
  tetap dihitung ada.
- Untuk laporan: apa isi `dst` dan `dstchannel` saat penelepon tersambung,
  dan saat tidak? Lakukan satu panggilan untuk setiap jenis dan lihat
  barisnya.

## Daftar uji

| Situasi | Yang diharapkan |
|---|---|
| 1, seseorang menjawab | percakapan, satu baris dengan `talked` |
| 1, tidak ada yang menjawab selama tiga menit | prompt 22, lalu voicemail |
| 1, semua telepon di queue di-pause atau mati | langsung prompt 22, lalu voicemail |
| 2 | voicemail |
| Tidak menekan tombol, tiga kali | voicemail |
| 7 | "invalid", lalu menu lagi |
| Pada hari Minggu | prompt 21, lalu voicemail |

## Yang belum bisa kamu pakai

Tidak ada yang kurang. Tapi sistemnya belum terlindungi, jadi pakai
hanya di jaringanmu sendiri sampai kamu selesai membaca bagian berikutnya.

## Selesai?

Minta seseorang yang tidak mengenal sistemnya untuk menelepon. Jangan
membantu. Di mana mereka ragu? Perbaiki prompt-nya, bukan peneleponnya. Lalu
lanjutkan ke Bagian 7: [Bab 30](30-securing-the-server.html).
