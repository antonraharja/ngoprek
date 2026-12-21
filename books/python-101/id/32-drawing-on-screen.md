# 32. Menggambar di layar

Dengan jendela terbuka dan game loop berjalan, langkah berikutnya adalah
menaruh sesuatu yang terlihat di layar. pygame punya fungsi menggambar
untuk persegi panjang, lingkaran, garis, dan poligon. Semuanya mengikuti
pola yang sama: beri tahu pygame *Surface mana* yang digambari, *warna
apa* yang dipakai, dan *di mana* menaruhnya.

::: note
pygame dan buku ini memakai ejaan US **color** di kode, misalnya pada
nama seperti `color`. Teks berbahasa Indonesia di buku ini memakai
"warna". Tulis `color` di kode kamu juga.
:::

## Sistem koordinat

Di pygame, `(0, 0)` adalah **pojok kiri atas** jendela. x bertambah ke
kanan dan y bertambah **ke bawah**. Di pelajaran matematika, y bertambah
ke atas; di layar kebalikannya.

```text
(0,0) ──────────────────► x
  │
  │
  │
  ▼
  y
```

Untuk jendela 800x600:

- Pojok kiri atas: `(0, 0)`
- Pojok kanan atas: `(799, 0)`
- Pojok kiri bawah: `(0, 599)`
- Pojok kanan bawah: `(799, 599)`
- Tengah: `(400, 300)`

Pixel terakhir adalah 799, bukan 800, karena hitungannya mulai dari 0,
sama seperti posisi di list.

## Warna sebagai tuple RGB

Setiap warna di pygame adalah tuple berisi tiga bilangan bulat:
`(red, green, blue)`. Setiap angka bernilai dari 0 (tidak ada) sampai
255 (penuh). Layar mencampur cahaya, jadi ketiganya di 255 menghasilkan
putih.

| Warna       | Tuple             |
|-------------|-------------------|
| Hitam       | `(0, 0, 0)`       |
| Putih       | `(255, 255, 255)` |
| Merah       | `(255, 0, 0)`     |
| Hijau       | `(0, 255, 0)`     |
| Biru        | `(0, 0, 255)`     |
| Kuning      | `(255, 255, 0)`   |
| Cyan        | `(0, 255, 255)`   |
| Magenta     | `(255, 0, 255)`   |
| Oranye      | `(255, 165, 0)`   |
| Abu-abu tua | `(64, 64, 64)`    |

Campur angkanya untuk mendapatkan warna apa pun. `(200, 100, 50)` adalah
oranye kecokelatan; `(30, 30, 80)` adalah biru navy gelap.

Simpan warna di variabel di dekat bagian atas file supaya kamu tidak
mengulang tuple-nya di mana-mana. Nama berhuruf kapital adalah kebiasaan
di Python untuk nilai yang tidak pernah berubah:

```python
RED = (255, 0, 0)
GREEN = (0, 200, 0)
WHITE = (255, 255, 255)
BLACK = (0, 0, 0)
SKY = (135, 206, 235)
```

## Fungsi menggambar

Semua fungsi menggambar ada di `pygame.draw`. Panggil di dalam game
loop, **setelah** `screen.fill(...)` (yang menghapus frame sebelumnya)
dan **sebelum** `pygame.display.flip()` (yang menampilkan frame).

Setiap fungsi di bawah ditunjukkan dulu sebagai **Bentuk**: bentuk
pemanggilannya, dengan nama-nama yang mewakili nilai yang kamu isi.
Bentuk bukan kode untuk disalin. Contoh setelahnya adalah kode.

### Persegi panjang

Bentuk:

```text
pygame.draw.rect(surface, color, (x, y, width, height), thickness)
```

- `x`, `y`: pojok kiri atas persegi panjang.
- `width`, `height`: ukuran dalam pixel.
- `thickness` boleh tidak diisi. Kosongkan (atau pakai `0`) untuk
  persegi panjang yang terisi penuh; angka positif hanya menggambar
  garis tepinya, setebal sekian pixel. pygame menamai argumen ini
  `width`; buku ini menyebutnya thickness supaya tidak tertukar dengan
  lebar persegi panjang. Berikan sebagai argumen posisi.

```python
pygame.draw.rect(screen, (255, 0, 0), (100, 150, 200, 80))
pygame.draw.rect(screen, (255, 255, 255), (100, 150, 200, 80), 3)
```

Baris pertama menggambar persegi panjang merah penuh dengan pojok kiri
atas di `(100, 150)`, lebar 200 pixel dan tinggi 80 pixel. Baris kedua
menggambar garis tepi putih setebal 3 pixel di sekeliling persegi
panjang yang sama.

### Lingkaran

Bentuk:

```text
pygame.draw.circle(surface, color, (center_x, center_y), radius, thickness)
```

- `center_x`, `center_y`: titik tengah lingkaran.
- `radius`: jarak dari titik tengah ke tepi, dalam pixel.
- `thickness`: boleh tidak diisi, sama seperti persegi panjang.

```python
pygame.draw.circle(screen, (255, 255, 0), (400, 300), 50)
```

Menggambar lingkaran kuning penuh dengan titik tengah di `(400, 300)`
dan radius 50.

