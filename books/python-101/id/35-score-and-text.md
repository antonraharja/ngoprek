# 35. Skor dan teks

Hampir setiap game menampilkan informasi di layar: skor, waktu, pesan
ketika pemain menang atau kalah. Bab ini menggambar teks, menyimpan
skor, menempatkan pesan di tengah, dan mengakhiri game dengan
kemenangan.

## Font

Sebelum bisa menggambar teks, kamu butuh objek **font**: satu jenis
huruf pada satu ukuran.

```python
font = pygame.font.Font(None, 36)
```

`None` berarti font bawaan pygame. Font ini ikut terpasang bersama
pygame, jadi tampilannya sama di Windows dan Ubuntu. Buku ini memakainya
di mana-mana.

`pygame.font.SysFont("arial", 36)` memakai font yang terpasang di
komputer. Arial terpasang di Windows tetapi tidak di Ubuntu standar.
Kalau font-nya tidak ada, pygame memakai font bawaannya (pygame-ce juga
mencetak peringatan di terminal), jadi teksnya bisa terlihat berbeda di
komputer lain.

Angkanya adalah ukuran font: angka yang lebih besar memberi teks yang
lebih besar. Angka itu bukan tinggi dalam pixel; teks dari
`Font(None, 32)` tingginya sekitar 23 pixel.

Buat font **sekali**, sebelum game loop. Membuat font berarti membaca
file font, dan melakukannya 60 kali per detik membuang waktu.

## Merender teks

`font.render(text, antialias, color)` mengubah string menjadi Surface:
gambar kecil berisi teks itu.

```python
text = font.render("Hello, world!", True, (255, 255, 255))
```

- `text`: string yang akan digambar. Harus berupa string; ubah angka
  menjadi string dengan f-string atau `str()`.
- `antialias`: `True` untuk tepi yang halus, `False` untuk tepi yang
  bergerigi. Gunakan `True`.
- `color`: warna teks sebagai tuple RGB.

## Blit

`screen.blit(surface, (x, y))` menyalin satu surface ke surface lain.
**Blit** adalah istilah grafika lama untuk "menyalin satu blok pixel".
Posisinya adalah tempat sudut kiri atas gambar yang disalin diletakkan:

```python
score_text = font.render("Score: 0", True, (255, 255, 255))
screen.blit(score_text, (10, 10))
```

Panggil `blit` di langkah draw, setelah `screen.fill` dan sebelum
`pygame.display.flip()`, seperti gambar lainnya.

## Menampilkan skor

Skor adalah variabel angka. Di setiap frame, render skor itu menjadi
surface teks baru lalu blit:

```python
score_text = font.render(f"Score: {score}", True, (255, 255, 255))
screen.blit(score_text, (10, 10))
```

Merender satu baris pendek setiap frame cukup cepat, dan layar selalu
menampilkan nilai terkini. Teks yang tidak pernah berubah, seperti judul
atau "You win!", bisa dirender sekali sebelum loop dan hanya di-blit di
dalam loop.

## Menempatkan teks di tengah

Surface teks punya method `get_rect()` yang memberi `Rect` seukuran
surface itu. Dengan argumen keyword `center=`, rect ditempatkan dengan
titik tengahnya di titik itu. `blit` menerima rect sebagai posisi:

```python
message = font.render("Game Over", True, (255, 255, 255))
message_rect = message.get_rect(center=(400, 300))
screen.blit(message, message_rect)
```

Teks berada di tengah `(400, 300)` berapa pun panjangnya. Untuk titik
tengah jendela mana pun, gunakan `screen.get_rect().center`.

::: try-this
Buka `exercises/35/01-click-score.py`. Setiap klik kiri menambah skor
sebesar 1. Tampilkan `Score: N` di `(10, 10)`. Ketika skor mencapai 5,
tampilkan juga `Done!` di tengah jendela.
:::

## Menang: flag game_over

Untuk mengakhiri game, simpan variabel `game_over`. Nilai awalnya
`False`. Ketika tujuan tercapai, ubah menjadi `True`. Selama nilainya
`True`, game mengabaikan gerakan pemain dan berhenti mengubah skor,
tetapi tetap menggambar, dengan sebuah pesan di atasnya. Game tetap
membaca event, jadi tombol X tetap berfungsi.

## Game lengkap: klik target

`exercises/35/02-click-target.py` menggabungkan semuanya. Sebuah target
muncul di tempat acak. Mengkliknya memberi satu poin dan memindahkannya.
Sepuluh poin berarti menang. Kelas `Target` menyimpan rect target dan
kode yang memindahkan, menguji dan menggambarnya.

