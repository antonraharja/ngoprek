// Contoh Bab 03: variabel dan tipe data.
//
// Compile:  g++ -std=c++17 -O2 -o variabel exercises/03/01-variabel.cpp
// Jalankan: ./variabel

#include <iostream>
#include <string>
using namespace std;

int main() {
    int umur = 15;
    long long penduduk = 8000000000LL;
    double berat = 47.5;
    char nilai = 'A';
    bool lulus = true;
    string nama = "Budi";

    cout << nama << " umur " << umur << " berat " << berat << "\n";
    cout << "nilai " << nilai << " lulus " << lulus << "\n";
    cout << "penduduk dunia " << penduduk << "\n";

    // bool dicetak sebagai 1 atau 0.
    return 0;
}
