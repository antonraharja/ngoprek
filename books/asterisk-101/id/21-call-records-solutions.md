# 21. Catatan panggilan — Solusi PR

Coba setiap soal sendiri dulu. Susun query secara bertahap: pilih dulu
baris-barisnya, lihat hasilnya, baru kelompokkan dan hitung. Semua solusi
ada di `exercises/21/homework/solutions/reports.sql.txt`.

## Soal 1 — Hari ini

**Soal.** Semua panggilan hari ini, terbaru dulu.

**Cara berpikir.** `CURDATE()` adalah hari ini pukul 00:00. Semua yang
dimulai tepat pada atau setelah saat itu adalah panggilan hari ini.

**Solusi yang dikerjakan.**

```sql
-- Problem 1
SELECT start, src, dst, disposition, billsec
FROM cdr
WHERE start >= CURDATE()
ORDER BY start DESC;
```

**Kesalahan umum.** `WHERE start = CURDATE()`. Itu hanya menemukan panggilan
yang dimulai persis tengah malam.

## Soal 2 — Siapa yang paling sering menelepon?

**Soal.** Jumlah panggilan per telepon, yang paling sering lebih dulu.

**Cara berpikir.** "Per telepon" berarti `GROUP BY accountcode`. Satu
panggilan bisa punya beberapa baris, jadi hitung nilai `linkedid` yang
berbeda.

**Solusi yang dikerjakan.**

```sql
-- Problem 2
SELECT accountcode, COUNT(DISTINCT linkedid) AS calls
FROM cdr
WHERE accountcode <> ''
GROUP BY accountcode
ORDER BY calls DESC;
```

**Kesalahan umum.** `COUNT(*)`. Panggilan ke ring group dengan tiga telepon
akan terhitung tiga kali.

## Soal 3 — Berapa yang dijawab?

**Soal.** Jumlah panggilan dan persentase yang dijawab untuk setiap hari.

**Cara berpikir.** Hitung dua kali: semua panggilan, lalu hanya panggilan
yang dijawab orang. Pesan rekaman juga `ANSWERED`, tapi `dstchannel`-nya
kosong. `IF(condition, linkedid, NULL)` memberikan
nomornya hanya kalau kondisinya benar, dan `COUNT` mengabaikan `NULL`.

**Solusi yang dikerjakan.**

```sql
-- Problem 3
SELECT DATE(start) AS day,
       COUNT(DISTINCT linkedid) AS calls,
       ROUND(100 * COUNT(DISTINCT IF(disposition = 'ANSWERED' AND dstchannel <> '',
                                      linkedid, NULL))
                 / COUNT(DISTINCT linkedid), 1) AS answered_percent
FROM cdr
GROUP BY day
ORDER BY day;
```

**Kesalahan umum.** Hanya memeriksa `disposition`. Voicemail dan pesan "tidak
ada yang bisa menjawab" lalu dihitung sebagai terjawab, dan hasilnya terlihat
jauh lebih baik daripada kenyataannya.

## Tantangan — Jam tersibuk

**Soal.** Jumlah panggilan untuk setiap jam dalam sehari.

**Cara berpikir.** `HOUR()` mengambil jam dari sebuah waktu. Kelompokkan
berdasarkan jam itu.

**Solusi yang dikerjakan.**

```sql
-- Challenge
SELECT HOUR(start) AS hour, COUNT(DISTINCT linkedid) AS calls
FROM cdr
GROUP BY hour
ORDER BY hour;
```

**Kesalahan umum.** Mengharapkan 24 baris. Jam tanpa panggilan tidak punya
baris sama sekali.

## Selesai?

Sekarang kamu tahu apa yang terjadi di telepon-teleponmu. Berikutnya, server
mendapat suaranya sendiri: [Bab 22](22-recording-prompts.html).
