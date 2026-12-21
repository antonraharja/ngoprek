# Mini-proyek Bagian 6: Pertempuran Monster

Proyek Bagian 6 yang kedua adalah pertarungan bergiliran yang kecil: dua
instance dari kelas yang sama, masing-masing dengan health-nya sendiri,
bergantian sampai salah satu jatuh. Proyek ini memakai kelas dan method
(bab 26 sampai 30), loop `while`, dan sedikit keacakan dari
`random.randint` (Bab 13).

## Apa yang dibangun

Program yang, saat dijalankan:

1. Mendefinisikan kelas `Monster` dengan nama, hit points, dan kekuatan
   serangan.
2. Membuat dua monster, Hero dan Goblin, masing-masing dengan angkanya
   sendiri. `finished.py` memakai Hero dengan HP 30 dan serangan 8, dan
   Goblin dengan HP 25 dan serangan 6.
3. Loop: selama keduanya hidup, yang pertama memukul yang kedua, lalu,
   kalau masih berdiri, yang kedua membalas. Setiap pukulan memberi
   kerusakan acak dari `1` sampai kekuatan serangan si penyerang.
4. Berhenti ketika HP salah satu monster mencapai `0`, dan mencetak
   pemenangnya.

Sebagian output dari satu kali jalan terlihat seperti ini. Angkanya acak,
jadi hasilnya berbeda setiap kali dijalankan:

Output:

```text
-- Round 3 --
Hero hits Goblin for 6. Goblin has 14 HP left.
Goblin hits Hero for 5. Hero has 19 HP left.
```

dan baris-baris terakhirnya:

Output:

```text
-- Round 6 --
Hero hits Goblin for 4. Goblin has 0 HP left.
Hero wins!
```

## Bahan untuk membangunnya

Kelas `Monster` membutuhkan:

- `__init__(self, name, hp, attack)`: menyimpan ketiga attribute.
- `is_alive(self)`: mengembalikan `True` selama `hp > 0`.
- `take_damage(self, amount)`: menurunkan `hp` sebesar `amount`, tidak
  pernah di bawah `0`.
- `hit(self, other)`: memilih `random.randint(1, self.attack)` sebagai
  kerusakan, memanggil `other.take_damage(damage)`, dan mencetak hasilnya.

`hit` tidak mengubah `other.hp` sendiri. Ia meminta monster lain menerima
kerusakannya, dan `take_damage` memastikan HP tidak pernah di bawah `0`.
Itulah aturan dari Bab 30: data sebuah objek diubah lewat method-nya
sendiri.

Pertarungannya adalah loop `while` yang berjalan selama keduanya hidup;
pemeriksaan pemenang sesudahnya cukup satu `if`.

## File

Kedua versi ada di `projects/05a-monster-battle/`:

- `starter.py`: komentar `# TODO` untuk kelas, kedua monster, loop, dan
  hasilnya. File ini bisa dijalankan apa adanya, tapi tidak mencetak apa
  pun sampai kamu menambahkan kode.
- `finished.py`: versi yang sudah jadi untuk dibandingkan sesudahnya.

Jalankan starter dari folder kerjamu:

```bash
python projects/05a-monster-battle/starter.py
```

## Petunjuk

- Kerusakan acak berarti setiap kali dijalankan hasilnya berbeda, tapi pertarungannya
  selalu berakhir: setiap pukulan menurunkan HP setidaknya `1`, dan HP
  tidak pernah naik lagi.
- Biarkan monster kedua membalas hanya `if goblin.is_alive()`, agar
  monster yang baru saja pingsan tidak dapat pukulan gratis.
- Hitung ronde di variabel bernama `round_number`, bukan `round`. `round`
  adalah fungsi bawaan (Bab 13), dan nama itu akan menutupinya.
- Cetak nomor ronde di awal setiap putaran loop, lalu tambahkan `1` di
  akhirnya.

## Tantangan yang lebih besar (tidak wajib)

- **Hero dengan ramuan.** Jadikan `Hero` kelas anak dari `Monster`
  (Bab 29) dengan satu attribute tambahan, `potions`, dan method untuk
  meminum satu:

  ```python
  class Hero(Monster):
      def __init__(self, name, hp, attack, potions):
          super().__init__(name, hp, attack)
          self.potions = potions

      def drink_potion(self):
          if self.potions > 0 and self.hp > 0:
              self.potions = self.potions - 1
              self.hp = self.hp + 10
              print(f"{self.name} drinks a potion. {self.name} has {self.hp} HP.")
  ```

  Buat hero-nya dengan `Hero("Hero", 30, 8, 2)`. Di dalam loop, biarkan
  hero meminum ramuan alih-alih menyerang saat HP-nya di bawah `10`.
  `is_alive`, `take_damage`, dan `hit` semuanya bekerja pada `Hero` tanpa
  diubah, karena diwariskan.
- **Sebuah regu.** Taruh tiga monster dalam list (Bab 28). Setiap ronde,
  setiap monster yang masih hidup memukul monster hidup berikutnya di
  list, dan yang terakhir memukul yang pertama. Monster yang pingsan tidak
  menyerang dan tidak diserang. Buat list baru berisi monster yang hidup di
  awal setiap ronde, dan berhenti saat hanya satu yang tersisa.
- **Critical hit.** Satu dari lima kali (`random.randint(1, 5) == 1`),
  gandakan kerusakannya dan cetak `Critical!`.

Tidak satu pun dari ini diwajibkan untuk menyelesaikan proyek.

## Selesai?

Ketika dua monster bertarung sampai akhir dan pemenang yang tepat
diumumkan, Bagian 6 selesai. Lanjutkan ke
[Bab 31 — Dari Python ke pygame](31-from-python-to-pygame.html), awal
Bagian 7.
