# 19a. Pattern untuk nomormu sendiri

Pattern di Bab 19 cocok untuk satu negara dan berakhir dengan titik, yang menerima
panjang berapa pun. Halaman ini mulai dari sebuah daftar nomor, mengubahnya menjadi
pattern, dan membiarkan sebuah script memeriksa hasilnya. Tidak ada panggilan yang
dilakukan, jadi tidak ada kesalahan yang memakan biaya.

Context-nya ada di `exercises/19/practice/19a-patterns.conf`. Tidak ada telepon yang
memakainya:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/19/practice/19a-patterns.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "dialplan reload"
```

## Daftarnya dulu

Ajukan tiga pertanyaan untuk setiap jenis nomor: bagaimana awalannya, berapa digit
yang terpendek, berapa digit yang terpanjang?

| Jenis | Dimulai dengan | Digit | Contoh |
|---|---|---|---|
| kota | 2 sampai 9 | 7 atau 8 | 2000000 |
| seluler | 08 | 10 sampai 13 | 084000000001 |
| mahal | 0809 | bebas | 08090000001 |
| internasional | 00 | bebas | 00999000000 |

Daftar harga dari provider adalah sumber terbaik. Di sana tercantum setiap kelompok
yang punya harga sendiri. Jangan menebak panjangnya: lihat aturan dari otoritas
telekomunikasi di negaramu, atau hitung digit di tagihan-tagihan terakhirmu.

::: note
Panjang nomor di tabel ini adalah contoh untuk halaman ini. Periksa dulu sebelum kamu
memakai pattern-nya di sebuah kantor.
:::

## Dari daftar ke pattern

Panjang yang tetap membutuhkan satu `X` untuk setiap digit, dan satu baris untuk
setiap panjang:

```ini
; City numbers: 7 or 8 digits, the first one from 2 to 9.
[num-local]
exten = _9NXXXXXX,1,NoOp(local, 7 digits)
exten = _9NXXXXXXX,1,NoOp(local, 8 digits)
```

Hitung dengan suara keras: angka 9 untuk saluran luar, `N` untuk digit pertama, lalu
enam atau tujuh `X`. Untuk nomor seluler, empat baris dari `_908XXXXXXXX` sampai
`_908XXXXXXXXXXX` mencakup 10 sampai 13 digit.

Atau pakai titik? Keduanya ada harganya:

| | Panjang tetap | Titik di akhir |
|---|---|---|
| Nomor terlalu pendek | langsung ditolak | ditolak kalau di bawah batas minimum |
| Nomor terlalu panjang | langsung ditolak | dikirim ke provider |
| Muncul panjang yang baru | kamu harus menambah satu baris | berfungsi tanpa perubahan |
| Pakai untuk | jenis yang panjangnya kamu tahu | nomor internasional |

`_9NXXXXX.` dari Bab 19 menerima 9200000012345678 sebagai nomor kota. Kebanyakan
provider menolaknya, dan penelepon mendengar pesan yang tidak jelas beberapa detik
kemudian. Dengan panjang tetap, dialplan-mu sendiri langsung mengatakannya.

## Pattern yang paling mahal

```ini
; One pattern for everything. Never do this.
[wide-open]
exten = _9.,1,NoOp(anything)
```

Pattern ini ada di banyak contoh di internet, karena selalu berfungsi. Ia juga
berfungsi untuk nomor internasional dan semua nomor yang mahal. Dengan baris ini,
context per kelompok di Bab 19 tidak ada gunanya.

## Pemblokiran harus di depan

Nomor dengan 0809 berawalan seperti nomor seluler. `_90809X.` adalah pattern yang
lebih spesifik, jadi seharusnya ia yang menang:

```ini
[num-blocked]
exten = _90809X.,1,NoOp(blocked)

[try-sales]
include = num-blocked
include = num-address-book
include = num-local
include = num-mobile
include = num-refused

