# 28. Banyak objek bersama

Bab 26 dan 27 bekerja dengan satu atau dua objek sekaligus. Game punya
banyak: regu karakter, gerombolan musuh, lapangan penuh koin. Bab ini
menggabungkan kelas (Bab 26) dan list (Bab 22) menjadi pola sehari-hari
berupa *list berisi objek*. Bab ini juga menunjukkan cara menghapus objek
dari list dengan aman, dan bagaimana satu objek bisa memegang objek lain.

## Kelas untuk dibuat banyak

Kelas `Critter` kecil dengan dua method:

```python
class Critter:
    def __init__(self, name, energy):
        self.name = name
        self.energy = energy

    def play(self):
        self.energy = self.energy - 1
        print(f"{self.name} plays. Energy: {self.energy}")

    def is_tired(self):
        return self.energy <= 0
```

## Taruh objek dalam list

Setiap pemanggilan `Critter(...)` mengembalikan instance baru. Simpan
beberapa dalam list, seperti nilai lainnya:

```python
critters = [
    Critter("Spark", 3),
    Critter("Bolt", 2),
    Critter("Nova", 1),
]
```

`critters` adalah list biasa. Yang baru: setiap item adalah objek dengan
attribute dan method-nya sendiri.

## Loop dan panggil method pada setiap objek

Telusuri list dengan loop `for` dan panggil method pada setiap objek.
Masing-masing bekerja pada datanya sendiri:

```python
for c in critters:
    c.play()
```

Output:

```text
Spark plays. Energy: 2
Bolt plays. Energy: 1
Nova plays. Energy: 0
```

Satu loop, tiga objek, tiga energi terpisah. Simpan sekumpulan objek,
kerjakan sebagai kelompok, dan biarkan setiap objek mencatat dirinya
sendiri.

::: try-this
Buka `exercises/28/01-critters.py`. File itu membuat list-nya dan menyuruh
setiap critter bermain sekali. Tambahkan loop kedua agar masing-masing
bermain lagi, dan perhatikan energinya turun.
:::

## Menghitung objek

Setiap pola loop dari Bab 20 bekerja pada list berisi objek. Hitung berapa
critter yang lelah setelah satu ronde di atas:

```python
tired = 0
for c in critters:
    if c.is_tired():
        tired = tired + 1
print(f"Tired critters: {tired}")
```

Output:

```text
Tired critters: 1
```

`if` memanggil method, `c.is_tired()`, alih-alih menguji nilai biasa,
tapi pola menghitungnya sama.

## Menambah objek

`append` (Bab 22) menambahkan objek ke list, sama seperti angka:

```python
critters.append(Critter("Zip", 5))
print(len(critters))
```

Output:

```text
4
```

## Menghapus objek: jebakan loop

Dalam game, objek terus-menerus pergi: musuh dikalahkan, koin diambil.
Kode yang paling jelas terlihat benar tapi salah. Di sini dua critter yang
lelah ada di awal list:

```python
critters = [Critter("Spark", 0), Critter("Bolt", 0), Critter("Nova", 2)]
for c in critters:
    if c.is_tired():
        critters.remove(c)
print([c.name for c in critters])
```

Output:

```text
['Bolt', 'Nova']
```

Baris terakhir membuat list berisi nama-nama dengan list comprehension
(Bab 24). Bolt lelah tapi masih ada di list. Loop menelusuri list berdasarkan
posisi. Di putaran pertama ia melihat posisi 0, Spark, lalu menghapusnya.
Semuanya bergeser maju satu tempat: Bolt kini di posisi 0, Nova di 1.
Putaran kedua melihat posisi 1, yaitu Nova, jadi Bolt terlewat. Python
tidak menampilkan error; hasilnya hanya salah.

Aturannya: jangan menghapus item dari list selagi loop `for` menelusuri
list yang sama. Ada dua cara yang aman.

**Buat list baru** berisi objek yang dipertahankan, lalu pakai sebagai
pengganti list lama (Bab 24):

```python
awake = []
for c in critters:
    if not c.is_tired():
        awake.append(c)
critters = awake
```

Sama, dalam satu baris, dengan comprehension dari Bab 24:

```python
critters = [c for c in critters if not c.is_tired()]
```

