// Latihan bergaya OSN, Bab 03, soal 2 -- pembahasan.
//
// Bobot ditulis sebagai pecahan supaya perkalian dilakukan dalam double.
// fixed + setprecision(2) mengunci dua digit di belakang koma.

#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    int tugas, uts, uas;
    cin >> tugas >> uts >> uas;

    double akhir = 0.3 * tugas + 0.3 * uts + 0.4 * uas;

    cout << fixed << setprecision(2) << akhir << "\n";
    return 0;
}
