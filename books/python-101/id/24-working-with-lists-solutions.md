# 24. Bekerja dengan list — Solusi Pekerjaan Rumah

File solusi `.py` ada di `exercises/24/homework/solutions/`.

## Soal 1 — Daftar belanja

**Soal.** Simpan barang yang belum dibeli, urutkan, lalu cetak dalam
satu baris dengan koma sebagai pemisah.

**Cara berpikir.** Tiga langkah, berurutan. Pertama filter: sebuah
comprehension dengan kondisi `item not in bought` hanya menyimpan yang
masih dibutuhkan. Lalu urutkan list baru itu. Lalu `join` dengan
`", "`. Item-nya sudah berupa string, jadi `join` bisa langsung
menerima list-nya.

**Solusi.**

```python
to_buy = ["milk", "eggs", "bread", "apples", "rice"]
bought = ["eggs", "rice"]

still_needed = [item for item in to_buy if item not in bought]
still_needed.sort()
print(", ".join(still_needed))
```

Output:

```text
apples, bread, milk
```

**Kesalahan umum.**

- Menghapus barang yang sudah dibeli dari `to_buy` di dalam loop `for`
  pada `to_buy`. Kalau ada dua barang yang sudah dibeli bersebelahan,
  loop melewatkan salah satunya (lihat "Menghapus item selagi loop
  berjalan").
- Memanggil `join` terbalik: `still_needed.join(", ")`. Pemisahnya
  adalah string yang dipanggil `.join`-nya, dan list-nya masuk ke dalam
  tanda kurung.

## Soal 2 — Dari besar ke kecil

**Soal.** Cetak angka dari yang terbesar ke yang terkecil, lalu list
aslinya, tanpa berubah.

**Cara berpikir.** List aslinya harus tetap dalam urutannya, jadi
pakai `sorted`, yang memberikan list baru, dengan `reverse=True`.
`join` butuh string, jadi ubah dulu setiap angka menjadi string dengan
sebuah comprehension.

**Solusi.**

```python
nums = [30, 12, 7, 24]

high_to_low = sorted(nums, reverse=True)
print(" ".join([str(n) for n in high_to_low]))
print(nums)
```

Output:

```text
30 24 12 7
[30, 12, 7, 24]
```

**Kesalahan umum.**

- Memakai `nums.sort(reverse=True)`. Angkanya tercetak dalam urutan
  yang benar, tetapi `nums` berubah, jadi baris kedua salah.
- Menulis `" ".join(high_to_low)` dengan angka-angka. `join` berhenti
  dengan `TypeError: sequence item 0: expected str instance, int found`.
- Menulis `high_to_low = nums.sort(reverse=True)`. `.sort()`
  mengembalikan `None`, jadi `high_to_low` bernilai `None`.

## Soal 3 — Papan peringkat

**Soal.** Urutkan nama menurut abjad tanpa huruf kapital didahulukan,
lalu cetak daftar bernomor.

**Cara berpikir.** Pengurutan biasa memberikan
`['Ada', 'Dan', 'ben', 'cara']`, karena huruf kapital datang sebelum
huruf kecil. Mengurutkan menurut bentuk huruf kecil setiap nama,
`key=str.lower`, membandingkan `"ben"` dengan `"dan"`, bukan dengan
`"Dan"`. `enumerate(players, 1)` memberi nomor pada hasilnya.

**Solusi.**

```python
players = ["ben", "Dan", "Ada", "cara"]
players.sort(key=str.lower)

for number, name in enumerate(players, 1):
    print(f"{number}. {name}")
```

Output:

```text
1. Ada
2. ben
3. cara
4. Dan
```

**Kesalahan umum.**

- Menulis `key=str.lower()`. Tanda kurung langsung memanggil method-nya,
  tanpa string yang bisa dikerjakan, dan Python berhenti dengan
  `TypeError`. Berikan fungsinya tanpa tanda kurung, dan `sort` akan
  memanggilnya untuk setiap nama.
- Mengubah semua nama menjadi huruf kecil lebih dulu, dengan
  `[name.lower() for name in players]`. Urutannya benar, tetapi
  nama-nama kehilangan ejaannya sendiri: `Ada` tercetak sebagai `ada`.

## Tantangan — Tiga teratas

**Soal.** Buang skor negatif, urutkan dari besar ke kecil, lalu cetak
tiga teratas.

**Cara berpikir.** Jangan menghapus skor negatif dari `scores` di
dalam loop; buat list baru yang menyimpan skor yang bernilai `0` atau
lebih. Urutkan list itu dengan `reverse=True`. Tiga teratas adalah tiga
item pertama, yaitu slice `[:3]` (Bab 22a). Ubah menjadi string lalu
gabungkan dengan `join`.

**Solusi.**

```python
scores = [30, -5, 12, 45, 7, -1, 24, 50]

valid = [s for s in scores if s >= 0]
valid.sort(reverse=True)

top = valid[:3]
print(" ".join([str(s) for s in top]))
```

Output:

```text
50 45 30
```

**Kesalahan umum.**

- Mengurutkan tanpa `reverse=True` lalu mengambil `[:3]`. Hasilnya tiga
  skor terendah. Urutkan dari besar ke kecil, atau ambil tiga terakhir
  dengan `[-3:]` lalu balik urutannya.
- Memfilter dengan `s > 0`. Soalnya menyatakan hanya skor negatif yang
  merupakan kesalahan, jadi skor `0` harus tetap ada.
- Mengurutkan dan mengambil slice tanpa memfilter. Di sini hasilnya
  terlihat benar, tetapi kalau skor yang valid kurang dari tiga, skor
  negatif akan masuk ke tiga teratas.

## Selesai?

Sekarang kamu bisa mengurutkan list, membuat list baru dari list lama,
memfilternya, dan menghapus item dengan aman. Bab terakhir Bagian 5,
[Bab 25 — Module dan import](25-modules-and-import.html), menunjukkan
cara membagi program ke beberapa file.
