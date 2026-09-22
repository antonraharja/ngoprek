# 12. Greedy

**Greedy** (serakah) berarti mengambil pilihan yang paling menguntungkan
saat ini, lalu tidak pernah mundur. Algoritmanya biasanya pendek dan cepat —
sering hanya `sort` diikuti satu penelusuran. Bahayanya juga di situ: greedy
yang salah terlihat sama meyakinkannya dengan greedy yang benar.

## Bentuk umum

1. Urutkan data menurut suatu ukuran.
2. Telusuri sekali dari depan.
3. Di setiap langkah, ambil kalau memungkinkan.

Jumlah langkahnya O(n log n) karena `sort`, jadi greedy cocok untuk soal
berbatasan `n ≤ 200.000` atau lebih.

Seluruh kesulitan greedy ada di langkah 1: **diurutkan menurut apa?**

## Contoh yang berhasil: uang kembalian

> Diberikan pecahan uang Indonesia 100.000, 50.000, 20.000, 10.000, 5.000,
> 2.000, dan 1.000. Berapa lembar paling sedikit untuk membayar `k` rupiah?

Greedy: ambil sebanyak mungkin dari pecahan terbesar, lalu turun.

```cpp
int pecahan[] = {100000, 50000, 20000, 10000, 5000, 2000, 1000};

int lembar = 0;
for (int i = 0; i < 7; i++) {
    lembar += k / pecahan[i];
    k %= pecahan[i];
}
```

Untuk `k = 87.000`: 87.000 → satu 50.000, sisa 37.000 → satu 20.000, sisa
17.000 → satu 10.000, sisa 7.000 → satu 5.000, sisa 2.000 → satu 2.000.
Lima lembar, dan tidak ada cara dengan empat lembar.

## Contoh yang gagal: pecahan buatan

Ganti pecahannya menjadi 1, 3, dan 4, lalu bayar 6.

- Greedy: ambil 4, sisa 2; ambil 1, sisa 1; ambil 1. **Tiga koin.**
- Jawaban terbaik: 3 + 3. **Dua koin.**

Greedy salah. Tidak ada yang bisa diperbaiki dengan menambah aturan kecil;
soal seperti ini membutuhkan dynamic programming (Bab 13).

::: warn
Greedy yang benar untuk pecahan uang sungguhan **tidak** berarti greedy
benar untuk semua pecahan. Kebenaran greedy bergantung pada datanya, bukan
pada bentuk soalnya. Selalu uji dengan pembanding sebelum percaya.
:::

::: try-this
Buka `exercises/12/02-koin-gagal.cpp`. Program itu membandingkan greedy
dengan pencarian menyeluruh untuk pecahan `{1, 3, 4}`. Jalankan, lalu ubah
pecahannya menjadi `{1, 5, 10, 25}` (koin Amerika) dan lihat greedy kembali
benar untuk semua nilai yang diuji.
:::

## Contoh klasik: penjadwalan kegiatan

> Ada `n` kegiatan, masing-masing dengan waktu mulai `s[i]` dan waktu
> selesai `f[i]`. Kamu hanya bisa mengikuti satu kegiatan pada satu waktu.
> Berapa kegiatan terbanyak yang bisa diikuti?

Tiga ukuran pengurutan yang terlihat masuk akal:

| Diurutkan menurut     | Benar? |
|-----------------------|--------|
| waktu mulai paling awal | tidak — satu kegiatan panjang bisa memakan semuanya |
| durasi terpendek        | tidak — kegiatan pendek bisa menabrak dua kegiatan lain |
| **waktu selesai paling awal** | **ya** |

Alasan yang benar: kegiatan yang selesai paling awal menyisakan waktu
terbanyak bagi kegiatan berikutnya. Setiap penyelesaian lain bisa ditukar
kegiatan pertamanya dengan kegiatan yang selesai paling awal tanpa membuat
jawabannya lebih buruk.

```cpp
sort(keg, keg + n, [](Kegiatan a, Kegiatan b) {
    return a.selesai < b.selesai;
});

int banyak = 0;
int waktu = -1000000000;          // kapan kegiatan terakhir selesai
for (int i = 0; i < n; i++) {
    if (keg[i].mulai >= waktu) {
        banyak++;
        waktu = keg[i].selesai;
    }
}
```

Bentuk `[](...) { return ...; }` adalah *lambda*: fungsi kecil tanpa nama
yang diberikan kepada `sort` sebagai aturan pengurutan. Untuk buku ini,
cukup kenali polanya — kembalikan `true` kalau `a` harus berada sebelum `b`.

