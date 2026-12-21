# 36a. Sprite dan group

Setiap objek game sejauh ini adalah kelas dengan gambar atau bentuk,
sebuah rect, dan method `update` serta `draw`. pygame punya kelas untuk
persis hal ini: **sprite** dan **group**. Halaman ini memakainya, lalu
menunjukkan apa yang datang setelah buku ini.

## Sprite

**Sprite** adalah objek game yang punya gambar dan posisi. pygame punya
kelas untuk itu, `pygame.sprite.Sprite`. Kelasmu menjadi kelas anak dari
kelas itu (pewarisan, Bab 29), dan `__init__`-nya memanggil
`super().__init__()` lebih dulu, lalu mengatur dua attribute yang
diharapkan pygame:

- `self.image`: Surface yang digambar.
- `self.rect`: tempat menggambarnya, sekaligus kotak yang dipakai untuk
  tabrakan.

```python
class Coin(pygame.sprite.Sprite):
    def __init__(self, image, x, y):
        super().__init__()
        self.image = image
        self.rect = image.get_rect(center=(x, y))
```

`super().__init__()` menjalankan persiapan `Sprite` yang membuat group
bisa melacak sprite tersebut. Tanpa itu, menambahkan sprite ke group
menghentikan program dengan `AttributeError: 'Coin' object has no attribute
'_Sprite__g'`, pesan error yang tidak menyebutkan apa yang kurang.

## Group

**Group** (`pygame.sprite.Group`) adalah wadah untuk sprite, seperti list
dengan method khusus game:

| Kode                         | Fungsinya                                             |
|------------------------------|-------------------------------------------------------|
| `coins = pygame.sprite.Group()` | group kosong                                       |
| `coins.add(coin)`            | memasukkan sprite ke group                            |
| `coins.draw(screen)`         | mem-blit `image` setiap sprite di `rect`-nya          |
| `coins.update(dt)`           | memanggil `update(dt)` pada setiap sprite di group    |
| `len(coins)`                 | jumlah sprite di dalam group                          |
| `coin.kill()`                | menghapus sprite itu dari setiap group tempatnya berada |
| `coins.sprites()`            | list berisi sprite-sprite-nya, aman ditelusuri dengan loop sambil memanggil `kill()` |

Dengan group, game loop tidak lagi butuh loop `for` untuk menggambar atau
meng-update setiap objek, dan menghapus objek cukup satu panggilan,
`kill()`. Itu menggantikan cara membuat list baru tanpa item yang
dihapus.

## Tabrakan dengan group

```python
caught = pygame.sprite.spritecollide(player, coins, True)
```

`spritecollide(sprite, group, dokill)` mengembalikan list berisi sprite
di `group` yang rect-nya bersentuhan dengan `sprite.rect`. Dengan `True`
sebagai argumen ketiga, sprite-sprite itu juga dihapus dari group.
Dengan `False`, sprite-sprite itu tetap ada.

## Contoh: koin berjatuhan

`exercises/36/04-falling-coins.py` menjatuhkan koin dari bagian atas
jendela. Pemain menangkapnya di bagian bawah dengan tombol panah; setiap
tangkapan menambah satu poin dan memutar suara. Koin yang jatuh keluar
dari jendela menghapus dirinya sendiri dengan `kill()`.

```python
import random

import pygame

WIDTH = 800
HEIGHT = 600


class Player(pygame.sprite.Sprite):
    def __init__(self, image):
        super().__init__()
        self.image = image
        self.rect = image.get_rect(midbottom=(WIDTH // 2, HEIGHT - 10))
        self.x = self.rect.x    # exact position, can have decimals
        self.speed = 400        # pixels per second

    def update(self, dt, keys):
        if keys[pygame.K_LEFT]:
            self.x -= self.speed * dt
        if keys[pygame.K_RIGHT]:
            self.x += self.speed * dt
        # Stay inside the window
        if self.x < 0:
            self.x = 0
        if self.x > WIDTH - self.rect.width:
            self.x = WIDTH - self.rect.width
        self.rect.x = round(self.x)


class FallingCoin(pygame.sprite.Sprite):
    def __init__(self, image):
        super().__init__()
        self.image = image
        self.rect = image.get_rect()
        self.rect.x = random.randint(0, WIDTH - self.rect.width)
        self.rect.bottom = 0            # start just above the window
        self.y = self.rect.y
        self.speed = random.randint(100, 250)

    def update(self, dt):
        self.y += self.speed * dt
        self.rect.y = round(self.y)
        if self.rect.top > HEIGHT:
            self.kill()                 # fell out of the window: remove it


pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Falling coins")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 36)

player_image = pygame.image.load("exercises/36/player.png").convert_alpha()
coin_image = pygame.image.load("exercises/36/coin.png").convert_alpha()
coin_sound = pygame.mixer.Sound("exercises/36/coin.wav")

player = Player(player_image)
players = pygame.sprite.Group(player)
coins = pygame.sprite.Group()

score = 0
spawn_timer = 0.0       # seconds until the next coin

running = True
while running:
    dt = clock.tick(60) / 1000

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    # A new coin every 0.6 seconds
    spawn_timer -= dt
    if spawn_timer <= 0:
        coins.add(FallingCoin(coin_image))
        spawn_timer = 0.6

    keys = pygame.key.get_pressed()
    player.update(dt, keys)
    coins.update(dt)

    # Coins that touch the player: removed from the group, one point each
    caught = pygame.sprite.spritecollide(player, coins, True)
    for coin in caught:
        score += 1
        coin_sound.play()

    screen.fill((20, 20, 40))
    coins.draw(screen)
    players.draw(screen)
    text = font.render(f"Score: {score}   Coins falling: {len(coins)}", True, (255, 255, 255))
    screen.blit(text, (10, 10))
    pygame.display.flip()

pygame.quit()
```