### Garis

Bentuk:

```text
pygame.draw.line(surface, color, (x1, y1), (x2, y2), thickness)
```

```python
pygame.draw.line(screen, (255, 255, 255), (0, 0), (799, 599), 2)
```

Menggambar garis putih dari pojok kiri atas ke pojok kanan bawah,
setebal 2 pixel. Untuk garis, `thickness` adalah lebar garis; kosongkan
untuk garis 1 pixel.

### Poligon

Bentuk:

```text
pygame.draw.polygon(surface, color, [(x1, y1), (x2, y2), (x3, y3)])
```

Menerima list titik sudut (sebanyak yang kamu mau) dan menggambar bentuk
penuh yang menghubungkan titik-titik itu secara berurutan, lalu kembali
ke titik pertama. Tiga titik membentuk segitiga:

```python
pygame.draw.polygon(screen, (200, 100, 50), [(400, 100), (300, 250), (500, 250)])
```

Ini menggambar segitiga yang menghadap ke atas.

## Urutan menggambar itu penting

pygame menggambar bentuk sesuai urutan kamu memanggil fungsinya. Bentuk
yang digambar belakangan muncul **di atas** bentuk yang digambar lebih
dulu, seperti cat yang menutupi cat.

```python
screen.fill((0, 0, 0))

# Draw the background rectangle first
pygame.draw.rect(screen, (0, 100, 200), (50, 50, 300, 200))

# Draw the circle on top of it
pygame.draw.circle(screen, (255, 255, 0), (200, 150), 60)
```

Lingkaran kuning ada di atas persegi panjang biru. Tukar kedua
pemanggilan itu dan persegi panjangnya menutupi sebagian lingkaran.

## Memakai variabel untuk posisi dan ukuran

Angka yang diketik langsung di pemanggilan fungsi menggambar sulit
diubah nanti. Simpan posisi dan ukuran di variabel:

```python
x = 100
y = 200
width = 60
height = 60
color = (255, 0, 0)

pygame.draw.rect(screen, color, (x, y, width, height))
```

Sekarang kamu bisa memindahkan persegi itu dengan mengubah `x` dan `y`.
Bab 34 mengubah variabel-variabel ini setiap frame supaya benda
bergerak.

## Contoh menggambar yang lengkap

Ini `exercises/32/02-landscape.py`: langit, tanah, pohon, dan matahari.

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Landscape")
clock = pygame.time.Clock()

SKY = (135, 206, 235)
GROUND = (34, 139, 34)
TRUNK = (110, 70, 30)
LEAVES = (20, 100, 20)
YELLOW = (255, 220, 0)

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    # Clear
    screen.fill(SKY)

    # Ground
    pygame.draw.rect(screen, GROUND, (0, 450, 800, 150))

    # Tree: trunk first, then the leaves on top
    pygame.draw.rect(screen, TRUNK, (140, 330, 40, 130))
    pygame.draw.circle(screen, LEAVES, (160, 300), 70)

    # Sun
    pygame.draw.circle(screen, YELLOW, (700, 80), 50)

    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

Jalankan:

```bash
python exercises/32/02-landscape.py
```

Batang pohon digambar sebelum daun, jadi lingkaran daun menutupi bagian
atas batang.

::: try-this
Buka `exercises/32/01-scene.py`. Gambar sebuah rumah sederhana:

- Persegi panjang besar untuk badan rumah.
- Segitiga (poligon) untuk atap, di atas badan rumah.
- Persegi panjang kecil untuk pintu, di bagian bawah badan rumah.
- Lingkaran kuning untuk matahari di salah satu pojok.

Ubah angka-angkanya sampai gambarnya terlihat pas. Kemampuan menggambar
tidak penting; latihannya adalah mendapatkan koordinat dan urutan
menggambar yang benar. Salah satu jawaban ada di halaman solusi.
:::

## Pekerjaan Rumah

::: homework
### Soal 1: Bendera

Buka `exercises/32/homework/01-flag.py`. Gambar bendera dengan tiga
lajur horizontal yang memenuhi jendela. Setiap lajur punya warna yang
berbeda. Pakai `pygame.draw.rect` untuk setiap lajur.

### Soal 2: Papan sasaran

Buka `exercises/32/homework/02-target.py`. Gambar papan sasaran: tiga
lingkaran dengan titik tengah yang sama, satu di dalam yang lain, dengan
warna berselang-seling (misalnya merah, putih, merah). Lingkaran luar
paling besar; lingkaran dalam paling kecil.

### Soal 3: Grid

Buka `exercises/32/homework/03-grid.py`. Gambar grid 4x4 berisi
sel-sel yang menutupi jendela. Pakai nested loop `for` untuk menghitung
posisi setiap sel. Gambar hanya garis tepi sel (pakai thickness positif)
supaya garis grid-nya terlihat.

### Tantangan: Papan catur

Buka `exercises/32/homework/04-chessboard.py`. Gambar papan catur 8x8.
Kotak dengan `(row + col) % 2 == 0` berwarna terang; sisanya gelap.
Pakai nested loop `for`. Papannya memenuhi jendela 600x600.
:::

Buntu atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](32-drawing-on-screen-solutions.html).
