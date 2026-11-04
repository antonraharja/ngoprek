// Latihan bergaya OSN, Bab 07, soal 3 -- pembahasan.
//
// Jumlah per baris dan per kolom dikumpulkan dalam satu kali baca.
// Perbandingan memakai > (bukan >=) supaya indeks terkecil yang menang.

#include <iostream>
#include <vector>
using namespace std;

int main() {
    int r, c;
    cin >> r >> c;

    vector<long long> jumlahBaris(r, 0), jumlahKolom(c, 0);

    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            int x;
            cin >> x;
            jumlahBaris[i] += x;
            jumlahKolom[j] += x;
        }
    }

    int baris = 0;
    for (int i = 1; i < r; i++) {
        if (jumlahBaris[i] > jumlahBaris[baris]) baris = i;
    }

    int kolom = 0;
    for (int j = 1; j < c; j++) {
        if (jumlahKolom[j] > jumlahKolom[kolom]) kolom = j;
    }

    cout << baris + 1 << " " << kolom + 1 << "\n";
    return 0;
}
