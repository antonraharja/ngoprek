# 14a. Lima keluhan dan satu log

Orang tidak melaporkan baris log. Mereka berkata "tidak jalan". Halaman ini
mengambil lima kalimat seperti itu dan mencari jawabannya di file yang sama.
Setelah itu sebuah skrip mengubah file tersebut menjadi daftar panggilan.

File-nya adalah `exercises/14/sample-day.log`: sembilan menit di hari Sabtu,
direkam di server dengan dialplan dari Bab 13.

## Caranya

1. Tanyakan **siapa** yang menelepon, **nomor berapa**, dan **kapan**.
2. Temukan satu baris dari panggilan itu.
3. Ambil semua baris dengan nomor `C-` yang sama.
4. Baca dari akhir. Baris-baris terakhir mengatakan bagaimana panggilan berakhir,
   baris sebelumnya mengatakan kenapa.

## "5504 tidak pernah ada"

Meja depan berkata: "Saya menghubungi gudang jam 10:54. Suaranya langsung
mengatakan tidak ada orang. Berdering pun tidak."

```bash
grep 'to 5504' exercises/14/sample-day.log | head -n 1
```

Output:

    [2026-12-12 10:54:11] VERBOSE[1473][C-00000002] pbx.c: Executing [5504@office:1] NoOp(...)

```bash
grep C-00000002 exercises/14/sample-day.log
```

Output:

    NOTICE[1473][C-00000002] app_dial.c: Unable to create channel of type 'PJSIP'
    (cause 3 - No route to destination)
    VERBOSE[1473][C-00000002] app_dial.c: Everyone is busy/congested at this time (1:0/0/1)

Tidak ada baris `Called PJSIP/104`. Asterisk tidak punya alamat untuk dihubungi.
Ada dua baris lagi yang berkaitan, tapi tidak punya nomor panggilan, jadi `grep`
melewatkannya. Lihat detik yang sama:

```bash
grep 10:54:11 exercises/14/sample-day.log | grep ERROR
```

Output:

    ... Endpoint '104': Could not create dialog to invalid URI '104'.  Is endpoint
    registered and reachable?

**Jawaban:** telepon gudang tidak terdaftar. Teleponnya mati, atau tidak punya
jaringan.

::: note
Beberapa baris tidak punya nomor `C-`, karena bagian Asterisk yang menulisnya
bekerja untuk semua panggilan. Kalau sebuah panggilan berakhir tanpa alasan, cari
juga berdasarkan waktunya.
:::

## "Saya menghubungi kantor dan yang menjawab toko"

Meja depan menghubungi 5502 jam 10:55, dan yang menjawab adalah toko.

    ExecIf("PJSIP/101-00000003", "1?Set(TARGET=5503)")
    Gosub("PJSIP/101-00000003", "ring-phone,s,1(103,20)")

Angka `1` sebelum `?` mengatakan bahwa kondisinya benar: ada nilai di database.
Siapa yang menyimpannya? Cari tempat nilai itu ditulis:

```bash
grep 'DB(forward' exercises/14/sample-day.log
```

Output:

    [2026-12-12 10:53:09] ... Set("PJSIP/102-00000000", "DB(forward/5502)=5503")

**Jawaban:** 102 menyalakan penerusan ke toko dua menit sebelumnya. Penyebab
sebuah masalah sering ada di panggilan yang *lebih awal* daripada yang dikeluhkan
orang.

## "78 tidak bersuara"

Rekan di 5502 ingin mendengar rekamannya dan tidak mendengar apa-apa.
Panggilannya hanya satu detik. Kali ini `messages.log` sudah cukup, karena ada
warning yang ditulis:

```bash
grep WARNING exercises/14/sample-day.log
```

Output:

    ... file.c: File recordings/temp-5502 does not exist in any format
    ... app_playback.c: Playback failed on PJSIP/102-00000005 for recordings/temp-5502

**Jawaban:** belum pernah ada yang direkam di telepon ini. Tekan 77 dulu.
Warning itu tidak menghentikan panggilan: `Playback` gagal, dan langkah
berikutnya adalah `Hangup()`.

## "Telepon saya berdering, dan tidak ada siapa-siapa"

Toko mengatakan ini tentang dua panggilan, keduanya jam 10:56. Bandingkan
akhirnya:

    [10:56:04] [C-00000006] app_dial.c: PJSIP/103-00000007 is ringing
    [10:56:13] [C-00000006] pbx.c: Spawn extension (ring-phone, s, 1) exited non-zero ...

    [10:56:44] [C-00000007] app_dial.c: PJSIP/103-00000009 is ringing
    [10:57:04] [C-00000007] app_dial.c: Nobody picked up in 20000 ms
    [10:57:04] [C-00000007] pbx.c: Executing [s@ring-phone:2] GotoIf(...)

