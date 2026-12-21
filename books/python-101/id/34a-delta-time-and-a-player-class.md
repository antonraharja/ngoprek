# 34a. Delta time dan kelas Player

Bab 34 menggerakkan benda sejumlah pixel **per frame**. Halaman ini
membuat kecepatannya sama di setiap komputer dan memasukkan data dan
kode pemain ke dalam sebuah kelas.

## Masalah dengan pixel per frame

`clock.tick(60)` membuat loop berjalan *paling banyak* 60 kali per
detik. Komputer yang lambat, atau yang sedang sibuk, mungkin hanya
sanggup 30. Maka semua yang bergerak 4 pixel per frame bergerak 120
pixel per detik, bukan 240: seluruh game berjalan dalam gerak lambat.

Kamu bisa melihatnya sendiri: di `exercises/34/03-touch-block.py`, ubah
`clock.tick(60)` menjadi `clock.tick(30)` lalu jalankan. Kotak bergerak
dengan setengah kecepatan.

## Delta time

Solusinya adalah mengukur berapa lama setiap frame berlangsung dan
bergerak sejauh **kecepatan x waktu**. `clock.tick(60)` mengembalikan
jumlah milidetik sejak pemanggilan sebelumnya. Dibagi 1000, itu adalah
panjang frame dalam detik, yang disebut **delta time** atau `dt` (delta
berarti "perubahan"; di sini, perubahan waktu).

Ini `exercises/34/04-delta-time.py`. Program ini mencetak `dt` untuk
lima frame pertama:

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Delta time")
clock = pygame.time.Clock()

frame = 0
running = True
while running:
    dt = clock.tick(60) / 1000   # seconds since the last frame
    frame += 1
    if frame <= 5:
        print(dt)

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    screen.fill((30, 30, 30))
    pygame.display.flip()

pygame.quit()
```

Jalankan:

```bash
python exercises/34/04-delta-time.py
```

Output:

```text
0.016
0.016
0.017
0.016
0.016
```

Setiap frame berlangsung sekitar 16 milidetik, karena 1 / 60 adalah
0.0166... detik. Angka kamu mungkin sedikit berbeda.

`clock.tick` sekarang ada di **awal** loop, jadi `dt` sudah siap sebelum
langkah update memakainya. Loop tetap berjalan 60 frame per detik.

::: note
Di Windows, menyeret jendela lewat title bar-nya menghentikan loop
sementara. Saat kamu melepasnya, `dt` berikutnya sepanjang jeda itu, dan
semuanya melompat maju. Satu baris tepat setelah `clock.tick`,
`dt = min(dt, 0.05)`, membatasi `dt` paling banyak 0.05 detik, jadi
pemain tidak bisa melompat lebih dari satu langkah kecil.
:::

Dengan `dt`, kecepatan dinyatakan dalam **pixel per detik**:

```python
speed = 300                 # pixels per second
x += speed * dt
```

Pada 60 fps, `dt` sekitar 0.0167 dan langkahnya 5 pixel. Pada 30 fps,
`dt` sekitar 0.033 dan langkahnya 10 pixel. Bagaimanapun, objek
bergerak 300 pixel dalam satu detik.

`speed * dt` hampir tidak pernah bilangan bulat (300 x 0.017 = 5.1).
Itu masalah untuk `Rect`.

### Rect menyimpan bilangan bulat

`Rect` hanya menyimpan bilangan bulat. Desimal yang kamu berikan hilang.
Ini `exercises/34/02-whole-numbers.py`:

```python
import pygame

rect = pygame.Rect(100, 100, 40, 40)
rect.x += 0.5
print(rect.x)
rect.x += 0.5
print(rect.x)
rect.x += 2.7
print(rect.x)

# A plain variable keeps the decimals
x = 100
x += 0.5
x += 0.5
x += 2.7
print(x)
print(round(x))
```

Di Windows (pygame-ce) program ini mencetak ini setelah banner.

Output:

```text
100
100
102
103.7
104
```

Di Ubuntu (pygame 2.6.1) program ini mencetak ini setelah peringatan dan
banner.

Output:

```text
101
102
105
103.7
104
```

Kedua versi membuang desimal dengan cara yang berbeda:

- pygame-ce **memotong** desimalnya: 100.5 menjadi 100, dan 102.7
  menjadi 102. Menambahkan 0.5 dua kali membuat rect tetap di
  tempatnya, jadi kecepatan 0.5 pixel per frame tidak pernah
  menggerakkan `Rect` sama sekali.
- pygame di Ubuntu **membulatkan** ke bilangan bulat terdekat: 100.5
  menjadi 101, 101.5 menjadi 102, dan 104.7 menjadi 105. Kecepatan 0.5
  yang sama menggerakkan rect satu pixel penuh setiap frame, dua kali
  lebih cepat dari seharusnya.

Keduanya tidak tepat. Variabel biasa `x` menyimpan semua desimal dan
berakhir di 103.7, dan `round(x)` memberi 104 di kedua sistem.

::: warn
Kalau sebuah posisi bisa punya desimal, simpan di variabel kamu sendiri,
yang menyimpan desimal, lalu salin ke `Rect` setiap frame dengan
`rect.x = round(x)` dan `rect.y = round(y)`.
:::

Jadi pemain menyimpan posisinya di variabelnya sendiri `x` dan `y` dan
menyalinnya ke rect dengan `round()` di setiap frame.

## Kelas Player

Sekarang pemain punya posisi yang tepat, kecepatan, rect dan warna,
ditambah kode untuk menggerakkan dan menggambarnya. Bagian 6 menunjukkan
bagaimana sebuah kelas menyatukan data dan kode yang memakainya.
`exercises/34/05-player-class.py`:

```python
import pygame


