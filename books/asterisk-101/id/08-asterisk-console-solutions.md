# 08. Console Asterisk — Solusi PR

Coba setiap soal sendiri dulu. Menekan Tab dua kali menampilkan apa yang bisa
mengikuti kata-kata yang sudah kamu ketik.

## Soal 1 — Tiga pertanyaan

**Soal.** Cari alamat telepon 101, codec telepon 102, dan jumlah panggilan
sejak Asterisk dijalankan.

**Cara berpikir.** Yang pertama tentang telepon yang tersambung *sekarang*,
jadi itu sebuah contact. Yang kedua adalah pengaturan, jadi itu milik endpoint.
Yang ketiga tentang Asterisk secara keseluruhan, dan perintah untuk itu dimulai
dengan `core show`.

**Solusi yang dikerjakan.**

1. `pjsip show contacts`. Alamatnya ada setelah `@`.
2. `pjsip show endpoint 102`, di baris `allow`: `(g722|ulaw|alaw)`.
3. `core show channels` diakhiri dengan `... calls processed`, dan
   `core show uptime` menunjukkan sudah berapa lama Asterisk berjalan.

**Kesalahan umum.** Mencari codec-nya di `pjsip.conf`. Itu hanya file-nya.
Asterisk memakai apa yang dibacanya saat reload terakhir, dan isinya bisa
berbeda.

## Soal 2 — Baca manualnya

**Soal.** Cari perbedaan antara `Wait` dan `WaitExten`, dan opsi `Dial` untuk
musik tunggu.

**Cara berpikir.** Synopsis menjelaskan kegunaannya dalam satu baris.
Opsi-opsinya ada di bawah `[Arguments]`, masing-masing satu huruf.

**Solusi yang dikerjakan.**

1. `Wait` tidak melakukan apa-apa selama beberapa detik, lalu lanjut ke
   langkah berikutnya. `WaitExten` menunggu penelepon menekan tombol, lalu
   melompat ke extension yang diketik.
2. Opsinya adalah `m`: `Dial(PJSIP/102,20,m)`. Dengan nama di dalam tanda
   kurung, `m(company)`, opsi itu memakai kelas musik tersebut. Bab 23
   menyiapkannya.

**Kesalahan umum.** Menaruh opsi di tempat waktu. Argumen dipisahkan dengan
koma dan urutannya tetap. Untuk mengosongkan waktunya, pertahankan komanya:
`Dial(PJSIP/102,,m)`.

## Tantangan — Monitor kecil

**Soal.** Tampilkan jumlah panggilan aktif setiap dua detik.

**Cara berpikir.** Susun dalam tiga langkah: perintah yang menampilkan
panggilan, filter yang menyisakan satu baris, lalu pengulangannya.

**Solusi yang dikerjakan.**

```bash
sudo watch -n 2 'asterisk -rx "core show channels" | grep "active call"'
```

**Kesalahan umum.** Lupa tanda kutip luarnya. Tanpa tanda kutip itu, `watch`
hanya menerima bagian sebelum `|`, dan filter-nya diterapkan pada tampilan
layarnya.

## Selesai?

Bagian 2 berakhir di sini. Sebelum menulis dialplan yang lebih panjang,
lindungi apa yang sudah kamu punya:
[proyek Bagian 2](project-01-config-backup.html) adalah sebuah backup.