Jalankan:

```bash
python exercises/36/04-falling-coins.py
```

Cara kerjanya:

- `Player` dan `FallingCoin` sama-sama kelas anak dari `Sprite`.
  Masing-masing menyimpan posisi pasti dengan desimal (`self.x` atau
  `self.y`) dan menyalinnya ke rect-nya, seperti di Bab 34a.
- `coins.update(dt)` memanggil `update(dt)` pada setiap koin.
  `player.update` dipanggil langsung, karena juga butuh `keys`.
- `players = pygame.sprite.Group(player)` adalah group berisi satu
  sprite, jadi pemain digambar dengan `players.draw(screen)` seperti
  koin-koinnya.
- `spawn_timer` menghitung mundur dengan `dt`. Saat mencapai 0, koin
  baru ditambahkan dan timer mulai lagi dari 0.6 detik.
- `len(coins)` di layar menunjukkan bahwa koin benar-benar keluar dari
  group: angkanya tetap kecil berapa lama pun kamu bermain.

::: try-this
Di `exercises/36/04-falling-coins.py`, ubah `spawn_timer = 0.6` menjadi
`0.2` dan kecepatan koin menjadi `random.randint(300, 500)`. Lalu ubah
`spritecollide(player, coins, True)` menjadi `False` dan perhatikan skor
saat kamu menangkap koin. Kembalikan nilai-nilainya setelah selesai.
:::

## Selanjutnya ke mana

Kamu sudah punya alat yang dipakai setiap game pygame: game loop, event,
`Rect`, delta time, kelas, teks, gambar, suara, state, sprite, dan
group. Game yang lebih besar memakai lebih banyak dari hal yang sama.

Dokumentasinya menjelaskan setiap fungsi dan kelas:

- pygame-ce (yang di-install pembaca Windows): <https://pyga.me/docs/>
- pygame (`python3-pygame` dari Ubuntu): <https://www.pygame.org/docs/>

Keduanya hampir sama. Kalau sebuah fungsi dari dokumentasi pygame-ce
tidak ada di Ubuntu, fungsi itu baru di pygame-ce; lihat dokumentasi
pygame untuk tahu apa yang dipakai di sana. Kode di buku ini hanya
memakai yang ada di keduanya. Misalnya, pygame-ce punya `pygame.FRect`,
rect yang menyimpan desimal, tetapi pygame 2.6 tidak punya, jadi buku ini
menyalin posisi pasti ke sebuah `Rect` sebagai gantinya.

Ide untuk game buatanmu sendiri, kira-kira dari yang mudah ke yang sulit:

- **Tangkap dan hindari.** Koin dan batu berjatuhan; batu mengurangi satu
  nyawa.
- **Snake.** Ular adalah list berisi rect di sebuah grid. Ular bertambah
  panjang satu kotak untuk setiap makanan.
- **Breakout.** Bola memantul dari papan pemukul dan menghancurkan dinding
  bata; bata-batanya adalah sebuah group, dan `spritecollide` dengan
  `True` menghapusnya.
- **Shooter.** Pemain menembakkan peluru (sebuah group) ke musuh (group
  lain). `pygame.sprite.groupcollide` memeriksa satu group terhadap group
  lain.
- **Platformer.** Gravitasi menambah kecepatan pemain di setiap frame;
  pemain berdiri di atas platform dan melompat dengan `KEYDOWN`.

Mulailah dari yang kecil, jalankan program setelah setiap langkah, dan
tambahkan satu hal setiap kali, seperti yang dilakukan proyek-proyek di
buku ini.

## Pekerjaan Rumah

::: homework
### Soal 1: Sprite koin

Buka `exercises/36/homework/04-coin-sprites.py`. Tulis kelas `Coin` yang
merupakan `pygame.sprite.Sprite`. Taruh 10 koin di tempat acak dalam
sebuah group, gambar group-nya, dan tampilkan `Coins: N` dengan `len()`.

### Soal 2: Klik koinnya

Buka `exercises/36/homework/05-click-coins.py`. Klik kiri pada sebuah
koin menghapusnya dengan `kill()` dan memutar `coin.wav`. Saat tidak ada
koin tersisa, tampilkan `All gone!` di tengah.

### Tantangan: Koin yang terlewat

Buka `exercises/36/homework/06-missed-coins.py`, salinan contoh koin
berjatuhan. Pemain punya 3 nyawa. Setiap koin yang jatuh keluar dari
bawah mengurangi satu nyawa. Tampilkan `Lives: N`. Saat nyawa 0, game
berhenti dan menampilkan `Game Over`.
:::

Buntu atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](36a-sprites-and-groups-solutions.html).

Proyek terakhir buku ini adalah
[Kumpulkan Semua Koin](project-06a-collect-all-coins.html). Proyek itu
memakai sprite, gambar, suara, game state, dan delta time sekaligus.
