# 02. Memecahkan masalah di atas kertas terlebih dahulu — Solusi PR

Diagram alir di bawah ini adalah contoh jawaban. Punyamu bisa digambar dengan
tangan memakai bentuk yang sama: oval, persegi panjang, belah ketupat, panah.

## Soal 1 — Sikat gigi

**Soal.** Diagram alir garis lurus tanpa pertanyaan dan tanpa loop.

**Contoh jawaban.**

```flowchart
N s oval 0 0 Mulai
N a action 1 0 Ambil sikat gigi
N b action 2 0 Basahi bulu sikat dengan air
N c action 3 0 Tekan pasta gigi|ke atas sikat
N d action 4 0 Sikat gigi selama dua menit
N e action 5 0 Ludahkan pasta gigi
N f action 6 0 Bilas sikat dengan air
N g action 7 0 Kembalikan sikat gigi
N h oval 8 0 Selesai
E s a
E a b
E b c
E c d
E d e
E e f
E f g
E g h
```

**Kesalahan umum.**

- Melewati langkah yang membosankan (menekan pasta gigi, membilas). Komputer
  juga akan melewatinya.
- Menggabungkan dua aksi dalam satu kotak (*Sikat gigi dan ludahkan*). Satu
  kotak adalah satu aksi. Kata *dan* biasanya berarti dua kotak.

## Soal 2 — Mau menonton apa

**Soal.** Satu belah ketupat. Cabang `ya` kembali ke atas; cabang `tidak`
berakhir dengan *tekan putar*.

**Contoh jawaban.**

```flowchart
N s oval 0 1 Mulai
N open action 1 1 Buka aplikasi streaming
N pick action 2 1 Pilih acara yang menarik
N q decision 3 1 Sudah pernah ditonton?
N play action 4 2 Tekan putar
N done oval 5 2 Selesai
E s open
E open pick
E pick q
E q play label=tidak
E play done
E q pick label=ya route=back
```

Cabang `ya` kembali ke *pilih acara*, sehingga program mencoba lagi.


**Kesalahan umum.**

- Kembali ke *buka aplikasi*. Aplikasinya sudah terbuka. Loop seharusnya
  kembali ke langkah pertama yang *berubah*: memilih acara, bukan membuka
  aplikasi.

## Soal 3 — Mau pakai baju apa

**Soal.** Setidaknya dua belah ketupat. Jalur-jalurnya bergabung di akhir.

**Contoh jawaban.**

```flowchart
N s oval 0 1 Mulai
N q1 decision 1 1 Apakah dingin?
N warm action 2 0 Pilih baju hangat
N light action 2 2 Pilih baju tipis
N q2 decision 3 1 Apakah hujan?
N coat action 4 0 Tambah jas hujan
N nocoat action 4 2 Tidak perlu jas hujan
N put action 5 1 Pakai dan berangkat
N done oval 6 1 Selesai
E s q1
E q1 warm label=ya
E q1 light label=tidak
E warm q2
E light q2
E q2 coat label=ya
E q2 nocoat label=tidak
E coat put
E nocoat put
E put done
```

Ada empat jalur: dingin + hujan, dingin + kering, tidak dingin + hujan, tidak
dingin + kering. Masing-masing membuat pilihan berbeda, lalu keempatnya bertemu
di *pakai dan berangkat*.

**Kesalahan umum.**

- Lupa menggabungkan kembali jalur dari belah ketupat kedua. Kalau tidak
  bergabung, sebagian jalur tidak pernah mencapai *pakai dan berangkat*. Periksa
  bahwa setiap panah akhirnya mencapai ujung.


## Tantangan — Loop dengan penghitung

**Soal.** Berhenti tepat setelah sepuluh push-up. Butuh penghitung dan
pertanyaan.

**Cara berpikir.** Loop yang berjalan *N* kali punya bentuk ini:

1. Atur penghitung ke 0.
2. Apakah penghitung sudah mencapai N? Kalau ya, berhenti.
3. Kerjakan satu putaran.
4. Tambah 1 ke penghitung.
5. Kembali ke langkah 2.

**Contoh jawaban.**

```flowchart
N s oval 0 1 Mulai
N set action 1 1 Atur penghitung ke 0
N q decision 2 1 Apakah penghitung 10?
N done oval 2 2 Selesai
N do action 3 1 Lakukan satu push-up
N add action 4 1 Tambah 1 ke penghitung
E s set
E set q
E q done label=ya
E q do label=tidak
E do add
E add q route=back
```

Telusuri: penghitung mulai dari 0. Apakah 10? Tidak. Push-up ke-1, penghitung
menjadi 1. Apakah 10? Tidak. Push-up ke-2, penghitung menjadi 2. ... Saat
penghitung mencapai 10, jawabannya ya dan kita berhenti tepat di sepuluh.

Ini adalah pola loop `for i := 0; i < 10; i++ {` yang akan kamu tulis di
Bab 18. `i := 0` adalah kotak yang mengatur penghitung, `i < 10` adalah
pertanyaannya (terus berjalan selama penghitung belum mencapai 10), dan `i++`
adalah kotak yang menambah 1. Diagram alir adalah gambarnya; kode Go adalah
gambar itu yang dituliskan.

**Kesalahan umum.**

- Lupa kotak *tambah 1 ke penghitung*. Penghitung tetap 0 selamanya dan kamu
  push-up seumur hidup. Inilah **infinite loop**, bug
  nyata dalam kode nyata.
- Memeriksa *apakah penghitung lebih besar dari 10* lalu berhenti di sana.
  Setelah push-up kesepuluh penghitung bernilai 10, dan 10 tidak lebih besar
  dari 10, jadi kamu melakukan push-up kesebelas: bug **off-by-one** (meleset
  satu). *Sama dengan 10*, dengan tambah 1 *setelah* push-up, adalah yang
  paling rapi.

## Selesai?

Bab berikutnya melihat lebih luas pada **tiga blok bangunan** yang sudah kamu
temui di sini: mengerjakan sesuatu secara berurutan, mengajukan pertanyaan
ya/tidak untuk memilih jalur, dan kembali ke atas untuk mengulang pekerjaan.
