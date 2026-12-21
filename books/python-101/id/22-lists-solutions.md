# 22. List — Solusi Pekerjaan Rumah

File solusi `.py` ada di `exercises/22/homework/solutions/`.

## Soal 1 — Game favorit

**Soal.** Cetak daftar bernomor berisi lima game dengan `enumerate`.

**Cara berpikir.** `enumerate(games, 1)` memberikan sebuah nomor,
mulai dari 1, dan game-nya di setiap putaran loop. Unpack keduanya ke
dua variabel loop dan cetak dalam bentuk `1. Minecraft`.

**Solusi.**

```python
games = ["Minecraft", "Roblox", "Terraria", "Stardew Valley", "Hades"]

for number, name in enumerate(games, 1):
    print(f"{number}. {name}")
```

Output:

```text
1. Minecraft
2. Roblox
3. Terraria
4. Stardew Valley
5. Hades
```

**Kesalahan umum.**

- Tidak menulis `1` sehingga hasilnya `0. Minecraft`. `enumerate`
  menghitung dari 0 kecuali kamu memberinya angka awal.
- Menukar variabel loop: `for name, number in ...` mencetak
  `Minecraft. 1`. `enumerate` memberikan nomornya lebih dulu.

## Soal 2 — Sisipkan dan hapus

**Soal.** Lima perubahan pada list, dengan mencetak list di awal dan
setelah setiap perubahan.

**Cara berpikir.** Setiap langkah adalah satu pemanggilan method atau
satu `del`. Pilih alatnya berdasarkan apa yang kamu tahu: ujung list
(`append`, `pop()`), sebuah posisi (`insert`, `pop(i)`), atau sebuah
nilai (`remove`). Cetak setelah setiap langkah supaya setiap perubahan
terlihat.

**Solusi.**

```python
fruits = ["apple", "banana", "cherry"]
print("Start:          ", fruits)

fruits.append("date")
print("After append:   ", fruits)

fruits.insert(0, "apricot")
print("After insert 0: ", fruits)

fruits.pop()
print("After pop:      ", fruits)

fruits.pop(1)
print("After pop 1:    ", fruits)

fruits.remove("cherry")
print("After remove:   ", fruits)
```

Output:

```text
Start:           ['apple', 'banana', 'cherry']
After append:    ['apple', 'banana', 'cherry', 'date']
After insert 0:  ['apricot', 'apple', 'banana', 'cherry', 'date']
After pop:       ['apricot', 'apple', 'banana', 'cherry']
After pop 1:     ['apricot', 'banana', 'cherry']
After remove:    ['apricot', 'banana']
```

Langkah 4 menghapus `apple`, bukan `banana`: setelah insert, `apple`
ada di posisi 1.

**Kesalahan umum.**

- Menghitung posisi dari list awal. Setiap insert atau penghapusan
  menggeser item-item sesudahnya, jadi baca posisinya dari list
  seperti isinya *sekarang*.
- Menulis `fruits.remove(1)` untuk menghapus posisi 1. `remove`
  menerima nilai, jadi baris ini mencari item yang sama dengan angka
  `1` dan berhenti dengan `ValueError`. Pakai `pop(1)` atau
  `del fruits[1]`.

## Tantangan — Daftar tamu

**Soal.** Buat list tamu tanpa nama berulang dan tanpa nama yang tidak
diundang, lalu hapus satu tamu.

**Cara berpikir.** Mulai dengan `guests = []`. Untuk setiap nama di
daftar permintaan ada dua pertanyaan: apakah nama itu sudah ada di
`guests`, dan apakah ada di `not_invited`? Append hanya jika jawaban
keduanya tidak, yaitu
`name not in guests and name not in not_invited`. Saat `Keiko` muncul
kedua kalinya, ia sudah ada di `guests`, jadi dilewati.

**Solusi.**

```python
requests = ["Keiko", "Budi", "Sari", "Keiko", "Rina", "Budi", "Tono"]
not_invited = ["Rina"]

guests = []
for name in requests:
    if name not in guests and name not in not_invited:
        guests.append(name)

print(guests)

guests.remove("Budi")
print(guests)
print("Guests:", len(guests))
```

Output:

```text
['Keiko', 'Budi', 'Sari', 'Tono']
['Keiko', 'Sari', 'Tono']
Guests: 3
```

**Kesalahan umum.**

- Memakai `or` sebagai ganti `and`. `name not in guests or name not in
  not_invited` bernilai true untuk `Rina` saat pertama kali (ia belum
  ada di `guests`), jadi ia ikut ditambahkan.
- Membuat `guests = []` di dalam loop. List-nya dikosongkan di setiap
  putaran, dan hanya nama terakhir yang tersisa.

## Selesai?

Lanjutkan ke [Bab 22a — Lebih lanjut tentang list](22a-more-about-lists.html).
