// Contoh Bab 03: mencetak bilangan pecahan dengan jumlah digit tertentu.
//
// Compile:  g++ -std=c++17 -O2 -o pecahan exercises/03/04-pecahan.cpp
// Jalankan: ./pecahan

#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    double rata = 7.0 / 3.0;

    cout << rata << "\n";                            // bawaan: 6 digit berarti
    cout << fixed << setprecision(2) << rata << "\n";// 2.33

    // Coba ini: ganti 2 menjadi 6, compile ulang, bandingkan hasilnya.
    return 0;
}
