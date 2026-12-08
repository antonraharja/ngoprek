# 03. Tiga blok pembangun — Solusi PR

## Soal 1 — Kenali polanya

**Contoh jawaban.**

1. **Menghitung kelereng dalam toples** — *perulangan*. Lihat satu
   kelereng, tambah 1 ke hitungan, lalu yang berikutnya, dan seterusnya,
   sampai tidak ada yang tersisa.
2. **Memutuskan apakah kamu mampu membeli game baru** — *keputusan*. Pertanyaannya
   adalah *apakah harganya lebih murah dari tabunganku?*. Ya berarti beli;
   tidak berarti tunggu dulu.
3. **Mengikuti resep yang tidak punya pilihan sama sekali** — *urutan*. Setiap
   langkah terjadi sekali, secara berurutan.
4. **Meminta pengguna memasukkan angka sampai mereka mengetik angka yang valid**
   — *perulangan* di luar (terus bertanya), dengan *keputusan* di
   dalam (apakah jawabannya valid?). Perulangan adalah pola utamanya.
5. **Mencetak setiap nama dalam daftar kelas** — *perulangan*. Polanya
   adalah "untuk setiap nama, cetak nama itu". Apakah daftarnya punya 20
   nama atau 200, perulangan berjalan sekali per nama.

**Kesalahan umum.**

- Menyebut semuanya sebagai keputusan karena deskripsinya mengandung kata *jika*.
  *Jika* sering berada di dalam perulangan tanpa menjadi pola utama. Tanyakan:
  *apakah ini berhenti setelah satu putaran, atau terus berjalan?* Kalau terus
  berjalan, pola utamanya adalah perulangan.

## Soal 2 — Urutan saja

**Contoh jawaban.**

```flowchart
N s oval 0 0 Mulai
N a action 1 0 Ambil selembar roti|dari bungkusnya
N b action 2 0 Masukkan roti ke pemanggang
N c action 3 0 Tekan tuas pemanggang ke bawah
N d action 4 0 Tunggu sampai roti melompat naik
N e action 5 0 Keluarkan roti panggang
N f action 6 0 Oleskan mentega pada roti
N g oval 7 0 Selesai
E s a
E a b
E b c
E c d
E d e
E e f
E f g
```

**Kesalahan umum.**

- Menyelipkan pertanyaan. *Apakah rotinya sudah cukup kecokelatan?* adalah
  bentuk belah ketupat, dan soal ini bilang tidak ada belah ketupat. Percayakan kepada
  pemanggang roti untuk pop sendiri.

## Soal 3 — Urutan dan keputusan

**Contoh jawaban.**

```flowchart
N s oval 0 1 Mulai
N a action 1 1 Sikat gigi
N b action 2 1 Pakai piyama
N c action 3 1 Naik ke tempat tidur
N q decision 4 1 Apakah ini|malam sekolah?
N alarm action 5 0 Atur alarm
N light action 6 1 Matikan lampu
N sleep oval 7 1 Tidur
E s a
E a b
E b c
E c q
E q alarm label=ya
E alarm light
E q light label=tidak
E light sleep
```

**Kesalahan umum.**

- Meletakkan langkah *matikan lampu* hanya di satu cabang. Kedua cabang
  berakhir dengan cara yang sama, jadi langkah itu seharusnya berada *setelah*
  keduanya bergabung, bukan di dalam salah satunya.

## Tantangan — Ketiga pola sekaligus

**Contoh jawaban.** Diagram alir ini menggunakan ketiga pola sekaligus: sebuah
**urutan** langkah persiapan di atas, sebuah **perulangan** di tengah yang terus
memanggil hewan peliharaan, dan sebuah **keputusan** di bawah soal hadiah.

```flowchart
N s oval 0 1 Mulai
N f1 action 1 1 Isi mangkuk makanan
N f2 action 2 1 Isi mangkuk air
N setc action 3 1 Set call count ke 0
N q1 decision 4 1 Apakah hewan|sudah datang?
N showed action 4 2 Hewan datang
N q2 decision 5 1 Apakah call count 5?
N gaveup action 5 3 Menyerah
N call action 6 1 Panggil hewan peliharaan
N addc action 7 1 Tambah 1 ke call count
N q3 decision 8 1 Apakah hewan|datang?
N treat action 9 0 Beri hadiah
N away action 9 2 Simpan makanan
N done oval 10 1 Selesai
E s f1
E f1 f2
E f2 setc
E setc q1
E q1 showed label=ya
E q1 q2 label=tidak
E q2 gaveup label=ya
E q2 call label=tidak
E call addc
E addc q1 route=back
E showed q3 route=down
E gaveup q3 route=down
E q3 treat label=ya
E q3 away label=tidak
E treat done
E away done
```

Setiap pola ada di sini:

- Sebuah **urutan** di atas mengisi mangkuk dan memulai penghitung.
- Sebuah **perulangan** di tengah memanggil hewan peliharaan hingga lima kali,
  dengan keputusan kecil di dalamnya (*apakah hewan peliharaan sudah datang?*
  dan *apakah hitungan panggilan sudah 5?*).
- Sebuah **keputusan** di bawah memeriksa apa yang terjadi dan kemudian
  memberi hadiah kepada hewan peliharaan atau menyimpan makanannya.

Kedua jalan keluar dari perulangan mengarah ke tempat yang sama (keputusan di
bawah), sehingga sisa program berjalan dengan cara yang sama tidak peduli
bagaimana perulangan berakhir.

**Kesalahan umum.**

- Bagian yang paling sulit adalah *dua cara keluar dari perulangan*: hewan
  peliharaan muncul, atau penghitung mencapai 5. Lupakan salah satunya dan itu
  menjadi bug — perulangan tidak pernah berakhir, atau menyerah terlalu cepat.
- Kehilangan jejak "apakah hewan peliharaan muncul?" setelah perulangan. Dalam
  kode, kamu akan menyimpan jawabannya dalam sebuah variabel. Di atas kertas,
  beri label pada panah yang keluar dari perulangan agar keputusan di bawah
  tahu apa yang harus diperiksa.

## Selesai?

Kamu sekarang bisa mengenali tiga blok pembangun dalam rencana apa pun. Dua bab
berikutnya mempertajam sisi membaca dari keterampilan yang sama: **Penelusuran
program secara manual** menunjukkan cara mencari tahu apa yang dilakukan kode di
atas kertas, dan **Penamaan dan dekomposisi** menunjukkan cara menjaga program
tetap cukup jelas untuk ditelusuri. Kemudian mini-proyek Bagian 1 menyatukan
semua keterampilan perencanaan ini.
