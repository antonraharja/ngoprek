# 09. Flowchart dan pseudocode

Algoritma perlu ditulis sebelum menjadi kode. Ada dua cara menuliskannya:
**flowchart** (gambar) dan **pseudocode** (tulisan). Keduanya muncul di soal
OSN tingkat kabupaten, dan keduanya memaksa kamu memikirkan urutan langkah
tanpa direpotkan titik koma.

## Simbol flowchart

| Bentuk        | Arti                              | Isinya                     |
|---------------|-----------------------------------|----------------------------|
| oval          | mulai atau selesai                | `Mulai`, `Selesai`         |
| persegi       | satu tindakan                     | `jumlah = jumlah + a[i]`   |
| belah ketupat | keputusan, dua cabang             | `a[i] > besar?`            |
| panah         | urutan pengerjaan                 | —                          |

Satu aturan yang sering dilanggar pemula: **belah ketupat selalu punya tepat
dua panah keluar**, diberi label `ya` dan `tidak`.

## Tiga pola dasar

Setiap algoritma, sepanjang apa pun, tersusun dari tiga pola ini.

### Urutan

```flowchart
N a oval 0 0 Mulai
N b action 1 0 baca a dan b
N c action 2 0 jumlah = a + b
N d action 3 0 cetak jumlah
N e oval 4 0 Selesai
E a b
E b c
E c d
E d e
```

### Percabangan

```flowchart
N a oval 0 1 Mulai
N b action 1 1 baca n
N c decision 2 1 n habis dibagi 2?
N d action 3 0 cetak "genap"
N e action 3 2 cetak "ganjil"
N f oval 4 1 Selesai
E a b
E b c
E c d label=ya
E c e label=tidak
E d f
E e f
```

### Perulangan

```flowchart
N a oval 0 1 Mulai
N b action 1 1 baca n
N c action 2 1 i = 1, jumlah = 0
N d decision 3 1 i <= n?
N e action 4 1 jumlah = jumlah + i
N f action 5 1 i = i + 1
N g action 4 2 cetak jumlah
N h oval 5 2 Selesai
E a b
E b c
E c d
E d e label=ya
E d g label=tidak
E e f
E f d route=back
E g h
```

Panah dari `i = i + 1` kembali ke belah ketupat itulah perulangannya. Tanpa
panah balik, tidak ada pengulangan.

::: warn
Perulangan yang digambar tanpa langkah `i = i + 1` adalah perulangan tak
berujung. Pada gambar, kesalahan ini kelihatan jelas: tidak ada kotak yang
mengubah nilai yang diperiksa belah ketupat.
:::

## Pseudocode

Pseudocode adalah algoritma yang ditulis sebagai kalimat pendek, satu
langkah per baris, dengan indentasi untuk menunjukkan bagian dalam. Tidak
ada aturan baku, tetapi bentuk yang dipakai buku ini:

```text
BACA n
jumlah <- 0
UNTUK i DARI 1 SAMPAI n
    jumlah <- jumlah + i
CETAK jumlah
```

Kata kunci yang cukup dikuasai:

| Kata kunci                    | Arti                          |
|-------------------------------|-------------------------------|
| `BACA x`                      | membaca masukan               |
| `CETAK x`                     | menulis keluaran              |
| `x <- nilai`                  | mengisi variabel              |
| `JIKA syarat ... SELAIN ITU`  | percabangan                   |
| `UNTUK i DARI a SAMPAI b`     | perulangan dengan cacah tetap |
| `SELAMA syarat`               | perulangan bersyarat          |

Contoh yang lebih panjang — mencari nilai terbesar:

```text
BACA n
BACA a[1..n]
besar <- a[1]
UNTUK i DARI 2 SAMPAI n
    JIKA a[i] > besar
        besar <- a[i]
CETAK besar
```

## Dari pseudocode ke C++

Terjemahannya nyaris baris per baris:

