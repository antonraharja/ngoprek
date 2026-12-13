# 26a. Siapa yang berdering, dan kapan

Bab 26 punya tabel strategi. Di atas kertas, semuanya terdengar masuk akal. Perbedaannya
muncul saat seseorang tidak menjawab. Halaman ini mengirim panggilan yang sama lewat
queue yang berbeda-beda dan melihat telepon siapa yang berdering di detik ke berapa.

## Lima queue, orang yang sama

`exercises/26/practice/26a-queues.conf` mendefinisikan satu queue untuk setiap strategi.
Anggotanya 102, 103 dan 104, jadi kamu menelepon dari 101.

    $ sudo install -o asterisk -g asterisk -m 640 exercises/26/practice/26a-queues.conf /etc/asterisk/
    $ sudo install -o asterisk -g asterisk -m 640 exercises/26/practice/26a-strategies.conf /etc/asterisk/extensions.d/
    $ sudo nano /etc/asterisk/queues.conf

Tambahkan satu baris di akhir `queues.conf`:

    #include "26?-queues.conf"

Lalu muat ulang:

    $ sudo asterisk -rx "queue reload all"
    $ sudo asterisk -rx "dialplan reload"

4261 adalah `linear`, 4262 `rrmemory`, 4263 `leastrecent`, 4264 `fewestcalls` dan 4265
`ringall`.

::: warn
Tulis `strategy` di setiap queue, jangan pernah di template. Asterisk memakai baris
`strategy` **pertama** yang ditemukannya, dan baris-baris template ada di depan. Untuk
pengaturan lain, baris terakhir yang berlaku. `queue show` memberi tahu strategi mana
yang sebenarnya dipakai sebuah queue.
:::

## Kalau semua orang menjawab

Lima panggilan berturut-turut ke setiap queue. Siapa yang menjawab?

| Strategi | 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|---|
| `linear` | 102 | 102 | 102 | 102 | 102 |
| `rrmemory` | 102 | 103 | 104 | 102 | 103 |
| `leastrecent` | 102 | 103 | 104 | 102 | 103 |
| `fewestcalls` | 102 | 103 | 104 | 102 | 103 |

Tiga dari empat terlihat sama. Sekarang pengujian yang penting.

## Kalau tidak ada yang menjawab

Satu panggilan selama 75 detik. Ketiga telepon terhubung, tapi tidak ada yang
mengangkat:

| Strategi | Pertama | Kedua | Ketiga | Keempat |
|---|---|---|---|---|
| `linear` | 102 | 103 | 104 | 102 |
| `rrmemory` | 102 | 103 | 104 | 102 |
| `leastrecent` | 102 | 102 | 102 | 102 |
| `fewestcalls` | 102 | 102 | 102 | 102 |
| `ringall` | semua | semua | semua | semua |

Dengan `leastrecent` dan `fewestcalls`, hanya satu telepon yang berdering, terus-menerus.
Ini logis: 102 punya panggilan paling sedikit, tidak menjawab, dan *tetap* punya
panggilan paling sedikit. Kalau 102 sedang makan siang dan belum logout, setiap
penelepon menunggu kursi kosong sementara dua rekannya bebas.

Pakai keduanya hanya bersama

    autopause=yes

Dengan ini, Asterisk menjeda anggota yang tidak menjawab, dan percobaan berikutnya menuju
orang lain. Kami mengulang pengujiannya dengan baris itu:

    [15:14:38] Called PJSIP/102
    [15:14:53] Nobody picked up in 15000 ms
    [15:15:05] Called PJSIP/103
    [15:15:07] PJSIP/103-00000050 answered PJSIP/101-0000004e

    Office Two (PJSIP/102) ... (paused:Auto-Pause was 21 secs ago) (Not in use)

102 tetap dijeda sampai seseorang mengakhirinya.
[26b](26b-members-and-full-queues.html) menunjukkan caranya dari telepon. Tanpa nomor
seperti itu, jangan pakai `autopause`.

## Detik demi detik

Panggilan ke 4261 lagi, seperti yang ditampilkan console:

| Detik | Yang terjadi |
|---|---|
| 0 | 102 berdering |
| 15 | `timeout`: 102 berhenti berdering |
| 20 | `retry` selesai. Penelepon mendengar bahwa ia berikutnya. |
| 27 | 103 berdering |
| 42 | 103 berhenti |
| 47 | 104 berdering |
| 62 | 104 berhenti |
| 67 | Penelepon mendengar bahwa ia berikutnya. |
| 74 | 102 berdering lagi |

- Satu percobaan memakan `timeout` ditambah `retry`, di sini 20 detik.
- **Selama sebuah pengumuman diputar untuk penelepon pertama, tidak ada telepon yang
  berdering.** Ini memakan tujuh detik, dua kali. `announce-frequency` menentukan
  seberapa sering.
- Dalam 74 detik, telepon hanya berdering selama 45 detik.

Untuk tim kecil yang duduk di sebelah teleponnya, `retry=1` dan `announce-frequency=90`
membuang lebih sedikit waktu. Jangan membuat `timeout` terlalu pendek. Hitung berapa
detik yang kamu butuhkan dari sisi lain ruangan ke teleponmu.

