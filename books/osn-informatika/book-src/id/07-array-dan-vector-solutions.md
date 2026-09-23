# 07. Array dan vector — Pembahasan PR

Berkas `.cpp` jawabannya ada di <a class="src-link" href="../exercises/07/homework/solutions/" target="_blank" rel="noopener"><code>exercises/07/homework/solutions/</code></a>.

Halaman ini dibuka **sesudah** mencoba sendiri. Bandingkan jalan pikiranmu
dengan bagian **Cara berpikir**, bukan kodenya baris per baris: dua kode
yang berbeda bentuk bisa sama-sama benar, dan yang perlu ditiru adalah cara
sampai ke sana. Bagian **Uji** di tiap soal berisi masukan dan keluaran yang
sudah diperiksa — jalankan jawabanmu sendiri dengan masukan itu sebelum
merasa selesai.

Menjalankan salah satu jawabannya:

    g++ -std=c++17 -O2 -o jawab exercises/07/homework/solutions/01-statistik.cpp
    ./jawab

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

**Uji.**

| Masukan              | Keluaran (tiga baris) |
|----------------------|------------------------|
| `5` / `3 1 4 1 5`    | `1`, `5`, `14`         |
| `1` / `-7`           | `-7`, `-7`, `-7`       |
| `4` / `-3 -9 -1 -4`  | `-9`, `-1`, `-17`      |

Dua baris terakhir adalah kasus tepi yang paling sering meruntuhkan jawaban:
array berisi satu elemen (nilai terkecil dan terbesarnya sama), dan data
yang seluruhnya negatif (nilai awal `besar` harus `a[0]`, bukan `0`).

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

**Uji.**

| Masukan             | Keluaran     |
|---------------------|--------------|
| `5` / `3 1 4 1 5`   | `5 1 4 1 3`  |
| `1` / `9`           | `9`          |

Kasus `n = 1` menguji aturan "tanpa spasi di akhir baris": keluarannya harus
satu angka saja, tanpa spasi sesudahnya. Cara paling aman adalah mencetak
spasi **sebelum** setiap angka kecuali yang pertama.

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

**Uji.**

| Masukan                      | Keluaran | Alasannya                    |
|------------------------------|----------|------------------------------|
| `5` / `3 1 4 1 5` / `1`      | `1`      | kemunculan **pertama**, bukan yang di indeks 3 |
| `5` / `3 1 4 1 5` / `9`      | `-1`     | tidak ada                    |
| `1` / `7` / `7`              | `0`      | ada di indeks pertama        |

Baris pertama adalah inti soalnya: angka `1` muncul dua kali, dan yang
diminta adalah indeks terkecil. Karena itu perulangannya harus `break`
begitu ketemu — tanpa `break`, jawabannya menjadi kemunculan terakhir.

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

**Uji.**

| Masukan                        | Keluaran       |
|--------------------------------|----------------|
| `2 3` / `1 2 3` / `4 5 6`      | `6` lalu `15`  |
| `1 1` / `-5`                   | `-5`           |

Perhatikan urutan pembacaannya: `b` dan `k` dulu, lalu `b × k` angka dibaca
baris demi baris. `cin >>` tidak peduli pada pindah baris, jadi susunan
masukannya boleh berbeda — tetapi urutan angkanya tidak boleh.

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

**Uji.**

| Masukan     | Keluaran |
|-------------|----------|
| `1`         | `0`      |
| `2`         | `1`      |
| `10`        | `4`      |
| `1000000`   | `78498`  |

Baris terakhir sekaligus menguji kecepatan. Memeriksa setiap bilangan satu
per satu dengan cara akar memerlukan sekitar 67,7 juta langkah, sedangkan
saringan hanya beberapa juta — pada pengukuran, 0,108 detik berbanding
0,001 detik, sekitar tujuh puluh kali lebih cepat.

**Kesalahan umum.**

- Menaruh array `bool coret[1000001]` di dalam `main`. Array sebesar itu di
  memori tumpukan membuat program berhenti mendadak; letakkan sebagai
  variabel global.
- Lupa mencoret `0` dan `1`, sehingga cacahnya bertambah dua.
- Memakai perulangan dalam yang dimulai dari `2 * i`. Hasilnya tetap benar,
  hanya lebih lambat.

## Kalau masih tersendat

- Program berhenti mendadak pada data besar → Bab 07, peringatan tentang
  indeks di luar batas dan array lokal yang terlalu besar.
- Jawaban salah hanya untuk data negatif → Bab 07, bagian *Pola dasar pada
  array* (nilai awal `a[0]`, bukan `0`).
- Perulangan pada `vector` berjalan tak masuk akal → Bab 07, peringatan
  tentang `v.size()` yang tak bertanda.

Sebelum lanjut ke Bagian 2, pastikan kamu bisa menulis dari ingatan: membaca
`n` bilangan ke dalam array, mencari nilai terbesar dan terkecil, dan
mengurutkan dengan `sort`.