| Pseudocode                 | C++                                  |
|----------------------------|--------------------------------------|
| `BACA n`                   | `cin >> n;`                          |
| `CETAK besar`              | `cout << besar << "\n";`             |
| `besar <- a[1]`            | `besar = a[0];`                      |
| `UNTUK i DARI 2 SAMPAI n`  | `for (int i = 1; i < n; i++)`        |
| `JIKA a[i] > besar`        | `if (a[i] > besar)`                  |

Perhatikan pergeseran indeks: pseudocode di buku ini menulis array mulai
dari 1 (seperti soal OSN), sedangkan C++ mulai dari 0. Salah satu sumber
kesalahan paling sering saat menerjemahkan.

::: try-this
Buka `exercises/09/01-terbesar.cpp`. Bandingkan setiap barisnya dengan
pseudocode di atas, lalu ubah agar mencetak nilai **terkecil** — cukup
ganti dua tempat.
:::

## Kapan memakai yang mana

- **Flowchart** untuk algoritma pendek dengan percabangan rumit. Bentuk
  gambarnya memperlihatkan cabang yang terlewat.
- **Pseudocode** untuk algoritma dengan perulangan bersarang atau banyak
  langkah. Menggambar tiga perulangan bersarang menjadi gambar yang tidak
  terbaca; menuliskannya cukup enam baris.

Di lembar jawaban OSN tingkat kabupaten, soal sering menyajikan pseudocode
lalu bertanya "apa keluarannya?". Kemampuan **membaca** pseudocode orang
lain sama pentingnya dengan menulisnya — dan itu latihan Bab 10.

::: try-this
Buka `exercises/09/02-pseudocode-ke-kode.cpp`. Di bagian atasnya ada
pseudocode sebagai komentar, di bawahnya terjemahan C++-nya. Jalankan, lalu
ubah pseudocode-nya menjadi "cetak bilangan ganjil saja" dan sesuaikan
kodenya.
:::

## Pekerjaan rumah

::: homework
Soal 1 dan 2 dikerjakan di kertas.

### Soal 1 — Gambar flowchart

Gambar flowchart untuk algoritma berikut: *baca `n`, lalu baca `n`
bilangan, cetak berapa banyak yang bernilai negatif.* Flowchart-mu harus
punya satu oval mulai, satu oval selesai, satu belah ketupat untuk
perulangan, satu belah ketupat untuk pemeriksaan negatif, dan satu panah
balik.

### Soal 2 — Tulis pseudocode

Tulis pseudocode untuk: *baca `n`, cetak semua pembagi `n` dari 1 sampai
`n`, lalu cetak jumlah pembagi tersebut.* Gunakan kata kunci dari tabel di
bab ini.

### Soal 3 — Baca flowchart, tulis kodenya

Buka `exercises/09/homework/03-dari-flowchart.cpp`. Di bagian atas file ada
flowchart yang digambar dengan karakter teks. Tulis kode C++ yang
menjalankan algoritma itu persis.

### Soal 4 — Baca pseudocode, ramalkan keluarannya

Buka `exercises/09/homework/04-ramalkan.cpp`. Ada tiga potongan pseudocode
di dalam komentarnya. Untuk setiap potongan, **tulis dulu tebakanmu** di
komentar, baru terjemahkan ke kode dan jalankan untuk memeriksa.

### Tantangan — Perbaiki flowchart yang salah

Buka `exercises/09/homework/05-flowchart-salah.cpp`. Flowchart dalam
komentar seharusnya mencetak bilangan prima dari 2 sampai `n`, tetapi ada
tiga kesalahan: satu cabang belah ketupat tidak diberi label, satu langkah
penambahan terlewat, dan satu panah balik menuju kotak yang keliru.
Temukan ketiganya, tulis perbaikannya sebagai komentar, lalu tulis kode
yang benar.
:::

Bingung atau sudah selesai? Buka
[halaman pembahasan PR](09-flowchart-dan-pseudocode-solutions.html).
