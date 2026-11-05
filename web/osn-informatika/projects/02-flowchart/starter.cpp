// Mini-proyek Bagian 2: Gedung dan matahari terbit -- starter.
//
// Jawab dulu dua pertanyaan ini sebelum menulis kode:
//   Notasi O algoritmaku:
//   Untuk n = 1.000.000, masuk satu detik?
//
// Compile:  g++ -std=c++17 -O2 -o gedung projects/02-flowchart/starter.cpp
// Jalankan: Get-Content projects/02-flowchart/contoh-masukan.txt | ./gedung

#include <iostream>
using namespace std;

const int MAKS = 1000005;
int t[MAKS];

int main() {
    int n;
    cin >> n;

    // TODO: baca n tinggi gedung ke dalam array.

    // TODO: telusuri dari gedung paling timur (indeks n-1) ke barat.
    //       Simpan tertinggi yang pernah dilihat.
    //       Sebuah gedung terlihat kalau tingginya lebih dari tertinggi itu.

    // TODO: cetak banyaknya gedung yang terlihat.

    return 0;
}
