# 05. Perulangan — Pembahasan PR

Berkas `.cpp` jawabannya ada di `exercises/05/homework/solutions/`.

## Soal 1 — Jumlah 1 sampai N

**Soal.** Baca `n` sampai 1.000.000, cetak jumlah 1 sampai `n`.

**Cara berpikir.** Pola akumulasi biasa. Yang diuji di sini adalah pemilihan
tipe: untuk `n = 1.000.000`, hasilnya 500.000.500.000 — sekitar 5 × 10¹¹,
jauh melewati batas `int`. Penampungnya harus `long long`.

**Pembahasan.**

```cpp
int n;
cin >> n;

long long total = 0;
for (int i = 1; i <= n; i++) total += i;

cout << total << "\n";
```

Rumus `n × (n + 1) / 2` memberi jawaban yang sama tanpa perulangan:

```cpp
long long total = (long long)n * (n + 1) / 2;
```

Bentuk `(long long)n` penting: tanpa itu, `n * (n + 1)` dihitung sebagai
`int` dan meluap sebelum sempat disimpan.

**Kesalahan umum.**

- Memakai `int total`. Hasilnya angka negatif tanpa pesan error.
- Memakai rumus tetapi lupa *cast*, sehingga hasilnya tetap salah.

## Soal 2 — Jumlah digit

**Soal.** Jumlahkan digit sebuah bilangan sampai 10¹⁸.

**Cara berpikir.** Ambil digit terakhir dengan `% 10`, tambahkan ke
penampung, buang digit itu dengan `/ 10`, ulangi selama bilangannya masih
lebih dari nol. Karena batasnya 10¹⁸, bilangan yang dibaca harus
`long long`; penampung jumlahnya boleh `int` karena maksimalnya hanya
19 × 9 = 171.

**Pembahasan.**

```cpp
long long n;
cin >> n;

int jumlah = 0;
while (n > 0) {
    jumlah += n % 10;
    n /= 10;
}

cout << jumlah << "\n";
```

**Kesalahan umum.**

- Membaca ke `int` untuk masukan 10¹⁸. `cin` akan gagal dan `n` berisi nilai
  tak terduga.
- Menulis `while (n >= 0)`, yang tidak pernah berhenti karena `0 / 10`
  tetap `0`.

## Soal 3 — Tabel perkalian

**Soal.** Cetak tabel `n × n`, angka dipisahkan spasi, tanpa spasi di akhir
baris.

**Cara berpikir.** Dua perulangan bersarang: yang luar mengurus baris, yang
dalam mengurus kolom. Bagian yang menjebak adalah spasi. Kalau ditulis
`cout << i * j << " "`, setiap baris berakhir dengan spasi tambahan.
Sebagian penilai memaafkannya, sebagian tidak — biasakan cara yang aman:
cetak spasi **sebelum** angka, kecuali angka pertama.

**Pembahasan.**

```cpp
for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= n; j++) {
        if (j > 1) cout << " ";
        cout << i * j;
    }
    cout << "\n";
}
```

**Kesalahan umum.**

- Menaruh `cout << "\n"` di dalam perulangan dalam, sehingga setiap angka
  jatuh ke baris sendiri.
- Memakai `endl` di dalam perulangan besar. Untuk keluaran ribuan baris,
  `"\n"` jauh lebih cepat.

## Soal 4 — Segitiga angka

**Soal.** Cetak pola segitiga berisi angka 1 sampai nomor barisnya.

**Cara berpikir.** Perhatikan hubungan antara nomor baris dan isinya: baris
ke-`b` berisi angka 1 sampai `b`. Jadi batas perulangan dalam adalah
variabel perulangan luar. Ini pola yang sama dengan segitiga bintang di
bab, hanya yang dicetak berganti dari `*` menjadi nomor kolom.

**Pembahasan.**

```cpp
for (int baris = 1; baris <= n; baris++) {
    for (int kolom = 1; kolom <= baris; kolom++) {
        cout << kolom;
    }
    cout << "\n";
}
```

**Kesalahan umum.**

- Menulis `kolom <= n` pada perulangan dalam, sehingga semua baris sama
  panjang.
- Mencetak `baris` alih-alih `kolom`, sehingga keluarannya `1 / 22 / 333`.

## Tantangan — Uji bilangan prima

**Soal.** Tentukan `n` sampai 10¹² prima atau bukan.

**Cara berpikir.** Memeriksa setiap bilangan dari 2 sampai `n − 1` berarti
10¹² langkah — butuh waktu berjam-jam. Kuncinya: kalau `n = a × b` dengan
`a ≤ b`, maka `a ≤ √n`. Artinya, kalau tidak ada faktor sampai akar `n`,
tidak akan ada faktor sama sekali. Jumlah langkahnya turun menjadi 10⁶,
selesai dalam sepersekian detik.

Tulis syaratnya sebagai `i * i <= n`, bukan `i <= sqrt(n)`: `sqrt` bekerja
dengan `double` dan bisa meleset satu di bilangan besar.

Jangan lupa dua kasus tepi: `n = 0` dan `n = 1` bukan prima, sedangkan
`n = 2` prima.

**Pembahasan.**

```cpp
long long n;
cin >> n;

if (n < 2) {
    cout << "BUKAN\n";
    return 0;
}

bool prima = true;
for (long long i = 2; i * i <= n; i++) {
    if (n % i == 0) {
        prima = false;
        break;
    }
}

cout << (prima ? "PRIMA" : "BUKAN") << "\n";
```

**Kesalahan umum.**

- Menulis `int i` pada perulangan. Untuk `n` mendekati 10¹², `i * i` meluap
  sebagai `int`.
- Lupa `break`. Programnya tetap benar, tetapi mengerjakan sisa perulangan
  tanpa guna.
- Menjawab `PRIMA` untuk `n = 1`, karena perulangannya tidak pernah berjalan
  dan `prima` tetap `true`.