class Player:
    def __init__(self, x, y):
        self.x = x              # exact position, can have decimals
        self.y = y
        self.speed = 300        # pixels per second
        self.rect = pygame.Rect(round(x), round(y), 40, 40)
        self.color = (80, 160, 255)

    def update(self, dt, keys, area):
        if keys[pygame.K_LEFT]:
            self.x -= self.speed * dt
        if keys[pygame.K_RIGHT]:
            self.x += self.speed * dt
        if keys[pygame.K_UP]:
            self.y -= self.speed * dt
        if keys[pygame.K_DOWN]:
            self.y += self.speed * dt
        self.rect.x = round(self.x)
        self.rect.y = round(self.y)
        # Keep the player inside area, and copy the fixed position back
        if not area.contains(self.rect):
            self.rect.clamp_ip(area)
            self.x = self.rect.x
            self.y = self.rect.y

    def draw(self, surface):
        pygame.draw.rect(surface, self.color, self.rect)


pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Player class")
clock = pygame.time.Clock()

player = Player(380, 280)

running = True
while running:
    dt = clock.tick(60) / 1000   # seconds since the last frame

    # 1. Events
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    # 2. Update
    keys = pygame.key.get_pressed()
    player.update(dt, keys, screen.get_rect())

    # 3. Draw
    screen.fill((30, 30, 30))
    player.draw(screen)

    # 4. Show
    pygame.display.flip()

pygame.quit()
```

Jalankan:

```bash
python exercises/34/05-player-class.py
```

Cara kerjanya:

- `self.x` dan `self.y` adalah posisi yang tepat, dengan desimal.
  `self.rect` adalah salinannya dalam bilangan bulat, dipakai untuk
  menggambar dan, nanti, untuk tabrakan.
- `update` menggerakkan `self.x` dan `self.y` sejauh `self.speed * dt`,
  lalu menyalinnya ke rect.
- `area.contains(self.rect)` bernilai `True` ketika rect seluruhnya
  berada di dalam `area`. Kalau tidak, `clamp_ip` memindahkan rect ke
  dalam, dan posisi yang sudah diperbaiki disalin kembali ke `self.x`
  dan `self.y`. Tanpa salinan itu, `self.x` akan terus melewati tepi dan
  frame berikutnya akan menempatkan rect di luar lagi.
- Game loop sekarang pendek: membaca `dt`, memberikannya ke
  `player.update`, dan memanggil `player.draw`. Pemain kedua cukup tiga
  baris lagi (membuat, update, menggambar), bukan dua puluh.

::: try-this
Di `exercises/34/05-player-class.py`, ubah `clock.tick(60)` menjadi
`clock.tick(20)` lalu jalankan. Tahan satu tombol panah: pemain
menyeberangi jendela dalam waktu yang sama seperti sebelumnya, tetapi
gerakannya terlihat kurang halus, karena frame-nya lebih sedikit. Lalu
coba `self.speed = 600`: sekarang pemain menyeberangi jendela dalam
setengah waktunya. Kembalikan kedua nilai itu setelah selesai.
:::

## Pekerjaan Rumah

::: homework
### Soal 1: Bola dengan delta time

Buka `exercises/34/homework/05-dt-ball.py`. Bola bergerak 240 pixel per
detik di sumbu x dan 160 di sumbu y. Simpan posisinya di `x` dan `y`,
salin ke rect dengan `round()` di setiap frame, dan buat bola memantul
dari keempat tepi.

### Soal 2: Kelas Ball

Buka `exercises/34/homework/06-ball-class.py`. Tulis kelas `Ball`
dengan `__init__(self, x, y, vx, vy, color)`, method
`update(self, dt)` yang menggerakkan dan memantulkan bola, dan method
`draw(self, surface)`. `x`, `y` adalah titik tengahnya; pakai radius
20. Masukkan tiga bola ke sebuah list lalu update dan
gambar masing-masing di setiap frame.

### Tantangan: Lari cepat

Buka `exercises/34/homework/07-sprint.py`. Selama tombol Shift kiri
(`pygame.K_LSHIFT`) ditahan, pemain bergerak dua kali kecepatannya dan
punya warna berbeda. Saat Shift dilepas, kecepatan dan warnanya kembali
normal. Ubah hanya kelas `Player`.
:::

Buntu atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](34a-delta-time-and-a-player-class-solutions.html).

Berikutnya [Bab 35](35-score-and-text.html): teks, skor, dan menang atau
kalah.