`wrapuptime=5` adalah jeda *setelah* percakapan. Dengan ini, penelepon kedua tidak
tersambung tepat saat yang pertama menutup telepon, dan ada waktu untuk menulis catatan.

## Pembantu

Anggota bisa punya **penalty**. Itu nilai kedua setelah `member=`:

```ini
[try-helper](queue-template)
strategy=rrmemory
timeout=10
retry=2
member=PJSIP/102,0,Office Two
member=PJSIP/103,0,Store
member=PJSIP/104,1,Warehouse
```

Penalty yang lebih rendah didahulukan. Kami mengira 104 berdering kalau 102 dan 103 tidak
menjawab. Ternyata tidak:

| 4266 | Telepon yang berdering |
|---|---|
| 102 dan 103 bebas, dan tidak ada yang menjawab | 102, 103, 102, 103, 102 ... |
| 102 dan 103 sedang dalam panggilan | 104, langsung |

Penalty bertanya "apakah ada orang dengan angka lebih rendah yang *tersedia*?", bukan
"apakah ada yang menjawab?". Telepon yang berdering tanpa dijawab tetap tersedia.

Untuk melibatkan pembantu setelah beberapa waktu, biarkan penelepon keluar dari queue
sebentar lalu kembali dengan syarat lain:

```ini
exten = 4267,1,Answer()
    same = n,Queue(try-helper,,,,30)
    same = n,Set(QUEUE_RAISE_PENALTY=1)
    same = n,Queue(try-helper,,,,90,,,,1)
    same = n,NoOp(try-helper ended with ${QUEUESTATUS})
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()
```

`QUEUE_RAISE_PENALTY=1` berarti: anggap semua yang di bawah 1 sebagai 1. Sekarang
ketiganya setara. Argumen terakhir dari `Queue` kedua adalah posisinya: penelepon kembali
ke depan, bukan ke ujung antrean. Tidak ada orang yang datang belakangan yang
mendahuluinya.

::: note
`queuerules.conf` dibuat untuk tujuan yang sama: ia mengubah penalty selama penelepon
menunggu. Dalam pengujian kami dengan versi 22.5.2, aturannya dimuat dan ditampilkan oleh
`queue show rules`, tapi tidak berpengaruh pada panggilannya. Cara di atas berhasil.
:::

## Yang didengar penelepon

4268 punya satu anggota dan semua pengumuman:

| Detik | Suara | Pengaturan |
|---|---|---|
| 0 | musik tunggu | `musicclass` |
| 20 | posisi di antrean, lalu "terima kasih" | `announce-position=yes` |
| 47 | permintaan untuk menunggu sedikit lagi | `periodic-announce` |
| 75 | posisinya lagi | `announce-frequency=30` |
| 102 | permintaan untuk menunggu lagi | `periodic-announce-frequency=45` |

Waktunya sedikit lebih lambat daripada pengaturannya, karena pengumuman menunggu sampai
telepon berhenti berdering. `periodic-announce` menerima nama sebuah suara, jadi kamu bisa
memakai prompt-mu sendiri: `recordings/prompt-12`.

`announce-holdtime=yes` menambahkan perkiraan waktu tunggu. Itu rata-rata dari
panggilan-panggilan terakhir. Di queue kecil angkanya sering salah, dan janji yang salah
lebih buruk daripada tidak ada janji.

## Mulai dari mana

| Tim | Pengaturan |
|---|---|
| 2 sampai 4 orang di satu ruangan | `ringall`, `retry=1` |
| 5 orang atau lebih, pekerjaan yang sama | `rrmemory`, `timeout=15`, `retry=1` |
| satu orang lebih dulu, yang lain membantu | `rrmemory` dengan penalty, seperti di 4267 |
| panggilan dihitung untuk setiap orang | `fewestcalls` dengan `autopause=yes` |

::: try-this
Hubungi 4263 dari 101 dan jangan jawab di 102. Jeda anggotanya selama panggilan, dengan
`queue pause member PJSIP/102 queue try-leastrecent`. Siapa yang berdering berikutnya?
:::

## PR

::: homework
### Soal 1 — Perkirakan

Sebuah queue punya tiga anggota, A, B dan C, `timeout=20`, `retry=5` dan tanpa
pengumuman. A sedang makan siang dan tidak logout. B dan C menjawab setelah tiga detik.
Kapan penelepon berbicara dengan seseorang?

1. `linear`, dengan urutan A, B, C
2. `ringall`
3. `fewestcalls`, dan A punya panggilan paling sedikit
4. `rrmemory`, dan panggilan terakhir menuju A

### Soal 2 — Pemula dan seorang ahli

102 dan 103 masih pemula, 104 adalah ahlinya. Para pemula berdering bergantian. Sang ahli
berdering kalau keduanya sedang dalam panggilan, atau kalau penelepon sudah menunggu 40
detik. Setelah 100 detik panggilannya berakhir. Nomornya 3265.
`exercises/26/homework/26a-02-night-team.conf`.

### Tantangan — Detik yang hilang

Seorang penelepon menunggu 120 detik di 4261, dan tidak ada yang menjawab. Berapa kali
telepon berdering penuh, dengan `announce-frequency=45` dan dengan 0? Hitung dulu, lalu
ukur.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](26a-strategies-and-timing-solutions.html).
