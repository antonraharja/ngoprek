# 02. Program C++ pertama — Pembahasan PR

Berkas `.cpp` jawabannya ada di `exercises/02/homework/solutions/`.

## Soal 1 — Biodata

**Soal.** Cetak empat baris keterangan diri, satu `cout` per baris.

**Cara berpikir.** Setiap baris keluaran adalah satu pernyataan `cout` yang
diakhiri `endl`. Tidak ada variabel, tidak ada logika — tujuannya membiasakan
tangan dengan bentuk `cout << ... << endl;` dan titik koma.

**Pembahasan.**

```cpp
#include <iostream>
using namespace std;

int main() {
    cout << "Nama: Budi Santoso" << endl;
    cout << "Kelas: 9A" << endl;
    cout << "Sekolah: SMP Negeri 1 Bandung" << endl;
    cout << "Saya ingin ikut OSN karena senang memecahkan teka-teki." << endl;
    return 0;
}
```

**Kesalahan umum.**

- Lupa titik koma di akhir salah satu baris.
- Menulis `cout << "Nama: Budi" << endl` tanpa tanda kutip penutup, sehingga
  compiler mengeluh `missing terminating " character`.

## Soal 2 — Kartu nama

**Soal.** Cetak kotak dari `+`, `-`, dan `|` dengan nama di tengah.

**Cara berpikir.** Gambarnya tiga baris, jadi kodenya tiga `cout`. Yang
penting: **panjang baris atas, tengah, dan bawah harus sama**, kalau tidak
kotaknya miring. Hitung dulu lebar isinya (di sini 16 karakter), baru tulis
`+`, 16 tanda `-`, lalu `+`.

**Pembahasan.**

```cpp
cout << "+----------------+" << endl;
cout << "|   Budi Santoso |" << endl;
cout << "+----------------+" << endl;
```

**Kesalahan umum.**

- Jumlah `-` pada baris atas dan bawah berbeda.
- Menghitung panjang baris tengah tanpa memperhitungkan spasi.

## Soal 3 — Tabel dengan tab

**Soal.** Cetak tabel nama dan nilai tiga teman dengan pemisah `\t`.

**Cara berpikir.** `\t` melompat ke posisi tab berikutnya, bukan menambah
jumlah spasi tetap. Karena itu kolom terlihat rapi selama nama-namanya sama
panjang atau selisihnya tidak lebih dari satu lompatan tab.

**Pembahasan.**

```cpp
cout << "Nama\tNilai\n";
cout << "Budi\t90\n";
cout << "Siti\t85\n";
cout << "Andi\t78\n";
```

**Kesalahan umum.**

- Menulis `\t` di luar tanda kutip.
- Memakai nama yang panjangnya jauh berbeda (`Muhammad Rizki` dan `Ani`),
  lalu heran kolomnya tidak sejajar. Untuk kasus itu dibutuhkan `setw` dari
  `<iomanip>`, yang belum dipakai di bab ini.

## Soal 4 — Perbaiki error

**Soal.** File sengaja rusak dengan tiga kesalahan.

**Cara berpikir.** Perbaiki **satu** kesalahan paling atas, lalu compile
lagi. Satu kesalahan sering memunculkan banyak baris pesan, jadi memperbaiki
semuanya sekaligus berdasarkan tebakan biasanya malah menambah masalah.

Tiga kesalahannya:

1. `using namespace std` tanpa titik koma.
2. `Cout` seharusnya `cout` — C++ membedakan huruf besar dan kecil.
3. Tidak ada titik koma setelah `endl`.

**Pembahasan.**

```cpp
#include <iostream>
using namespace std;

int main() {
    cout << "Semua error sudah diperbaiki." << endl;
    return 0;
}
```

**Kesalahan umum.**

- Panik melihat pesan error yang panjang. Pesan pertama hampir selalu yang
  sebenarnya; sisanya akibat.
- Menghapus baris yang error alih-alih memperbaikinya.

## Tantangan — Kutipan berlapis

**Soal.** Cetak `Guru berkata: "tulis \n untuk pindah baris"` apa adanya.

**Cara berpikir.** Ada dua jenis karakter yang perlu di-*escape*: tanda kutip
ganda menjadi `\"`, dan garis miring terbalik menjadi `\\`. Yang menjebak
adalah `\n` di dalam kalimat: kalau ditulis apa adanya, ia berubah menjadi
pindah baris. Supaya muncul sebagai dua huruf `\` dan `n`, tulis `\\n`.

**Pembahasan.**

```cpp
cout << "Guru berkata: \"tulis \\n untuk pindah baris\"" << endl;
```

**Kesalahan umum.**

- Menulis `\n` alih-alih `\\n`, sehingga kalimat terpotong jadi dua baris.
- Lupa `\` pada tanda kutip, sehingga compiler mengira teksnya sudah selesai
  dan mengeluh `expected ';'`.
