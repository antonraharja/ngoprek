# 03. Tiga blok bangunan — Solusi pekerjaan rumah

## Soal 1 — Temukan polanya

**Cara berpikir.** Untuk setiap skenario, ajukan dua pertanyaan.
Apakah ia berhenti setelah satu putaran, atau terus berjalan? Kalau
terus berjalan, itu pengulangan. Apakah ia memilih di antara dua
jalur? Berarti itu keputusan. Kalau bukan keduanya, itu urutan.

**Contoh jawaban.**

1. **Menghitung kelereng dalam toples** — *pengulangan*. Lihat satu
   kelereng, tambah 1 ke penghitung, lalu yang berikutnya, dan yang berikutnya, sampai
   tidak ada yang tersisa.
2. **Memutuskan apakah kamu bisa membeli game baru** — *keputusan*. Pertanyaannya adalah
   *apakah harganya kurang dari tabunganku?*. Ya mengarah ke beli; tidak mengarah ke tunggu.
3. **Mengikuti resep tanpa pilihan di dalamnya** — *urutan*. Setiap
   langkah terjadi sekali, berurutan.
4. **Meminta pengguna memasukkan angka sampai mereka mengetik yang valid**
   — *pengulangan* di luar (terus bertanya), dengan sebuah *keputusan*
   di dalamnya (apakah jawabannya valid?). Pengulangan adalah pola utamanya.
5. **Mencetak setiap nama dalam daftar kelas** — *pengulangan*. Polanya
   adalah "untuk setiap nama, cetak". Apakah list-nya punya 20
   nama atau 200, loop berjalan sekali per nama.

**Kesalahan umum.**

- Menyebut segalanya keputusan karena deskripsinya punya *if*.
  *If* sering ada di dalam loop tanpa menjadi pola utama. Tanyakan:
  *apakah ini berhenti setelah satu putaran, atau terus berjalan?* Jika terus
  berjalan, pola utamanya adalah pengulangan.

## Soal 2 — Hanya urutan

**Cara berpikir.** Bayangkan kamu membuat serealnya, lalu tulis setiap
hal yang dikerjakan tanganmu sebagai satu kotak. Tidak boleh ada kotak
yang bertanya: di tempat kamu ingin memeriksa sesuatu, pakai jumlah
yang tetap.

**Contoh jawaban.**

```flowchart
N s oval 0 0 Mulai
N a action 1 0 Ambil mangkuk|dari lemari
N b action 2 0 Tuang satu cangkir sereal|ke mangkuk
N c action 3 0 Tuang setengah cangkir susu|ke atas sereal
N d action 4 0 Taruh sendok di mangkuk
N e action 5 0 Simpan kotak sereal|dan susunya
N f oval 6 0 Selesai
E s a
E a b
E b c
E c d
E d e
E e f
```

**Kesalahan umum.**

- Menyelipkan pertanyaan. *Apakah susunya sudah cukup?* adalah belah
  ketupat, dan soal ini mengatakan tidak ada belah ketupat. Tuang
  jumlah yang tetap saja.
- Menulis *tuang sereal sampai mangkuk penuh*. *Sampai* berarti loop.
  Jumlah yang tetap membuatnya tetap urutan.

## Soal 3 — Urutan dan keputusan

**Cara berpikir.** Tulis dulu langkah yang kamu lakukan setiap malam.
Satu langkah yang hanya terjadi di malam sekolah masuk ke cabang *ya*.
Langkah yang dipakai kedua jalur, *matikan lampu*, diletakkan setelah
kedua jalur bergabung.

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
E alarm light route=down
E q light label=tidak
E light sleep
```

**Kesalahan umum.**

- Meletakkan *matikan lampu* hanya di satu cabang. Kedua cabang berakhir dengan cara
  yang sama, jadi langkah itu ada *setelah* keduanya bergabung, bukan
  di dalam salah satunya.

## Tantangan — Ketiga pola

**Cara berpikir.** Bangun dalam tiga bagian, dari atas ke bawah.
Pertama urutan persiapannya. Lalu loop-nya: ia butuh penghitung,
seperti loop push-up di Bab 2, ditambah pertanyaan kedua tentang
hewannya, jadi ada dua jalan keluar. Terakhir keputusannya, yang
berjalan setelah kedua jalan keluar bergabung.

**Contoh jawaban.** Flowchart ini menggunakan ketiga pola sekaligus: sebuah
**urutan** langkah persiapan di atas, sebuah **loop** di tengah yang
terus memanggil hewan peliharaan, dan sebuah **keputusan** di bawah tentang hadiahnya.

```flowchart
N s oval 0 1 Mulai
N f1 action 1 1 Isi mangkuk makanan
N f2 action 2 1 Isi mangkuk air
N setc action 3 1 Set jumlah panggilan ke 0
N q1 decision 4 1 Apakah hewan|sudah datang?
N q2 decision 5 1 Apakah jumlah|panggilan 5?
N call action 6 1 Panggil hewan peliharaan
N addc action 7 1 Tambah 1 ke|jumlah panggilan
N q3 decision 8 2 Apakah hewan|datang?
N treat action 9 1 Beri hadiah
N away action 9 3 Simpan makanan
N done oval 10 2 Selesai
E s f1
E f1 f2
E f2 setc
E setc q1
E q1 q3 label=ya
E q1 q2 label=tidak
E q2 q3 label=ya
E q2 call label=tidak
E call addc
E addc q1 route=back
E q3 treat label=ya
E q3 away label=tidak
E treat done
E away done
```

Setiap pola ada di sini:

- Sebuah **urutan** di atas mengisi mangkuk dan memulai penghitung.
- Sebuah **loop** di tengah memanggil hewan peliharaan hingga lima kali, dengan
  dua keputusan kecil di dalamnya (*apakah hewan peliharaan sudah datang?* dan
  *apakah jumlah panggilan 5?*). Jawaban *ya* pada salah satunya keluar dari loop.
- Sebuah **keputusan** di bawah memeriksa apa yang terjadi, lalu memberi
  hadiah atau menyimpan makanan.

Kedua jalur keluar dari loop mengarah ke tempat yang sama (keputusan di
bawah), sehingga sisa program berjalan dengan cara yang sama tidak peduli
bagaimana loop berakhir.

**Kesalahan umum.**

- Bagian yang paling sulit adalah *dua cara keluar dari loop*: hewan peliharaan
  datang, atau penghitung mencapai 5. Kalau salah satunya terlupa, itu bug —
  loop tidak pernah berakhir, atau menyerah terlalu cepat.
- Kehilangan jejak "apakah hewan peliharaan datang?" setelah loop. Dua jalur
  keluar bergabung, jadi belah ketupat di bawah harus bertanya lagi. Dalam kode
  kamu akan menyimpan jawabannya dalam sebuah variabel (nama yang menyimpan
  nilai, Bab 11) agar tidak perlu bertanya dua kali.

## Selesai?

Sekarang kamu bisa menemukan tiga blok bangunan dalam rencana apa pun. Dua bab
berikutnya mempertajam sisi membaca dari keterampilan yang sama: **Menelusuri
program secara manual** menunjukkan cara mengetahui apa yang dilakukan kode di atas kertas,
dan **Penamaan dan dekomposisi** menunjukkan cara menjaga program tetap
cukup jelas untuk bisa ditelusuri. Kemudian mini-proyek Bagian 1 menyatukan
keterampilan perencanaan itu.
