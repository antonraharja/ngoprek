# 08. Comment dan catatan untuk dirimu sendiri — Solusi pekerjaan rumah

File solusi `.py` ada di `exercises/08/homework/solutions/`.

## Soal 1 — Beri anotasi pada program

**Soal.** Tambahkan header dan dua comment *mengapa* tanpa mengubah output.

**Cara memikirkannya.** Comment tidak pernah mempengaruhi output, jadi ini
murni komunikasi. Header menjelaskan apa yang dilakukan file; comment inline
menjelaskan pilihan yang mungkin dipertanyakan pembaca.

**Solusi yang dikerjakan.**

```python
"""
Mencetak satu baris papan skor kecil untuk satu pemain.
Dipakai untuk memeriksa rumus skor dengan mata.
"""

base = 50        # semua orang memulai ronde dengan 50
bonus = 25       # hadiah karena selesai tanpa kena serangan
print("Score: " + str(base + bonus))
```

**Kesalahan umum.**

- `# add base and bonus` di atas baris print hanya mengulangnya. Jelaskan
  *mengapa* 25 adalah bonusnya, bukan *bahwa* itu ditambahkan.

## Soal 2 — Temukan bug dengan mengkomentari

**Soal.** Matikan satu baris sehingga outputnya adalah `start` lalu `end`.

**Solusi yang dikerjakan.**

```python
print("start")
# print("this line should not be here")
print("end")
```

**Kesalahan umum.**

- Menghapus baris daripada mengkomentarinya. Mengkomentari mempertahankannya
  kalau kamu ingin memakainya kembali.

## Soal 3 — Matikan sebuah blok

**Soal.** Gunakan satu blok `"""` untuk mematikan tiga baris di tengah.

**Solusi yang dikerjakan.**

```python
print("first")
"""
print("middle 1")
print("middle 2")
print("middle 3")
"""
print("last")
```

Output:

    first
    last

**Kesalahan umum.**

- Lupa penutup `"""`, yang mematikan sisa file termasuk `print("last")`.

## Tantangan — Mengapa, bukan apa

**Soal.** Ganti comment yang mengulang kode dengan comment yang berguna.

**Cara memikirkannya.** Untuk setiap baris, tanya "apakah pembaca sudah tahu
ini dari kode?" Kalau iya, comment itu adalah kebisingan — hapus atau berikan
alasannya sebagai gantinya.

**Solusi yang dikerjakan.** Sebelum:

```python
lives = 3      # setel lives ke 3
lives = lives - 1    # kurangi lives dengan 1
print("Lives: " + str(lives))
```

Sesudah:

```python
lives = 3      # awal standar; tiga kesempatan per game
lives = lives - 1    # pemain masuk ke lava
print("Lives: " + str(lives))
```

**Kesalahan umum.**

- Memperbarui kata-kata setiap comment tanpa memotong. Terkadang comment
  terbaik adalah tidak ada — kalau kode sudah jelas, diam itu baik.

## Selesai?

Kamu sekarang bisa meninggalkan catatan yang membantu, bukan mengacaukan,
dan mematikan kode tanpa menghapusnya. Selanjutnya adalah **Perintah cetak**,
lebih dalam tentang menampilkan hal-hal di layar.
