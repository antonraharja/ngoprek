# 23. Musik tunggu

Penelepon yang ditahan dan tidak mendengar apa-apa akan mengira salurannya
terputus. Musik tunggu memberi tahu mereka bahwa mereka masih terhubung.
Asterisk menyebut sekumpulan file musik sebagai **class**.

## Dua class

`exercises/23/musiconhold.conf`:

```ini
[general]

; The music from the Ubuntu package.
[default]
mode=files
directory=moh

; Your own files.
[company]
mode=files
directory=/var/lib/asterisk/moh/company
sort=randstart
```

- `default` dipakai kalau tidak ada class lain yang dipilih. Class ini memutar lima
  lagu yang ikut dengan paketnya.
- `company` memutar file-filemu sendiri. `sort=randstart` mulai dari file
  acak, supaya orang yang sering menelepon tidak selalu mendengar awal yang
  sama.
- `mode=files` berarti Asterisk membaca sendiri file-filenya. Formatnya harus
  dikenal Asterisk, misalnya WAV dengan 8000 sampel per detik.

Buat direktorinya dan isi dengan musik. Sebagai permulaan, ambil dua lagu dari
paket:

    $ sudo install -d -o asterisk -g asterisk /var/lib/asterisk/moh/company
    $ sudo cp /usr/share/asterisk/moh/macroform-cold_day.gsm /usr/share/asterisk/moh/reno_project-system.gsm /var/lib/asterisk/moh/company/
    $ sudo install -o asterisk -g asterisk -m 640 exercises/23/musiconhold.conf /etc/asterisk/
    $ sudo install -o asterisk -g asterisk -m 640 exercises/23/extensions.d/music.conf /etc/asterisk/extensions.d/
    $ sudo asterisk -rx "core reload"
    $ sudo asterisk -rx "moh show files"

Tekan 87 untuk mendengarkan selama satu menit:

```ini
[services]
exten = 87,1,Answer()
    same = n,MusicOnHold(company,60)
    same = n,Hangup()
```

## Musikmu sendiri

    $ sox song.mp3 -r 8000 -c 1 -b 16 song.wav norm -6
    $ sudo install -o asterisk -g asterisk -m 644 song.wav /var/lib/asterisk/moh/company/
    $ sudo asterisk -rx "moh reload"

`sox` membutuhkan `libsox-fmt-mp3` untuk file MP3. `norm -6` mengatur volume
sedikit di bawah maksimum. Musik yang keras terdengar pecah di telepon. Lagu
tenang dengan sedikit instrumen paling cocok, karena saluran telepon memotong
nada rendah dan nada tinggi.

::: warn
Musik yang kamu beli untuk diri sendiri tidak boleh diputar untuk penelepon.
Itu termasuk pertunjukan publik dan membutuhkan lisensi, di Indonesia seperti
di kebanyakan negara. Pakai musik yang lisensinya mengizinkan hal ini, atau
rekam sendiri.
:::

Kalimat rekaman di antara dua lagu juga berguna: "Kami akan segera melayani
Anda. Jam buka kami adalah ...". Simpan sebagai file di direktori yang sama.
Asterisk baru menemukan file baru setelah `moh reload`.

## Kalau tidak ada musik

Tekan 87 dengan console terbuka. Kami membuat berbagai kesalahan di sebuah class dan melihat hasilnya:

| Yang salah | Penelepon mendengar | Di console |
|---|---|---|
| File WAV stereo | hening | `Not in mono 2` dan `Unable to open file` |
| File MP3 yang tidak dikonversi | hening | `does not exist in any format` |
| Direktorinya kosong | class `default` | `Music on Hold class '...' not found in memory` |
| Nama class salah ketik | class `default` | sama |

File yang disalin dari koleksi musik tanpa `sox` adalah kasus pertama:

    -- Started music on hold, class 'company', on channel 'PJSIP/101-0000003a'
    WARNING[...] format_wav.c: Not in mono 2
    WARNING[...] res_musiconhold.c: Unable to open file '/var/lib/asterisk/moh/company/song': No such file or directory
    -- Stopped music on hold on PJSIP/101-0000003a

Pesan `No such file or directory` menyesatkan: file-nya ada. Asterisk tidak bisa membacanya, jadi ia mencoba
format berikutnya dan tidak menemukan apa-apa. `soxi`, yang terpasang bersama `sox`, menunjukkan isi sebuah
file:

    $ soxi song.wav
    Channels       : 2
    Sample Rate    : 44100
    Precision      : 16-bit

Seharusnya tertulis 1, 8000 dan 16-bit.

Musik yang salah adalah pertanda baik. Kalau penelepon mendengar lagu dari paket, bukan lagumu, Asterisk tidak
menemukan class-mu. `moh show classes` menampilkan class yang ia kenal. Class tanpa file tidak ada di daftar
itu.

## Siapa mendengar class yang mana?

| Situasi | Di mana class dipilih |
|---|---|
| Sebuah telepon menahan panggilan seseorang | `moh_suggest=company` di endpoint telepon yang menekan *hold* |
| `Dial` dengan musik, bukan nada dering | `Dial(PJSIP/102,20,m(company))` |
| Queue | `musicclass=company` di `queues.conf` (Bab 26) |
| Ruang konferensi dengan satu orang | `music_on_hold_class=company` di profil user (Bab 24) |

Tambahkan `moh_suggest=company` ke setiap endpoint di `pjsip.d/phones.conf`,
lalu reload. Setelah itu hubungi 102 dari 101, dan tekan *hold* di 101.
Console menampilkan:

    -- Started music on hold, class 'company', on channel 'PJSIP/102-0000000a'

102 mendengar musiknya, karena 101 yang menekan tombol.

::: note
Sebagian telepon memutar musiknya sendiri saat *telepon itu* ditahan, atau
mengirim keheningan. Kalau console menampilkan "Started music on hold" dan
kamu tidak mendengar apa-apa, suaranya terhenti di jalan atau di dalam
telepon. Uji dengan 87.
:::

::: try-this
Dengarkan lagu yang sama di 87 dengan dua telepon pada saat yang sama. Apakah
keduanya memutar bagian lagu yang sama? Apa yang bisa kamu simpulkan tentang
cara Asterisk memutar file?
:::

## PR

Bab ini tidak punya halaman solusi.

::: homework
### Soal 1 — Class untuk toko

Buat class `store` dengan satu lagu dan satu pengumuman tentang sebuah
penawaran. Hanya telepon 103 yang boleh memakainya.

### Soal 2 — Apakah terlalu keras?

Konversi lagu yang sama dengan `norm -3`, `norm -6` dan `norm -12`.
Dengarkan ketiganya dengan 87. Mana yang mau kamu dengarkan selama lima
menit?

### Tantangan — Hanya pada siang hari

Buat 2002 dari Bab 25 memutar musik tunggu sebagai pengganti nada dering
selama jam kerja, dan nada biasa di luar itu. Kembali ke soal ini setelah
bab tersebut.
:::

Lanjutkan ke [Bab 24](24-conference-rooms.html).