Di panggilan pertama tidak ada langkah berikutnya. Penelepon menutup telepon
setelah sembilan detik, dan dialplan berakhir di tempatnya berada. Di panggilan
kedua, 20 detiknya habis, dan dialplan melanjutkan ke pesannya.

**Jawaban:** penelepon yang satu tidak sabar, yang lain menunggu sampai akhir.
Kata-kata `exited non-zero` bukan error. Itu muncul di akhir hampir setiap
panggilan.

## "Tidak terjadi apa-apa saat saya menekan nomor"

Meja depan ingin meneruskan panggilan dan menekan sebuah kode. Teleponnya hanya
menampilkan "not found". Tidak ada satu pun baris `Executing` untuknya. Cari
peneleponnya di antara notice:

```bash
grep NOTICE exercises/14/sample-day.log | grep 101:
```

Output:

    ... 101: Call (UDP:192.168.1.101:5060) to extension '*725505' rejected because
    extension not found in context 'office'.

**Jawaban:** 5505 tidak ada, dan pattern `_*72550[1-4]` tidak menerimanya.
Context `invalid` juga tidak menjawab: pattern `_X.` di sana membutuhkan angka di
awal, bukan bintang. Panggilan seperti itu tidak pernah menjadi panggilan, jadi
tidak punya nomor.

## Semua panggilan sekaligus

Membaca 144 baris untuk sembilan menit masih bisa. Untuk sehari penuh tidak.
`exercises/14/calls.sh` mencetak satu baris untuk setiap panggilan:

```bash
bash exercises/14/calls.sh exercises/14/sample-day.log
```

Output:

    start     end       call        from      number         result
    10:53:09  10:53:16  C-00000001  102       *725503        -
    10:54:11  10:54:14  C-00000002  101       5504           failed (1:0/0/1)
    10:54:13  10:54:15  C-00000003  103       1000           -
    10:55:04  10:55:26  C-00000004  101       5502           answered
    10:55:13  10:55:14  C-00000005  102       78             sound file missing
    10:56:04  10:56:13  C-00000006  101       5503           gave up while ringing
    10:56:44  10:57:07  C-00000007  102       5503           no answer
    10:57:53  10:57:56  C-00000008  101       5503           failed (1:0/0/1)
    ...

Skrip ini memakai `awk`, sebuah bahasa kecil untuk file teks. `awk` membaca baris
demi baris, dan setiap aturannya berbentuk *kalau ini cocok, lakukan itu*:

```bash
# Each of these replaces the one before, so the last one stays.
/ is ringing/           { result[id] = "gave up while ringing" }
/ answered PJSIP/       { result[id] = "answered" }
/Nobody picked up/      { result[id] = "no answer" }
```

`id` adalah nomor `C-` dari baris itu, dan `result[id]` adalah sebuah kotak dengan
nama tersebut. Kuncinya ada di urutan. Telepon yang berdering dicatat dulu
sebagai "menyerah" (*gave up*). Kalau nanti ada yang menjawab, catatannya
diganti. Kalau tidak ada lagi yang datang, catatan itu memang benar.

Tanda `-` berarti tidak ada aturan yang cocok: misalnya, panggilannya menuju
sebuah layanan, bukan telepon. Di server-mu:

```bash
sudo bash exercises/14/calls.sh /var/log/asterisk/full.log
```

Angka di `failed (1:0/0/1)` berasal dari log. Artinya: satu telepon dihubungi, di
antaranya 0 sibuk, 0 padat, 1 tidak tersedia.

::: warn
Skrip ini mencari kalimat. Versi Asterisk berikutnya mungkin menulisnya dengan
cara lain. Untuk statistik dan tagihan, Bab 21 punya sumber yang lebih baik:
catatan panggilan.
:::

::: try-this
Buat tiga panggilan di server-mu: satu yang dijawab, satu yang kamu tutup saat
masih berdering, dan satu ke 88. Tebak ketiga barisnya sebelum menjalankan
skrip.
:::

## PR

Pakai `exercises/14/sample-day.log`.

::: homework
### Soal 1 — Angka yang sama

Panggilan `C-00000002` dan `C-00000008` sama-sama berakhir dengan `(1:0/0/1)`. Di
salah satunya, teleponnya tidak terhubung. Apa yang terjadi di panggilan yang
lain? Baris mana yang menunjukkan bedanya?

### Soal 2 — Sudah kembali

Sejak kapan telepon gudang bisa dihubungi lagi? Temukan barisnya, dan panggilan
pertama yang membuktikannya.

### Soal 3 — Tutup

Jam 10:59 toko menghubungi 5500 dan mendengar bahwa tidak ada layanan, padahal
masih pagi. Apakah ini kerusakan?

### Tantangan — Hitung hasilnya

Cetak berapa kali setiap hasil muncul di daftar itu. `sort` dan `uniq -c`
menghitung baris yang sama.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](14a-complaints-and-the-log-solutions.html).
