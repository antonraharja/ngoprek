# 11. Variabel dan tipe — Solusi pekerjaan rumah

File solusi `.py` ada di
`exercises/11/homework/solutions/`. Penjelasan di bawah menjabarkan cara
berpikirnya.

## Soal 1 — Data karakter

**Soal.** Buat empat variabel dengan tipe yang tepat dan cetak
masing-masing dengan label.

**Cara berpikir.** Empat assignment, empat baris print. Cocokkan tipe
dengan nilai: string untuk `name`, bilangan bulat untuk `level` dan
`hit_points`, boolean untuk `alive`. Setiap label adalah teks biasa,
jadi f-string berisi label dan nama di dalam kurung kurawal sudah
cukup.

**Solusi.**

```python
name = "Keiko"
level = 7
hit_points = 95
alive = True

print(f"Name: {name}")
print(f"Level: {level}")
print(f"Hit points: {hit_points}")
print(f"Alive: {alive}")
```

Output:

```text
Name: Keiko
Level: 7
Hit points: 95
Alive: True
```

F-string mengubah boolean `True` menjadi teks `True` dengan sendirinya.
Bentuk koma dari Bab 9 juga bisa: `print("Alive:", alive)`.

**Kesalahan umum.**

- Memberi tanda kutip pada `True` atau `False`. Tanda kutip membuat
  `True` menjadi string `"True"`; tercetak sama, tapi tipenya str,
  seperti yang akan ditunjukkan `type(alive)`.
- Menulis `true` atau `false` dengan huruf kecil. Python memunculkan
  `NameError`, karena `true` bukan nama yang dikenalnya.

## Soal 2 — Pemeriksa tipe

**Soal.** Cetak tipe dari lima nilai.

**Cara berpikir.** `type(nilai)` memberi tipenya, dan `print`
menampilkannya. Taruh yang satu di dalam yang lain: `print(type(42))`.
Python menjalankan pemanggilan di dalam lebih dulu. Tidak perlu
variabel.

**Solusi.**

```python
print(type("world"))
print(type(42))
print(type(3.14))
print(type(False))
print(type(None))
```

Output:

```text
<class 'str'>
<class 'int'>
<class 'float'>
<class 'bool'>
<class 'NoneType'>
```

**Kesalahan umum.**

- Menulis `type(42)` tanpa `print`. Di dalam file, tipenya dihitung
  lalu dibuang; tidak ada yang muncul.
- Membungkus pemanggilan dengan tanda kutip: `print("type(42)")`. Itu
  mencetak teks `type(42)`. Tanpa tanda kutip, Python menjalankannya.

## Soal 3 — Ganti nama dan beri nilai baru

**Soal.** Ganti nama tiga variabel yang namanya buruk, cetak setelah
label `Before:`, beri nilai baru, lalu cetak lagi setelah label
`After:`.

**Cara berpikir.** Baca nilainya untuk tahu kegunaan setiap variabel:
`a = "Sword of Light"` adalah nama item, jadi sebut `item_name`; `12`
di dekat item kemungkinan level-nya; `True` bisa berarti "sedang
dipakai". Lalu ikuti langkahnya: cetak, beri nilai baru, cetak.

**Solusi.** Starter-nya berisi:

```python
a = "Sword of Light"
b = 12
c = True
```

Tulisan ulang yang masuk akal:

```python
item_name = "Sword of Light"
item_level = 12
is_equipped = True

print("Before:", item_name, item_level, is_equipped)

item_name = "Shield of Ages"
item_level = 5
is_equipped = False

print("After:", item_name, item_level, is_equipped)
```

Output:

```text
Before: Sword of Light 12 True
After: Shield of Ages 5 False
```

**Kesalahan umum.**

- Mengganti nama variabel di baris pertama tapi tidak di baris
  `print`. Nama lama sudah tidak ada, jadi Python memunculkan
  `NameError`.
- Memberi nama variabel dengan keyword seperti `class` atau `None`.
  Python memunculkan `SyntaxError` karena kata itu sudah punya arti.

## Tantangan — Misteri None

**Soal.** Beri sebuah variabel `None`, cetak tipenya, lalu beri string
dan cetak tipenya lagi.

**Cara berpikir.** Variabel tidak punya tipe tetap: tipenya adalah
tipe nilai yang sedang disimpannya. Jadi nama yang sama bisa
menunjukkan dua tipe berbeda di dua saat berbeda. Beri `None`, cetak
`type(treasure)`, beri `"Gold Coin"`, cetak tipenya lagi.

**Solusi.**

```python
# None is Python's way of saying "there is no value here".
# It is not the same as 0, "" or False. Give a variable the value
# None when it has no real value yet, for example a treasure that
# has not been found.

treasure = None
print("Before:", type(treasure))

treasure = "Gold Coin"
print("After:", type(treasure))
```

Output:

```text
Before: <class 'NoneType'>
After: <class 'str'>
```

Komentar di kode itu berbahasa Inggris, sama dengan file `.py`-nya.
Artinya: `None` adalah cara Python mengatakan "tidak ada nilai di
sini". `None` tidak sama dengan `0`, `""` atau `False`. Beri sebuah
variabel nilai `None` saat ia belum punya nilai yang sebenarnya,
misalnya harta karun yang belum ditemukan.

**Kesalahan umum.**

- Menulis `none` dengan huruf kecil. Python memunculkan `NameError`;
  ejaannya `None` dengan N kapital.
- Mengira `None` sama dengan `False` atau `0`. Ketiganya nilai berbeda
  dengan tipe berbeda. Bab 16 dan 17 menunjukkan di mana mereka
  berperilaku mirip.

## Selesai?

Berikutnya, [Bab 12 — String](12-strings.html) membahas lebih dalam tipe yang paling sering
kamu pakai. Lalu angka, bekerja dengan teks, input keyboard, dan
mini-proyek Bagian 3.
