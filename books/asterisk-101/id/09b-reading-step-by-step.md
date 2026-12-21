# 09b. Membaca dialplan langkah demi langkah

Kamu akan lebih sering membaca dialplan daripada menulisnya: milikmu sendiri
dari tahun lalu, atau yang ditinggalkan seorang rekan. Halaman ini menunjukkan
sebuah cara dengan tabel, memakainya tiga kali pada satu extension, lalu
menemukan sebuah kesalahan dengan cara itu.

Contoh-contohnya ada di `exercises/09/practice/09b-reading.conf`:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/09/practice/09b-reading.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "dialplan reload"
```

## Extension-nya

```ini
exten = 4095,1,NoOp(Reception, call from ${CALLERID(num)})
    same = n,Set(ROUND=1)
    same = n(start),Dial(PJSIP/102,5)
    same = n,GotoIf($["${DIALSTATUS}" = "BUSY"]?second)
    same = n,GotoIf($[${ROUND} >= 2]?nobody)
    same = n,Set(ROUND=$[${ROUND} + 1])
    same = n,Goto(start)
    same = n(second),Dial(PJSIP/103,5)
    same = n,GotoIf($["${DIALSTATUS}" = "BUSY"]?all-busy)
    same = n(nobody),Playback(vm-nobodyavail)
    same = n,Hangup()
    same = n(all-busy),Playback(tt-allbusy)
    same = n,Hangup()
