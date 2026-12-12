# 01. Apa itu sistem telepon?

Kantor dengan sepuluh orang tidak punya sepuluh saluran telepon. Kantor itu
punya sepuluh telepon, satu atau dua saluran ke perusahaan telepon, dan
sebuah mesin di antaranya yang menghubungkan semuanya. Mesin itu disebut
**PBX**, singkatan dari *private branch exchange*. Bab ini menjelaskan apa
yang dilakukan PBX dan bagian-bagian mana yang akan kamu temui di sisa buku
ini. Tidak perlu komputer.

## Pekerjaan sebuah PBX

Bayangkan apa yang terjadi di sebuah kantor selama satu pagi:

- Seseorang di toko menekan 5501 dan telepon di meja depan berdering.
- Seorang pelanggan menelepon nomor kantor dan mendengar "tekan 1 untuk
  dukungan".
- Gudang mencoba menelepon nomor ponsel dan ditolak.
- Tidak ada yang menjawab, jadi penelepon meninggalkan pesan.

Untuk setiap panggilan, PBX membuat keputusan yang sama: *telepon ini
menghubungi nomor ini, apa yang harus terjadi sekarang?* Selebihnya hanya
detail.

Dulu, PBX adalah sebuah lemari dengan satu kabel ke setiap telepon.
**Asterisk** adalah program yang melakukan pekerjaan yang sama di komputer
biasa. Telepon terhubung lewat jaringan, dan keputusannya ditulis di file
teks yang bisa kamu baca dan ubah.

## Istilah yang dipakai buku ini

| Istilah | Arti |
|---|---|
| **Endpoint** | Apa pun yang bertukar panggilan dengan Asterisk: telepon, server lain, perusahaan telepon. |
| **Akun** | Nama dan password yang dipakai telepon untuk login, misalnya 101. |
| **Extension** | Nomor yang bisa dihubungi seseorang, misalnya 5501. |
| **Dialplan** | Aturan yang menentukan apa yang terjadi saat sebuah extension dihubungi. |
| **Trunk** | Sambungan ke sistem telepon lain atau ke perusahaan telepon. |
| **Channel** | Satu leg dari sebuah panggilan, antara Asterisk dan satu endpoint. |
| **Codec** | Metode untuk mengubah suara menjadi data dan sebaliknya. |

Dua di antaranya mudah tertukar. *Akun* adalah milik sebuah perangkat.
*Extension* adalah nomor yang ditekan orang. Extension 5501 bisa membuat akun
101 berdering, atau tiga akun sekaligus, atau tidak satu telepon pun:
extension 88 di buku ini memberi tahu jam.

## Satu panggilan punya dua leg

Saat toko menelepon meja depan, kedua telepon tidak berbicara langsung satu
sama lain. Telepon toko memanggil Asterisk. Asterisk mencari tahu apa yang
harus dilakukan, lalu membuat panggilan kedua ke meja depan, dan
menghubungkan keduanya.

```flowchart
N a oval 0 0 Telepon toko
N b action 0 1 Asterisk|membaca dialplan
N c oval 0 2 Telepon meja depan
E a b label=leg 1
E b c label=leg 2
```

Setiap leg adalah sebuah channel. Karena itulah Asterisk bisa melakukan
sesuatu di tengah-tengah: memutar musik ke satu sisi, merekam panggilan, atau
membuat telepon lain berdering saat telepon pertama tidak menjawab.

## Pensinyalan dan suara berjalan terpisah

Panggilan lewat jaringan memakai dua jenis lalu lintas data:

- **SIP** (Session Initiation Protocol) membawa *pensinyalan*: "saya mau
  menelepon 5501", "sedang berdering", "sudah dijawab", "selesai". Ini adalah
  pesan teks pendek, biasanya dikirim ke port 5060.
- **RTP** (Real-time Transport Protocol) membawa *suara*: sekitar 50 paket
  kecil per detik di setiap arah, lewat port yang disepakati untuk setiap
  panggilan.

```flowchart
N a oval 0 0 Telepon
N b oval 0 2 Asterisk
N c oval 1 0 Telepon
N d oval 1 2 Asterisk
E a b label=SIP
E c d label=RTP
```

Ingat pemisahan ini. Kalau telepon berdering dan dijawab tapi tidak ada yang
mendengar apa pun, SIP berhasil dan RTP tidak. Bab 16 membahas persis hal
itu.

