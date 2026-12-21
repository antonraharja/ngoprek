# 32. Menggambar di layar: Solusi pekerjaan rumah

Setiap solusi adalah program pygame yang lengkap. Jalankan dari folder
kerja kamu dengan path dari baris `Run with:`-nya, misalnya:

```bash
python exercises/32/homework/solutions/01-flag.py
```

## Coba ini: Gambar rumah

**Cara berpikir.** Tentukan badan rumah lebih dulu, lalu letakkan
bentuk lain relatif terhadapnya. Dua pojok bawah atap ada di tepi atas
badan rumah, jadi nilai y-nya sama (280). Tepi bawah pintu adalah tepi
bawah badan rumah: `y + height` pintu sama dengan `280 + 170 = 450`.
Pintu digambar setelah badan rumah, kalau tidak badan rumah akan
menutupinya.

**Salah satu jawaban** (`exercises/32/03-house.py`):

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Scene")
clock = pygame.time.Clock()

SKY = (135, 206, 235)
GROUND = (34, 139, 34)
WALL = (139, 90, 43)
ROOF = (200, 50, 50)
DOOR = (70, 40, 20)
YELLOW = (255, 220, 0)

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    screen.fill(SKY)

    # Ground
    pygame.draw.rect(screen, GROUND, (0, 450, 800, 150))

    # House body: top-left corner (300, 280), 200 wide, 170 tall
    pygame.draw.rect(screen, WALL, (300, 280, 200, 170))

    # Roof: its two bottom corners sit on the top edge of the body (y = 280)
    pygame.draw.polygon(screen, ROOF, [(280, 280), (400, 160), (520, 280)])

    # Door: drawn after the body so it appears on top; bottom edge at y = 450
    pygame.draw.rect(screen, DOOR, (375, 370, 50, 80))

    # Sun
    pygame.draw.circle(screen, YELLOW, (700, 80), 50)

    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

**Kesalahan umum.**

- Menggambar pintu sebelum badan rumah. Pintunya ada, tetapi badan
  rumah mengecat di atasnya.
- Memberi pojok bawah atap nilai y selain 280, tepi atas badan rumah.
  y yang lebih besar dari 280 membuat atap menimpa dinding; y yang lebih
  kecil menyisakan celah antara atap dan dinding.

## Soal 1: Bendera

**Soal.** Gambar bendera dengan tiga lajur horizontal yang memenuhi
jendela.

**Cara berpikir.** Bagi tinggi jendela dengan 3. Setiap lajur
adalah persegi panjang selebar jendela di posisi y yang berbeda.

**Solusi.**

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Flag")
clock = pygame.time.Clock()

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    screen.fill((64, 64, 64))

    stripe_height = 600 // 3
    pygame.draw.rect(screen, (0, 57, 166), (0, 0, 800, stripe_height))
    pygame.draw.rect(screen, (255, 255, 255), (0, stripe_height, 800, stripe_height))
    pygame.draw.rect(screen, (255, 0, 0), (0, stripe_height * 2, 800, stripe_height))

    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

Tiga warna apa pun bisa dipakai. Posisi y setiap lajur adalah
`stripe_height` dikali nomornya (0, 1, 2). Latarnya abu-abu tua supaya
lajur putih terlihat; dengan latar putih, lajur tengah akan terlihat
seperti celah.

**Kesalahan umum.**

- Menulis langsung posisi pixel seperti `0, 200, 400` dan bukan
  menghitungnya dari `600 // 3`. Menghitung dari satu angka berarti
  cukup satu perubahan kalau tingginya berubah.

## Soal 2: Papan sasaran

**Soal.** Tiga lingkaran dengan titik tengah yang sama, warnanya
berselang-seling.

**Cara berpikir.** Gambar lingkaran terbesar lebih dulu, lalu yang
sedang di atasnya, lalu yang terkecil. Semuanya punya titik tengah yang
sama. Radius yang berbeda di sekitar titik tengah yang sama membentuk
cincin.

**Solusi.**

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Target")
clock = pygame.time.Clock()

cx, cy = 400, 300   # center

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    screen.fill((200, 200, 200))

    pygame.draw.circle(screen, (220, 0, 0),     (cx, cy), 150)
    pygame.draw.circle(screen, (255, 255, 255), (cx, cy), 100)
    pygame.draw.circle(screen, (220, 0, 0),     (cx, cy), 50)

    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

**Kesalahan umum.**

- Menggambar yang terkecil lebih dulu. Lingkaran terbesar akan mengecat
  di atas lingkaran yang lebih kecil, sehingga hanya tersisa satu
  lingkaran penuh. Gambar dari belakang ke depan.

## Soal 3: Grid

**Soal.** Grid 4x4 berisi sel bergaris tepi, memakai nested loop.

**Cara berpikir.** Bagi jendela menjadi 4 kolom yang sama dan 4
baris yang sama. Pojok kiri atas setiap sel ada di
`(col * cell_w, row * cell_h)`.

**Solusi.**

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Grid")
clock = pygame.time.Clock()

cols = 4
rows = 4
cell_w = 800 // cols
cell_h = 600 // rows

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    screen.fill((30, 30, 30))

    for row in range(rows):
        for col in range(cols):
            x = col * cell_w
            y = row * cell_h
            pygame.draw.rect(screen, (180, 180, 180), (x, y, cell_w, cell_h), 2)

    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

Argumen thickness `2` hanya menggambar garis tepinya. Kalau diatur ke
`0`, setiap sel akan terisi penuh.

**Kesalahan umum.**

- Memakai `range(1, 5)` dan bukan `range(4)`. Keduanya memberikan empat
  nilai, tetapi dengan `range(1, 5)` sel pertama mulai di `1 * cell_w`,
  sehingga kolom kiri dan baris atas hilang dan yang terakhir berada di
  luar jendela. `range(4)` mulai dari 0, dan `0 * cell_w` adalah tepi
  kiri.

## Tantangan: Papan catur

**Soal.** Papan catur 8x8 dengan `(row + col) % 2 == 0` berwarna terang
dan sisanya gelap.

**Cara berpikir.** Strukturnya sama dengan grid, tetapi warna
isinya bergantung pada `(row + col) % 2`. Pakai persegi panjang penuh
(thickness 0).

**Solusi.**

```python
import pygame

pygame.init()
SIZE = 600
screen = pygame.display.set_mode((SIZE, SIZE))
pygame.display.set_caption("Chessboard")
clock = pygame.time.Clock()

LIGHT = (240, 217, 181)
DARK  = (181, 136, 99)
CELLS = 8
cell = SIZE // CELLS

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    screen.fill((0, 0, 0))

    for row in range(CELLS):
        for col in range(CELLS):
            color = LIGHT if (row + col) % 2 == 0 else DARK
            x = col * cell
            y = row * cell
            pygame.draw.rect(screen, color, (x, y, cell, cell))

    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

Jendela persegi 600x600 dibagi 8 memberikan sel tepat 75 pixel
(`600 // 8` adalah 75 tanpa sisa). `LIGHT if ... else DARK` adalah
conditional expression dari Bab 17.

**Kesalahan umum.**

- Memakai jendela yang bukan persegi (misalnya 800x600).
  `800 // 8` adalah 100 dan `600 // 8` adalah 75, jadi selnya berbentuk persegi
  panjang, bukan persegi. Pakai jendela persegi atau pakai `cell_w` dan
  `cell_h` yang terpisah.

## Selesai?

[Bab 33](33-events-and-input.html) menambahkan input keyboard dan mouse supaya program bisa
bereaksi terhadap apa yang dilakukan pemain.
