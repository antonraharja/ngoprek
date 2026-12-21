# 02b. Pipe dan filter — Solusi PR

Coba dulu setiap soal sendiri. Bangun setiap baris dari kiri, dan lihat keluarannya setelah
setiap potongan.

## Soal 1 — Satu jam yang buruk

**Soal.** Panggilan dalam satu jam yang tidak dijawab siapa pun.

**Cara berpikir.** Dua syarat: waktunya, dan "tidak dijawab". Waktunya ada di awal baris. `-v`
membalik sebuah pencarian.

**Solusi yang dikerjakan.**

```bash
grep '^2026-12-08 09:' calls.log | grep -v ANSWERED
```

Output:

    2026-12-08 09:15:56;5502;5503;BUSY;0
    2026-12-08 09:40:05;5503;5501;BUSY;0

**Kesalahan umum.** `grep 09:` tanpa tanggal dan `^`. Itu juga menemukan panggilan 7 Desember,
dan akan menemukan 08:09:12, sembilan menit setelah jam delapan.

## Soal 2 — Sulit dihubungi

**Soal.** Panggilan tak terjawab untuk setiap nomor yang dihubungi.

**Cara berpikir.** Buang dulu panggilan yang dijawab, selama barisnya masih utuh. Lalu simpan
kolomnya, urutkan dan hitung.

**Solusi yang dikerjakan.**

```bash
grep -v ANSWERED calls.log | cut -d';' -f3 | sort | uniq -c | sort -rn
```

Output:

          5 5501
          4 5502
          3 5504
          3 5503

5501, meja depan, melewatkan 5 dari 10 panggilannya.

**Kesalahan umum.** Menaruh `cut` sebelum `grep`. Setelah `cut -f3`, hanya nomor teleponnya yang
tersisa, dan tidak ada `ANSWERED` untuk dicari.

## Tantangan — Menit per jam

**Soal.** Sebuah jumlah untuk setiap jam.

**Cara berpikir.** Ini baris untuk penelepon dari halaman ini, dengan key lain: jamnya sebagai
ganti kolom 2.

**Solusi yang dikerjakan.**

```bash
awk -F';' '{ s[substr($1, 12, 2)] += $5 } END { for (h in s) print h, s[h] }' calls.log | sort
```

Output:

    08 2256
    09 1552
    10 952

Untuk menit, cetak `s[h] / 60`.

**Kesalahan umum.** Melupakan `sort` di akhir. `awk` mencetak key sebuah daftar tanpa urutan
tertentu.

## Selesai?

Sekarang kamu bisa menanyai file log mana pun. Bab 3 membangun server-nya:
[Ubuntu Server dan alamat tetap](03-ubuntu-server.html).
