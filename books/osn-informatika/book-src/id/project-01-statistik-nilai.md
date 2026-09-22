# Mini-proyek Bagian 1: Statistik Nilai

Proyek ini merangkum seluruh Bagian 1: masukan, percabangan, perulangan,
fungsi, dan array — dengan format masukan/keluaran seperti soal penilai
daring.

Programnya membaca daftar nilai ujian satu kelas, lalu mencetak ringkasan
statistiknya.

## Yang harus dibuat

Program yang membaca dari masukan standar:

- baris pertama: satu bilangan bulat `n` (1 ≤ n ≤ 100.000), banyaknya siswa,
- baris kedua: `n` bilangan bulat `0..100`, nilai tiap siswa.

Lalu mencetak **lima baris**:

1. nilai terendah,
2. nilai tertinggi,
3. rata-rata dengan dua angka di belakang koma,
4. banyaknya siswa yang nilainya di atas rata-rata,
5. lima bilangan dipisahkan spasi: banyaknya nilai A, B, C, D, dan E.

Batas huruf memakai aturan Bab 04: A ≥ 90, B ≥ 80, C ≥ 70, D ≥ 60, selain
itu E.

Contoh masukan:

    8
    95 72 88 60 45 79 91 83

Contoh keluaran:

    45
    95
    76.62
    5
    2 2 2 1 1

Periksa sendiri: rata-ratanya 613 / 8 = 76,625 → dibulatkan `76.62` oleh
`setprecision`. Nilai di atas rata-rata ada lima (95, 88, 79, 91, 83).

## File

Versi starter dan versi selesai ada di `projects/01-statistik-nilai/`:

- `starter.cpp` — kerangka dengan komentar TODO.
- `finished.cpp` — versi yang sudah berjalan. Lihat sesudah mencoba
  punyamu sendiri.

Compile dan jalankan:

    g++ -std=c++17 -O2 -o statistik projects/01-statistik-nilai/starter.cpp
    ./statistik < projects/01-statistik-nilai/contoh-masukan.txt

Tanda `<` memberi isi berkas sebagai masukan, persis seperti yang dilakukan
penilai daring. Dengan begitu kamu tidak perlu mengetik ulang angkanya
setiap kali menguji.

## Petunjuk

- Simpan nilainya di array global berukuran `100005`.
- Terendah, tertinggi, dan jumlah bisa dihitung dalam satu penelusuran.
  Banyaknya siswa di atas rata-rata butuh penelusuran kedua, karena
  rata-ratanya baru diketahui sesudah semua data terbaca.
- Bandingkan dengan rata-rata memakai `double`, bukan `int`.
- Buat satu fungsi `char huruf(int nilai)` yang mengembalikan `'A'` sampai
  `'E'`, lalu cacah hasilnya dengan lima penghitung atau sebuah array
  berukuran 5.
- Jangan mencetak kalimat pengantar apa pun.

## Yang belum bisa dipakai

- `map`, `set`, atau struktur data lain yang belum diajarkan. Array sudah
  cukup.
- `sort`. Boleh dipakai, tetapi tidak dibutuhkan: semua jawabannya bisa
  diperoleh dengan penelusuran biasa.

## Sudah selesai?

Kalau keluaran programmu sama persis dengan contoh di atas — termasuk jumlah
angka di belakang koma dan tidak ada spasi berlebih — proyek ini selesai.

Lanjut ke [Bab 08 — Apa itu berpikir komputasional](08-berpikir-komputasional.html),
tempat perhatian berpindah dari menulis kode ke merancang cara
menyelesaikannya.
