# 28a. Salam, folder dan opsi — Solusi PR

Coba dulu setiap soal sendiri. `voicemail show users` menunjukkan berapa pesan baru yang
dimiliki setiap mailbox.

## Soal 1 — Apa yang mereka dengar?

**Soal.** Temukan salam untuk empat keadaan.

**Cara berpikir.** Mulai dari `temp.wav`, lalu file untuk opsinya, lalu namanya, lalu teks
standarnya.

**Solusi yang dikerjakan.**

1. `busy.wav`, lalu petunjuk dan nadanya.
2. `unavail.wav` tidak ada, jadi namanya dari `greet.wav` dan "is unavailable".
3. `temp.wav`, lalu petunjuk dan nadanya.
4. Hanya nadanya. Tanpa `u` atau `b`, tidak ada salam sama sekali.

**Kesalahan umum.** Hanya merekam satu salam. Banyak orang merekam `unavail.wav` dan lupa
bahwa telepon yang sibuk masih memakai teks standarnya.

## Soal 2 — Hanya kalau ada isinya

**Soal.** Lihat isi mailbox sebelum membukanya.

**Cara berpikir.** `VM_INFO` dengan `count` dan `INBOX` memberikan jumlah pesan baru.
Bandingkan dengan 0.

**Solusi yang dikerjakan.**

```ini
[services]
exten = 3285,1,Answer()
    same = n,Wait(1)
    same = n,Set(BOX=${CALLERID(num)}@office)
    same = n,GotoIf($[${VM_INFO(${BOX},count,INBOX)} > 0]?open)
    same = n,Playback(vm-youhave&vm-no&vm-messages)
    same = n,Hangup()
    same = n(open),VoiceMailMain(${BOX})
    same = n,Hangup()
```

**Kesalahan umum.** Lupa `@office`. Asterisk lalu mencari di voicemail context `default`,
yang tidak ada.

## Tantangan — Keliling pagi

**Soal.** Empat mailbox, satu per satu.

**Cara berpikir.** Sebuah loop dengan penghitung, seperti di
[9a](09a-labels-and-loops.html). Nomor mailbox-nya sendiri yang menjadi penghitung.

**Solusi yang dikerjakan.**

```ini
exten = 3286,1,Answer()
    same = n,Wait(1)
    same = n,Set(N=5501)
    same = n(next),Set(NEW=${VM_INFO(${N}@office,count,INBOX)})
    same = n,GotoIf($[${NEW} = 0]?skip)
    same = n,SayDigits(${N})
    same = n,Wait(1)
    same = n,SayNumber(${NEW})
    same = n,Wait(1)
    same = n(skip),Set(N=$[${N} + 1])
    same = n,GotoIf($[${N} <= 5504]?next)
    same = n,Hangup()
```

**Kesalahan umum.** Menaruh `skip` setelah baris yang menambah 1. Loop-nya lalu tidak
pernah meninggalkan mailbox kosong yang pertama.

## Selesai?

Tidak ada lagi panggilan yang hilang begitu saja, dan kamu tahu di mana setiap pesan
berada. Kalau teleponmu punya kamera, baca [Bab 29](29-video-calls.html). Kalau tidak,
langsung lanjut ke [proyek Bagian 6](project-05-support-desk.html).