; The same, with the block in the wrong place.
[try-wrong]
include = num-local
include = num-mobile
include = num-blocked
include = num-refused
```

Tanyakan nomor yang sama di keduanya:

```bash
sudo asterisk -rx "dialplan show 908090000001@try-sales"
```

Output:

    [ Included context 'num-blocked' created by 'pbx_config' ]
      '_90809X.' =>     1. NoOp(blocked)

```bash
sudo asterisk -rx "dialplan show 908090000001@try-wrong"
```

Output:

    [ Included context 'num-mobile' created by 'pbx_config' ]
      '_908XXXXXXXXX' => 1. NoOp(mobile, 11 digits)

    [ Included context 'num-blocked' created by 'pbx_config' ]
      '_90809X.' =>     1. NoOp(blocked)

Di `[try-wrong]` nomor yang mahal itu dihubungi. Aturan dari
[10a](10a-which-pattern-wins.html) hanya berlaku **di dalam satu context**. Di antara
context yang di-include, urutan baris `include` yang menentukan, dan context pertama
yang punya pattern yang cocok adalah pemenangnya. Jadi context yang melarang sesuatu
diletakkan paling atas, tepat setelah nomor darurat.

## Nomor dari buku alamat

Di buku alamat sebuah ponsel, nomor terlihat seperti +6284000000001. Softphone yang
boleh membaca buku alamat itu mengirimnya seperti itu: dengan `+`, tanpa 9. Tidak ada
pattern dengan `X` yang cocok.

```ini
[num-address-book]
exten = _+62X.,1,Goto(90${EXTEN:3},1)
```

`${EXTEN:3}` membuang `+62`. Lalu 9 untuk saluran luar dan angka 0 ditambahkan di
depan. `Goto` dengan dua bagian tetap di context yang sekarang, yaitu context
**teleponnya**, di sini `try-sales`, bukan `num-address-book`:

    Executing [+6284000000001@try-sales:1] Goto("...", "9084000000001,1")
    Executing [9084000000001@try-sales:1] NoOp("...", "mobile, 12 digits")

Nomornya mulai lagi dari atas dengan semua include milik telepon ini. Yang tidak boleh
menghubungi nomor seluler juga tidak boleh menghubunginya dari buku alamat. Kalau kamu
menulis context-nya di dalam `Goto`, kamu memberi setiap telepon hak dari context itu.

## Biarkan script yang memeriksa

`check-plan.sh` dari [12a](12a-permission-levels.html) membaca daftar berisi kelompok,
nomor dan context yang harus menjawab. Daftar untuk halaman ini adalah
`exercises/19/practice/19a-plan.txt`:

Output:

    try-sales   9084000000001     num-mobile
    try-sales   9084000000        num-refused
    try-sales   +6284000000001    num-address-book
    try-sales   900999000000      num-refused
    try-sales   908090000001      num-blocked
    try-wrong   908090000001      num-blocked
    wide-open   900999000000      num-refused

```bash
sudo bash exercises/12/check-plan.sh exercises/19/practice/19a-plan.txt
```

Output:

    ...
    WRONG  try-wrong 908090000001: expected num-blocked, found num-mobile
    ok     try-sales 5501 num-refused
    WRONG  wide-open 900999000000: expected num-refused, found wide-open
    2 wrong

Kedua kesalahan itu disengaja. Sisanya harus `ok`.

Pilih nomor untuk daftarmu sendiri seperti ini:

1. Satu nomor biasa dari setiap jenis.
2. Yang terpendek dan yang terpanjang.
3. Satu digit kurang dari yang terpendek, dan satu digit lebih dari yang terpanjang.
4. Setidaknya satu nomor dari setiap jenis yang **tidak** boleh dihubungi sebuah
   kelompok.

Nomor 4 yang paling penting. Nomor yang tidak berfungsi akan dilaporkan rekan-rekanmu
dalam satu jam. Nomor yang berfungsi padahal tidak boleh dilaporkan oleh tagihan.

::: try-this
Hapus baris untuk 13 digit dari `[num-mobile]` lalu reload. Baris mana di daftar yang
menemukannya? Kalau tidak ada, apa yang kurang di daftarnya?
:::

## PR

::: homework
### Soal 1 — Negara lain

Tulis rencana untuk sebuah kantor di Amerika Utara.
`exercises/19/homework/19a-01-north-america.conf` menjelaskan jenis-jenis nomornya,
dan `exercises/19/homework/19a-01-plan.txt` adalah daftar untuk pemeriksaannya.

### Soal 2 — Baca pattern-nya

Nomor mana yang diterima setiap pattern, dan apa yang salah dengannya?

1. `_9X.` untuk nomor kota
2. `_9[2-9]XXXXXX!` untuk nomor kota dengan 7 digit
3. `908XXXXXXXX` untuk nomor seluler
4. `_900.` untuk nomor internasional, di-include untuk toko, "karena mereka tetap
   butuh PIN"

### Tantangan — Periksa rencana yang sebenarnya

Tulis daftar untuk context `office`, `store` dan `warehouse` dari Bab 19, sedikitnya
12 baris. Tambahkan satu nomor kota yang jauh terlalu panjang. Apa yang ditemukan
pemeriksaannya?
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](19a-patterns-for-your-numbers-solutions.html).
