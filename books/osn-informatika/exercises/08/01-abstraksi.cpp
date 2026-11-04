// Contoh Bab 08: soal bercerita yang intinya dua baris.
//
// "Bu Dengklek punya n ember berisi ikan. Berapa detik paling sedikit
// untuk memindahkan seluruh ikan ke satu ember, satu detik per ikan?"
//
// Inti soal: jumlah seluruh ikan dikurangi isi ember terbanyak.
//
// Compile:  g++ -std=c++17 -O2 -o ember exercises/08/01-abstraksi.cpp
// Jalankan: ./ember
// Contoh masukan: 4
//                 3 7 2 5

#include <iostream>
using namespace std;

const int MAKS = 100005;
int a[MAKS];

int main() {
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) cin >> a[i];

    long long jumlah = 0;
    int terbesar = a[0];
    for (int i = 0; i < n; i++) {
        jumlah += a[i];
        if (a[i] > terbesar) terbesar = a[i];
    }

    cout << jumlah - terbesar << "\n";
    return 0;
}