**Loop pada salinan.** `critters[:]` (Bab 22a) adalah salinan list. Loop
menelusuri salinannya, jadi menghapus dari list asli tidak mengganggunya:

```python
for c in critters[:]:
    if c.is_tired():
        critters.remove(c)
```

Keduanya menghasilkan `['Nova']`. Membuat list baru adalah pilihan yang
biasa di game.

::: try-this
Buka `exercises/28/02-remove-tired.py` dan jalankan. File itu menjalankan
loop yang salah dan kedua perbaikannya. Tambahkan critter keempat, `Zip`,
dengan energi `0`, di akhir `make_critters()`, lalu periksa bagian mana
yang masih memberi jawaban benar.
:::

## Satu objek memegang objek lain

Attribute sebuah objek bisa berupa list berisi objek lain. Sebuah `Team`
memiliki critter-nya:

```python
class Team:
    def __init__(self, name):
        self.name = name
        self.critters = []

    def add(self, critter):
        self.critters.append(critter)

    def play_all(self):
        for c in self.critters:
            c.play()

    def remove_tired(self):
        awake = []
        for c in self.critters:
            if not c.is_tired():
                awake.append(c)
        self.critters = awake

    def size(self):
        return len(self.critters)


team = Team("Sparks")
team.add(Critter("Spark", 3))
team.add(Critter("Bolt", 2))
team.add(Critter("Nova", 1))

team.play_all()
team.remove_tired()
print(f"{team.name} has {team.size()} critters left.")
```

Output:

```text
Spark plays. Energy: 2
Bolt plays. Energy: 1
Nova plays. Energy: 0
Sparks has 2 critters left.
```

Ini disebut **komposisi**: objek besar dibangun dari objek yang lebih
kecil. Sebuah tim *punya* critter; inventaris *punya* item; level game
*punya* musuh dan koin. Bagian program lainnya berbicara dengan `Team`, dan
`Team` mengurus list-nya. List-nya dibuat di `__init__`, jadi setiap tim
mendapat miliknya sendiri (Bab 27).

::: try-this
Buka `exercises/28/03-team.py`. Tambahkan method `rest_all(self)` yang
menambah `2` ke energi setiap critter. Panggil sebelum `remove_tired()`
dan periksa berapa critter yang tersisa.
:::

## Pekerjaan Rumah

File pekerjaan rumah ada di `exercises/28/homework/`. Setiap starter punya
kelas `Hero` kecil dengan `name`, `hp`, dan `max_hp` di bagian atas.

::: homework
### Soal 1 — Regu pahlawan

Buka `exercises/28/homework/01-party.py`. Buat list berisi tiga pahlawan
dengan nama dan hit points berbeda, lalu loop ke seluruh list dan cetak
nama dan HP masing-masing di barisnya sendiri.

### Soal 2 — Total HP

Buka `exercises/28/homework/02-total-hp.py`. Buat regu yang sama, pakai
pola akumulasi untuk menjumlahkan HP semua pahlawan, lalu cetak total tim.

### Soal 3 — Siapa yang terluka?

Buka `exercises/28/homework/03-who-is-hurt.py`. Buat regu, turunkan `hp`
satu pahlawan agar ada yang terluka, lalu loop ke seluruh regu dan cetak
setiap pahlawan yang `hp`-nya di bawah `max_hp`.

### Soal 4 — Pahlawan terkuat

Buka `exercises/28/homework/04-strongest.py`. Loop ke seluruh regu dan
cetak nama pahlawan dengan HP terbanyak. Ingat pahlawan terbaik sejauh
ini, dan ganti saat kamu menemukan yang lebih kuat.

### Tantangan — Kelas Party

Buka `exercises/28/homework/05-party-class.py`. Buat kelas `Party` yang
memiliki list berisi pahlawan, dengan `add(hero)`, `total_hp()`,
`remove_fallen()` (menghapus setiap pahlawan yang `hp`-nya `0`), dan
`names()`. Tambahkan empat pahlawan, jadikan HP dua pahlawan pertama di
list `0`, lalu hapus yang gugur dan cetak nama-nama dan total HP-nya.
:::

Buntu atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](28-many-objects-solutions.html).
