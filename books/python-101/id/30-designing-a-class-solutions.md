# 30. Merancang kelas kecil — Solusi pekerjaan rumah

File solusi `.py` ada di `exercises/30/homework/solutions/`.

## Soal 1 — Pintu terkunci

**Soal.** `Door` yang tidak pernah terbuka selagi terkunci.

**Cara berpikir.** Jawab tiga pertanyaan dulu. Pintu *tahu* kodenya,
apakah terkunci, dan apakah terbuka: tiga attribute. Pintu *bisa* membuka
kunci, mengunci, membuka, menutup, dan melapor. Aturannya "terkunci berarti
tertutup". Dua method bisa melanggarnya: `open` (membuka pintu yang
terkunci) dan `lock` (mengunci pintu yang terbuka). Jadi keduanya memeriksa
dulu dan mengembalikan `False` saat menolak. Semuanya dimulai tertutup dan
terkunci, yang sudah sesuai aturan.

**Solusi.**

```python
class Door:
    def __init__(self, code):
        self._code = code
        self._locked = True
        self._open = False

    def unlock(self, code):
        if code == self._code:
            self._locked = False
            return True
        return False

    def lock(self):
        if self._open:
            return False
        self._locked = True
        return True

    def open(self):
        if self._locked:
            return False
        self._open = True
        return True

    def close(self):
        self._open = False

    def is_open(self):
        return self._open


door = Door("1234")
print(door.open())
print(door.unlock("0000"))
print(door.unlock("1234"))
print(door.open())
print(door.lock())
door.close()
print(door.lock())
print(door.is_open())
```

Output:

```text
False
False
True
True
False
True
False
```

Baris demi baris: membuka saat terkunci ditolak, kode yang salah ditolak,
kode yang benar berhasil, pintu terbuka, mengunci saat terbuka ditolak,
dan setelah ditutup, mengunci berhasil, dan pintunya tetap tertutup.

**Kesalahan umum.**

- Membiarkan `lock()` mengunci pintu yang terbuka. Objeknya lalu bilang
  terkunci sekaligus terbuka, yang dilarang aturan.
- Menyimpan keadaan terbuka/tertutup di attribute bernama `open`.
  Attribute `self.open` lalu menutupi method `open` pada objek itu, dan
  `door.open()` gagal dengan `TypeError: 'bool' object is not callable`.
  Pakai `_open` untuk attribute-nya.

## Soal 2 — Health yang dibatasi

**Soal.** Health yang selalu tetap di antara `0` dan `max_hp`.

**Cara berpikir.** Setiap perubahan lewat `heal` atau `damage`, jadi
masing-masing memeriksa batasnya setelah mengubah nilai. Keduanya
mengabaikan `n` negatif: `heal(-500)` kalau tidak dicegah akan menurunkan
health di bawah `0` tanpa pernah melewati pemeriksaan di `damage`.
Parameternya bernama `max_hp`, bukan `max`, agar fungsi bawaan `max()`
tetap bisa dipakai.

**Solusi.**

```python
class Health:
    def __init__(self, max_hp):
        self.max_hp = max_hp
        self._hp = max_hp

    def heal(self, n):
        if n < 0:
            return
        self._hp = self._hp + n
        if self._hp > self.max_hp:
            self._hp = self.max_hp

    def damage(self, n):
        if n < 0:
            return
        self._hp = self._hp - n
        if self._hp < 0:
            self._hp = 0

    def get(self):
        return self._hp


h = Health(100)
h.damage(30)
print(h.get())
h.heal(1000)
print(h.get())
h.damage(9999)
print(h.get())
```

Output:

```text
70
100
0
```

**Kesalahan umum.**

- Memeriksa batas sebelum mengubah nilai, bukan sesudahnya. Pemeriksaannya
  lalu menguji nilai lama, dan health masih bisa melewati `max_hp`.
- Menamai parameternya `max`. Di sini itu berjalan, tapi di dalam
  `__init__` nama `max` tidak lagi berarti fungsi bawaan.

## Soal 3 — Saklar lampu

**Soal.** Saklar yang dibalik `toggle()` antara menyala dan mati.

**Cara berpikir.** Saklar tahu satu hal, apakah ia menyala: sebuah
boolean. Membalik boolean adalah `not` (Bab 17): `not False` adalah
`True`, dan `not True` adalah `False`. Jadi `toggle` cukup satu baris, dan
tidak perlu `if`.

**Solusi.**

```python
class Switch:
    def __init__(self):
        self._on = False

    def toggle(self):
        self._on = not self._on

    def is_on(self):
        return self._on


s = Switch()
print(s.is_on())
s.toggle()
print(s.is_on())
s.toggle()
print(s.is_on())
```

Output:

```text
False
True
False
```

**Kesalahan umum.**

- Menulis `self._on = True` di `toggle`. Saklarnya lalu menyala tapi
  tidak pernah mati lagi.
- Menulis `not self._on` saja, tanpa `self._on =` di depannya. Itu
  menghitung nilai yang dibalik lalu membuangnya.

## Tantangan — Stack yang dijaga

**Soal.** `Stack` dari Bab 26, dirancang ulang agar `pop()` dan `peek()`
tidak pernah crash.

**Cara berpikir.** `list.pop()` pada list kosong memunculkan
`IndexError`, begitu juga `self._items[-1]`. Aturan yang dijaga adalah
"tidak pernah crash", jadi kedua method memeriksa stack kosong lebih dulu
dan mengembalikan `None`. Pemeriksaan itu dibutuhkan dua kali, jadi ia
menjadi method sendiri, `is_empty()`, yang juga bisa dipakai kode dari
luar.

**Solusi.**

```python
class Stack:
    def __init__(self):
        self._items = []

    def push(self, v):
        self._items.append(v)

    def is_empty(self):
        return len(self._items) == 0

    def pop(self):
        if self.is_empty():
            return None
        return self._items.pop()

    def peek(self):
        if self.is_empty():
            return None
        return self._items[-1]

    def size(self):
        return len(self._items)


s = Stack()
s.push("a")
s.push("b")
print(s.pop())
print(s.pop())
print(s.pop())
print(s.peek())
print(s.size())
```

Output:

```text
b
a
None
None
0
```

**Kesalahan umum.**

- Menjaga `pop` tapi lupa `peek`. `peek()` pada stack kosong tetap
  memunculkan `IndexError: list index out of range`.
- Menulis `if self.is_empty:` tanpa kurung. Method tanpa kurung tidak
  dipanggil; method-nya sendiri dianggap benar, jadi `pop` selalu
  mengembalikan `None`.

## Selesai?

Itulah akhir Bagian 6. Kamu bisa membuat kelas, membuat banyak instance,
memakai inheritance, meng-override, dan merancang kelas yang menjaga
datanya sendiri. Bagian 6 punya dua mini-proyek: Inventaris dan
Pertempuran Monster, keduanya dibangun dari objek-objek yang bekerja sama.
