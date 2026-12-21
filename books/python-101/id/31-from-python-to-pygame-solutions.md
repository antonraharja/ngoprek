# 31. Dari Python ke pygame: Solusi pekerjaan rumah

Untuk menjalankan sebuah solusi, buka terminal di folder kerja kamu dan jalankan `python` dengan path dari baris `Run with:` di bagian atas file, misalnya:

```bash
python exercises/31/homework/solutions/01-window-size.py
```

Jendela terbuka; tutup dengan tombol X.

## Soal 1: Ukuran jendela yang berbeda

**Soal.** Buka jendela 1024x768 dengan caption `"Big Window"`.

**Cara berpikir.** Hanya dua baris yang berubah dari program
minimal: tuple di `set_mode` dan string di `set_caption`.

**Solusi.**

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((1024, 768))
pygame.display.set_caption("Big Window")
clock = pygame.time.Clock()

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    screen.fill((0, 0, 0))
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

**Kesalahan umum.**

- Menulis `set_mode(1024, 768)` tanpa tuple di dalamnya. `set_mode`
  menerima satu argumen, yaitu tuple `(width, height)`, bukan dua angka
  terpisah.

## Soal 2: Warna latar

**Soal.** Isi latar dengan warna yang bukan hitam.

**Cara berpikir.** `screen.fill` menerima tuple `(R, G, B)`.
Setiap komponen bernilai dari 0 sampai 255. Coba-coba nilainya sampai
kamu menemukan warna yang kamu suka.

**Solusi** (latar biru navy gelap):

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Colored Background")
clock = pygame.time.Clock()

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    screen.fill((30, 30, 80))   # dark navy
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

Beberapa warna untuk dicoba: `(200, 100, 50)` oranye bata, `(0, 128, 0)`
hijau, `(128, 0, 128)` ungu.

**Kesalahan umum.**

- Memberikan tiga argumen terpisah: `screen.fill(30, 30, 80)`.
  Argumennya harus satu tuple.

## Soal 3: Dua fill

**Soal.** Panggil `screen.fill` dua kali (merah, lalu biru) sebelum
`flip()`. Amati hasilnya dan jelaskan dalam sebuah komentar.

**Cara berpikir.** `screen.fill` menimpa seluruh kanvas. Panggilan
kedua menimpa apa yang dicat oleh panggilan pertama. Hanya warna kedua
yang terlihat saat `flip()` menampilkan frame.

**Solusi.**

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Two Fills")
clock = pygame.time.Clock()

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    screen.fill((255, 0, 0))   # paint red...
    screen.fill((0, 0, 255))   # ...then overwrite with blue
    # Result: the window is blue.
    # The red fill is never shown because flip() has not been called yet.
    # The second fill replaces every pixel the first fill set.
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

**Ide utama.** Menggambar terjadi di gambar tersembunyi. Tidak ada yang
berubah di mata pemain sampai `flip()` dipanggil. Kedua fill terjadi
sebelum `flip()`, jadi hanya gambar terakhir, yang biru, yang
ditampilkan.

**Kesalahan umum.**

- Mengira akan muncul campuran dua warna, atau kilatan merah. `fill`
  mengecat setiap pixel, dan gambar merah tidak pernah ditampilkan.

## Tantangan: Jendela yang mengecil

**Soal.** Mulai 500x500. Setiap kali tombol spasi ditekan, jendela
mengecil 50 di setiap dimensi, minimal 100x100.

**Cara berpikir.** Simpan ukuran saat ini di variabel. Saat
`K_SPACE`, kurangi keduanya dengan 50, batasi di 100, lalu panggil
`pygame.display.set_mode` lagi dengan ukuran baru.

**Solusi.**

```python
import pygame

pygame.init()
width = 500
height = 500
screen = pygame.display.set_mode((width, height))
pygame.display.set_caption("Shrinking Window")
clock = pygame.time.Clock()

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.KEYDOWN:
            if event.key == pygame.K_SPACE:
                width = max(100, width - 50)
                height = max(100, height - 50)
                screen = pygame.display.set_mode((width, height))

    screen.fill((50, 50, 50))
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

`max(100, width - 50)` memberikan angka yang lebih besar dari keduanya,
jadi ukurannya tidak pernah di bawah 100. `set_mode` mengembalikan
Surface layar, jadi menyimpan ulang ke `screen` membuat kodenya jelas.

**Kesalahan umum.**

- Tidak menyimpan nilai kembalian `set_mode` ke `screen`. Selalu simpan
  Surface yang dikembalikan `set_mode` dan gambar di Surface itu.
- Menulis `width - 50` tanpa `max`. Setelah delapan kali tekan ukurannya
  mencapai 100, lalu 50, lalu 0, dan `set_mode((0, 0))` membuka jendela
  sebesar layar; satu tekan lagi memberi -50 dan program berhenti dengan
  `pygame.error: Cannot set negative sized display mode`.
- Memakai `pygame.KEYUP` dan bukan `pygame.KEYDOWN`. `KEYDOWN` terjadi
  sekali saat tombol ditekan; `KEYUP` terjadi sekali saat tombol
  dilepas. Keduanya bisa dipakai di sini, tetapi `KEYDOWN` adalah
  pilihan yang wajar untuk aksi sekali jalan.

## Selesai?

[Bab 32](32-drawing-on-screen.html) menggambar bentuk dan warna di dalam game loop.
