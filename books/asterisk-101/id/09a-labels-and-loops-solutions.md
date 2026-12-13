# 09a. Label, lompatan, dan perulangan — Solusi PR

Coba setiap soal sendiri dulu. Perulangan lebih mudah di atas kertas: buat satu
kolom untuk setiap variabel dan tulis nilai barunya di setiap putaran.

## Soal 1 — Sibuk, coba lagi

**Soal.** Bunyikan lagi selama teleponnya sibuk, paling banyak empat kali.

**Cara berpikir.** Ada dua alasan untuk keluar dari perulangan: hasilnya bukan
"sibuk", atau itu percobaan keempat. Setiap alasan adalah satu `GotoIf`.
Keduanya menuju label yang sama.

**Solusi yang dikerjakan.**

```ini
[office]
exten = 3095,1,Set(TRY=1)
    same = n(ring),Dial(PJSIP/102,10)
    same = n,GotoIf($["${DIALSTATUS}" != "BUSY"]?give-up)
    same = n,Set(TRY=$[${TRY} + 1])
    same = n,GotoIf($[${TRY} > 4]?give-up)
    same = n,Playback(pls-hold-while-try)
    same = n,Wait(5)
    same = n,Goto(ring)
    same = n(give-up),Playback(vm-nobodyavail)
    same = n,Hangup()
```

**Kesalahan umum.** Menaruh pemeriksaan empat percobaan setelah pesannya.
Penelepon lalu mendengar "please hold" dan langsung setelah itu "nobody is
available".

## Soal 2 — Perulangan yang tidak pernah selesai

**Soal.** Temukan dua kesalahan di perulangan yang seharusnya menghitung sampai
tiga.

**Cara berpikir.** Ikuti dua putaran pertama dengan jari dan catat `COUNT`. Di
file yang salah, nilainya kembali menjadi 1 di awal setiap putaran, jadi kamu
mendengar "one, one, one" sampai menutup telepon.

**Solusi yang dikerjakan.**

```ini
[office]
exten = 3096,1,Answer()
    same = n,Set(COUNT=1)
    same = n(again),SayNumber(${COUNT})
    same = n,Set(COUNT=$[${COUNT} + 1])
    same = n,GotoIf($[${COUNT} <= 3]?again)
    same = n,Playback(vm-goodbye)
    same = n,Hangup()
```

1. Labelnya ada di baris yang berisi nilai awal.
2. Dengan `< 3`, perulangan berakhir setelah 2. `COUNT` sudah satu lebih besar
   dari angka yang diucapkan.

**Kesalahan umum.** Hanya memperbaiki yang pertama. Perulangannya lalu
berakhir, dan tidak ada yang sadar bahwa angka 3 hilang, kecuali kalau
mendengarkan sampai selesai.

## Tantangan — Balikkan

**Soal.** Putar bunyi bip hanya untuk telepon 101.

**Cara berpikir.** Bunyi bip ada di baris berikutnya. Jadi kondisi "adalah 101"
harus lanjut, dan yang lainnya harus melompat. Bagian sebelum titik dua
dibiarkan kosong.

**Solusi yang dikerjakan.**

```ini
exten = 4093,1,GotoIf($["${CALLERID(num)}" = "101"]?:desk)
```

`$["${CALLERID(num)}" != "101"]?desk` melakukan hal yang sama dan lebih mudah
dibaca.

**Kesalahan umum.** Melupakan tanda tanya atau titik duanya. Tanpa titik dua,
`desk` kembali menjadi tujuan untuk "benar".

## Selesai?

Halaman berikutnya membaca satu extension utuh langkah demi langkah:
[09b](09b-reading-step-by-step.html).
