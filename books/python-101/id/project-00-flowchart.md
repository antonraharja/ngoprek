# Mini-proyek Bagian 1: Flowchart untuk program nyata

Mini-proyek pertama tidak punya kode. Ini adalah flowchart, digambar di atas
kertas, untuk program nyata — bukti bahwa kamu bisa merencanakan seluruh program
sebelum menulisnya, menggunakan tiga pola dari Bab 3.

## Apa yang akan dibangun

Pilih salah satu dari berikut:

- Game kecil (Batu-Gunting-Kertas, Tebak Kata, game memori).
- Rutinitas harian (paginmu, waktu tidurmu, bersiap untuk sekolah).
- Tugas rumah tangga dengan titik berhenti yang jelas (mencuci piring, mengajak
  setiap anjing di rumah jalan-jalan, menyiram setiap tanaman di rak).

Gambar flowchart untuknya di satu lembar kertas. Harus mengandung
**ketiga** pola dari Bab 3:

- **Urutan:** setidaknya dua aksi berturut-turut.
- **Keputusan:** setidaknya satu belah ketupat dengan cabang ya dan
  cabang tidak.
- **Pengulangan:** setidaknya satu panah yang menunjuk kembali ke langkah sebelumnya.

Itulah seluruh spesifikasi. Tidak ada file starter — hanya kertas, sebuah
pensil, dan penghapus.

## Contoh yang dikerjakan: Permainan Tebak Angka

Permainan Tebak Angka dari Bagian 4 (yang kodenya akan kamu tulis di
[mini-proyek Bagian 4](project-03-number-guess.html)) punya ketiga pola.
Flowchart-nya terlihat seperti ini:

```flowchart
N start oval 0 1 Mulai
N pick action 1 1 Pilih angka acak|1 sampai 100
N seta action 2 1 Set jumlah tebakan ke 0
N ask action 3 1 Minta tebakan dari pemain
N addr action 4 1 Tambah 1 ke|jumlah tebakan
N qlow decision 5 1 Apakah tebakan|terlalu rendah?
N low action 6 1 Katakan "too low"
N qhigh decision 7 2 Apakah tebakan|terlalu tinggi?
N high action 8 2 Katakan "too high"
N correct action 9 3 Katakan "correct!" dan|tampilkan jumlah tebakan
N done oval 10 3 Selesai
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

Temukan tiga polanya:

- **Urutan:** *pilih angka acak → set jumlah tebakan ke 0* berjalan
  sebelum loop, dan *minta tebakan → tambah 1 ke jumlah tebakan* ada di
  bagian atas tubuh loop.
- **Keputusan:** *apakah tebakan terlalu rendah?* dan *apakah tebakan terlalu
  tinggi?* adalah dua keputusan. Cabang ya dari masing-masing kembali ke atas (loop); jalur ketiga
  (tidak rendah dan tidak tinggi) mencapai *Selesai*.
- **Pengulangan:** panah panjang di kiri, mundur dari
  *Katakan "too low"* dan *Katakan "too high"* ke atas ke *Minta tebakan
  dari pemain*, adalah sebuah loop. Kasus *correct!* adalah jalan keluarnya.

Ketika kamu membaca kode proyek itu, kamu akan mengenali bentuk ini. Program
yang sudah jadi menambahkan pengecekan bahwa yang kamu ketik adalah angka;
intinya seperti ini (kamu akan mempelajari setiap kata di sini paling lambat di Bagian 4):

```python
while True:
    guess = int(input("Guess: "))
    attempts = attempts + 1
    if guess < target:
        print("Too low.")
    elif guess > target:
        print("Too high.")
    else:
        word = "attempt" if attempts == 1 else "attempts"
        print(f"Correct! You got it in {attempts} {word}.")
        break
```

`while True` dengan `break` adalah panah loop. `if/elif/else` adalah
dua keputusan. Baris di antaranya adalah urutan dalam tubuh loop.
Flowchart menjadi kode, hampir langkah demi langkah.

## Cara memeriksa flowchart-mu sendiri

Ketika selesai, bacakan dengan suara keras sambil menelusuri
setiap panah dengan jarimu. Seharusnya terdengar seperti lembar instruksi untuk
teman yang berhati-hati tapi tidak tahu apa-apa. Jika terdengar alami, flowchart-nya
mungkin sudah baik. Jika melewati langkah, jarimu tersangkut tepat di sana.

Periksa juga:

- Apakah setiap panah akhirnya mencapai ujung (oval Selesai atau Akhir)?
- Apakah setiap belah ketupat punya **dua** panah yang keluar (satu ya, satu
  tidak)?
- Apakah pertanyaan loop menyertakan sesuatu yang berubah di dalam
  tubuh loop? Jika pertanyaannya tidak pernah mendapat jawaban baru, loop
  tidak pernah berakhir.

## Selesai?

Ketika flowchart-mu lulus tes *bacakan dengan suara keras* dan punya
ketiga pola, kamu selesai. Tunjukkan ke seseorang jika mau —
menjelaskan flowchart-mu sendiri adalah cara yang bagus untuk menguji apakah kamu
memahaminya.

Bab berikutnya — [Bab 6 — Persiapan](06-setup.html) — meng-install
Python dan editor kode di komputer Windows atau Ubuntu-mu. Setelah itu, kamu
mulai mengubah flowchart menjadi kode nyata.
