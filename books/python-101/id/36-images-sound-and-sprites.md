# 36. Gambar, suara, dan game state

Kotak dan lingkaran sudah cukup supaya game berjalan. Bab ini membuatnya
terlihat dan terdengar seperti game sungguhan: gambar dari file, efek
suara, dan layar seperti layar judul dan layar game over. Bab 36a
menambahkan kelas sprite milik pygame.

## Gambar dari file

File gambar dimuat ke sebuah Surface, jenis objek yang sama dengan
`screen` dan teks yang sudah dirender. Lalu kamu blit gambar itu seperti
teks.

Folder `exercises/36/` berisi tiga file kecil untuk bab ini:
`player.png` (40x40 pixel), `coin.png` (30x30) dan `coin.wav` (suara
pendek). Kalau kamu sudah meng-unzip `python-101-files.zip` di Bab 6,
file-file itu sudah ada di folder kerjamu. Kamu juga bisa membuat gambar
sendiri di program gambar apa pun lalu menyimpannya sebagai PNG; buat
gambarnya kecil, sekitar 40x40 pixel, seperti pemain.

```python
coin_image = pygame.image.load("exercises/36/coin.png").convert_alpha()
```

- `pygame.image.load(path)` membaca file dan mengembalikan sebuah Surface.
- `.convert_alpha()` mengembalikan salinan dalam format pixel jendela,
  yang jauh lebih cepat di-blit, dan tetap menjaga bagian gambar yang
  transparan: sudut-sudut di sekitar koin yang bulat tembus pandang,
  bukan hitam. Ini hanya bisa dipakai setelah `pygame.display.set_mode`,
  jadi muat gambar setelah jendela terbuka.

Muat setiap gambar **sekali**, sebelum game loop, sama seperti font.
Membaca file 60 kali per detik itu lambat.

### Di mana pygame mencari file-nya

Path `"exercises/36/coin.png"` dihitung dari folder tempat terminal
berada, bukan dari folder file `.py`. Buku ini menjalankan semuanya dari
folder kerja, jadi path-nya diawali `exercises/`. Kalau dijalankan dari
tempat lain, file-nya tidak ditemukan. Kalau dijalankan dari dalam folder
`exercises`, program berhenti seperti ini:

Output:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/36/01-images.py", line 43, in <module>
    player_image = pygame.image.load("exercises/36/player.png").convert_alpha()
                   ~~~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^
FileNotFoundError: No file 'exercises/36/player.png' found in working directory '/home/keiko/Workspace/Python/exercises'.
```

Baris terakhir menyebutkan folder tempat pygame mencari. Buka terminal di
folder kerja (di VS Code, buka folder kerja dengan
**File → Open Folder...**) dan jalankan perintahnya dari sana. Path
memakai `/` di Windows maupun Ubuntu.

### Menggambar sebuah gambar

`blit` menggambar gambar dengan sudut kiri atasnya di sebuah posisi.
Untuk menempatkannya berdasarkan titik tengahnya, atau untuk menguji
tabrakan, pakai rect milik gambar itu:

```python
coin_rect = coin_image.get_rect(center=(400, 300))
screen.blit(coin_image, coin_rect)
```

`exercises/36/01-images.py` menggambar dua koin dan gambar pemain yang
digerakkan dengan tombol panah. Kelas `Player`-nya sama dengan yang di
Bab 34a, dengan gambar sebagai ganti kotak berwarna:

```python
import pygame


class Player:
    def __init__(self, image, x, y):
        self.image = image
        self.rect = image.get_rect(center=(x, y))
        self.x = self.rect.x    # exact position, can have decimals
        self.y = self.rect.y
        self.speed = 300        # pixels per second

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
        surface.blit(self.image, self.rect)


pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Images")
clock = pygame.time.Clock()

# Load after set_mode: convert_alpha needs the window to exist
player_image = pygame.image.load("exercises/36/player.png").convert_alpha()
coin_image = pygame.image.load("exercises/36/coin.png").convert_alpha()

player = Player(player_image, 400, 300)

running = True
while running:
    dt = clock.tick(60) / 1000

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    keys = pygame.key.get_pressed()
    player.update(dt, keys, screen.get_rect())

    screen.fill((30, 30, 30))
    screen.blit(coin_image, (100, 100))
    screen.blit(coin_image, (200, 100))
    player.draw(screen)
    pygame.display.flip()

