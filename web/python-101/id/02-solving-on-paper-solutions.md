# 02. Memecahkan masalah di atas kertas — Solusi pekerjaan rumah

Flowchart di bawah ini adalah contoh jawaban. Milikmu bisa digambar dengan tangan
dengan bentuk yang sama — oval, persegi panjang, belah ketupat, panah.

## Soal 1 — Sikat gigi

**Soal.** Flowchart garis lurus tanpa pertanyaan dan tanpa
loop.

**Cara berpikir.** Lakukan rutinitasnya di kepalamu, atau sungguhan,
lalu catat apa yang dikerjakan tanganmu, berurutan. Setiap hal yang
dikerjakan tanganmu adalah satu kotak. Kalau sebuah kotak butuh kata
*dan*, pecah menjadi dua.

**Contoh jawaban.**

```flowchart
N s oval 0 0 Mulai
N a action 1 0 Ambil sikat gigi
N b action 2 0 Basahi bulu sikat dengan air
N c action 3 0 Peras pasta gigi|ke sikat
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

- Melewati langkah yang membosankan (memeras pasta gigi, membilas). Komputer
  juga melewatinya.
- Menggabungkan dua aksi ke dalam satu kotak (*Sikat gigi dan meludah*).
  Sebuah kotak adalah satu aksi. Sebuah *dan* biasanya berarti dua kotak.

## Soal 2 — Apa yang akan ditonton

**Soal.** Satu belah ketupat. Cabang ya kembali ke atas (loop); cabang tidak berakhir dengan *tekan play*.

**Cara berpikir.** Tanyakan langkah mana yang harus terjadi lagi saat
jawabannya *ya*. Kamu tidak membuka aplikasinya lagi; kamu memilih
episode lain. Ke langkah itulah panah balik menunjuk.

**Contoh jawaban.**

```flowchart
N s oval 0 1 Mulai
N open action 1 1 Buka aplikasi streaming
N pick action 2 1 Pilih sebuah episode
N q decision 3 1 Sudahkah saya|menonton episode|ini sebelumnya?
N play action 4 2 Tekan play
N done oval 5 2 Selesai
E s open
E open pick
E pick q
E q play label=tidak
E play done
E q pick label=ya route=back
```

Cabang `ya` kembali ke *pilih sebuah episode*, sehingga program mencoba
lagi.

**Kesalahan umum.**

- Loop kembali ke *buka aplikasi*. Aplikasinya sudah terbuka. Loop seharusnya
  kembali ke langkah pertama yang *berubah* — memilih episode, bukan
  membuka aplikasi.

## Soal 3 — Apa yang akan dipakai

**Soal.** Setidaknya dua belah ketupat. Jalur-jalur bergabung di akhir.

**Cara berpikir.** Setiap belah ketupat memecah jalur menjadi dua.
Kedua jalur harus bergabung lagi sebelum pertanyaan berikutnya, supaya
pertanyaan kedua tetap ditanyakan ke mana pun jawaban pertama mengarah.

**Contoh jawaban.**

```flowchart
N s oval 0 1 Mulai
N q1 decision 1 1 Apakah dingin?
N warm action 2 0 Pilih baju hangat
N light action 2 2 Pilih baju tipis
N q2 decision 3 1 Apakah hujan?
N coat action 4 0 Tambah jas hujan
N nocoat action 4 2 Tidak perlu jas hujan
N put action 5 1 Kenakan dan pergi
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

Empat jalur berjalan melaluinya: dingin + hujan, dingin + kering, hangat + hujan,
hangat + kering. Setiap jalur membuat pilihan yang berbeda, lalu keempat jalur bertemu di *kenakan dan pergi*.

**Kesalahan umum.**

- Lupa bahwa jalur belah ketupat kedua bergabung kembali. Jika tidak,
  dalam separuh kasus program tidak pernah mencapai *kenakan dan pergi*.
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
N s oval 0 1 Mulai
N set action 1 1 Set penghitung ke 0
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

Telusuri: penghitung mulai di 0. Apakah 10? Tidak. Push-up 1, penghitung
menjadi 1. Apakah 10? Tidak. Push-up 2, penghitung menjadi 2. ... Setelah
push-up ke-10 penghitung menjadi 10, jawabannya ya, dan kita berhenti
tepat di sepuluh.

Penghitung bernilai 0 saat push-up pertama dan 9 saat push-up terakhir.
Itulah pola loop Python `for i in range(10):`, yang akan kamu tulis di
Bab 18: loop itu berjalan sepuluh kali, dengan `i` menghitung 0, 1, 2,
dan seterusnya sampai 9. Flowchart adalah gambarnya; kode Python adalah
gambar itu yang dituliskan.

**Kesalahan umum.**

- Lupa kotak *tambah 1 ke penghitung*. Penghitung tetap di 0
  selamanya dan kamu melakukan push-up seumur hidup — sebuah
  **infinite loop**, bug nyata dalam kode nyata.
- Bertanya *apakah penghitung lebih besar dari 10?* sebagai gantinya.
  Setelah push-up kesepuluh penghitung bernilai 10, yang tidak lebih
  besar dari 10, jadi kamu melakukan push-up kesebelas sebelum loop
  berhenti. Loop yang berjalan satu kali terlalu banyak (atau terlalu
  sedikit) punya bug **off-by-one**. *Apakah penghitung 10?*, dengan tambah 1
  *setelah* push-up, berhenti tepat di sepuluh.

## Selesai?

Bab berikutnya memperbesar tampilan ke **tiga blok bangunan** yang sudah kamu
temukan di sini: melakukan hal-hal secara berurutan, mengajukan pertanyaan ya/tidak untuk
memilih jalur, dan loop kembali untuk mengulang pekerjaan.
