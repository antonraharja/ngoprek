# 27. Menu suara — Solusi PR

Coba setiap soal sendiri dulu. Kalau sebuah tombol tidak berpengaruh, lihat
console. Di sana terlihat di context mana Asterisk mencarinya.

## Soal 1 — Gambar menumu sendiri

**Soal.** Gambar menu kantormu.

**Cara berpikir.** Mulai dari panggilan yang benar-benar kamu terima. Apa
yang ditanyakan tiga penelepon pertama pada Senin pagi? Itulah tombolmu.

**Solusi yang dikerjakan.** Tidak ada satu jawaban tunggal. Periksa gambarmu:
apakah setiap kotak punya jalan keluar? Apakah ada jalur untuk "tombol salah"
dan untuk "tanpa tombol"? Bisakah orang yang tidak melakukan apa-apa
tersambung ke orang, atau panggilannya berakhir?

**Kesalahan umum.** Lingkaran tanpa jalan keluar, misalnya "tombol salah:
putar menu lagi" tanpa menghitung.

## Soal 2 — Dua tingkat

**Soal.** Menu dengan jam buka dan menu kedua untuk kantor-kantor.

**Cara berpikir.** Tombol 1 punya arti yang berbeda di kedua menu. Jadi setiap
menu membutuhkan context sendiri.

**Solusi yang dikerjakan.**

```ini
[services]
exten = 3272,1,Goto(info-menu,s,1)

[info-menu]
exten = s,1,Answer()
    same = n,Wait(1)
    same = n(menu),Background(recordings/prompt-10)
    same = n,WaitExten(5)
    same = n,Hangup()

exten = 1,1,Playback(hours)
    same = n,SayNumber(8)
    same = n,SayNumber(17)
    same = n,Goto(s,menu)

exten = 2,1,Goto(offices-menu,s,1)

exten = i,1,Playback(invalid)
    same = n,Goto(s,menu)

[offices-menu]
exten = s,1,Background(recordings/prompt-11)
    same = n,WaitExten(5)
    same = n,Hangup()

exten = 1,1,Goto(internal,5501,1)
exten = 2,1,Goto(internal,5503,1)
exten = *,1,Goto(info-menu,s,menu)

exten = i,1,Playback(invalid)
    same = n,Goto(s,1)
```

`Goto(info-menu,s,menu)` melompat ke label di context lain.

**Kesalahan umum.** Menulis `Goto(s,menu)` di context kedua untuk kembali.
Tanpa context, Asterisk mencari label itu di context tempatnya berada, dan
tidak menemukannya.

## Tantangan — Tutup

**Soal.** Menu yang berbeda di luar jam kerja.

**Cara berpikir.** Semua orang yang menelepon dari luar melewati
`[ivr-main]`. Waktunya harus diperiksa di sana, sebelum prompt. 5500 hanya
salah satu dari beberapa jalan keluar dari menu. Kalau kamu memeriksanya di
sana, penelepon harus mendengarkan dulu menu yang tidak berfungsi.

**Solusi yang dikerjakan.** Langsung setelah `Wait(1)`:

        same = n,GotoIfTime(08:00-17:00,mon-fri,*,*?open)
        same = n,Goto(ivr-closed,s,1)
        same = n(open),Set(TRIES=0)

`[ivr-closed]` adalah menu kecil tersendiri dengan dua tombol.

**Kesalahan umum.** Hanya mengganti prompt-nya. Tombol-tombol dari menu buka
akan tetap berfungsi, dan penelepon akan menunggu di queue yang kosong.

## Selesai?

Menu ini mengantar penelepon ke orang. Kalau tidak ada siapa-siapa, mereka
bisa meninggalkan pesan: [Bab 28](28-voicemail.html).
