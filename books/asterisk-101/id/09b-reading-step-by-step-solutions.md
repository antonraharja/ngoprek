# 09b. Membaca dialplan langkah demi langkah — Solusi PR

Coba setiap soal sendiri dulu. Kalau tabelmu dan halaman ini berbeda, cari baris
pertama yang berbeda.

## Soal 1 — Di atas kertas

**Soal.** Ikuti panggilan ke 4095: 102 tidak menjawab, lalu sibuk, dan 103
dimatikan.

**Cara berpikir.** Tulis satu baris untuk setiap langkah. `DIALSTATUS` berubah
di langkah 3 dan 8, dan tidak di tempat lain.

**Solusi yang dikerjakan.**

| Langkah | Yang terjadi | `ROUND` | `DIALSTATUS` |
|---|---|---|---|
| 1, 2 | mulai | 1 | |
| 3 | 102 berdering selama 5 detik | 1 | `NOANSWER` |
| 4 | apakah `BUSY`? tidak | 1 | `NOANSWER` |
| 5 | apakah 1 >= 2? tidak | 1 | `NOANSWER` |
| 6, 7 | tambah satu, ke 3 | 2 | `NOANSWER` |
| 3 | 102 sibuk | 2 | `BUSY` |
| 4 | apakah `BUSY`? ya, ke 8 | 2 | `BUSY` |
| 8 | 103 tidak tersambung | 2 | `CHANUNAVAIL` |
| 9 | apakah `BUSY`? tidak | 2 | `CHANUNAVAIL` |
| 10, 11 | "nobody is available", selesai | 2 | `CHANUNAVAIL` |

Penelepon mendengar nada dering selama lima detik, lalu "nobody is available".

**Kesalahan umum.** Pergi ke langkah 5 setelah `Dial` kedua, karena `ROUND`
adalah 2. Langkah 4 datang lebih dulu, dan langkah itu melompat.

## Soal 2 — Tiga kesalahan

**Soal.** Temukan tiga kesalahan di 3097.

**Cara berpikir.** Saat 102 sibuk, console menampilkan `0?bussy` lalu *kedua*
pesan. Angka `0` menunjuk ke kondisinya, kedua pesan menunjuk ke `Hangup()` yang
hilang. Kesalahan ketiga baru terlihat setelah yang pertama diperbaiki.

**Solusi yang dikerjakan.**

```ini
[office]
exten = 3097,1,NoOp(Three mistakes)
    same = n,Dial(PJSIP/102,5)
    same = n,GotoIf($["${DIALSTATUS}" = "BUSY"]?busy)
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()
    same = n(busy),Playback(tt-allbusy)
    same = n,Hangup()
```

1. `{DIALSTATUS}` tanpa `$` hanyalah teks. Nilainya tidak pernah sama dengan
   `BUSY`.
2. Labelnya `busy`, lompatannya ke `bussy`.
3. Tanpa `Hangup()` sebelum label, pesan pertama berlanjut ke pesan kedua.

**Kesalahan umum.** Hanya mencoba satu kali setelah perbaikan pertama. Satu
kesalahan bisa menyembunyikan yang lain.

## Tantangan — Jelaskan kepada orang lain

Tidak ada satu gambar yang paling benar. Periksa gambarmu:

- Setiap pertanyaan punya tepat dua jalan keluar.
- Satu panah kembali ke `Dial` pertama.
- "Nobody is available" didatangi dua panah: dari pertanyaan tentang `ROUND` dan
  dari pertanyaan tentang 103.

## Selesai?

Sekarang kamu bisa membaca dialplan apa pun, selama kamu tahu nomornya. Dengan
pattern, satu baris menangani banyak nomor. Itulah topik
[Bab 10](10-patterns-and-variables.html).
