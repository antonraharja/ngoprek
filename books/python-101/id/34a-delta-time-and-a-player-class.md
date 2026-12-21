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
setengah lebih lambat.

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
0.0166... detik. Angkamu mungkin sedikit berbeda.

`clock.tick` sekarang ada di **awal** loop, jadi `dt` sudah siap sebelum
langkah update memakainya. Loop tetap berjalan 60 frame per detik.

Dengan `dt`, kecepatan dinyatakan dalam **pixel per detik**:

```python
speed = 300                 # pixels per second
x += speed * dt
```

Pada 60 fps, `dt` sekitar 0.0167 dan langkahnya 5 pixel. Pada 30 fps,
`dt` sekitar 0.033 dan langkahnya 10 pixel. Bagaimanapun, objek
bergerak 300 pixel dalam satu detik.

`speed * dt` hampir tidak pernah bilangan bulat (300 x 0.017 = 5.1).
`Rect` akan kehilangan desimalnya (Bab 34), jadi simpan posisi di
variabelmu sendiri `x` dan `y` dan salin ke rect dengan `round()` di
setiap frame.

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
  `player.update`, dan memanggil `player.draw`. Pemain kedua cukup satu
  baris lagi, `player2 = Player(100, 100)`, bukan dua puluh.

::: try-this
Di `exercises/34/05-player-class.py`, ubah `clock.tick(60)` menjadi
`clock.tick(20)` lalu jalankan. Tahan satu tombol panah: pemain
menyeberangi jendela dalam waktu yang sama seperti sebelumnya, tetapi
gerakannya terlihat kurang halus, karena frame-nya lebih sedikit. Lalu
coba `self.speed = 600`. Kembalikan kedua nilai itu setelah selesai.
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
`draw(self, surface)`. Masukkan tiga bola ke sebuah list lalu update dan
gambar masing-masing di setiap frame.

### Tantangan: Lari cepat

Buka `exercises/34/homework/07-sprint.py`. Selama tombol Shift kiri
(`pygame.K_LSHIFT`) ditahan, pemain bergerak dua kali kecepatannya dan
punya warna berbeda. Ubah hanya kelas `Player`.
:::

Buntu atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](34a-delta-time-and-a-player-class-solutions.html).

Berikutnya [Bab 35](35-score-and-text.html): teks, skor, dan menang atau
kalah.