::: note
Struktur `Kegiatan` dibuat dengan `struct`:

```cpp
struct Kegiatan {
    int mulai, selesai;
};
Kegiatan keg[100005];
```

`struct` menggabungkan beberapa nilai menjadi satu, sehingga saat diurutkan,
`mulai` dan `selesai` ikut berpindah bersama. Tanpa itu, mengurutkan dua
array terpisah akan merusak pasangannya.
:::

## Contoh: muatan perahu

> `n` orang menunggu menyeberang. Berat orang ke-`i` adalah `b[i]`. Setiap
> perahu memuat paling banyak dua orang dan total berat paling banyak `k`.
> Berapa perahu paling sedikit?

Greedy yang benar: urutkan berat, lalu pasangkan yang **paling ringan**
dengan yang **paling berat**. Kalau keduanya muat, berangkatkan berdua;
kalau tidak, yang terberat berangkat sendiri.

```cpp
sort(b, b + n);

int kiri = 0, kanan = n - 1, perahu = 0;
while (kiri <= kanan) {
    if (b[kiri] + b[kanan] <= k) kiri++;   // yang ringan ikut
    kanan--;                               // yang berat selalu berangkat
    perahu++;
}
```

Pola "dua penunjuk dari ujung berlawanan" ini muncul di banyak soal greedy.

## Cara meyakinkan diri bahwa greedy benar

Tiga cara, dari yang paling cepat sampai yang paling meyakinkan:

1. **Cari contoh penyangkal.** Coba data kecil yang aneh: dua elemen sama,
   satu elemen sangat besar, semua elemen sama. Satu contoh yang gagal sudah
   cukup untuk membuang rencana itu.
2. **Uji dengan pembanding.** Tulis brute force yang mencoba semua
   kemungkinan untuk `n ≤ 8`, lalu bandingkan pada ribuan data acak
   (Bab 10). Ini cara paling praktis saat lomba.
3. **Argumen penukaran.** Tunjukkan bahwa jawaban terbaik mana pun bisa
   diubah sedikit demi sedikit menjadi jawaban greedy tanpa memperburuknya.
   Inilah pembuktian sungguhan, dan itulah yang dilakukan pada penjadwalan
   kegiatan di atas.

::: warn
Di lomba, urutan yang benar adalah: duga greedy-nya, **uji dengan
pembanding**, baru tulis versi cepatnya. Mengirim greedy yang belum diuji
adalah cara tercepat kehilangan seluruh nilai satu soal.
:::

## Pekerjaan rumah

::: homework
### Soal 1 — Uang kembalian

Buka `exercises/12/homework/01-kembalian.cpp`. Baca `k` (kelipatan 1.000,
sampai 10⁹), cetak jumlah lembar uang paling sedikit memakai pecahan
100.000, 50.000, 20.000, 10.000, 5.000, 2.000, dan 1.000.

### Soal 2 — Penjadwalan kegiatan

Buka `exercises/12/homework/02-jadwal.cpp`. Baca `n` (≤ 200.000), lalu `n`
pasang `mulai` dan `selesai`. Cetak jumlah kegiatan terbanyak yang bisa
diikuti. Kegiatan yang mulai tepat saat kegiatan lain selesai boleh
diambil.

### Soal 3 — Muatan perahu

Buka `exercises/12/homework/03-perahu.cpp`. Baca `n` dan `k`, lalu `n`
berat. Cetak jumlah perahu paling sedikit dengan aturan di bab ini
(maksimal dua orang, total berat maksimal `k`). Dijamin setiap orang muat
sendirian.

### Soal 4 — Greedy yang gagal

Buka `exercises/12/homework/04-greedy-gagal.cpp`. Pecahan koinnya
`{1, 3, 4}`. Tulis dua fungsi: `greedy(k)` yang mengambil koin terbesar
lebih dulu, dan `terbaik(k)` yang mencoba semua kemungkinan secara
rekursif. Cetak semua `k` dari 1 sampai 30 yang hasil keduanya berbeda.

### Tantangan — Ukuran pengurutan yang salah

Buka `exercises/12/homework/05-uji-greedy.cpp`. Untuk soal penjadwalan
kegiatan, tulis tiga fungsi: greedy menurut **waktu mulai paling awal**,
greedy menurut **durasi terpendek**, dan brute force yang mencoba semua
himpunan bagian (`n ≤ 8`). Cari, dengan data acak, contoh kasus terkecil
yang membuat masing-masing greedy salah. Tulis contoh kasus itu sebagai
komentar.
:::

Bingung atau sudah selesai? Buka
[halaman pembahasan PR](12-greedy-solutions.html).
