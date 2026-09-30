// Contoh Bab 04: switch dan pentingnya break.
//
// Compile:  g++ -std=c++17 -O2 -o hari exercises/04/03-switch.cpp
// Jalankan: ./hari
// Lalu ketik satu angka 1 sampai 7.

#include <iostream>
using namespace std;

int main() {
    int hari;
    cin >> hari;

    switch (hari) {
        case 1: cout << "Senin\n"; break;
        case 2: cout << "Selasa\n"; break;
        case 3: cout << "Rabu\n"; break;
        case 4: cout << "Kamis\n"; break;
        case 5: cout << "Jumat\n"; break;
        case 6:
        case 7: cout << "akhir pekan\n"; break;   // case 6 sengaja jatuh ke 7
        default: cout << "hari tidak ada\n";
    }
    return 0;
}
