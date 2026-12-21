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

- **Sequence:** setidaknya dua aksi berturut-turut.
- **Decision:** setidaknya satu berlian dengan cabang ya dan
  cabang tidak.
- **Repetition:** setidaknya satu panah yang menunjuk kembali ke langkah sebelumnya.

Itulah seluruh spesifikasi. Tidak ada file starter — hanya kertas, sebuah
pensil, dan penghapus.

## Contoh yang dikerjakan: Permainan Tebak Angka

Permainan Tebak Angka dari Bagian 4 (yang akan kamu kode di
[mini-proyek Bagian 4](project-03-number-guess.html)) punya ketiga pola.
Flowchart-nya terlihat seperti ini:

```flowchart
N start oval 0 1 Mulai
N pick action 1 1 Pilih angka acak|1 sampai 100
N seta action 2 1 Atur attempts ke 0
N ask action 3 1 Minta pemain untuk tebakan
N addr action 4 1 Tambah 1 ke attempts
N qlow decision 5 1 Apakah tebakan|terlalu rendah?
N low action 6 2 Katakan "too low"
N qhigh decision 7 1 Apakah tebakan|terlalu tinggi?
N high action 8 2 Katakan "too high"
N correct action 9 1 Katakan "correct!" dan|tampilkan attempts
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

Temukan tiga polanya:

- **Sequence:** *pilih angka acak → atur attempts ke 0* berjalan
  sebelum loop, dan *minta tebakan → tambah 1 ke attempts* ada di
  bagian atas tubuh loop.
- **Decision:** *apakah tebakan terlalu rendah?* dan *apakah tebakan terlalu
  tinggi?* adalah dua decision. Salah satu cabang loop kembali; jalur ketiga
  (tidak rendah dan tidak tinggi) mencapai *Selesai*.
- **Repetition:** panah panjang di kiri, mundur dari
  *Katakan "too low"* dan *Katakan "too high"* ke atas ke *Minta pemain untuk
  tebakan*, adalah sebuah loop. Kasus *correct!* adalah keluarannya.

Ketika kamu membaca kode proyek itu, kamu akan mengenali bentuk ini. Program
yang sudah jadi menambahkan pengecekan bahwa yang kamu ketik adalah angka;
intinya seperti ini:

```python
while True:
    guess = int(input("Guess: "))
    attempts = attempts + 1
    if guess < target:
        print("Too low.")
    elif guess > target:
        print("Too high.")
    else:
        print(f"Correct! You got it in {attempts} attempts.")
        break
```

`while True` dengan `break` adalah panah loop. `if/elif/else` adalah
dua decision. Baris di antaranya adalah sequence dalam tubuh loop.
Flowchart menjadi kode, hampir langkah demi langkah.

## Cara memeriksa flowchart-mu sendiri

Ketika selesai, baca dengan keras sambil menelusuri jarimu di sepanjang
setiap panah. Seharusnya terdengar seperti lembar instruksi untuk
teman yang berhati-hati tapi tidak tahu apa-apa. Jika terdengar alami, flowchart-nya
mungkin sudah baik. Jika melewati langkah, jarimu tersangkut tepat di sana.

Periksa juga:

- Apakah setiap panah akhirnya mencapai ujung (oval Selesai atau Akhir)?
- Apakah setiap berlian punya **dua** panah yang keluar (satu ya, satu
  tidak)?
- Apakah pertanyaan loop menyertakan sesuatu yang berubah di dalam
  tubuh loop? Jika pertanyaannya tidak pernah mendapat jawaban baru, loop
  tidak pernah berakhir.

## Selesai?

Ketika flowchart-mu lulus tes *baca dengan keras* dan punya semua
tiga pola, kamu selesai. Tunjukkan ke seseorang jika mau —
menjelaskan flowchart-mu sendiri adalah tes yang bagus apakah kamu
memahaminya.

Bab berikutnya — [Bab 6 — Persiapan](06-setup.html) — menginstal
Python dan editor kode di komputer Windows atau Ubuntu-mu. Setelah itu, kamu
mulai mengubah flowchart menjadi kode nyata.
