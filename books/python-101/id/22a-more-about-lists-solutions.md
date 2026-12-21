# 22a. Lebih lanjut tentang list — Solusi Pekerjaan Rumah

File solusi `.py` ada di `exercises/22/homework/solutions/`.

## Soal 1 — Jumlahkan list

**Soal.** Jumlahkan sebuah list dengan loop, cek hasilnya dengan `sum`,
lalu cetak nilai terendah dan tertinggi.

**Cara berpikir.** Ini pola total berjalan dari Bab 20: sebuah variabel
yang dimulai dari `0` sebelum loop, dan bertambah satu item di setiap
putaran. Setelah loop, variabel itu berisi totalnya. `sum` melakukan
hal yang sama dalam satu panggilan, jadi kedua angka itu harus sama.

**Solusi.**

```python
scores = [12, 7, 24, 9, 30]

total = 0
for value in scores:
    total = total + value

print(f"Total: {total}")
print(f"Check: {sum(scores)}")
print(f"Lowest: {min(scores)}")
print(f"Highest: {max(scores)}")
```

Output:

```text
Total: 82
Check: 82
Lowest: 7
Highest: 30
```

**Kesalahan umum.**

- Lupa menulis `total = 0` sebelum loop. `total = total + value` lalu
  berhenti dengan `NameError`, karena `total` belum ada.
- Menaruh `total = 0` di dalam loop. Totalnya di-reset di setiap
  putaran, dan program hanya mencetak skor terakhir, `30`.
- Menaruh `print` di dalam loop. Program lalu mencetak total berjalan
  setelah setiap item, bukan satu total di akhir.

## Soal 2 — Slice

**Soal.** Cetak empat slice dari sebuah list dan gabungkan list itu
menjadi satu baris.

**Cara berpikir.** Tulis dulu index-nya di bawah setiap item: `Meadow`
adalah 0 dan `Sky` adalah 5, atau -1 dari belakang. Lalu setiap slice
adalah sebuah start dan stop, dengan stop tidak ikut. "Kecuali yang
pertama dan terakhir" dimulai di 1 dan berhenti sebelum -1.

**Solusi.**

```python
levels = ["Meadow", "Forest", "Cave", "Lava", "Castle", "Sky"]

print(levels[:3])
print(levels[-2:])
print(levels[1:-1])
print(levels[::-1])
print(" > ".join(levels))
```

Output:

```text
['Meadow', 'Forest', 'Cave']
['Castle', 'Sky']
['Forest', 'Cave', 'Lava', 'Castle']
['Sky', 'Castle', 'Lava', 'Cave', 'Forest', 'Meadow']
Meadow > Forest > Cave > Lava > Castle > Sky
```

**Kesalahan umum.**

- Menulis `levels[0:2]` untuk tiga level pertama. Stop tidak ikut,
  jadi hasilnya dua item. Panjang slice adalah `stop - start`.
- Menulis `levels.join(" > ")`. `join` dipanggil pada string
  pemisahnya, dengan list di dalam tanda kurung.

## Tantangan — Membalik list

**Soal.** `reverse(lst)` mengembalikan list baru yang terbalik,
dibangun dengan loop, dan tidak mengubah list aslinya.

**Cara berpikir.** Mulai dengan list kosong `result` di dalam fungsi.
Telusuri `lst` dari item pertama sampai terakhir, dan taruh setiap item
di *depan* `result` dengan `insert(0, item)`. Item pertama berakhir di
belakang, dan item terakhir berakhir di depan. Karena `result` adalah
list baru, `lst` hanya dibaca, tidak pernah diubah.

**Solusi.**

```python
def reverse(lst):
    result = []
    for item in lst:
        result.insert(0, item)
    return result

fruits = ["apple", "banana", "cherry"]
print("Original:", fruits)

backwards = reverse(fruits)
print("Reversed:", backwards)
print("Original:", fruits)
print("Check:   ", fruits[::-1])
```

Output:

```text
Original: ['apple', 'banana', 'cherry']
Reversed: ['cherry', 'banana', 'apple']
Original: ['apple', 'banana', 'cherry']
Check:    ['cherry', 'banana', 'apple']
```

Cara lain adalah loop pada posisi dari yang terakhir sampai yang
pertama, `for i in range(len(lst) - 1, -1, -1):`, lalu
`append(lst[i])`. Stop `-1` tidak ikut, jadi posisi terakhir yang
dipakai adalah `0`.

**Kesalahan umum.**

- Mengubah `lst` itu sendiri, misalnya dengan `lst.pop()` di dalam
  loop. Parameternya adalah nama lain untuk list si pemanggil
  (lihat "Dua nama, satu list"), jadi `fruits` milik si pemanggil ikut
  kosong.
- Menulis `result = lst` lalu mengubah `result`. Itu alias, bukan list
  baru, jadi list aslinya juga berubah.

## Selesai?

Lanjutkan ke [Bab 23 — Dictionary](23-dictionaries.html).
