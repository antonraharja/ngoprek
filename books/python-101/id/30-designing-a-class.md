# 30. Merancang kelas kecil

Kamu bisa membuat kelas, membuat banyak instance, dan memakai inheritance.
Bab terakhir Bagian 6 ini hampir tidak menambah sintaks baru. Isinya
tentang merancang kelas yang aman dan mudah dipakai. Ide utamanya punya
nama panjang, **enkapsulasi** (encapsulation), tapi sebenarnya sederhana.

## Biarkan method menjaga datanya

Enkapsulasi berarti menjaga data objek tetap valid dengan mengubahnya
hanya lewat method objek itu sendiri. Kode lain meminta objek melakukan
sesuatu; kode lain tidak masuk dan mengubah attribute-nya langsung.

Ini sebuah rekening bank. Saldonya tidak boleh negatif, dan setoran harus
berupa jumlah positif. Method-nya memeriksa aturan itu:

```python
class Account:
    def __init__(self, owner):
        self.owner = owner
        self._balance = 0

    def deposit(self, amount):
        if amount > 0:
            self._balance = self._balance + amount
            return True
        return False

    def withdraw(self, amount):
        if amount > 0 and amount <= self._balance:
            self._balance = self._balance - amount
            return True
        return False

    def get_balance(self):
        return self._balance


acc = Account("Keiko")
acc.deposit(100)
acc.withdraw(30)
print(acc.get_balance())

print(acc.withdraw(1000))
print(acc.get_balance())
```

Output:

```text
70
False
70
```

`deposit` dan `withdraw` mengembalikan `True` saat berhasil dan `False`
saat menolak, jadi pemanggilnya tahu apa yang terjadi. Penarikan yang ditolak membiarkan
saldo tetap `70`.

Selama setiap perubahan lewat method yang memeriksa dulu, rekening itu
tidak bisa masuk ke keadaan yang mustahil.

## Garis bawah: "pakai method-nya"

Saldo disimpan di `self._balance`, bukan `self.balance`. Nama yang diawali
satu garis bawah adalah tanda bagi programmer lain: *ini urusan dalam;
jangan dipakai dari luar kelas, pakai method-nya*. Bab 25 memakai
kebiasaan yang sama untuk fungsi pembantu di dalam module.

Python tidak memaksakannya. `acc._balance = -500` tetap berjalan dan
melanggar aturannya. Garis bawah hanya membuat kesalahannya mudah
terlihat: kode di luar kelas yang menulis `._sesuatu` sedang melanggar
kesepakatan.

`owner` tidak memakai garis bawah. Membacanya dari luar, seperti
`print(acc.owner)`, tidak masalah.

## Sisi publik yang kecil

Bayangkan kelas punya dua sisi:

- Sisi **dalam**: attribute seperti `_balance`, dan logika pembantu apa
  pun. Detail yang bisa berubah nanti.
- Sisi **luar**: method yang dipanggil kode lain. Di sini: `deposit`,
  `withdraw`, dan `get_balance`.

Jaga sisi luar tetap kecil dan jelas. Orang yang memakai `Account` butuh
tiga method dan tidak perlu tahu cara saldonya disimpan. Kalau nanti kamu
menyimpannya dalam sen, sebagai bilangan bulat, hanya sisi dalam yang
berubah; setiap program yang memakai ketiga method itu tetap berjalan.

## Nama: kata kerja untuk method, kata benda untuk attribute

Method *melakukan* sesuatu, jadi beri nama dengan kata kerja: `deposit`,
`withdraw`, `move`, `attack`, `reset`. Attribute *menyimpan* sesuatu, jadi
beri nama dengan kata benda: `balance`, `name`, `hp`. `acc.withdraw(30)`
terbaca seperti perintah, dan memang itu perintah.

Jangan pakai nama fungsi bawaan, seperti `max`, `min`, `sum`, `list`, atau
`round`, untuk variabel atau parameter. Parameter bernama `max` menutupi
fungsi `max()` di dalam method itu. Tulis `max_hp` atau `limit`. Nama
method berbeda: `door.open()` tidak masalah, karena dipanggil lewat
objeknya dan tidak menutupi fungsi bawaan `open()`.

::: try-this
Buka `exercises/30/01-account.py`. Tambahkan method `can_afford(amount)`
yang mengembalikan `True` jika saldo setidaknya `amount`, tanpa
mengubahnya. Pakai di dalam `if` sebelum penarikan.
:::

## Tiga pertanyaan untuk setiap kelas

Saat merancang kelas, tanyakan:

1. **Apa yang diketahuinya?** Attribute-nya: rekening tahu pemilik dan
   saldonya.
2. **Apa yang bisa dilakukannya?** Method-nya: setor, tarik, laporkan
   saldo.
3. **Apa yang harus selalu benar?** Aturan yang dijaga method-nya: saldo
   tidak pernah negatif.

Jawab ketiganya sebelum menulis kode, dan sebagian besar kelasnya akan
mengikuti.

## Pekerjaan Rumah

File pekerjaan rumah: `exercises/30/homework/`. Simpan keadaan yang
berubah di attribute yang diawali garis bawah.

::: homework
### Soal 1 — Pintu terkunci

Buka `exercises/30/homework/01-door.py`. Rancang `Door` yang dimulai
dalam keadaan tertutup dan terkunci, dengan kode rahasia. `unlock(code)`
membuka kuncinya hanya dengan kode yang benar; `lock()` menguncinya, tapi
hanya jika tertutup; `open()` membukanya hanya jika tidak terkunci;
`close()` menutupnya; `is_open()` melaporkan keadaannya. Method yang bisa
menolak mengembalikan `True` atau `False`. Aturan yang dijaga: pintu yang
terkunci tidak pernah terbuka.

### Soal 2 — Health yang dibatasi

Buka `exercises/30/homework/02-health.py`. Rancang kelas `Health` dengan
`max_hp`. `heal(n)` menaikkan health tapi tidak pernah di atas `max_hp`;
`damage(n)` menurunkannya tapi tidak pernah di bawah `0`; `get()`
membacanya. Keduanya mengabaikan `n` yang negatif. Aturan yang dijaga:
health tetap di antara `0` dan `max_hp`.

### Soal 3 — Saklar lampu

Buka `exercises/30/homework/03-switch.py`. Rancang `Switch` yang menyala
atau mati. `toggle()` membaliknya, `is_on()` melaporkan keadaannya. Mulai
dalam keadaan mati, toggle beberapa kali, dan cetak keadaannya setelah
setiap toggle.

### Tantangan — Stack yang dijaga

Buka `exercises/30/homework/04-stack.py`. Rancang ulang `Stack` dari
Bab 26 agar tidak bisa crash: `pop()` dan `peek()` pada stack kosong
mengembalikan `None` alih-alih memunculkan `IndexError`. Simpan list-nya
di `_items` dan tambahkan method `is_empty()`. Tunjukkan cara kerjanya,
termasuk `pop` pada stack kosong.
:::

Buntu atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](30-designing-a-class-solutions.html).
