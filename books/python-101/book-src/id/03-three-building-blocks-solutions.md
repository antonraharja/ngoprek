# 03. Tiga blok bangunan — Solusi pekerjaan rumah

## Soal 1 — Temukan polanya

**Contoh jawaban.**

1. **Menghitung kelereng dalam toples** — *repetition*. Lihat satu
   kelereng, tambah 1 ke count, lalu yang berikutnya, dan yang berikutnya, sampai
   tidak ada yang tersisa.
2. **Memutuskan apakah kamu bisa membeli game baru** — *decision*. Pertanyaannya adalah
   *apakah harganya kurang dari tabunganku?*. Ya mengarah ke beli; tidak mengarah ke tunggu.
3. **Mengikuti resep tanpa pilihan di dalamnya** — *sequence*. Setiap
   langkah terjadi sekali, berurutan.
4. **Meminta pengguna memasukkan angka sampai mereka mengetik yang valid**
   — *repetition* di luar (terus bertanya), dengan sebuah *decision*
   di dalamnya (apakah jawabannya valid?). Repetition adalah pola utamanya.
5. **Mencetak setiap nama dalam daftar kelas** — *repetition*. Polanya
   adalah "untuk setiap nama, cetak". Apakah list-nya punya 20
   nama atau 200, loop berjalan sekali per nama.

**Kesalahan umum.**

- Menyebut segalanya decision karena deskripsinya punya *if*.
  *If* sering ada di dalam loop tanpa menjadi pola utama. Tanyakan:
  *apakah ini berhenti setelah satu putaran, atau terus berjalan?* Jika terus
  berjalan, pola utamanya adalah repetition.

## Soal 2 — Hanya sequence

**Contoh jawaban.**

```flowchart
N s oval 0 0 Start
N a action 1 0 Take a slice of bread|from the loaf
N b action 2 0 Put the slice in the toaster
N c action 3 0 Push the toaster lever down
N d action 4 0 Wait until the toast pops up
N e action 5 0 Take the toast out
N f action 6 0 Spread butter on the toast
N g oval 7 0 Done
E s a
E a b
E b c
E c d
E d e
E e f
E f g
```

**Kesalahan umum.**

- Menyelipkan pertanyaan. *Apakah roti panggangnya sudah cukup coklat?* adalah
  berlian, dan soal ini mengatakan tidak ada berlian. Percayakan pada pemanggang untuk
  pop sendiri.

## Soal 3 — Sequence dan decision

**Contoh jawaban.**

```flowchart
N s oval 0 1 Start
N a action 1 1 Brush teeth
N b action 2 1 Put on pyjamas
N c action 3 1 Climb into bed
N q decision 4 1 Is it a school night?
N alarm action 5 0 Set the alarm
N light action 6 1 Turn out the light
N sleep oval 7 1 Sleep
E s a
E a b
E b c
E c q
E q alarm label=yes
E alarm light
E q light label=no
E light sleep
```

**Kesalahan umum.**

- Meletakkan *matikan lampu* hanya di satu cabang. Kedua cabang berakhir dengan cara
  yang sama, jadi langkah itu ada *setelah* keduanya bergabung, bukan
  di dalam salah satunya.

## Tantangan — Ketiga pola

**Contoh jawaban.** Flowchart ini menggunakan ketiga pola sekaligus: sebuah
**sequence** dari langkah-langkah setup di atas, sebuah **loop** di tengah yang
terus memanggil hewan peliharaan, dan sebuah **decision** di bawah tentang hadiahnya.

```flowchart
N s oval 0 1 Start
N f1 action 1 1 Fill the food bowl
N f2 action 2 1 Fill the water bowl
N setc action 3 1 Set call count to 0
N q1 decision 4 1 Has the pet arrived?
N showed action 4 2 Pet showed up
N q2 decision 5 1 Is call count 5?
N gaveup action 5 3 Gave up
N call action 6 1 Call the pet
N addc action 7 1 Add 1 to call count
N q3 decision 8 1 Did the pet show up?
N treat action 9 0 Give the pet a treat
N away action 9 2 Put the food away
N done oval 10 1 Done
E s f1
E f1 f2
E f2 setc
E setc q1
E q1 showed label=yes
E q1 q2 label=no
E q2 gaveup label=yes
E q2 call label=no
E call addc
E addc q1 route=back
E showed q3 route=down
E gaveup q3 route=down
E q3 treat label=yes
E q3 away label=no
E treat done
E away done
```

Setiap pola ada di sini:

- Sebuah **sequence** di atas mengisi mangkuk dan memulai penghitung.
- Sebuah **loop** di tengah memanggil hewan peliharaan hingga lima kali, dengan
  decision kecil di dalamnya (*apakah hewan peliharaan sudah datang?* dan *apakah call count 5?*).
- Sebuah **decision** di bawah memeriksa apa yang terjadi dan baik
  memberi hadiah hewan peliharaan atau menyimpan makanan.

Kedua jalur keluar dari loop mengarah ke tempat yang sama (decision di
bawah), sehingga sisa program berjalan dengan cara yang sama tidak peduli
bagaimana loop berakhir.

**Kesalahan umum.**

- Bagian yang paling sulit adalah *dua cara keluar dari loop*: hewan peliharaan
  datang, atau penghitung mencapai 5. Lupakan salah satunya dan itu adalah bug —
  loop tidak pernah berakhir, atau menyerah terlalu cepat.
- Kehilangan jejak "apakah hewan peliharaan datang?" setelah loop. Dalam kode
  kamu akan menyimpan jawabannya dalam sebuah variable. Di kertas, beri label
  panah yang keluar dari loop sehingga decision di bawah tahu apa yang harus diperiksa.

## Selesai?

Sekarang kamu bisa menemukan tiga blok bangunan dalam rencana apa pun. Dua bab
berikutnya mempertajam sisi membaca dari keterampilan yang sama: **Menelusuri
program dengan tangan** menunjukkan cara mengetahui apa yang dilakukan kode di atas kertas,
dan **Penamaan dan dekomposisi** menunjukkan cara menjaga program tetap
cukup jelas untuk ditelusuri dari awal. Kemudian proyek mini Bagian 1 mengikat
keterampilan perencanaan bersama.