pygame.quit()
```

Jalankan:

```bash
python exercises/36/01-images.py
```

Rect-nya berasal dari `image.get_rect(...)`, jadi ukurannya sama dengan
gambar (40x40) dan tabrakan sesuai dengan yang dilihat pemain.

## Suara

`pygame.mixer` memutar suara. `pygame.init()` menyalakannya. File suara
dimuat sekali ke sebuah objek `Sound`, dan `.play()` memutarnya. Program
tidak menunggu: suara diputar sementara game loop terus berjalan, dan
beberapa suara bisa diputar bersamaan.

Ini `exercises/36/02-sound.py`:

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((400, 300))
pygame.display.set_caption("Sound")
clock = pygame.time.Clock()

coin_sound = pygame.mixer.Sound("exercises/36/coin.wav")

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.KEYDOWN:
            if event.key == pygame.K_SPACE:
                coin_sound.play()

    screen.fill((30, 30, 30))
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

Jalankan, lalu tekan Space:

```bash
python exercises/36/02-sound.py
```

File WAV dan OGG bisa dipakai di kedua versi pygame; pakai format itu
untuk efek suara. Kalau komputer tidak punya perangkat suara yang
berfungsi, `pygame.init()` tidak bisa menyalakan mixer, dan pembuatan
`Sound` menghentikan program dengan
`pygame.error: mixer not initialized`.

## Game state

Game sungguhan punya lebih dari satu layar: layar judul, game-nya
sendiri, dan layar game over. Masing-masing adalah sebuah **state**.
Simpan state saat ini di sebuah variabel, sebagai string, dan biarkan
state itu menentukan apa yang dilakukan event, apa yang di-update, dan
apa yang digambar:

```flowchart
N t oval 0 1 "title"
N p oval 1 1 "play"
N g oval 2 1 "game_over"
E t p label=Space
E p g label=time_up
E g t label=Space route=back
```

`exercises/36/03-game-states.py` adalah game kecil dengan tiga state
ini. Selama bermain, setiap tekanan spasi menambah satu poin, selama
5 detik.

```python
import pygame

WIDTH = 800
HEIGHT = 600
ROUND_TIME = 5          # seconds


def draw_centered(surface, font, text, y):
    image = font.render(text, True, (255, 255, 255))
    surface.blit(image, image.get_rect(center=(WIDTH // 2, y)))


pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Game states")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 48)

state = "title"
score = 0
time_left = 0.0

running = True
while running:
    dt = clock.tick(60) / 1000

    # 1. Events: what a key does depends on the state
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.KEYDOWN and event.key == pygame.K_SPACE:
            if state == "title":
                score = 0
                time_left = ROUND_TIME
                state = "play"
            elif state == "play":
                score += 1
            elif state == "game_over":
                state = "title"

    # 2. Update: only the play state changes anything
    if state == "play":
        time_left -= dt
        if time_left <= 0:
            state = "game_over"

    # 3. Draw: each state has its own screen
    screen.fill((20, 20, 40))
    if state == "title":
        draw_centered(screen, font, "Space Race", 250)
        draw_centered(screen, font, "Press Space to start", 330)
    elif state == "play":
        draw_centered(screen, font, f"Press Space! Score: {score}", 250)
        draw_centered(screen, font, f"Time: {time_left:.1f}", 330)
    elif state == "game_over":
        draw_centered(screen, font, f"Game over. Score: {score}", 250)
        draw_centered(screen, font, "Press Space for the title", 330)

    # 4. Show
    pygame.display.flip()

pygame.quit()
```

Jalankan:

```bash
python exercises/36/03-game-states.py
```

Cara kerjanya:

- Satu game loop berjalan sepanjang waktu. Pergantian state cukup satu
  penugasan, misalnya `state = "play"`. Loop tetap membaca event di
  setiap state, jadi tombol X selalu berfungsi.
- Memulai ronde mengatur nilai-nilai ronde (`score`, `time_left`)
  sebelum `state = "play"`. Ronde baru dimulai bersih, tanpa menjalankan
  ulang program.
- `draw_centered` adalah fungsi kecil yang merender satu baris teks dan
  mem-blit-nya di tengah pada ketinggian `y`. Enam baris teks
  memakainya.
- `{time_left:.1f}` menampilkan waktu dengan satu angka desimal
  (Bab 12).

::: try-this
Di `exercises/36/03-game-states.py`, ubah `ROUND_TIME = 5` menjadi
`ROUND_TIME = 10` dan mainkan satu ronde.
:::

::: try-this
Di file yang sama, buat Escape di layar judul mengakhiri program, dan
hanya di sana.
:::

## Pekerjaan Rumah

::: homework
### Soal 1: Deretan koin

Buka `exercises/36/homework/01-coin-row.py`. Muat `coin.png` sekali.
Gambar koin itu 10 kali berderet di dekat bagian atas jendela, dengan
jarak 10 pixel antar koin. Pakai `coin_image.get_width()` untuk
menghitung langkahnya.

### Soal 2: Suara klik dan koin

Buka `exercises/36/homework/02-click-sound.py`. Setiap klik kiri memutar
`coin.wav` dan meninggalkan koin yang titik tengahnya di posisi mouse
saat itu. Simpan posisi-posisi klik di sebuah list dan gambar koin di
setiap posisi.

### Tantangan: Jeda

Buka `exercises/36/homework/03-pause.py`, salinan contoh game state.
Tambahkan state `"paused"`: selama bermain, P menjeda game; saat dijeda,
P kembali ke permainan. Saat dijeda, waktu tidak berkurang, Space tidak
menambah skor, dan layar menampilkan `Paused` dan `Press P to go on`.
:::

Buntu atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](36-images-sound-and-sprites-solutions.html).

Lalu lanjut ke [Bab 36a](36a-sprites-and-groups.html): sprite dan
group.
