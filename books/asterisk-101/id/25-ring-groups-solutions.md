# 25. Ring group — Solusi PR

Coba setiap soal sendiri dulu. Menguji ring group membutuhkan tiga telepon:
satu yang menelepon dan dua yang berdering.

## Soal 1 — Pilih salah satu

**Soal.** Pilih cara berdering untuk tiga situasi.

**Cara berpikir.** Ajukan dua pertanyaan: apakah ada satu orang yang
diutamakan? Seberapa buruk kalau penelepon harus menunggu?

**Solusi yang dikerjakan.**

1. Satu dulu, lalu yang lain (2001). Kantor hanya menjawab kalau mekaniknya
   tidak menjawab.
2. Semua sekaligus (2002). Setiap detik penting.
3. Satu dulu, lalu semua (2003). Pemilik mendapat kesempatan pertama, dan
   pelanggan tidak dibiarkan menunggu kalau pemilik sedang tidak ada.

**Kesalahan umum.** Memilih 2001 untuk daftar yang panjang. Dengan lima
telepon dan masing-masing 15 detik, yang terakhir berdering setelah satu
menit. Tidak ada yang mau menunggu selama itu.

## Soal 2 — Tumpang tindih

**Soal.** Bunyikan 101 langsung dan 102 setelah delapan detik.

**Cara berpikir.** `Dial` membunyikan semua tujuannya pada saat yang sama.
Salah satunya boleh berupa potongan dialplan, bukan telepon. **Local
channel**, `Local/extension@context`, melakukan itu. Potongan ini menunggu
delapan detik sebelum membunyikan telepon.

**Solusi yang dikerjakan.**

```ini
[services]
exten = 3252,1,NoOp(Overlapping ring group)
    same = n,Dial(PJSIP/101&Local/102@delayed-ring,25)
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()

[delayed-ring]
exten = _10X,1,Wait(8)
    same = n,Dial(PJSIP/${EXTEN})
    same = n,Hangup()
```

**Kesalahan umum.** Dua baris `Dial`, satu setelah yang lain. Akibatnya 101
berhenti berdering saat 102 mulai.

## Tantangan — Jangan yang ini

**Soal.** Keluarkan telepon yang sedang menelepon dari grup.

**Cara berpikir.** Susun daftarnya di sebuah variabel, dan tambahkan setiap
telepon hanya kalau bukan telepon si penelepon. `${CHANNEL(endpoint)}` adalah
akun penelepon.

**Solusi yang dikerjakan.**

    exten = 2002,1,Set(LIST=)
        same = n,ExecIf($["${CHANNEL(endpoint)}" != "101"]?Set(LIST=${LIST}&PJSIP/101))
        same = n,ExecIf($["${CHANNEL(endpoint)}" != "102"]?Set(LIST=${LIST}&PJSIP/102))
        same = n,Dial(${LIST:1},20)
        same = n,Playback(vm-nobodyavail)
        same = n,Hangup()

`${LIST:1}` membuang `&` yang pertama.

**Kesalahan umum.** Membandingkan dengan `${CALLERID(num)}`. Itu berfungsi
untuk panggilan dari dalam. Penelepon dari luar tidak punya
`CHANNEL(endpoint)` milik kita, tapi caller ID bisa berisi apa saja.

## Selesai?

Kalau penelepon harus menunggu, pakai queue:
[Bab 26](26-queues.html).
