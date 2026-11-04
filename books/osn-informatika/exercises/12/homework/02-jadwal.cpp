// PR Bab 12, soal 2: Penjadwalan kegiatan.
//
// Baca n (<= 200000), lalu n pasang mulai dan selesai.
// Cetak jumlah kegiatan terbanyak yang bisa diikuti.
// Kegiatan yang mulai tepat saat kegiatan lain selesai boleh diambil.
//
// Contoh masukan:  5
//                  1 4
//                  3 5
//                  0 6
//                  5 7
//                  8 9
// Contoh keluaran: 3
//
// Compile:  g++ -std=c++17 -O2 -o jadwalpr exercises/12/homework/02-jadwal.cpp
// Jalankan: ./jadwalpr

#include <iostream>
#include <algorithm>
using namespace std;

struct Kegiatan {
    int mulai, selesai;
};

Kegiatan keg[200005];

int main() {
    // Tulis kodemu di sini:

    return 0;
}
