# 17a. Satu panggilan, dua server — Solusi PR

Coba dulu setiap soal sendiri. Untuk rekamannya, mulai dengan `ladder.sh` dan buka
file-nya hanya kalau kamu butuh detailnya.

## Soal 1 — Hanya dari kantor pusat

**Soal.** Jelaskan dua panggilan gagal dari satu sisi trunk.

**Cara berpikir.** Lihat hanya baris-baris dengan 192.168.1.22. Keduanya berakhir
dengan `404`. Apakah ada `100 Trying` sebelumnya? Lalu bandingkan header `Reason`:

```bash
grep Reason exercises/17/homework/17a-01-call-a.txt
```

**Solusi yang dikerjakan.**

| Panggilan | Dihubungi | `100 Trying` | `Reason` | Artinya |
|---|---|---|---|---|
| A | 5601 | ada | `cause=3` | Extension-nya ada, teleponnya tidak registrasi |
| B | 5602 | tidak | `cause=1` | Cabang tidak punya extension 5602 |

Di panggilan A, seseorang di cabang harus memeriksa teleponnya. Di panggilan B,
penelepon memakai nomor yang salah, atau dialplan cabang kekurangan sebuah
extension. Trunk-nya baik di kedua panggilan.

**Kesalahan umum.** Mengatakan "trunk-nya rusak" karena ada `404`. Trunk yang rusak
tidak memberi jawaban, atau menjawab `401`.

## Soal 2 — Arah sebaliknya

**Soal.** Beri cabang satu pesan untuk setiap jenis kegagalan.

**Cara berpikir.** Langkah-langkahnya sama. Endpoint-nya bernama `main`, awalannya
empat digit, dan context-nya adalah tempat telepon 201 memulai.

**Solusi yang dikerjakan.**

```ini
[office]
exten = _317555XX,1,NoOp(Trunk to the main office: ${DEVICE_STATE(PJSIP/main)})
    same = n,GotoIf($["${DEVICE_STATE(PJSIP/main)}" = "UNAVAILABLE"]?down)
    same = n,Dial(PJSIP/${EXTEN:4}@main,40)
    same = n,NoOp(${EXTEN:4}: ${DIALSTATUS} with cause ${HANGUPCAUSE})
    same = n,GotoIf($["${DIALSTATUS}" = "BUSY"]?busy)
    same = n,GotoIf($["${HANGUPCAUSE}" = "1"]?nonumber)
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()
    same = n(busy),Busy(10)
    same = n,Hangup()
    same = n(nonumber),Playback(cannot-complete-as-dialed)
    same = n,Hangup()
    same = n(down),Playback(all-circuits-busy-now)
    same = n,Hangup()
```

5599 cocok untuk menguji nomor yang tidak ada: `[from-branch]` hanya meng-include
`internal`, dan 5599 tidak ada di sana.

**Kesalahan umum.** Membiarkan `${EXTEN:3}` dari contohnya. Cabang lalu meminta
55501, dan setiap panggilan berakhir dengan penyebab 1.

## Tantangan — Menit pertama

**Soal.** Sadari lebih cepat bahwa server yang lain sudah hilang.

**Cara berpikir.** Ada dua waktu yang berperan: seberapa sering Asterisk memeriksa,
dan berapa lama satu panggilan menunggu jawaban.

**Solusi yang dikerjakan.**

1. `qualify_frequency` yang lebih kecil, misalnya 15. Keadaannya berubah setelah 15
   detik, bukan 60. Kekurangannya: lebih banyak lalu lintas dan, di jaringan yang
   buruk, trunk yang dianggap hilang karena beberapa paket tidak sampai.
2. Waktu `Dial` lebih dari 32 detik. Setelah 32 detik tanpa jawaban apa pun, SIP
   sendiri menyerah, dan hasilnya `CHANUNAVAIL` dengan penyebab 18. `Dial` dengan 30
   detik berakhir sebelum itu dan berkata `NOANSWER`. Dengan 40, kamu bisa
   membedakan kedua kasus. Kekurangannya: penelepon menunggu lebih lama.

**Kesalahan umum.** Mengatur pemeriksaannya menjadi satu detik. Trunk tidak menjadi
lebih baik karena terus-menerus diperiksa.

## Selesai?

Kamu bisa mengikuti sebuah panggilan melalui dua server. Trunk berikutnya menuju
perusahaan yang log-nya tidak bisa kamu baca:
[Bab 18](18-registering-to-a-provider.html).
