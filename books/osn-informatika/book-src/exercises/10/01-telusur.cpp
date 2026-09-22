// Contoh Bab 10: program yang mencetak tabel penelusurannya sendiri.
//
// Algoritma: jumlah kuadrat 1..n.
//
// Compile:  g++ -std=c++17 -O2 -o telusur exercises/10/01-telusur.cpp
// Jalankan: ./telusur
// Contoh masukan: 4

#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;

    long long jumlah = 0;
    int i = 1;

    cout << "langkah\ti\ti*i\tjumlah\n";
    while (i <= n) {
        jumlah += (long long)i * i;
        cout << i << "\t" << i + 1 << "\t" << i * i << "\t" << jumlah << "\n";
        i++;
    }

    cout << "hasil: " << jumlah << "\n";
    return 0;
}