```python
import random

import pygame

WIDTH = 800
HEIGHT = 600
WIN_SCORE = 10


class Target:
    def __init__(self):
        self.radius = 30
        self.rect = pygame.Rect(0, 0, self.radius * 2, self.radius * 2)
        self.move()

    def move(self):
        # A random place that keeps the whole target inside the window,
        # below the score line
        self.rect.x = random.randint(0, WIDTH - self.rect.width)
        self.rect.y = random.randint(50, HEIGHT - self.rect.height)

    def is_hit(self, pos):
        return self.rect.collidepoint(pos)

    def draw(self, surface):
        pygame.draw.circle(surface, (230, 60, 60), self.rect.center, self.radius)
        pygame.draw.circle(surface, (255, 255, 255), self.rect.center, self.radius // 2)


pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Click the target")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 36)
big_font = pygame.font.Font(None, 96)

# Text that never changes: render it once, before the loop
win_text = big_font.render("You win!", True, (255, 220, 0))
win_rect = win_text.get_rect(center=(WIDTH // 2, HEIGHT // 2))

target = Target()
score = 0
game_over = False

running = True
while running:
    # 1. Events
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.KEYDOWN:
            if event.key == pygame.K_ESCAPE:
                running = False
        if event.type == pygame.MOUSEBUTTONDOWN and not game_over:
            if event.button == 1 and target.is_hit(event.pos):
                score += 1
                target.move()

    # 2. Update
    if score >= WIN_SCORE:
        game_over = True

    # 3. Draw
    screen.fill((20, 20, 40))
    if not game_over:
        target.draw(screen)
    score_text = font.render(f"Score: {score}", True, (255, 255, 255))
    screen.blit(score_text, (10, 10))
    if game_over:
        screen.blit(win_text, win_rect)

    # 4. Show
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

Jalankan:

```bash
python exercises/35/02-click-target.py
```

Cara kerjanya:

- `__init__` memanggil `self.move()`: sebuah method memanggil method
  lain dari objek yang sama dengan `self.`. Jadi target baru mulai di
  tempat acak.
- `Target.move` memilih posisi acak untuk rect target. Target tetap di
  dalam jendela dan di bawah baris skor.
- `rect.collidepoint(pos)` bernilai `True` ketika titik `pos` berada di
  dalam rect. Rect itu adalah persegi di sekeliling lingkaran, jadi klik
  yang sedikit di luar lingkaran, dekat sudut, juga terhitung.
- `and not game_over` di pemeriksaan event mencegah klik menambah skor
  setelah menang.
- `win_text` tidak pernah berubah, jadi dirender sekali sebelum loop.
  `score_text` berubah, jadi dirender di setiap frame.
- Escape atau tombol X mengakhiri program kapan saja.

## Pekerjaan Rumah

::: homework
### Soal 1: Tampilan skor

Buka `exercises/35/homework/01-score-display.py`. Tampilkan sebuah angka
yang mulai dari 0. Setiap tekanan tombol panah atas menambah 1; setiap
tekanan tombol panah bawah mengurangi 1, tetapi angkanya tidak pernah
kurang dari 0.

### Soal 2: Hitung mundur

Buka `exercises/35/homework/02-countdown.py`. Tampilkan hitung mundur
dari 10 sampai 0 di tengah jendela. Simpan sisa waktu dalam detik di
`time_left` dan kurangi dengan `dt` (Bab 34a) di setiap frame. Tampilkan
detik bulat: `math.ceil(x)` (Bab 13) membulatkan `x` ke atas menjadi bilangan
bulat, jadi `math.ceil(9.2)` adalah `10` dan `math.ceil(0.4)` adalah
`1`. Ketika waktu habis, berhenti menghitung, tampilkan `0`, dan
tampilkan `Time's up!` di bawahnya.

### Soal 3: Tombol terakhir

Buka `exercises/35/homework/03-last-key.py`. Tampilkan `Press a key` di
tengah jendela. Setelah setiap tekanan tombol, tampilkan `Last key: `
dan nama tombolnya, misalnya `Last key: left`, tetap di tengah.

### Tantangan: Tiga nyawa

Buka `exercises/35/homework/04-three-lives.py`. Pemain (kelas `Player`
dari Bab 34a, sudah ada di file) harus menjauh dari tiga kotak merah.
Tulis kelas `Enemy`: kotak merah 40x40 yang bergerak menuju pemain
dengan kecepatan 100 pixel per detik di setiap sumbu. Ketika sebuah
musuh menyentuh pemain, pemain kehilangan satu nyawa dan musuh itu
muncul lagi di tempat acak yang berjarak paling sedikit 150 pixel dari
pemain dan di bawah baris-baris teks (`y` mulai dari 80). Skornya adalah
jumlah detik bulat pemain bertahan. Tampilkan `Score: N` dan
`Lives: N`. Saat nyawa 0, tampilkan `Game Over` di tengah dan hentikan
game.

Petunjuk: `for _ in range(3):` mengulang tiga kali; `_` adalah nama
untuk variabel loop yang tidak kamu pakai (Bab 18).
`rect.inflate(300, 300)` mengembalikan rect baru, 150 pixel lebih besar
di setiap sisi, dengan titik tengah yang sama. Ambil langkah hanya
kalau jarak antara kedua titik tengah lebih besar dari langkahnya; kalau
tidak, musuh melompat bolak-balik melewati titik tengah pemain.
:::

Buntu atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](35-score-and-text-solutions.html).

Sekarang kamu bisa membuat satu game kecil yang utuh. Berikutnya, buat
proyek [Pengumpul Koin](project-06-coin-collector.html) dengan apa yang
diajarkan Bab 31 sampai 35. Setelah itu,
[Bab 36](36-images-sound-and-sprites.html) menambahkan gambar, suara, dan
game state.
