# 28. Banyak objek bersama — Solusi pekerjaan rumah

File solusi ada di `exercises/28/homework/solutions/`. Setiap file dimulai
dengan kelas `Hero` yang disediakan:

```python
class Hero:
    def __init__(self, name, hp):
        self.name = name
        self.hp = hp
        self.max_hp = hp
```

Setiap blok kode di bawah ini ditaruh di bawah kelas itu.

## Soal 1 — Regu pahlawan

**Soal.** Buat list berisi tiga pahlawan dan cetak masing-masing.

**Cara berpikir.** Setiap pemanggilan `Hero(...)` membuat satu objek, dan
list bisa memegang objek seperti nilai lainnya. Loop `for` lalu memberimu
satu pahlawan per putaran di variabel loop, dan kamu membaca attribute-nya
dengan titik.

**Solusi.**

```python
party = [
    Hero("Ada", 100),
    Hero("Ben", 80),
    Hero("Cara", 120),
]

for h in party:
    print(f"{h.name}: {h.hp} HP")
```

Output:

```text
Ada: 100 HP
Ben: 80 HP
Cara: 120 HP
```

**Kesalahan umum.**

- Mencetak `h` alih-alih `h.name` dan `h.hp`. `Hero` tidak punya
  `__str__`, jadi yang tercetak `<__main__.Hero object at 0x...>` (Bab 26).
- Menulis `Hero` alih-alih `h` di dalam loop. `Hero.name` bertanya pada
  kelas, yang tidak punya `name`; setiap objek punya miliknya sendiri.

## Soal 2 — Total HP

**Soal.** Jumlahkan HP semua pahlawan.

**Cara berpikir.** Ini pola akumulasi dari Bab 20: mulai total dari `0`,
dan tambahkan satu nilai per putaran loop. Nilainya berupa attribute,
`h.hp`, bukan angka biasa.

**Solusi.**

```python
party = [Hero("Ada", 100), Hero("Ben", 80), Hero("Cara", 120)]

total = 0
for h in party:
    total = total + h.hp
print(f"Team HP: {total}")
```

Output:

```text
Team HP: 300
```

**Kesalahan umum.**

- Menaruh `total = 0` di dalam loop. Nilainya diulang dari nol di setiap
  putaran, dan hasilnya hanya HP pahlawan terakhir.
- Menulis `sum(party)`. `sum` menjumlahkan angka, sedangkan list-nya
  berisi pahlawan, jadi Python memunculkan `TypeError`.

## Soal 3 — Siapa yang terluka?

**Soal.** Cetak setiap pahlawan yang `hp`-nya di bawah `max_hp`.

**Cara berpikir.** Di awal setiap pahlawan punya `hp == max_hp`, jadi ubah
satu dulu. `party[1]` adalah objek pahlawan kedua, dan `party[1].hp = 30`
mengubah attribute-nya. Lalu loop membandingkan dua attribute dari objek
yang sama.

**Solusi.**

```python
party = [Hero("Ada", 100), Hero("Ben", 80), Hero("Cara", 120)]
party[1].hp = 30

for h in party:
    if h.hp < h.max_hp:
        print(f"{h.name} is hurt.")
```

Output:

```text
Ben is hurt.
```

**Kesalahan umum.**

- Menulis `party[1] = 30`. Itu mengganti seluruh pahlawan di list dengan
  angka `30`, dan loop lalu gagal dengan
  `AttributeError: 'int' object has no attribute 'hp'`.

## Soal 4 — Pahlawan terkuat

**Soal.** Cari pahlawan dengan HP terbanyak.

**Cara berpikir.** Akumulasi nilai maksimum: simpan pahlawan terbaik
sejauh ini di sebuah variabel, dan ganti setiap kali muncul yang lebih
kuat. Mulai dari pahlawan pertama, supaya selalu ada pembanding. Ingat
seluruh pahlawannya, bukan hanya HP-nya, agar kamu bisa mencetak namanya.

**Solusi.**

```python
party = [Hero("Ada", 100), Hero("Ben", 80), Hero("Cara", 120)]

strongest = party[0]
for h in party:
    if h.hp > strongest.hp:
        strongest = h
print(f"Strongest: {strongest.name}")
```

Output:

```text
Strongest: Cara
```

**Kesalahan umum.**

- Memulai `strongest` dari `None` tapi tidak menulis tes
  `strongest is None or` dari Bab 20. Di putaran pertama `strongest.hp`
  memunculkan `AttributeError: 'NoneType' object has no attribute 'hp'`.
- Hanya menyimpan angka tertinggi, `best = h.hp`. Kamu tahu HP-nya, tapi
  tidak tahu milik siapa.

## Tantangan — Kelas Party

**Soal.** Kelas `Party` yang memiliki pahlawannya dan bisa menghapus yang
gugur.

**Cara berpikir.** Ini komposisi: `Party` punya list berisi pahlawan,
dibuat di `__init__` agar setiap regu punya miliknya sendiri. Setiap
method adalah salah satu loop yang sudah kamu tulis, kini bekerja pada
`self.heroes`. `remove_fallen` tidak boleh menghapus selagi loop, jadi ia
membuat list baru berisi pahlawan yang masih berdiri dan menyimpannya di
`self.heroes`.

**Solusi.**

```python
class Party:
    def __init__(self):
        self.heroes = []

    def add(self, hero):
        self.heroes.append(hero)

    def total_hp(self):
        total = 0
        for h in self.heroes:
            total = total + h.hp
        return total

    def remove_fallen(self):
        standing = []
        for h in self.heroes:
            if h.hp > 0:
                standing.append(h)
        self.heroes = standing

    def names(self):
        result = []
        for h in self.heroes:
            result.append(h.name)
        return result


party = Party()
party.add(Hero("Ada", 100))
party.add(Hero("Ben", 80))
party.add(Hero("Cara", 120))
party.add(Hero("Dev", 60))

party.heroes[0].hp = 0
party.heroes[1].hp = 0

party.remove_fallen()
print(party.names())
print(party.total_hp())
```

Output:

```text
['Cara', 'Dev']
180
```

**Kesalahan umum.**

- Memakai `self.heroes.remove(h)` di dalam `for h in self.heroes`. Dengan
  Ada dan Ben sama-sama `0` dan bersebelahan, Ben terlewat dan tetap di
  regu (Bab 28, "Menghapus objek: jebakan loop").
- Membuat `standing` tapi lupa `self.heroes = standing`. List barunya
  dibuang saat method selesai.
- Menulis `heroes = []` di badan kelas alih-alih `self.heroes = []` di
  `__init__`. Semua regu lalu berbagi satu list (Bab 27).

## Selesai?

Kamu bisa mengelola sekumpulan objek, menghapus sebagian dengan aman, dan
membangun objek dari objek lain. Selanjutnya, **Inheritance** membiarkan
satu kelas dibangun di atas kelas lain, sehingga kode yang sama cukup
ditulis sekali.
