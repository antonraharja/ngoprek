# 13. Logika dalam dialplan — Solusi PR

Coba setiap soal sendiri dulu. Kamu tidak perlu menunggu jam makan siang untuk
menguji soal 1: ubah waktu di dalam file supaya "sekarang" masuk ke setiap
rentang secara bergantian, lalu reload.

## Soal 1 — Istirahat makan siang

**Soal.** Buat 101 berdering di pagi dan siang hari, putar satu pesan saat
makan siang dan pesan lain di luar jam kerja.

**Cara berpikir.** Gambar hari itu sebagai garis dan tandai rentangnya. Setiap
rentang yang melakukan sesuatu yang khusus adalah satu `GotoIfTime`. Yang
tersisa di akhir adalah "tutup".

**Solusi yang dikerjakan.**

```ini
[services]
exten = 3131,1,NoOp(Office number with a lunch break)
    same = n,GotoIfTime(08:00-11:59,mon-fri,*,*?open)
    same = n,GotoIfTime(12:00-12:59,mon-fri,*,*?lunch)
    same = n,GotoIfTime(13:00-16:59,mon-fri,*,*?open)
    same = n,Playback(ss-noservice)
    same = n,Hangup()
    same = n(lunch),Playback(please-try-call-later)
    same = n,Hangup()
    same = n(open),Gosub(ring-phone,s,1(101,20))
    same = n,Hangup()
```

**Kesalahan umum.** Menulis `08:00-12:00` dan `12:00-13:00`. Keduanya berisi
12:00. Baris pertama menang untuk menit itu, jadi tidak ada akibat yang parah,
tapi rentangnya menyatakan hal yang berbeda dari maksudmu.

## Soal 2 — Jangan ganggu

**Soal.** Simpan "jangan ganggu" untuk sebuah extension, dan patuhi.

**Cara berpikir.** Idenya sama dengan penerusan panggilan. Satu extension
menulis ke database, satu menghapus, dan panggilan ke 5502 membacanya sebelum
telepon berdering.

**Solusi yang dikerjakan.**

```ini
[services]
exten = *78,1,Answer()
    same = n,Set(DB(dnd/${CALLERID(num)})=yes)
    same = n,Wait(1)
    same = n,Playback(do-not-disturb&activated)
    same = n,Hangup()

exten = *79,1,Answer()
    same = n,Set(OLD=${DB_DELETE(dnd/${CALLERID(num)})})
    same = n,Wait(1)
    same = n,Playback(do-not-disturb&de-activated)
    same = n,Hangup()

exten = 3132,1,NoOp(Ring 5502 unless it has do not disturb)
    same = n,GotoIf($["${DB(dnd/5502)}" = "yes"]?quiet)
    same = n,Gosub(ring-phone,s,1(102,20))
    same = n,Hangup()
    same = n(quiet),Playback(do-not-disturb)
    same = n,Hangup()
```

**Kesalahan umum.** Menyimpan `dnd/${EXTEN}` di extension pertama. Di sana,
`EXTEN` adalah `*78`. Nomor orangnya ada di `${CALLERID(num)}`.

## Tantangan — Hitung panggilannya

**Soal.** Hitung panggilan ke 3134 di database dan ucapkan angkanya.

**Cara berpikir.** Baca nilai lama, tambahkan satu, simpan, ucapkan. Pada
panggilan pertama belum ada nilai lama, dan `$[ + 1]` adalah error. Menaruh
`0` di depannya mengubah "tidak ada" menjadi `0`.

**Solusi yang dikerjakan.**

```ini
[services]
exten = 3134,1,Answer()
    same = n,Wait(1)
    same = n,Set(VISITS=$[0${DB(counter/visits)} + 1])
    same = n,Set(DB(counter/visits)=${VISITS})
    same = n,SayNumber(${VISITS})
    same = n,Hangup()
```

**Kesalahan umum.** Hanya menguji panggilan pertama, atau hanya yang
berikutnya. Hapus nilainya dengan `database del counter visits` untuk menguji
panggilan pertama lagi.

## Selesai?

Dengan context, kondisi, waktu, dan ingatan, kamu punya semua alat di
dialplan. Pakai semuanya di
[proyek Bagian 3](project-02-office-phone-system.html).
