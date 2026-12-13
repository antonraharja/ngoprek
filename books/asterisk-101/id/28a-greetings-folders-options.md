# 28a. Salam, folder dan opsi

Bab 28 memberi setiap telepon sebuah mailbox. Halaman ini melihat ke dalamnya: salam mana
yang didengar penelepon, apa fungsi tombol-tombolnya, bagaimana satu pesan sampai ke
beberapa orang, dan bagaimana PIN disimpan. Supaya bisa mencoba tanpa mengganggu
rekan-rekanmu, kamu mendapat mailbox latihan.

## Mailbox latihan

`exercises/28/practice/28a-voicemail.conf` punya voicemail context-nya sendiri:

```ini
[practice]
; number = PIN,name,e-mail,pager,options
4280 = CHANGE-ME,Practice,,,saycid=yes|sayduration=yes|saydurationm=1|maxsecs=60|operator=yes|exitcontext=vm-exit
```

Kolom kelima berisi opsi untuk mailbox ini saja, dengan `|` di antaranya. Opsi ini
menggantikan nilai dari `[general]`. Pilih sebuah PIN, lalu pasang kedua file-nya:

    $ nano exercises/28/practice/28a-voicemail.conf
    $ sudo install -o asterisk -g asterisk -m 640 exercises/28/practice/28a-voicemail.conf /etc/asterisk/
    $ sudo install -o asterisk -g asterisk -m 640 exercises/28/practice/28a-numbers.conf /etc/asterisk/extensions.d/
    $ sudo nano /etc/asterisk/voicemail.conf

Tambahkan satu baris di akhir `voicemail.conf`:

    #include "28a-voicemail.conf"

Lalu muat ulang:

    $ sudo asterisk -rx "voicemail reload"
    $ sudo asterisk -rx "dialplan reload"

4280 meninggalkan pesan di sana, 4281 membukanya.

## Salam yang mana?

Di dalam mailbox, 0 membuka opsi:

| Tombol | Merekam | File |
|---|---|---|
| 1 | salam untuk "tidak menjawab" | `unavail.wav` |
| 2 | salam untuk "sedang menelepon" | `busy.wav` |
| 3 | hanya namamu | `greet.wav` |
| 4 | salam sementara | `temp.wav` |
| 5 | (mengganti PIN) | |

File-nya ada di direktori mailbox, misalnya
`/var/spool/asterisk/voicemail/practice/4280/`. Asterisk memakai yang pertama ada:

1. `temp.wav`, selalu, juga untuk telepon yang sibuk.
2. `unavail.wav` dengan opsi `u`, atau `busy.wav` dengan `b`.
3. `greet.wav`, diikuti "is unavailable".
4. Tidak ada file: "The person at extension 4 2 8 0 is unavailable".

Dengan `temp.wav`, dan setelah file itu dihapus:

    -- <PJSIP/103-...> Playing '.../practice/4280/temp.slin' (language 'en')
    -- <PJSIP/103-...> Playing '.../practice/4280/greet.slin' (language 'en')

Salam sementara dibuat untuk liburan. "Saya kembali hari Senin" tidak menghapus salammu
yang biasa. Setelah liburan, hapus dengan 0 dan 4, atau salam itu masih akan diputar di
akhir tahun.

