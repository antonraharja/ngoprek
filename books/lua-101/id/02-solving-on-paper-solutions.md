# 02. Menyelesaikan masalah di atas kertas dulu — Solusi PR

Diagram alir di bawah ini adalah contoh jawaban. Punyamu bisa digambar dengan tangan menggunakan bentuk yang sama — oval, persegi panjang, belah ketupat, dan panah.

## Soal 1 — Sikat gigi

**Soal.** Diagram alir lurus tanpa pertanyaan dan tanpa perulangan.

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

- Melewatkan langkah yang membosankan (memencet pasta gigi, membilas). Komputer juga akan melewatinya.
- Menggabungkan dua aksi dalam satu kotak (*Sikat gigi dan buang ludah*). Satu kotak adalah satu aksi. Kata *dan* biasanya berarti dua kotak.

## Soal 2 — Mau nonton apa

**Soal.** Satu belah ketupat. Cabang ya kembali ke atas; cabang tidak berakhir dengan *tekan play*.

**Contoh jawaban.**

```flowchart
N s oval 0 1 Mulai
N open action 1 1 Buka aplikasi streaming
N pick action 2 1 Pilih acara yang terlihat bagus
N q decision 3 1 Sudahkah saya menonton|episode ini?
N play action 4 2 Tekan play
N done oval 5 2 Selesai
E s open
E open pick
E pick q
E q play label=tidak
E play done
E q pick label=ya route=back
```

Cabang `yes` kembali ke *pilih acara*, sehingga program mencoba lagi.


**Kesalahan umum.**

- Kembali ke *buka aplikasi*. Aplikasinya sudah terbuka. Perulangan seharusnya kembali ke langkah pertama yang *berubah* — memilih acara, bukan membuka aplikasi.

## Soal 3 — Mau pakai baju apa

**Soal.** Minimal dua belah ketupat. Jalur-jalurnya bertemu di akhir.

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

Ada empat jalur yang melewatinya: dingin + hujan, dingin + kering, hangat + hujan, hangat + kering. Masing-masing membuat pilihan yang berbeda, lalu keempat jalur bertemu di *pakai dan pergi*.

**Kesalahan umum.**

- Lupa bahwa jalur-jalur dari belah ketupat kedua harus bertemu kembali. Kalau tidak, setengah waktu program tidak pernah sampai ke *pakai dan pergi*. Pastikan setiap panah akhirnya mencapai ujung.


## Tantangan — Perulangan dengan penghitung

**Soal.** Berhenti tepat setelah sepuluh push-up. Butuh penghitung dan sebuah pertanyaan.

**Cara memikirkannya.** Sebuah perulangan yang berjalan sebanyak *N* kali memiliki bentuk seperti ini:

1. Set penghitung ke 0.
2. Apakah penghitung sudah mencapai N? Kalau ya, berhenti.
3. Lakukan satu putaran kerja.
4. Tambahkan 1 ke penghitung.
5. Kembali ke langkah 2.

**Contoh jawaban.**

```flowchart
N s oval 0 1 Mulai
N set action 1 1 Set penghitung ke 0
N q decision 2 1 Apakah penghitung|sama dengan 10?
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

Telusuri: penghitung mulai dari 0. Apakah 10? Tidak. Push-up ke-1, penghitung jadi 1. Apakah 10? Tidak. Push-up ke-2, penghitung jadi 2. ... Ketika mencapai 10 jawabannya ya dan kita berhenti tepat di sepuluh.

Ini adalah pola perulangan `for i = 1, 10 do ... end` yang akan kamu tulis di Bab 18. Diagram alir adalah gambarnya; kode Lua adalah gambar itu yang ditulis ke dalam kode.

**Kesalahan umum.**

- Lupa kotak *tambahkan 1 ke penghitung*. Penghitung akan terus bernilai 0 selamanya dan kamu melakukan push-up sepanjang hidupmu — sebuah **perulangan tak terbatas** (*infinite loop*), bug nyata dalam kode nyata.
- Memeriksa *apakah penghitung lebih dari 10* dan berhenti di sana. Bisa berhasil, tapi mudah meleset satu angka. *Sama dengan 10*, dengan penambahan 1 *setelah* push-up, adalah yang paling bersih.

## Selesai?

Bab berikutnya memperbesar tampilan ke **tiga blok pembangun** yang sudah kamu temui di sini: melakukan sesuatu secara berurutan, mengajukan pertanyaan ya/tidak untuk memilih jalur, dan kembali mengulang pekerjaan.