```

Sebelum mengikuti sebuah panggilan, lakukan dua hal:

1. **Beri nomor pada langkah-langkahnya**, atau biarkan
   `dialplan show 4095@office` melakukannya.
2. **Tandai labelnya**: `start` adalah 3, `second` adalah 8, `nobody` adalah
   10, `all-busy` adalah 12.

Lalu katakan dalam satu kalimat untuk apa extension ini: membuat 102 berdering
dua kali, atau 103 kalau 102 sibuk. Kalau belum bisa, tabel-tabel di bawah akan
memberitahumu.

## Tabelnya

Satu baris untuk setiap langkah yang dijalankan. Kolomnya adalah langkah, apa
yang dilakukannya, dan variabel yang berubah. Kamu yang menentukan apa yang
dilakukan telepon-teleponnya.

**Panggilan A: 102 sibuk, 103 tidak menjawab.**

| Langkah | Yang terjadi | `ROUND` | `DIALSTATUS` |
|---|---|---|---|
| 1, 2 | mulai | 1 | |
| 3 | 102 sibuk | 1 | `BUSY` |
| 4 | apakah `BUSY`? ya, ke 8 | 1 | `BUSY` |
| 8 | 103 berdering selama 5 detik | 1 | `NOANSWER` |
| 9 | apakah `BUSY`? tidak | 1 | `NOANSWER` |
| 10, 11 | "nobody is available", selesai | 1 | `NOANSWER` |

Langkah 8 memberi `DIALSTATUS` nilai baru. Nilai yang lama hilang. Ini sering
menjadi sumber kesalahan: setelah `Dial` kedua, kamu tidak bisa lagi bertanya
bagaimana yang pertama berakhir.

**Panggilan B: 102 tidak menjawab.**

| Langkah | Yang terjadi | `ROUND` | `DIALSTATUS` |
|---|---|---|---|
| 1, 2 | mulai | 1 | |
| 3 | 102 berdering selama 5 detik | 1 | `NOANSWER` |
| 4 | apakah `BUSY`? tidak | 1 | `NOANSWER` |
| 5 | apakah 1 >= 2? tidak | 1 | `NOANSWER` |
| 6, 7 | tambah satu, ke 3 | 2 | `NOANSWER` |
| 3 | 102 berdering selama 5 detik | 2 | `NOANSWER` |
| 4 | apakah `BUSY`? tidak | 2 | `NOANSWER` |
| 5 | apakah 2 >= 2? ya, ke 10 | 2 | `NOANSWER` |
| 10, 11 | "nobody is available", selesai | 2 | `NOANSWER` |

Telepon 103 tidak pernah berdering. Mungkin memang begitu maksudnya, mungkin
penulisnya lupa. Tabel tidak memberitahumu mana yang benar. Tabel memberitahumu
apa yang terjadi, supaya kamu bisa bertanya.

**Panggilan C: keduanya sibuk.** Langkah 1, 2, 3, 4, 8, 9, 12, 13. Tulis
tabelnya sendiri sebelum melanjutkan.

## Bandingkan dengan console

Ini panggilan C:

    -- Executing [4095@office:1] NoOp("PJSIP/101-00000011", "Reception, call from 101") in new stack
    -- Executing [4095@office:2] Set("PJSIP/101-00000011", "ROUND=1") in new stack
    -- Executing [4095@office:3] Dial("PJSIP/101-00000011", "PJSIP/102,5") in new stack
      == Everyone is busy/congested at this time (1:1/0/0)
    -- Executing [4095@office:4] GotoIf("PJSIP/101-00000011", "1?second") in new stack
    -- Goto (office,4095,8)
    -- Executing [4095@office:8] Dial("PJSIP/101-00000011", "PJSIP/103,5") in new stack
      == Everyone is busy/congested at this time (1:1/0/0)
    -- Executing [4095@office:9] GotoIf("PJSIP/101-00000011", "1?all-busy") in new stack
    -- Goto (office,4095,12)
    -- Executing [4095@office:12] Playback("PJSIP/101-00000011", "tt-allbusy") in new stack

Console adalah tabelmu, ditulis oleh Asterisk. Tiga hal yang perlu dilihat:

| Di console | Memberitahumu |
|---|---|
| angka setelah titik dua terakhir, `:8]` | langkah mana yang berjalan |
| `1?` atau `0?` di sebuah `GotoIf` | apakah kondisinya benar |
| teks di dalam tanda kutip | barisnya **setelah** variabel diganti |

Di file tertulis `Set(ROUND=$[${ROUND} + 1])`, di console `ROUND=2`. Kalau
console menampilkan nilai yang tidak kamu duga, naiklah ke baris yang mengisi
nilai itu.

## Temukan sebuah kesalahan

4096 seharusnya melakukan hal yang sama dengan 4095. Orang-orang melapor: "Saat
102 sibuk, 103 tidak berdering." Tabelmu untuk panggilan ini berisi 1, 2, 3, 4,
**8**. Console berisi:

    -- Executing [4096@office:3] Dial("PJSIP/101-00000014", "PJSIP/102,5") in new stack
      == Everyone is busy/congested at this time (1:1/0/0)
    -- Executing [4096@office:4] GotoIf("PJSIP/101-00000014", "0?second") in new stack
    -- Executing [4096@office:5] GotoIf("PJSIP/101-00000014", "0?nobody") in new stack
    -- Executing [4096@office:6] Set("PJSIP/101-00000014", "ROUND=2") in new stack

Langkah terakhir yang cocok adalah 3. Jadi kesalahannya ada di langkah 4, dan
kamu tidak perlu membaca baris lain. Kondisinya menghasilkan `0` padahal
teleponnya sibuk. Langkah 4 di file:

    same = n,GotoIf($["${DIALSTATUS}" = "Busy"]?second)

`Busy` dan `BUSY` adalah teks yang berbeda.

Kalau kamu tidak bisa melihat kenapa sebuah kondisi gagal, cetak nilainya tepat
sebelum baris itu, lalu reload:

    same = n,NoOp(DIALSTATUS is [${DIALSTATUS}])

Kurung siku itu hanya supaya nilai kosong atau spasi terlihat. `[]` dan
`[BUSY ]` mudah dilihat, baris kosong tidak.

::: try-this
Perbaiki 4096, reload, lalu hubungi lagi dengan 102 sibuk. Setelah itu tambahkan
baris `NoOp` berisi kedua variabel sebelum langkah 4 dan 5, dan lihat panggilan
B. Kamu sudah memasang tabelnya ke dalam dialplan.
:::

## Ringkasan caranya

1. Beri nomor pada langkah dan tandai labelnya.
2. Pilih satu panggilan: siapa yang menelepon, dan apa yang dilakukan setiap
   telepon?
3. Tulis tabelnya sampai panggilan berakhir.
4. Lakukan panggilan yang sama dan bandingkan dengan console.
5. Kesalahannya ada di langkah pertama yang berbeda, atau di baris yang mengisi
   variabelnya.

## PR

::: homework
### Soal 1 — Di atas kertas

Tulis tabel untuk panggilan ke 4095 dengan hasil berikut: 102 tidak menjawab
pada kali pertama, sibuk pada kali kedua, dan 103 dimatikan (`CHANUNAVAIL`).
Apa yang didengar penelepon?

### Soal 2 — Tiga kesalahan

3097 seharusnya memutar salah satu dari dua pesan. Baca dulu dan catat yang kamu
temukan. Lalu hubungi dan periksa.
`exercises/09/homework/09b-01-three-mistakes.conf`.

### Tantangan — Jelaskan kepada orang lain

Gambar 4095 sebagai flowchart. Lalu minta seseorang yang belum membaca buku ini
untuk mengatakan, dari gambarmu, apa yang didengar penelepon saat tidak ada
orang.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](09b-reading-step-by-step-solutions.html).
