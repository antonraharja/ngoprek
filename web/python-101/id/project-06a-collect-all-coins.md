# Mini-proyek Bagian 7: Kumpulkan Semua Koin

Proyek terakhir buku ini memakai seluruh Bagian 7: sprite dan group,
gambar dan suara, game state, dan delta time. Lima koin tersebar di
layar. Kumpulkan semuanya sebelum timer 30 detik habis.

## Yang harus dibuat

Saat program berjalan:

1. **Layar judul** menampilkan nama game, tujuannya, dan
   `Press Space to start`.
2. Space memulai ronde (state **play**). Gambar pemain muncul di tengah
   dan lima gambar koin muncul di tempat acak. Tidak ada koin yang
   bersentuhan dengan pemain atau dengan koin lain.
3. Tombol panah menggerakkan pemain dengan kecepatan 300 pixel per detik
   di dalam jendela.
4. Koin yang disentuh pemain hilang disertai suara. Sudut kiri atas
   menampilkan `Coins: N / 5`.
5. Sudut kanan atas menampilkan `Time: N`, menghitung mundur dari 30
   dalam detik bulat.
6. Saat kelima koin terkumpul, state **game over** menampilkan
   `You win!` berwarna hijau. Kalau waktu habis lebih dulu, yang tampil
   `Time's up!` berwarna merah.
7. Layar game over menunggu satu detik, sambil tetap membaca event, lalu
   menampilkan `Press Space for the title, Escape to quit.` Space kembali
   ke layar judul, dan di sana Space memulai ronde baru.
8. Escape atau tombol X mengakhiri program kapan saja, di setiap state.

## Ketentuan

- `Player` dan `Coin` adalah kelas anak dari `pygame.sprite.Sprite`.
  `__init__`-nya memanggil `super().__init__()` dan mengatur
  `self.image` serta `self.rect`.
- Koin-koinnya ada di sebuah `pygame.sprite.Group`, digambar dengan
  `draw` dan dikumpulkan dengan `pygame.sprite.spritecollide`.
- Gambar dan suara dimuat dari file, sekali, sebelum game loop.
- Satu variabel `state` menyimpan `"title"`, `"play"` atau
  `"game_over"`.
- Semua pengaturan waktu memakai `dt` dari `clock.tick(60) / 1000`:
  hitung mundur dan jeda satu detik. Tidak menghitung frame, tidak
  memakai `pygame.time.wait`.

## File

```text
projects/06a-collect-all-coins/
    collect_all_coins.py
    player.png
    coin.png
    coin.wav
```

`collect_all_coins.py` adalah versi jadi untuk pembanding. Tidak ada
file awal. Tulis versimu sendiri di folder kerjamu sebagai
`my_collect_all_coins.py`. Programmu bisa memuat gambar dan suara dari
folder proyek:

```python
player_image = pygame.image.load("projects/06a-collect-all-coins/player.png").convert_alpha()
```

Jalankan versimu dengan:

```bash
python my_collect_all_coins.py
```

Untuk menjalankan versi jadi:

```bash
python projects/06a-collect-all-coins/collect_all_coins.py
```

## Cara mengerjakannya

Jalankan program setelah setiap langkah:

1. Jendela, game loop dengan `dt`, dan `state = "title"` beserta layar
   judulnya. Escape mengakhiri program.
2. Space berpindah ke `"play"`. Muat gambar pemain dan tulis sprite
   `Player` (Bab 36 dan 36a); pemain bergerak di state play.
3. Muat gambar koin, tulis sprite `Coin`, dan taruh lima koin di sebuah
   group di tempat acak. Gambar group-nya.
4. Kumpulkan koin dengan `spritecollide(player, coins, True)`. Muat
   suaranya dan putar untuk setiap koin yang terkumpul.
5. Jauhkan koin dari pemain dan dari satu sama lain saat menaruhnya.
6. Tambahkan `time_left` dan dua cara ronde berakhir: koin habis
   (menang) atau waktu habis (kalah). Keduanya berpindah ke
   `"game_over"`.
7. Gambar layar game over, tambahkan jeda satu detik, dan buat Space
   kembali ke layar judul.

## Petunjuk

- Menaruh koin memakai pola tanya-sampai-valid: di dalam loop `while`
  yang berjalan sampai group berisi lima koin, buat koin di tempat acak;
  kalau koin itu bersentuhan dengan area pemain atau koin lain,
  `continue` ke percobaan berikutnya; kalau tidak, tambahkan ke group.
- `pygame.sprite.spritecollideany(coin, coins)` mengembalikan sebuah
  sprite dari `coins` yang bersentuhan dengan `coin`, atau `None` kalau
  tidak ada. Fungsi ini memeriksa koin baru terhadap koin yang sudah
  ditaruh.
- `player.rect.inflate(120, 120)` adalah rect yang 60 pixel lebih besar
  dari pemain di setiap sisi. Koin yang menyentuhnya terlalu dekat.
- `coins.empty()` menghapus setiap sprite dari group. Panggil sebelum
  menaruh koin-koin ronde baru.
- Jumlah koin yang terkumpul adalah `5 - len(coins)`.
- Mulai ronde di satu tempat, yaitu penanganan Space di state title:
  `Player` baru, koin-koin baru, `time_left = 30`, lalu
  `state = "play"`.
- Jeda satu detik adalah sebuah angka yang dihitung mundur oleh `dt` di
  state `"game_over"`, seperti timer. Space hanya berfungsi saat angkanya
  0 atau kurang. Karena game loop terus berjalan, Escape dan tombol X
  tetap berfungsi selama jeda. `pygame.time.wait(1000)` justru akan
  membekukan jendela.
- Kalau `pygame.mixer.Sound` berhenti dengan `pygame.error: mixer not
  initialized`, komputer tidak punya perangkat suara yang berfungsi
  (Bab 36).

::: note
Gambar pemain dengan group juga: `players = pygame.sprite.Group(player)`
dan `players.draw(screen)`. Dengan begitu setiap gambar di layar
digambar dengan cara yang sama.
:::

## Tantangan tambahan (opsional)

- **Ronde.** Setelah menang, ronde berikutnya punya satu koin lebih
  banyak dengan waktu yang sama. Tampilkan nomor rondenya.
- **Bar timer.** Bar di bagian bawah jendela memendek seiring waktu
  berjalan dan berubah merah di 10 detik terakhir.
- **Koin bergerak.** Beri setiap koin kecepatan dan method `update(dt)`
  yang memantulkannya dari dinding; panggil `coins.update(dt)`.
- **Gambar dan suara buatanmu sendiri.** Gambar file PNG baru, atau
  rekam file WAV pendek, lalu muat file-file itu sebagai gantinya.

Semua ini tidak wajib.

## Selesai?

Saat kamu bisa menang, kalah, dan bermain lagi dari layar judul, proyek
ini dan buku ini selesai.

Kamu mulai dengan `print("Hello")` dan berakhir dengan game yang punya
gambar, suara, dan beberapa layar. Bab 36a berisi dokumentasi dan ide
untuk apa yang bisa dibuat selanjutnya. Pilih game kecil, buat satu
langkah demi satu langkah, dan jalankan setelah setiap langkah.