Setelah setiap salam, Asterisk menambahkan petunjuknya sendiri ("Please leave your message
after the tone"). Kalau salammu sudah mengatakannya, pakai opsi `s` dari `VoiceMail` untuk
menghilangkannya, seperti di `VoiceMail(4280@practice,us)`.

## Tombol saat mendengarkan

| Tombol | Fungsinya |
|---|---|
| 1 | memutar pesan pertama |
| 4, 5, 6 | pesan sebelumnya, ulangi, pesan berikutnya |
| 7 | menghapus, atau mengembalikan |
| 8 | mengirimnya ke mailbox lain |
| 9 | menyimpannya di sebuah folder |
| 2 | mengganti folder |
| 3 | lainnya: membalas, menelepon balik, waktu dan nomor |
| `*`, `#` | bantuan, keluar |

Pesan yang dihapus baru hilang saat kamu keluar dari mailbox. Sampai saat itu, 7
mengembalikannya.

Pesan baru ada di folder `INBOX`. Setelah kamu dengarkan, pesannya pindah ke `Old` saat
kamu keluar. Tombol 9 menanyakan folder lain. Dalam pengujian kami, pesan 1 disimpan
dengan 9 dan 1. Setelah itu letaknya di server adalah

    /var/spool/asterisk/voicemail/practice/4280/Work/msg0000.wav

| Nomor | 0 | 1 | 2 | 3 | 4 |
|---|---|---|---|---|---|
| Folder | `INBOX` | `Old` | `Work` | `Family` | `Friends` |

`maxmsg=100` berlaku untuk setiap folder. Kalau `INBOX` penuh, penelepon mendengar bahwa
mailbox-nya penuh, jadi folder itu harus dikosongkan dari waktu ke waktu.

`saycid=yes` membacakan nomor penelepon sebelum pesannya. Ini berguna kalau suaranya
begitu buruk sehingga nomor yang diucapkan tidak bisa dimengerti.

## Jalan keluar

Sebagian penelepon tidak mau berbicara dengan mesin. Dengan `operator=yes`, 0 membawa
mereka keluar dari salam, dan `*` untuk pemilik mailbox. Asterisk mencari dua extension,
`o` dan `a`, di context yang disebut oleh `exitcontext`:

```ini
[vm-exit]
exten = o,1,Goto(internal,5501,1)
exten = a,1,VoiceMailMain(4280@practice)
    same = n,Hangup()
```

`o` adalah *operator*, `a` adalah *administrator*. Jadi pemiliknya bisa menghubungi
nomornya sendiri dari luar, menekan `*` selama salam diputar, dan mendengarkan pesannya
setelah memasukkan PIN. Sebutkan tombol 0 di salammu. Tidak ada yang akan menebaknya.

## Jalan masuk lainnya

`28a-numbers.conf` punya empat nomor lagi:

```ini
exten = _4282550[1-4],1,Answer()
    same = n,VoiceMail(${EXTEN:4}@office,u)
    same = n,Hangup()

exten = 4283,1,Answer()
    same = n,VoiceMail(5501@office&5502@office&5503@office&5504@office,s)
    same = n,Hangup()
```

- **42825502** meninggalkan pesan untuk 5502 tanpa membunyikan teleponnya. Ini cara yang
  sopan pada pukul tujuh pagi.
- **4283** merekam satu kali dan menaruh salinannya di empat mailbox:

      NOTICE[5943][C-0000007d] app_voicemail.c: Copying message from 5501@office to 5502@office

- **4284** menyebutkan berapa pesan baru yang dimiliki penelepon, tanpa PIN. Angkanya
  dibaca dengan `VM_INFO(5503@office,count,INBOX)`. Nilai lain selain `count` adalah
  `exists`, `email`, `fullname`, `pager`, `password`, `locale` dan `tz`.
- **4285** membuka mailbox sendiri seperti 71, dan menulis satu baris ke log kalau
  seseorang tidak tahu PIN-nya.

Kenapa 4285 diperlukan? Asterisk melaporkan PIN yang salah hanya sebagai pesan rincian
untuk console. `messages.log` tidak berisi apa-apa:

```ini
[my-mailbox]
exten = s,1,Answer()
    same = n,Wait(1)
    same = n,Set(WHO=${CALLERID(num)})
    same = n,VMAuthenticate(${WHO}@office)
    same = n,Set(PIN_OK=yes)
    same = n,VoiceMailMain(${WHO}@office,s)
    same = n,Hangup()
exten = h,1,ExecIf($["${PIN_OK}" != "yes"]?Log(WARNING,No valid PIN for mailbox ${WHO}))
```

`VMAuthenticate` meminta PIN dan menutup panggilan setelah tiga kali salah. Baru setelah
itu `VoiceMailMain` boleh memakai `s`, yang melewati pertanyaannya. `h` berjalan di akhir
setiap panggilan ([19b](19b-limits-and-second-provider.html)):

    WARNING[6042][C-00000080] Ext. h: No valid PIN for mailbox 5503

Baris itu juga muncul kalau seseorang menutup telepon tanpa mencoba. Kalau ini cocok
untukmu, ubah 71 dengan cara yang sama.

## Di mana PIN disimpan

Saat pengguna mengganti PIN dengan 0 dan 5, Asterisk menulis PIN yang baru ke
`voicemail.conf`. Seluruh file ditulis ulang. Bandingkan sebelum dan sesudahnya:

    maxmsg=100                           maxmsg = 100
    5503 = 482915,Store                  5503 = 739162,Store

Dari sini ada tiga akibat:

- `asterisk` harus bisa menulis ke file ini.
- Kalau kamu memasang lagi salinanmu dari `exercises/`, **semua PIN yang sudah diganti
  hilang**. Edit file yang ada di server, atau simpan PIN-nya di tempat lain.
- PIN-nya terbaca oleh siapa pun yang bisa membaca file itu atau backup-nya.

Dua pengaturan di `[general]` membantu:

    minpassword=6
    passwordlocation=spooldir

Dengan yang pertama, PIN baru yang kurang dari enam digit ditolak. Dengan yang kedua,
setiap PIN baru masuk ke file-nya sendiri, `secret.conf` di direktori mailbox, dan
`voicemail.conf` tetap seperti yang kamu tulis. PIN lama di sana tidak berlaku lagi. Kedua
PIN tetap disimpan tanpa enkripsi.

::: warn
Kalau PIN baru ditolak, atau diketik berbeda pada kali kedua, Asterisk menulisnya ke
`messages.log`: `Password mismatch for user 4280 (1234 != 739162)`. PIN yang salah saat
login juga muncul di log yang berisi pesan rincian. Orang yang tidak boleh tahu PIN-nya
juga tidak boleh membaca file-file ini.
:::

::: try-this
Rekam salam sementara di 4281 lalu hubungi 4280. Setelah itu lihat isi direktori
mailbox-nya dengan `sudo ls`. Hapus salamnya dan hubungi lagi.
:::

## Bersihkan

[Proyek Bagian 6](project-05-support-desk.html) punya menu, queue dan mailbox-nya sendiri.
Sebelum memulainya, hapus file latihan dari bagian ini:

    $ sudo sh -c 'rm -f /etc/asterisk/extensions.d/26?-*.conf /etc/asterisk/extensions.d/27?-*.conf /etc/asterisk/extensions.d/28?-*.conf'
    $ sudo sh -c 'rm -f /etc/asterisk/extensions.d/hw26*.conf /etc/asterisk/extensions.d/hw27*.conf /etc/asterisk/extensions.d/hw28*.conf'
    $ sudo rm -f /etc/asterisk/26a-queues.conf /etc/asterisk/26b-queues.conf /etc/asterisk/28a-voicemail.conf

Hapus juga kedua baris `#include` di akhir `queues.conf` dan `voicemail.conf`. Lalu
jalankan `core reload`.

## PR

::: homework
### Soal 1 — Apa yang mereka dengar?

Sebuah mailbox punya file `busy.wav` dan `greet.wav`. Apa yang didengar penelepon kalau
orangnya

1. sedang menelepon,
2. tidak menjawab,
3. tidak menjawab, dan `temp.wav` ada,
4. tidak menjawab, dan dialplan-nya memakai `VoiceMail(...,s)`?

### Soal 2 — Hanya kalau ada isinya

3285 membuka mailbox penelepon sendiri, tapi hanya kalau ada pesan baru. Kalau tidak ada,
ia mengatakannya lalu menutup telepon. `exercises/28/homework/28a-02-only-new.conf`.

### Tantangan — Keliling pagi

3286 melewati mailbox 5501 sampai 5504. Untuk setiap mailbox yang punya pesan baru, ia
menyebutkan nomornya dan jumlah pesannya. Ia tidak mengatakan apa-apa tentang yang lain.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](28a-greetings-folders-options-solutions.html).
