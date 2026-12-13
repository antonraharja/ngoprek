# 12a. Tingkat izin — Solusi PR

Coba setiap soal sendiri dulu. `dialplan show NUMBER@CONTEXT` memberitahumu
untuk setiap jawaban apakah jawaban itu benar.

## Soal 1 — Baca tingkatnya

**Soal.** Ikuti sebuah nomor melalui include yang bertingkat.

**Cara berpikir.** Masuki setiap include sampai habis sebelum mengambil yang
berikutnya. Tulis namanya dalam urutan kamu memasukinya.

**Solusi yang dikerjakan.**

1. `big-office`, `level-3`, `level-2`, `level-1`, `front-desk` (5502 tidak ada di
   sana), lalu `internal`, yang cocok.
2. `front-desk`, karena `level-1` disertakan lebih dulu. Penelepon tidak
   menyadarinya. Context itu melompat ke `internal` dan teleponnya berdering
   dengan cara yang sama.
3. Semua yang memakai sebuah tingkat: `big-lobby`, `big-warehouse`, `big-store`,
   dan `big-office`. Kantor sudah punya `services` sebelumnya, jadi di sana tidak
   ada yang berubah. Lobi sekarang bisa memakai 77 dan meninggalkan rekaman.

**Kesalahan umum.** Melupakan `big-store` di nomor 3. Kelompok itu sekarang
mendapat `services` kapan saja, dan waktu di include-nya sendiri tidak lagi
berpengaruh.

## Soal 2 — Ruang rapat

**Soal.** Semua rekan kerja dan 86, tanpa layanan lain.

**Cara berpikir.** `level-2` pas untuk rekan kerja. `level-3` terlalu banyak.
Jadi 86 membutuhkan context kecil, seperti yang dipakai untuk meja depan.

**Solusi yang dikerjakan.**

```ini
[echo-only]
exten = 86,1,Goto(services,86,1)

[big-meeting-room]
include = level-2
include = echo-only
include = invalid
```

**Kesalahan umum.** Menulis `exten = 86` langsung di `[big-meeting-room]`. Itu
berfungsi, tapi kelompok berikutnya jadi membutuhkan salinan. Context yang punya
nama bisa disertakan lagi.

## Tantangan — Rencanamu sendiri

**Soal.** Periksa context-context dari Bab 12 dengan skrip.

**Cara berpikir.** Ambil include-include di `phones.conf`, lalu pilih satu nomor
dari setiap context, dan satu yang harus ditolak.

**Solusi yang dikerjakan.** Salah satu kemungkinan isi file-nya:

    office      5502    internal
    office      88      services
    office      12345   invalid
    store       88      services
    store       9084000000001  invalid
    warehouse   5501    internal
    warehouse   88      invalid

**Kesalahan umum.** Hanya memeriksa yang berfungsi. Baris-baris dengan `invalid`
adalah yang penting. Simpan file-nya. Di Bab 19, saat nomor di luar sudah ada,
toko harus tetap ditolak saat menekan nomor ponsel 9084000000001.

## Selesai?

Dialplan tahu *siapa* yang menelepon. Di [Bab 13](13-logic.html), dialplan
belajar melihat jam.
