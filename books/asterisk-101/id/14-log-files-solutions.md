# 14. File log — Solusi PR

Coba setiap soal sendiri dulu. Lihat beberapa baris dari file sebelum menulis
perintah, supaya kamu tahu apa yang harus dicari.

## Soal 1 — Berapa panggilan?

**Soal.** Hitung panggilan yang berbeda di dalam file.

**Cara berpikir.** Setiap panggilan punya nomor `C-` sendiri, di banyak baris.
Cetak nomornya saja, buang yang berulang, lalu hitung.

**Solusi yang dikerjakan.**

```bash
grep -o 'C-[0-9a-f]*' exercises/14/sample-full.log | sort -u | wc -l
```

Output:

    6

**Kesalahan umum.** Tidak memakai `sort -u`. Yang terhitung jadi baris, bukan
panggilan. Nomornya heksadesimal, jadi `[0-9]*` saja akan memotong
`C-0000000a`.

## Soal 2 — Ditolak

**Soal.** Temukan panggilan yang ditolak dialplan.

**Cara berpikir.** Bab 12 menulis sebuah kalimat untuk kasus ini:
"... may not dial ..., or it does not exist".

**Solusi yang dikerjakan.**

```bash
grep 'may not dial' exercises/14/sample-full.log
```

Ada dua: 5503 menekan 9084000000001, dan 5504 menekan 88.

**Kesalahan umum.** Mencari `error`. Bagi Asterisk, tidak ada yang salah.
Asterisk hanya menjalankan dialplan.

## Soal 3 — Apa yang dilakukan pelanggan?

**Soal.** Temukan penelepon dari luar, dan apa yang pertama kali didengarnya.

**Cara berpikir.** Panggilan dari luar dimulai di context-nya sendiri.
`from-provider` muncul di baris pertama panggilan. Dengan nomor `C-`-nya kamu
menemukan sisanya.

**Solusi yang dikerjakan.**

```bash
grep from-provider exercises/14/sample-full.log
grep C-00000006 exercises/14/sample-full.log | grep Playing
```

Peneleponnya adalah 084000000001. Pada 08:25:09 dia mendengar
`recordings/prompt-01`, salam dari menu suara.

**Kesalahan umum.** Membaca semua baris mulai 08:25. Panggilan kedua masih
berjalan pada waktu itu, dan baris-barisnya ada di antaranya.

## Tantangan — Tabel panggilan

**Soal.** Cetak langkah pertama setiap panggilan.

**Cara berpikir.** Langkah pertama terlihat seperti `[5503@office:1]`.
Subrutin juga punya langkah 1, di context seperti `ring-phone`, jadi sebutkan
context tempat panggilan dimulai.

**Solusi yang dikerjakan.**

```bash
grep -E '@(office|store|warehouse|from-provider):1\]' exercises/14/sample-full.log | cut -c2-20,55-
```

`-E` memungkinkan `(a|b)`, dan `\]` adalah kurung siku biasa. `cut` mengambil
waktunya dan membuang bagian tengah.

**Kesalahan umum.** Hanya mencari `:1]`. Itu juga menemukan `ring-phone` dan
`dial-out`, jadi beberapa panggilan muncul dua kali.

## Selesai?

Kamu bisa mencari tahu apa yang dilakukan Asterisk. Kalau Asterisk sudah
melakukan hal yang benar dan panggilannya tetap gagal, kamu harus melihat apa
yang dikatakan telepon-telepon itu satu sama lain. Itulah
[Bab 15](15-reading-sip.html).
