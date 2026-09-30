// Latihan bergaya OSN, Bab 03, soal 3 -- pembahasan.
//
// U_n = a + (n-1) * b
// S_n = n * (2a + (n-1) * b) / 2
// Pembagian dengan 2 selalu pas karena n * (n-1) pasti genap.

#include <iostream>
using namespace std;

int main() {
    long long a, b, n;
    cin >> a >> b >> n;

    long long suku = a + (n - 1) * b;
    long long jumlah = n * (2 * a + (n - 1) * b) / 2;

    cout << suku << " " << jumlah << "\n";
    return 0;
}
