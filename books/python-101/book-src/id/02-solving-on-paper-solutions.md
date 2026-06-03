# 02. Menyelesaikan masalah di atas kertas terlebih dahulu — Solusi pekerjaan rumah

Flowchart di bawah ini adalah contoh jawaban. Milikmu bisa digambar dengan tangan
dengan bentuk yang sama — oval, persegi panjang, berlian, panah.

## Soal 1 — Sikat gigi

**Soal.** Flowchart garis lurus tanpa pertanyaan dan tanpa
loop.

**Contoh jawaban.**

```flowchart
N s oval 0 0 Start
N a action 1 0 Pick up the toothbrush
N b action 2 0 Run water over the bristles
N c action 3 0 Squeeze toothpaste|onto the brush
N d action 4 0 Brush teeth for two minutes
N e action 5 0 Spit out the toothpaste
N f action 6 0 Rinse the brush under water
N g action 7 0 Put the toothbrush back
N h oval 8 0 Done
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

- Melewati langkah yang membosankan (memeras pasta gigi, membilas). Komputer
  juga melewatinya.
- Menggabungkan dua aksi ke dalam satu kotak (*Sikat gigi dan meludah*).
  Sebuah kotak adalah satu aksi. Sebuah *dan* biasanya berarti dua kotak.

## Soal 2 — Apa yang akan ditonton

**Soal.** Satu berlian. Cabang ya-loop kembali; cabang tidak-berakhir dengan *tekan play*.

**Contoh jawaban.**

```flowchart
N s oval 0 1 Start
N open action 1 1 Open the streaming app
N pick action 2 1 Pick a show that looks good
N q decision 3 1 Have I seen this episode?
N play action 4 2 Press play
N done oval 5 2 Done
E s open
E open pick
E pick q
E q play label=no
E play done
E q open label=yes route=back
```

Cabang `yes` loop kembali ke *pilih acara*, sehingga program mencoba
lagi.


**Kesalahan umum.**

- Loop kembali ke *buka aplikasi*. Aplikasinya sudah terbuka. Loop seharusnya
  kembali ke langkah pertama yang *berubah* — memilih acara, bukan
  membuka aplikasi.

## Soal 3 — Apa yang akan dipakai

**Soal.** Setidaknya dua berlian. Jalur-jalur bergabung di akhir.

**Contoh jawaban.**

```flowchart
N s oval 0 1 Start
N q1 decision 1 1 Is it cold?
N warm action 2 0 Pick warm clothes
N light action 2 2 Pick light clothes
N q2 decision 3 1 Is it raining?
N coat action 4 0 Add a raincoat
N nocoat action 4 2 No raincoat needed
N put action 5 1 Put it on and leave
N done oval 6 1 Done
E s q1
E q1 warm label=yes
E q1 light label=no
E warm q2
E light q2
E q2 coat label=yes
E q2 nocoat label=no
E coat put
E nocoat put
E put done
```

Empat jalur berjalan melaluinya: dingin + hujan, dingin + kering, hangat + hujan,
hangat + kering. Setiap jalur membuat pilihan yang berbeda, lalu keempat jalur bertemu di *kenakan dan pergi*.

**Kesalahan umum.**

- Lupa bahwa jalur berlian kedua bergabung kembali. Jika tidak,
  setengah waktu program tidak pernah mencapai *kenakan dan pergi*.
  Periksa bahwa setiap panah akhirnya mencapai ujung.


## Tantangan — Loop dengan penghitung

**Soal.** Berhenti tepat setelah sepuluh push-up. Butuh penghitung dan
pertanyaan.

**Cara berpikir.** Loop yang berjalan *N* kali memiliki bentuk ini:

1. Set penghitung ke 0.
2. Apakah penghitung sudah mencapai N? Jika ya, berhenti.
3. Lakukan satu putaran kerja.
4. Tambah 1 ke penghitung.
5. Kembali ke langkah 2.

**Contoh jawaban.**

```flowchart
N s oval 0 1 Start
N set action 1 1 Set counter to 0
N q decision 2 1 Is counter equal to 10?
N done oval 2 2 Done
N do action 3 1 Do one press-up
N add action 4 1 Add 1 to the counter
E s set
E set q
E q done label=yes
E q do label=no
E do add
E add q route=back
```

Lacak: penghitung mulai di 0. Apakah 10? Tidak. Push-up 1, penghitung
menjadi 1. Apakah 10? Tidak. Push-up 2, penghitung menjadi 2. ... Ketika mencapai 10 jawabannya ya dan kita berhenti tepat di sepuluh.

Ini adalah pola loop `for i in range(1, 11):` yang akan kamu
tulis di Bab 18. Flowchart adalah gambarnya; kode Python adalah
gambar itu yang dituliskan.

**Kesalahan umum.**

- Lupa kotak *tambah 1 ke penghitung*. Penghitung tetap di 0
  selamanya dan kamu melakukan push-up seumur hidup — sebuah
  **infinite loop**, bug nyata dalam kode nyata.
- Memeriksa *apakah penghitung lebih besar dari 10* dan berhenti di sana. Itu bisa
  berfungsi, tapi mudah meleset satu. *Sama dengan 10*, dengan
  tambah 1 *setelah* push-up, adalah yang paling bersih.

## Selesai?

Bab berikutnya memperbesar tampilan ke **tiga blok bangunan** yang sudah kamu
temukan di sini: melakukan hal-hal secara berurutan, mengajukan pertanyaan ya/tidak untuk
memilih jalur, dan loop kembali untuk mengulang pekerjaan.
