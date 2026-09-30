// PR Bab 04, tantangan -- pembahasan.

#include <iostream>
using namespace std;

int main() {
    int umur, pelajar;
    cin >> umur >> pelajar;

    const int DASAR = 50000;
    int harga = DASAR;                 // mulai dari harga penuh

    int setengah = DASAR / 2;          // 25000
    int diskon20 = DASAR * 80 / 100;   // 40000

    if (umur >= 5 && umur <= 17 && setengah < harga) harga = setengah;
    if (pelajar == 1 && umur >= 18 && diskon20 < harga) harga = diskon20;
    if (umur >= 60 && setengah < harga) harga = setengah;
    if (umur < 5) harga = 0;

    cout << harga << "\n";
    return 0;
}
