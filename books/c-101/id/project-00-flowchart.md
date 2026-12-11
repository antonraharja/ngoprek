# Mini-proyek Bagian 1: Diagram alir untuk program nyata

Mini-proyek pertama tidak punya kode. Isinya diagram alir, digambar di atas kertas, untuk
program nyata. Ini bukti bahwa kamu bisa merencanakan seluruh program sebelum menulisnya,
dengan memakai tiga pola dari Bab 03.

## Apa yang dibuat

Pilih salah satu:

- Game kecil (Batu-Gunting-Kertas, Tebak Kata, game mengingat).
- Rutinitas harian (pagimu, menjelang tidur, bersiap ke sekolah).
- Pekerjaan rumah tangga dengan titik berhenti yang jelas (mencuci piring, mengajak setiap
  anjing di rumah berjalan-jalan, menyiram setiap tanaman di rak).

Gambar diagram alirnya di selembar kertas. Diagram itu harus berisi **ketiga** pola dari
Bab 03:

- **Urutan:** setidaknya dua aksi berturut-turut.
- **Keputusan:** setidaknya satu belah ketupat dengan cabang ya dan cabang tidak.
- **Pengulangan:** setidaknya satu panah yang menunjuk kembali ke langkah sebelumnya.

Itulah seluruh spesifikasinya. Tidak ada file awal, hanya kertas, pensil, dan penghapus.

## Contoh: Game Tebak Angka

Game Tebak Angka dari Bagian 4 (mini-proyek yang akan kamu kodekan di akhir bagian itu)
punya ketiga pola. Diagram alirnya seperti ini:

```flowchart
N start oval 0 1 Mulai
N pick action 1 1 Pilih angka acak|1 sampai 100
N seta action 2 1 Atur percobaan ke 0
N ask action 3 1 Minta tebakan pemain
N addr action 4 1 Tambah 1 ke percobaan
N qlow decision 5 1 Tebakan terlalu rendah?
N low action 6 2 Katakan|"terlalu rendah"
N qhigh decision 7 1 Tebakan terlalu tinggi?
N high action 8 2 Katakan|"terlalu tinggi"
N correct action 9 1 Katakan "benar!" dan|tampilkan percobaan
N done oval 10 1 Selesai
E start pick
E pick seta
E seta ask
E ask addr
E addr qlow
E qlow low label=ya
E qlow qhigh label=tidak
E qhigh high label=ya
E qhigh correct label=tidak
E correct done
E low ask route=back
E high ask route=back
```

Temukan ketiga polanya:

- **Urutan:** *pilih angka acak → atur percobaan ke 0* berada sebelum loop, dan *minta
  tebakan → tambah 1 ke percobaan* berada di bagian atas isi loop.
- **Keputusan:** *tebakan terlalu rendah?* dan *tebakan terlalu tinggi?* adalah dua keputusan.
  Kedua cabang ya kembali ke atas; jalur ketiga (tidak rendah dan tidak tinggi) sampai ke
  *Selesai*.
- **Pengulangan:** panah panjang di sebelah kiri, yang kembali dari *Katakan "terlalu rendah"*
  dan *Katakan "terlalu tinggi"* ke atas menuju *Minta tebakan pemain*, adalah loop.
  Kasus *benar!* adalah jalan keluarnya.

Saat membaca kode proyek itu nanti, kamu akan mengenali bentuk ini:

```c
while (true) {
    int guess = read_guess();
    attempts++;
    if (guess < target) {
        printf("Too low.\n");
    } else if (guess > target) {
        printf("Too high.\n");
    } else {
        printf("Correct! You got it in %d attempts.\n", attempts);
        break;
    }
}
```

`read_guess()` bukan bagian dari C. Ia mewakili beberapa baris untuk membaca angka dari
keyboard, yang diajarkan di Bab 15. `true` berasal dari `<stdbool.h>` dan selalu benar,
jadi `while (true)` berulang terus, dan `break` keluar dari loop; keduanya bersama-sama adalah panah loop. `if/else
if/else` adalah dua keputusan itu. Dua baris di atasnya adalah urutan dalam isi loop.
Diagram alir menjadi kode, nyaris langkah demi langkah.

## Cara memeriksa diagram alirmu

Setelah selesai, bacalah dengan suara keras sambil menelusurkan jari di sepanjang setiap
panah. Seharusnya terdengar seperti lembar instruksi untuk teman yang teliti tetapi tidak tahu
apa-apa. Kalau terdengar wajar, diagram alirnya mungkin sudah baik. Kalau ada langkah yang
terlewat, jarimu akan tersendat tepat di sana.

Periksa juga:

- Apakah setiap panah akhirnya sampai ke ujung (kotak `( Selesai )`)?
- Apakah setiap belah ketupat punya **dua** panah yang keluar (satu ya, satu tidak)?
- Apakah pertanyaan loop memuat sesuatu yang berubah di dalam isi loop? Kalau
  pertanyaannya tidak pernah mendapat jawaban baru, loop itu tidak pernah berakhir.

## Selesai?

Kalau diagram alirmu lulus test *baca dengan suara keras* dan punya ketiga pola, kamu selesai.
Tunjukkan kepada seseorang kalau mau; menjelaskan diagram alirmu sendiri adalah cara yang baik
untuk mengetes apakah kamu memahaminya.

Bab berikutnya, [Bab 06 — Persiapan](06-setup.html), menginstal WSL2 dengan Ubuntu, GCC, dan editor kode di
komputer Windows-mu. Setelah itu, kamu mulai mengubah diagram alir menjadi kode sungguhan.
