# 07a. Dial secara rinci — Solusi PR

Coba dulu setiap soal sendiri. Console menunjukkan baris `Dial` persis seperti yang dipahami Asterisk.
Bandingkan dengan yang ingin kamu katakan.

## Soal 1 — Apa yang salah di sini?

**Soal.** Temukan kesalahan di tiga baris.

**Cara berpikir.** Pisahkan setiap baris di komanya: siapa, berapa lama, opsi. Lalu tanyakan untuk setiap
bagian apakah bentuk dan satuannya benar.

**Solusi yang dikerjakan.**

1. `L` menghitung dalam milidetik. Console mengatakan `Setting call duration limit to 0.060 seconds`, dan
   panggilannya berakhir begitu seseorang menjawab. Satu menit adalah `L(60000)`.
2. `g` ada di tempat waktu. Console mengatakan `Invalid answer timeout specified`. Teleponnya berdering tanpa
   batas, dan opsinya tidak berpengaruh. Yang benar adalah `Dial(PJSIP/102,,g)`.
3. Setiap telepon membutuhkan driver-nya sendiri: `PJSIP/102&PJSIP/103`. Tanpa itu, panggilannya langsung
   berakhir, dan 102 pun tidak berdering.

**Kesalahan umum.** Mengira nomor 1 tidak mungkin salah karena teleponnya berdering. Baris itu baru gagal
setelah dijawab.

## Soal 2 — Yang satu dulu, lalu yang lain

**Soal.** Dua telepon, dan dua opsi untuk yang kedua.

**Cara berpikir.** Tidak ada yang perlu diperiksa: `Dial` kedua hanya berjalan kalau yang pertama tidak
menemukan siapa pun. Opsi ditulis berurutan, tanpa koma.

**Solusi yang dikerjakan.**

```ini
[office]
exten = 3075,1,NoOp(Office Two, then the store)
    same = n,Dial(PJSIP/102,10)
    same = n,Dial(PJSIP/103,15,A(beep)L(120000))
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()
```

Saat toko menjawab:

    -- Setting call duration limit to 120.000 seconds.
    -- PJSIP/103-0000001c answered PJSIP/101-0000001a
    -- <PJSIP/103-0000001c> Playing 'beep.gsm' (language 'en')

**Kesalahan umum.** `A(beep),L(120000)`. Koma mengakhiri opsinya, dan batasnya hilang.

## Tantangan — Berapa lama?

**Soal.** Sebutkan jumlah detiknya setelah panggilan.

**Cara berpikir.** Dialplan harus berlanjut setelah panggilannya, jadi kamu membutuhkan `g`. Angkanya ada di
`ANSWEREDTIME`.

**Solusi yang dikerjakan.**

```ini
[office]
exten = 3076,1,NoOp(Say the seconds)
    same = n,Dial(PJSIP/102,20,g)
    same = n,SayNumber(${ANSWEREDTIME})
    same = n,Hangup()
```

Penelepon tidak mendengar apa-apa dalam dua keadaan:

- Penelepon menutup telepon lebih dulu.
- Tidak ada yang menjawab. `ANSWEREDTIME` kosong, dan console mengatakan `SayNumber requires an argument
  (number)`. Dengan `GotoIf` dari Bab 9 kamu bisa memberi keadaan ini pesannya sendiri.

**Kesalahan umum.** Memakai `DIALEDTIME`. Di dalamnya juga ada detik-detik berderingnya.

## Selesai?

Panggilanmu punya urutan, batas dan akhir. Lanjutkan dengan
[console Asterisk](08-asterisk-console.html).
