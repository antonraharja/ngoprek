# 03. Tiga blok bangunan — Solusi PR

## Soal 1 — Temukan polanya

**Contoh jawaban.**

1. **Menghitung kelereng dalam toples**: *pengulangan*. Lihat satu kelereng,
   tambah 1 ke hitungan, lalu kelereng berikutnya, dan seterusnya sampai tidak
   ada yang tersisa.
2. **Memutuskan apakah kamu mampu membeli game baru**: *keputusan*. Pertanyaannya
   *apakah harganya kurang dari tabunganku?*. Ya berarti beli; tidak berarti
   tunggu.
3. **Mengikuti resep yang tidak punya pilihan**: *urutan*. Setiap langkah terjadi
   sekali, berurutan.
4. **Meminta pengguna memasukkan angka sampai mereka mengetik angka yang valid**:
   *pengulangan* di luar (terus bertanya), dengan *keputusan* di dalam (apakah
   jawabannya valid?). Pengulangan adalah pola utamanya.
5. **Mencetak setiap nama dalam daftar kelas**: *pengulangan*. Polanya "untuk
   setiap nama, cetak". Entah daftarnya berisi 20 nama atau 200, perulangan
   berjalan sekali per nama.

**Kesalahan umum.**

- Menyebut semuanya keputusan karena deskripsinya memuat kata *kalau*. *Kalau*
  sering berada di dalam perulangan tanpa menjadi pola utama. Tanyakan: *apakah
  ini berhenti setelah satu putaran, atau terus berjalan?* Kalau terus berjalan,
  pola utamanya pengulangan.

## Soal 2 — Hanya urutan

**Contoh jawaban.**

```flowchart
N s oval 0 0 Mulai
N a action 1 0 Ambil selembar roti|dari kemasan
N b action 2 0 Masukkan roti ke pemanggang
N c action 3 0 Tekan tuas pemanggang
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

- Menyelipkan pertanyaan. *Apakah rotinya sudah cukup cokelat?* adalah belah
  ketupat, dan soal ini melarang belah ketupat. Percayakan saja pada pemanggang
  yang melompatkan roti dengan sendirinya.

## Soal 3 — Urutan dan keputusan

**Contoh jawaban.**

```flowchart
N s oval 0 1 Mulai
N a action 1 1 Sikat gigi
N b action 2 1 Pakai piama
N c action 3 1 Naik ke tempat tidur
N q decision 4 1 Apakah besok sekolah?
N alarm action 5 0 Pasang alarm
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

- Menaruh *matikan lampu* hanya di satu cabang. Kedua cabang berakhir dengan cara
  yang sama, jadi langkah itu berada *setelah* keduanya bergabung, bukan di dalam
  salah satunya.

## Tantangan — Ketiga pola

**Contoh jawaban.** Diagram alir ini memakai ketiga pola sekaligus: **urutan**
langkah persiapan di atas, **perulangan** di tengah yang terus memanggil hewan
peliharaan, dan **keputusan** di bawah tentang camilannya.

```flowchart
N s oval 0 1 Mulai
N f1 action 1 1 Isi mangkuk makanan
N f2 action 2 1 Isi mangkuk air
N setc action 3 1 Atur jumlah panggilan ke 0
N q1 decision 4 1 Hewannya sudah datang?
N showed action 4 2 Hewannya datang
N q2 decision 5 1 Sudah 5 panggilan?
N gaveup action 5 3 Menyerah
N call action 6 1 Panggil hewannya
N addc action 7 1 Tambah 1 ke jumlah panggilan
N q3 decision 8 1 Hewannya datang?
N treat action 9 0 Beri hewannya camilan
N away action 9 2 Simpan makanannya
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

- **Urutan** di atas mengisi mangkuk dan memulai penghitung.
- **Perulangan** di tengah memanggil hewan peliharaan sampai lima kali, dengan
  keputusan kecil di dalamnya (*hewannya sudah datang?* dan *sudah 5 panggilan?*).
- **Keputusan** di bawah memeriksa apa yang terjadi, lalu memberi camilan atau
  menyimpan makanan.

Kedua jalur keluar dari perulangan menuju tempat yang sama (keputusan di bawah),
sehingga sisa program berjalan dengan cara yang sama, bagaimanapun perulangannya
berakhir.

**Kesalahan umum.**

- Bagian tersulit adalah *dua jalan keluar dari perulangan*: hewannya datang, atau
  penghitung mencapai 5. Lupakan salah satunya dan terjadilah bug: perulangan tidak
  pernah berakhir, atau menyerah terlalu cepat.
- Kehilangan jejak "apakah hewannya datang?" setelah perulangan. Dalam kode, kamu
  akan menyimpan jawabannya dalam variabel. Di kertas, beri label pada panah yang
  keluar dari perulangan supaya keputusan di bawah tahu apa yang harus diperiksa.

## Selesai?

Sekarang kamu bisa mengenali tiga blok bangunan dalam rencana apa pun. Dua bab
berikutnya mempertajam sisi membaca dari keterampilan yang sama: **Menelusuri
program secara manual** menunjukkan cara mengetahui apa yang dilakukan kode di
atas kertas, dan **Penamaan dan dekomposisi** menunjukkan cara menjaga program
cukup jelas untuk ditelusuri. Setelah itu, mini-proyek Bagian 1 menyatukan
keterampilan perencanaan ini.
