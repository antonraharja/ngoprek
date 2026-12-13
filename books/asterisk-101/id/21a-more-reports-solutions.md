# 21a. Laporan untuk kantor — Solusi PR

Coba dulu setiap soal sendiri. Query-nya ada di
`exercises/21/homework/solutions/21a-02-queries.sql.txt`. Hasil di bawah ini berasal
dari database latihan.

## Soal 1 — Apa yang terjadi?

**Soal.** Baca enam baris.

**Cara berpikir.** Baris dengan `linkedid` yang sama adalah satu panggilan. Lalu lihat
`dstchannel`: kalau kosong, yang menjawab adalah Asterisk sendiri.

**Solusi yang dikerjakan.** Empat panggilan:

1. `1200`: seseorang di kantor menghubungi nomor ponsel, dan nomornya sibuk. `src`
   adalah nomor kantor. Hanya `accountcode` yang bisa memberi tahu telepon yang mana.
2. `1204`: toko menghubungi ring group. 101 dan 102 berdering enam detik, lalu 102
   menjawab dan mereka berbicara selama 34 detik.
3. `1209`: seorang pelanggan menutup telepon setelah sebelas detik berdering. Tidak ada
   baris kedua, karena ia tidak menunggu sampai pesannya.
4. `1213`: 5501 menghubungi gudang. Tidak ada yang menjawab selama 20 detik, dan
   penelepon mendengar pesannya selama tiga detik.

**Kesalahan umum.** Menghitung `1209` dan `1213` sebagai jenis yang sama. Di yang
pertama, penelepon yang menyerah. Di yang kedua, kita.

## Soal 2 — Hari Senin

**Soal.** Panggilan dan bagian yang tidak terjawab untuk setiap hari dalam seminggu.

**Cara berpikir.** `DAYNAME` memberikan namanya, tapi kalau diurutkan menurut nama,
Jumat (*Friday*) ada di depan. `WEEKDAY` memberikan 0 untuk Senin sampai 6 untuk Minggu.

**Solusi yang dikerjakan.**

```sql
SELECT DAYNAME(start) AS day,
       COUNT(*) AS calls,
       ROUND(100 * SUM(NOT talked) / COUNT(*)) AS missed_percent
FROM calls
WHERE direction = 'in'
GROUP BY WEEKDAY(start), day
ORDER BY WEEKDAY(start);
```

    +-----------+-------+----------------+
    | day       | calls | missed_percent |
    +-----------+-------+----------------+
    | Monday    |    31 |             16 |
    | Tuesday   |    24 |             29 |
    | Wednesday |    23 |             22 |
    | Thursday  |    27 |             30 |
    | Friday    |    23 |             22 |
    +-----------+-------+----------------+

**Kesalahan umum.** Menarik kesimpulan terlalu jauh. Dengan sekitar 25 panggilan untuk
setiap hari, dua panggilan tak terjawab lebih atau kurang sudah mengubah bagiannya
sebesar delapan persen.

## Soal 3 — Siapa yang tidak pernah ada di meja?

**Soal.** Panggilan internal yang tidak terjawab untuk setiap nomor.

**Cara berpikir.** "Internal" dan "tidak dijawab siapa pun" adalah dua kolom di view.
Nomor yang dihubungi adalah `dst`.

**Solusi yang dikerjakan.**

```sql
SELECT dst, COUNT(*) AS not_answered
FROM calls
WHERE direction = 'internal' AND NOT talked
GROUP BY dst
ORDER BY not_answered DESC;
```

    +------+--------------+
    | dst  | not_answered |
    +------+--------------+
    | 5502 |            7 |
    | 5504 |            6 |
    | 5503 |            4 |
    | 5501 |            3 |
    +------+--------------+

**Kesalahan umum.** Lupa bahwa `NOT talked` juga mencakup panggilan yang sibuk. Telepon
yang sibuk berarti ada orang di mejanya. Tambahkan `AND ring_seconds > 0` untuk
mengeluarkannya.

## Tantangan — Salurannya cukup?

**Soal.** Jumlah terbesar panggilan luar pada satu saat.

**Cara berpikir.** Jumlahnya hanya bertambah saat sebuah panggilan dimulai. Jadi cukup
lihat saat-saat itu: untuk setiap panggilan, hitung panggilan yang sudah dimulai dan
belum berakhir. Sebuah tabel bisa digabungkan dengan dirinya sendiri, memakai dua nama.

**Solusi yang dikerjakan.**

```sql
SELECT MAX(at_once) AS lines_in_use
FROM (SELECT this.linkedid, COUNT(*) AS at_once
      FROM calls AS this
      JOIN calls AS other
        ON other.start <= this.start AND other.end > this.start
      WHERE this.direction <> 'internal' AND other.direction <> 'internal'
      GROUP BY this.linkedid) AS moments;
```

Hasilnya 2. Itu juga batas untuk panggilan keluar. Tapi panggilan dari pelanggan juga
memakai saluran, dan batas di Bab 19 tidak menghitungnya. Tanyakan kepada provider
berapa panggilan sekaligus yang diizinkan kontrakmu.

**Kesalahan umum.** Menulis `other.start < this.start`. Panggilannya lalu tidak
menghitung dirinya sendiri, dan hasilnya kurang satu.

## Selesai?

Kamu bisa menjawab pertanyaan yang belum ditanyakan siapa pun. Berikutnya, server-mu
mendapat suaranya sendiri: [Bab 22](22-recording-prompts.html).
