# 07. Array dan vector — Pembahasan PR

Berkas `.cpp` jawabannya ada di `exercises/07/homework/solutions/`.

## Soal 1 — Statistik sederhana

**Soal.** Cetak nilai terkecil, terbesar, dan jumlah dari `n` bilangan.

**Cara berpikir.** Ketiga jawaban bisa diperoleh dalam **satu** kali
penelusuran. Nilai awal `kecil` dan `besar` diambil dari `a[0]`, bukan dari
angka tebakan seperti `0` atau `1000000`; dengan begitu data negatif atau
data yang sangat besar tetap tertangani.

Penampung jumlah dibuat `long long`: 100.000 bilangan yang masing-masing
sampai 10⁹ menghasilkan 10¹⁴.

**Pembahasan.**

```cpp
int kecil = a[0], besar = a[0];
long long total = 0;

for (int i = 0; i < n; i++) {
    if (a[i] < kecil) kecil = a[i];
    if (a[i] > besar) besar = a[i];
    total += a[i];
}

cout << kecil << "\n" << besar << "\n" << total << "\n";
```

**Kesalahan umum.**

- Memulai `besar = 0`. Untuk data yang semuanya negatif, jawabannya jadi `0`.
- Membaca data ke array tetapi lupa bahwa indeksnya `0` sampai `n - 1`.

## Soal 2 — Membalik urutan

**Soal.** Cetak isi array dari belakang, tanpa spasi di akhir.

**Cara berpikir.** Tidak perlu benar-benar membalik isi array; cukup
menelusurinya mundur dari `n - 1` sampai `0`. Urusan spasi diselesaikan
seperti di Bab 05: cetak spasi **sebelum** setiap angka kecuali yang pertama
dicetak.

**Pembahasan.**

```cpp
for (int i = n - 1; i >= 0; i--) {
    if (i < n - 1) cout << " ";
    cout << a[i];
}
cout << "\n";
```

**Kesalahan umum.**

- Menulis `for (int i = n; i >= 0; i--)`, yang membaca `a[n]` — di luar batas
  data.
- Menukar isi array dengan perulangan penuh (`i` dari 0 sampai `n`), yang
  justru mengembalikan urutan semula karena setiap pasangan ditukar dua kali.
  Kalau memang ingin menukar, batasnya `i < n / 2`.

## Soal 3 — Mencari nilai

**Soal.** Cetak indeks kemunculan pertama, atau `-1`.

**Cara berpikir.** Pola pencarian beruntun: siapkan `posisi = -1` sebagai
jawaban bila tidak ketemu, telusuri dari depan, dan `break` pada kecocokan
pertama. `break` itulah yang membuat jawabannya indeks **pertama**, bukan
terakhir.

**Pembahasan.**

```cpp
int posisi = -1;
for (int i = 0; i < n; i++) {
    if (a[i] == target) { posisi = i; break; }
}
cout << posisi << "\n";
```

**Kesalahan umum.**

- Lupa `break`, sehingga yang tercetak indeks kemunculan terakhir.
- Mencetak di dalam perulangan, sehingga untuk target yang muncul tiga kali
  ada tiga baris keluaran.

## Soal 4 — Jumlah tiap baris

**Soal.** Baca matriks `b × k`, cetak jumlah setiap barisnya.

**Cara berpikir.** Kuncinya letak penampung: `jumlah` harus dibuat ulang
(bernilai 0) **di dalam** perulangan baris, bukan di luarnya. Kalau ditaruh
di luar, jumlahnya menumpuk dari baris ke baris.

**Pembahasan.**

```cpp
for (int i = 0; i < b; i++) {
    long long jumlah = 0;
    for (int j = 0; j < k; j++) jumlah += grid[i][j];
    cout << jumlah << "\n";
}
```

**Kesalahan umum.**

- Menaruh `long long jumlah = 0;` sebelum perulangan luar.
- Tertukar antara indeks baris dan kolom (`grid[j][i]`), yang baru ketahuan
  saat jumlah baris dan kolomnya berbeda.

## Tantangan — Saringan Eratosthenes

**Soal.** Cacah bilangan prima sampai 10⁶ di bawah satu detik.

**Cara berpikir.** Membalik cara berpikir soal Bab 06: alih-alih bertanya
"apakah bilangan ini prima?" satu per satu, tandai sekaligus semua kelipatan
setiap bilangan prima yang ditemukan.

Dua detail yang membuatnya cepat dan benar:

- Perulangan luar cukup sampai `i * i <= n`. Bilangan tersusun mana pun pasti
  punya faktor yang tidak melebihi akar `n`, jadi di atas itu tidak ada yang
  perlu dicoret lagi.
- Perulangan dalam dimulai dari `i * i`, bukan `2 * i`. Kelipatan yang lebih
  kecil (`2i`, `3i`, …) sudah dicoret oleh bilangan prima yang lebih kecil.

Tulis `(long long)i * i <= n` agar perkaliannya tidak meluap saat `i`
mendekati akar dari batas `int`.

**Pembahasan.**

```cpp
coret[0] = true;
if (n >= 1) coret[1] = true;

for (int i = 2; (long long)i * i <= n; i++) {
    if (!coret[i]) {
        for (int j = i * i; j <= n; j += i) coret[j] = true;
    }
}

int banyak = 0;
for (int i = 2; i <= n; i++) if (!coret[i]) banyak++;
cout << banyak << "\n";
```

Periksa: `n = 1000000` memberi 78498, `n = 2` memberi 1, `n = 1` memberi 0.

**Kesalahan umum.**

- Menaruh array `bool coret[1000001]` di dalam `main`. Array sebesar itu di
  memori tumpukan membuat program berhenti mendadak; letakkan sebagai
  variabel global.
- Lupa mencoret `0` dan `1`, sehingga cacahnya bertambah dua.
- Memakai perulangan dalam yang dimulai dari `2 * i`. Hasilnya tetap benar,
  hanya lebih lambat.