## Registrasi: di mana teleponnya?

Telepon bisa berpindah. Hari ini alamat jaringannya satu, besok lain lagi.
Karena itu telepon secara berkala memberi tahu Asterisk: *saya akun 101, ini
bukti bahwa saya tahu password-nya, dan saya bisa dihubungi di alamat ini.*
Ini disebut **registrasi**. Asterisk mengingat alamat itu selama beberapa
menit, dan telepon mengulangi pesannya sebelum waktunya habis.

Telepon tidak perlu teregistrasi untuk *membuat* panggilan, karena telepon
tahu di mana server-nya. Telepon harus teregistrasi untuk *menerima*
panggilan.

## Satu panggilan dari awal sampai akhir

Toko (akun 103) menelepon meja depan (extension 5501, akun 101):

1. Telepon toko mengirim pesan SIP ke Asterisk: hubungi 5501.
2. Asterisk memeriksa password akun 103.
3. Asterisk melihat dialplan: nomor apa yang boleh dihubungi toko, dan apa
   yang dilakukan 5501? Asterisk menemukan "deringkan akun 101".
4. Asterisk mencari di mana akun 101 teregistrasi, lalu memanggilnya.
5. Meja depan menjawab. Asterisk juga menjawab leg milik toko.
6. Suara mengalir antara setiap telepon dan Asterisk.
7. Seseorang menutup telepon. Asterisk mengakhiri leg yang satunya dan
   menulis catatan panggilan itu.

::: try-this
Ingat terakhir kali kamu menelepon sebuah perusahaan dan masuk ke menu suara.
Tulis setiap langkah yang kamu lalui, dari dering pertama sampai seseorang
menjawab. Langkah mana yang merupakan keputusan mesin, dan setiap keputusan
itu bergantung pada apa?
:::

## Berapa panggilan sekaligus?

Jumlah telepon tidak banyak menjelaskan beban server. Yang penting adalah
berapa panggilan yang terjadi *pada saat yang sama*. Codec yang umum, G.711,
butuh sekitar 90 kbit/s di setiap arah untuk setiap leg, termasuk header
paketnya. Panggilan luar lewat koneksi internet memakai sebanyak itu satu
kali di setiap arah. Sepuluh panggilan luar pada saat yang sama butuh sekitar
900 kbit/s untuk upload dan 900 kbit/s untuk download. Mesin virtual kecil bisa
menanganinya tanpa kesulitan.

## PR

Soal-soal ini dikerjakan di atas kertas.

::: homework
### Soal 1 — Akun, extension, atau trunk?

Untuk setiap hal berikut, tulis apakah itu akun, extension, atau trunk:

1. Nomor 88, yang memberi tahu jam.
2. Nama dan password yang diketik di aplikasi telepon.
3. Sambungan ke perusahaan telepon.
4. 5500, yang membuat tiga telepon berdering sekaligus.
5. Sambungan antara kantor pusat dan sebuah cabang.

### Soal 2 — Urutkan langkahnya

Ini adalah langkah-langkah sebuah panggilan dari gudang ke toko, tapi
urutannya diacak. Susun dalam urutan yang benar.

- A. Asterisk memanggil telepon toko.
- B. Toko menjawab.
- C. Telepon gudang mengirim "hubungi 5503" ke Asterisk.
- D. Asterisk menulis catatan panggilan itu.
- E. Asterisk memeriksa password telepon gudang.
- F. Suara mengalir di kedua arah.
- G. Asterisk menemukan di dialplan apa yang dilakukan 5503.
- H. Gudang menutup telepon.

### Soal 3 — SIP atau RTP?

Untuk setiap keluhan, tentukan apakah kamu akan memeriksa SIP atau RTP lebih
dulu:

1. "Teleponnya menampilkan *registration failed*."
2. "Saya bisa mendengar mereka, tapi mereka tidak bisa mendengar saya."
3. "Di sini berdering, tapi saat saya angkat tidak ada suara."
4. "Saat saya menekan 5502, langsung terdengar nada sibuk."

### Tantangan — Hitung leg-nya

Pada satu saat, sebuah kantor punya panggilan berikut: toko sedang berbicara
dengan meja depan; seorang pelanggan menunggu di queue dan mendengar musik;
empat orang ada di ruang konferensi, salah satunya menelepon dari luar.
Berapa channel yang terbuka di Asterisk?
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](01-what-is-a-pbx-solutions.html).
