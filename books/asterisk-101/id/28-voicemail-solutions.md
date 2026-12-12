# 28. Voicemail — Solusi PR

Coba setiap soal sendiri dulu. `voicemail show users` memberitahumu apakah
pesan sudah masuk dan di mana.

## Soal 1 — Ikuti jalurnya

**Soal.** Telusuri panggilan dari 103 ke 5504 yang berakhir di voicemail.

**Cara berpikir.** Mulai dari context milik telepon yang menelepon, lalu tulis
nilai setiap variabel saat nilainya berubah.

**Solusi yang dikerjakan.**

1. `[store]` meng-include `internal`. `_550[1-4]` cocok dengan 5504.
2. `TARGET` adalah 5504. Tidak ada penerusan panggilan.
3. `Gosub(ring-phone,s,1(104,20))`: `1${TARGET:2}` adalah 104.
4. `Dial(PJSIP/104,20)` berakhir setelah 20 detik dengan `NOANSWER`.
5. `BOX=55${ARG1:1}`: 104 tanpa digit pertamanya adalah 04, jadi 5504.
6. `DIALSTATUS` bukan `BUSY`, jadi `VoiceMail(5504@office,u)`.

**Kesalahan umum.** Menulis bahwa mailbox-nya adalah `${EXTEN}`. Di dalam
subrutin, `EXTEN` adalah `s`.

## Soal 2 — Mailbox untuk semua orang

**Soal.** Mailbox 5500, satu nomor untuk meninggalkan pesan, dan satu nomor
untuk mendengarkan.

**Cara berpikir.** `VoiceMail` merekam, `VoiceMailMain` memutar. Keduanya
butuh mailbox beserta context voicemail-nya.

**Solusi yang dikerjakan.**

```ini
; ---- add to [office] in voicemail.conf ----
; 5500 = CHANGE-ME,Office

; ---- copy to extensions.d/hw28-2.conf ----
[services]
exten = 3282,1,Answer()
    same = n,VoiceMail(5500@office,u)
    same = n,Hangup()

exten = 3283,1,Answer()
    same = n,Wait(1)
    same = n,VoiceMailMain(5500@office)
    same = n,Hangup()
```

**Kesalahan umum.** Menambahkan opsi `s` ke `VoiceMailMain` di 3283. Di sana,
`s` berarti *lewati PIN*. Siapa pun yang bisa menghubungi nomor itu bisa
mendengarkan.

## Tantangan — Diteruskan ke rekan kerja

**Soal.** Pakai mailbox milik nomor yang ditekan penelepon, juga saat
panggilannya diteruskan.

**Cara berpikir.** Di dalam subrutin, mailbox dihitung dari telepon yang
berdering. Setelah panggilan diteruskan, itu mailbox yang salah. Penelepon
ingin menghubungi 5502. Jadi, kirim mailbox-nya sebagai argumen tersendiri.

**Solusi yang dikerjakan.** Di `[internal]`:

        same = n,Gosub(ring-phone,s,1(1${TARGET:2},20,${EXTEN}))

dan di dalam subrutin, pakai `${ARG3}`:

        same = n,Set(BOX=${ARG3})

Panggilan di 5500 juga butuh argumen ketiga, `5501`.

**Kesalahan umum.** Hanya mengubah `[internal]`. `[ring-phone]` juga dipakai
oleh 5500, dan dengan `ARG3` yang kosong subrutin itu akan mencari mailbox
tanpa nomor.

## Selesai?

Tidak ada lagi panggilan yang hilang. Kalau teleponmu punya kamera, baca
[Bab 29](29-video-calls.html). Kalau tidak, langsung saja ke
[proyek Bagian 6](project-05-support-desk.html).
