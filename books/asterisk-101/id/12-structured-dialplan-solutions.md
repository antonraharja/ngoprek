# 12. Dialplan yang terstruktur — Solusi PR

Coba setiap soal sendiri dulu. `dialplan show 88@lobby` memberi tahu apa yang
akan didapat telepon di `[lobby]`, jadi kamu tidak membutuhkan telepon di
sana.

## Soal 1 — Telepon di lobi

**Soal.** Context yang bisa menghubungi 5501 dan 86, dan tidak ada yang lain.

**Cara berpikir.** Menyertakan `[internal]` akan mengizinkan semua telepon,
jadi kedua nomor itu harus ditulis satu per satu. Tapi langkah-langkahnya
sudah ada. `Goto(context,extension,priority)` melanjutkan panggilan di sana.

**Solusi yang dikerjakan.**

```ini
[lobby]
exten = 5501,1,Goto(internal,5501,1)
exten = 86,1,Goto(services,86,1)
include = invalid
```

**Kesalahan umum.** Menyalin langkah-langkah 86 ke `[lobby]`. Itu jalan,
sampai seseorang mengubah tes echo di satu tempat dan tidak di tempat lain.

## Soal 2 — Urutan yang salah

**Soal.** Cari tahu mengapa 88 tidak jalan di `[meeting-room]`.

**Cara berpikir.** Context itu menyertakan `services`, jadi 88 ada di
dalamnya. Pasti ada hal lain yang cocok lebih dulu.
`dialplan show 88@meeting-room` menampilkan kecocokan secara berurutan, dan
`invalid` ada di paling atas.

**Solusi yang dikerjakan.**

```ini
[meeting-room]
include = internal
include = services
include = invalid
```

**Kesalahan umum.** Mengira 88 menang karena lebih spesifik daripada `_X.`.
Itu benar di dalam satu context, tidak antara dua include.

## Tantangan — Rencana yang lebih aman

**Soal.** Tulis `phones.conf` untuk rencana kantormu sendiri.

**Cara berpikir.** Satu context untuk setiap baris tabelmu, satu include untuk
setiap "ya", dan `invalid` di akhir.

**Solusi yang dikerjakan.** Tidak ada satu jawaban tunggal. Kalau saat ini dua
kelompok punya include yang sama, tanyakan apakah akan tetap begitu. Toko dan
kantor sama di bab ini, tapi mulai Bab 19 hanya salah satunya yang boleh
menelepon nomor seluler. Kalau dua kelompok akan selalu sama, satu context
sudah cukup.

**Kesalahan umum.** Membuat satu context per *telepon*. Kelompok lebih mudah
diperiksa. Dengan dua puluh context, tidak ada yang menyadari satu baris yang
salah.

## Selesai?

Sekarang kamu bisa langsung membaca siapa yang boleh menghubungi apa.
Berikutnya, dialplan belajar memutuskan berdasarkan waktu dan mengingat
sesuatu: [Bab 13](13-logic.html).
