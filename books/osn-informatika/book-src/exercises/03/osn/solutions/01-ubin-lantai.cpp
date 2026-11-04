// Latihan bergaya OSN, Bab 03, soal 1 -- pembahasan.
//
// Ubin utuh per sisi dihitung dengan pembagian bilangan bulat, lalu
// dikalikan. Semua penampung long long karena P * L bisa mencapai 10^18.

#include <iostream>
using namespace std;

int main() {
    long long p, l, s;
    cin >> p >> l >> s;

    long long banyak = (p / s) * (l / s);
    long long sisa = p * l - banyak * s * s;

    cout << banyak << " " << sisa << "\n";
    return 0;
}
