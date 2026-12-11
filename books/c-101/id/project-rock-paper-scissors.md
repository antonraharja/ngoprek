# Mini-proyek Bagian 4: Batu-Gunting-Kertas

Proyek Bagian 4 yang kedua adalah game klasik. Kamu mengetik rock, paper,
atau scissors, komputer memilih secara acak, dan program menentukan siapa
yang memenangkan ronde itu. Permainan berlanjut sambil mencatat skor
sampai kamu berhenti. Proyek ini memakai angka acak, perbandingan string,
`switch`, rantai `if` dengan `&&` dan `||`, dan loop dengan counter untuk
setiap hasil.

## Apa yang harus dibuat

Sebuah program yang, saat dijalankan:

1. Mencetak petunjuk singkat.
2. Berulang-ulang:
    - menampilkan prompt untuk satu langkah dan membacanya,
    - menerima `r`, `p`, `s` atau kata `rock`, `paper`, `scissors`, dalam
      huruf besar maupun kecil,
    - menghentikan loop dengan `q` atau `quit`, atau di akhir input,
    - mencetak pesan untuk jawaban lain lalu bertanya lagi,
    - memilih langkah komputer secara acak dan mencetaknya,
    - mencetak hasil ronde dan skor sejauh ini.
3. Sesudah loop, mencetak skor akhir dan siapa yang memenangkan
   pertandingan.

Aturannya seperti biasa:

- batu (rock) mengalahkan gunting (scissors),
- kertas (paper) mengalahkan batu,
- gunting mengalahkan kertas,
- langkah yang sama di kedua sisi berarti seri.

Satu sesi:

    Rock-Paper-Scissors. Type r, p or s (or rock, paper, scissors).
    Type q or quit to stop.

    Your move: r
    The computer plays rock.
    A tie.
    Score: you 0, computer 0, ties 1

    Your move: Paper
    The computer plays paper.
    A tie.
    Score: you 0, computer 0, ties 2

    Your move: banana
    Type r, p, s or q.

    Your move: s
    The computer plays rock.
    The computer wins this round.
    Score: you 0, computer 1, ties 2

    Your move: ROCK
    The computer plays scissors.
    You win this round.
    Score: you 1, computer 1, ties 2

    Your move: quit

    Final score: you 1, computer 1, ties 2
    The match is a draw.

Langkah komputer acak, jadi sesimu akan berbeda.

## File

Starter dan versi jadi ada di `projects/rock-paper-scissors/`:

- `starter.c`: include, petunjuk, dan satu prompt, dengan komentar TODO
  untuk sisanya. File ini bisa langsung di-compile dan dijalankan: ia
  membaca satu langkah dan mencetak satu baris pengganti, yang harus kamu
  ganti.
- `finished.c`: versi yang sudah berfungsi. Lihat setelah kamu mencoba
  punyamu.

Di terminal, di folder `~/c-work`-mu, compile dan jalankan versimu
dengan:

    gcc -std=c17 -Wall -Wextra -pedantic -o rps projects/rock-paper-scissors/starter.c
    ./rps

## Petunjuk

- **Satu loop, dua jalan keluar.** `while (true)` dengan `break` untuk `q`,
  `quit`, dan akhir input (`fgets` mengembalikan `NULL`). Skor akhir
  dicetak sesudah loop, jadi ia muncul bagaimanapun loop-nya berakhir.
- **Huruf kecil dulu.** Hapus baris barunya, lalu ubah seluruh baris
  menjadi huruf kecil dengan loop atas karakternya,
  `line[i] = tolower(line[i]);` (Bab 13). Sesudah itu, `Rock`, `ROCK`,
  dan `rock` menjadi teks yang sama.
- **Satu `char` per langkah.** Ubah jawaban pemain menjadi `'r'`, `'p'`,
  atau `'s'` dengan rantai `if` / `else if` dan `strcmp(...) == 0`, dua
  perbandingan per langkah yang digabung dengan `||`. Sisa program lalu
  membandingkan karakter tunggal, bukan string. Deklarasikan `char`-nya
  sebelum rantai itu, supaya ia masih ada sesudahnya.
- **Jawaban yang tidak dikenal.** `else` terakhir mencetak pesan lalu
  `continue`, jadi tidak ada kode di bawahnya yang berjalan untuk jawaban
  itu.
- **Langkah komputer.** `rand() % 3` memberikan `0`, `1`, atau `2`.
  `switch` atas nilai itu mengatur `char` komputer dan mencetak
  langkahnya sebagai kata. Setiap `case` diakhiri `break`; tanpa itu,
  case berikutnya ikut berjalan (Bab 16). Di sini `break` hanya keluar
  dari `switch`, bukan dari loop.
- **Hasilnya.** Tes seri dulu, `player == computer`. Lalu tes tiga
  pasangan menang, masing-masing sebuah `&&`, digabung dengan `||`. Selain
  itu berarti kalah. Kondisinya panjang; C membolehkanmu memecahnya ke
  beberapa baris, dengan operator di akhir setiap baris:

```c
} else if ((player == 'r' && computer == 's') ||
           (player == 'p' && computer == 'r') ||
           (player == 's' && computer == 'p')) {
```

- **Skornya.** Tiga counter, diatur ke `0` sebelum loop. Setiap ronde
  menambahkan 1 ke tepat satu di antaranya.

## Apa yang belum boleh kamu gunakan

- Array berisi nama langkah, seperti daftar `"rock"`, `"paper"`, dan
  `"scissors"` yang dipilih dengan angka (Bab 23). `switch` mencetak
  namanya sebagai gantinya.
- Fungsi buatanmu sendiri (Bab 21). Tanpa fungsi, pemeriksaan langkah
  dan pemeriksaan hasil ditulis lengkap di `main`.

## Tantangan yang lebih besar (opsional)

- **Best of five.** Akhiri pertandingan begitu salah satu pihak menang
  tiga ronde, lalu sebutkan siapa yang menang.
- **Lizard dan Spock.** Tambahkan dua langkah ekstra dari "Rock, Paper,
  Scissors, Lizard, Spock": lizard mengalahkan Spock dan paper, Spock
  mengalahkan scissors dan rock, dan masing-masing kalah dari dua sisanya.
  Tes menangnya bertambah dari tiga pasangan menjadi sepuluh.
- **Kemenangan beruntun.** Catat rangkaian ronde terpanjang yang
  dimenangkan pemain berturut-turut, lalu cetak bersama skor akhir.

Tidak satu pun dari ini wajib untuk menganggap proyeknya selesai.

## Selesai?

Kalau permainannya menerima setiap bentuk langkah, menolak jawaban yang
tidak dikenal, memilih langkahnya sendiri, mengumumkan hasil yang benar
untuk seri, menang, dan kalah, dan mencetak skor akhir saat kamu berhenti,
Bagian 4 selesai. Lanjut ke [Bab 21 — Fungsi](21-functions.html), awal
Bagian 5.
