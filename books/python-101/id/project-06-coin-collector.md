# Mini-proyek Bagian 7: Pengumpul Koin

Proyek ini memakai Bab 31 sampai 35: jendela, input keyboard, kelas
`Player` yang bergerak dengan delta time, tabrakan, teks, dan timer.
Satu koin muncul di layar setiap kali. Kumpulkan sebanyak mungkin dalam
30 detik, lalu tekan R untuk mencoba mengalahkan skor terbaikmu.

## Yang harus dibuat

Saat program berjalan:

1. Jendela terbuka dengan kotak biru (pemain) dan lingkaran kuning
   (koin) di atas latar abu-abu gelap.
2. Tombol panah menggerakkan pemain dengan kecepatan 300 pixel per
   detik. Pemain tidak bisa keluar dari jendela.
3. Saat pemain menyentuh koin, skor bertambah 1 dan koin pindah ke
   tempat acak yang tidak bersentuhan dengan pemain.
4. Timer mulai dari 30 detik dan menghitung mundur dalam detik bulat.
5. Baris paling atas menampilkan `Score: N` di kiri, `Time: N` di tengah
   dan `Best: N` di kanan.
6. Saat timer mencapai 0, ronde berakhir: pemain berhenti, koin hilang,
   dan bagian tengah jendela menampilkan `Time's up! Score: N` dengan
   `Press R to play again` di bawahnya. Kalau skornya mengalahkan skor
   terbaik, skor itu menjadi skor terbaik yang baru.
7. R (hanya setelah ronde berakhir) memulai ronde baru: skor 0, timer
   30, pemain kembali ke tengah, koin baru. Skor terbaik tetap.
8. Escape atau tombol X mengakhiri program kapan saja.

Skor terbaik hanya disimpan selama program berjalan. Menyimpannya ke
file berada di luar cakupan buku ini.

## Ketentuan

- Kelas `Player` dengan `__init__(self, x, y)`, `update(self, dt, keys,
  area)` dan `draw(self, surface)`, seperti di Bab 34a.
- Kelas `Coin` dengan `__init__`, `move(self, player_rect)` dan
  `draw(self, surface)`. `move` memilih tempat acak baru yang tidak
  bersentuhan dengan pemain.
- Timer memakai `dt` dari `clock.tick(60) / 1000`, bukan jumlah frame.

## File

```text
projects/06-coin-collector/
    coin_collector.py
```

`coin_collector.py` adalah versi selesai untuk pembanding. Tidak ada
starter. Tulis versimu sendiri di folder kerjamu sebagai
`my_coin_collector.py`, supaya tidak menimpa versi selesai, lalu jalankan
dengan:

```bash
python my_coin_collector.py
```

Untuk menjalankan versi selesai:

```bash
python projects/06-coin-collector/coin_collector.py
```

## Cara mengerjakannya

Buat secara bertahap, dan jalankan program setelah setiap langkah:

1. Buka jendela dan jalankan game loop dengan `dt`; belum ada yang
   bergerak.
2. Tambahkan kelas `Player` (salin dari Bab 34a) dan gambar pemainnya.
3. Tambahkan kelas `Coin`. Gambar sebuah koin di tempat acak.
4. Periksa sentuhan, tambah skor, dan pindahkan koin.
5. Gambar `Score: N`.
6. Tambahkan `time_left` dan hitung mundurnya. Gambar `Time: N`.
7. Tambahkan `game_over`: saat waktu habis, berhenti meng-update dan
   tampilkan pesannya.
8. Tambahkan `best` dan tombol R.

## Petunjuk

- Koin butuh sebuah `Rect` untuk tabrakan. Buat persegi di sekitar
  lingkarannya: untuk radius 15, `pygame.Rect(0, 0, 30, 30)`. Gambar
  lingkarannya di `self.rect.center`.
- Memindahkan koin: pilih `self.rect.x` dari 0 sampai `WIDTH -
  self.rect.width` dan `self.rect.y` dari 40 (di bawah baris teks)
  sampai `HEIGHT - self.rect.height`, memakai `random.randint`. Ulangi selama rect koin bersentuhan dengan rect
  pemain (tantangan Bab 34).
- `screen.get_rect()` adalah area untuk `player.update`.
- Tampilkan detiknya dengan `math.ceil(time_left)` (Bab 35, Soal 2).
- `get_rect` juga bisa menempatkan teks berdasarkan titik selain titik
  tengah: `text.get_rect(midtop=(WIDTH // 2, 10))` menaruh bagian tengah
  tepi atas teks di titik itu, `text.get_rect(topright=(WIDTH - 10,
  10))` menaruh sudut kanan atasnya.
- Saat R memulai ronde baru, kembalikan setiap variabel yang diubah
  ronde ke nilai awalnya: `Player(380, 280)` yang baru, `coin.move(...)`,
  `score`, `time_left` dan `game_over`. Jangan reset `best`.
- Periksa `event.key == pygame.K_r` hanya saat `game_over` bernilai
  `True`, kalau tidak R akan memulai ulang ronde di tengah permainan.

::: note
Program tidak pernah menunggu dengan `pygame.time.wait` atau loop
terpisah. Layar akhir adalah bagian dari game loop yang sama:
`game_over` menentukan apa yang di-update dan digambar, dan event dibaca
di setiap frame, jadi R, Escape dan tombol X selalu berfungsi.
:::

## Tantangan tambahan (opsional)

- **Pemain makin cepat.** Tambah 10 pixel per detik ke kecepatan pemain
  untuk setiap koin. Reset kecepatannya di ronde baru.
- **Koin menyusut.** Radius setiap koin berkurang 5 pixel per detik.
  Saat koin habis, koin pindah ke tempat baru tanpa poin.
- **Dua koin.** Simpan list berisi dua objek `Coin` dan periksa
  keduanya.

Semua ini tidak wajib.

## Selesai?

Proyek selesai saat kamu bisa mengumpulkan koin selama 30 detik, melihat
pesan akhir, dan mulai lagi dengan R sementara `Best:` menyimpan skor
terbaikmu. Berikutnya, [Bab 36](36-images-sound-and-sprites.html)
mengganti kotak dan lingkaran dengan gambar dan menambahkan suara.
