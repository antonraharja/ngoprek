# 19. Panggilan keluar — Solusi PR

Coba setiap soal sendiri dulu. `dialplan show NUMBER@CONTEXT` adalah cara
tercepat untuk memeriksa sebuah pattern.

## Soal 1 — Context mana?

**Soal.** Cari context dan telepon yang diizinkan untuk lima nomor.

**Cara berpikir.** Buang angka 9 di kepalamu dan lihat awalannya: 11, 00, 08, 0
yang lain, atau tanpa 0 sama sekali.

**Solusi yang dikerjakan.**

1. 9118: `out-emergency`. Semua orang.
2. 900999000000: `out-international`. Hanya kantor, dengan PIN.
3. 93000000: `out-local`. Kantor dan toko.
4. 9022000001: `out-long-distance`, kode area 022. Hanya kantor.
5. 5601: `to-branch`. Kantor dan toko.

**Kesalahan umum.** Mengirim nomor 1 ke `out-local`. `_9NXXXXX.` membutuhkan
digit dari 2 sampai 9 setelah angka 9, dan sedikitnya delapan digit secara
keseluruhan.

## Soal 2 — Bebas pulsa

**Soal.** Izinkan setiap telepon menghubungi nomor yang dimulai dengan 0800.

**Cara berpikir.** Pattern-nya dimulai dengan 9, lalu 0800. Setelah itu,
context-nya harus di-include untuk setiap kelompok, termasuk gudang.

**Solusi yang dikerjakan.**

```ini
[out-toll-free]
exten = _90800XXXX.,1,Gosub(dial-out,s,1(${EXTEN:1}))
    same = n,Hangup()
```

Di `phones.conf`, tambahkan `include = out-toll-free` ke ketiga context, di
atas `invalid`.

**Kesalahan umum.** Menaruhnya di bawah `invalid`, sehingga tidak pernah
tercapai.

## Soal 3 — Jangan terlalu lama

**Soal.** Batasi panggilan sampai 60 detik dengan peringatan 20 detik sebelum
berakhir.

**Cara berpikir.** `Dial` punya opsi untuk ini, `L`. Manualnya menyebutkan
bahwa kedua angkanya dalam milidetik dan dipisahkan titik dua.

**Solusi yang dikerjakan.**

```ini
[services]
exten = 3193,1,Set(CALLERID(num)=${OUR_NUMBER})
    same = n,Dial(PJSIP/02100001234@provider,60,L(60000:20000))
    same = n,Hangup()
```

**Kesalahan umum.** Menulis `L(60:20)`. Panggilannya berakhir setelah 60
milidetik.

## Tantangan — Provider kedua

**Soal.** Pakai provider kedua saat yang pertama gagal.

**Cara berpikir.** `BUSY` dan `NOANSWER` berasal dari orang yang kamu hubungi.
Percobaan kedua hanya akan membuat teleponnya berdering lagi. `CHANUNAVAIL`
berarti provider tidak bisa dihubungi, `CONGESTION` berarti provider tidak bisa
menyelesaikan panggilannya.

**Solusi yang dikerjakan.** Setelah `Dial` pertama di `[dial-out]`, dua hasil
`BUSY` dan `NOANSWER` sudah melompat ke tempat lain. Yang tersisa adalah
kegagalan provider. Jadi baris-baris barunya ditaruh tepat di atas label
`full`. Hasil percobaan kedua diperiksa dengan cara yang sama:

        same = n,GotoIf($["${DIALSTATUS}" = "NOANSWER"]?noanswer)
        same = n,Dial(PJSIP/${ARG1}@provider2,60)
        same = n,GotoIf($["${DIALSTATUS}" = "BUSY"]?busy)
        same = n,GotoIf($["${DIALSTATUS}" = "NOANSWER"]?noanswer)
        same = n(full),Playback(all-circuits-busy-now)

**Kesalahan umum.** Menambahkan `Dial` kedua langsung setelah yang pertama.
Nomor yang sibuk akan dihubungi dua kali, lewat kedua provider.

## Selesai?

Panggilan keluar sekarang terkendali. Kalau gedungmu masih punya telepon atau
saluran analog, lanjutkan ke [Bab 20](20-dahdi-cards.html). Kalau tidak,
langsung ke [proyek Bagian 5](project-04-two-offices.html).
