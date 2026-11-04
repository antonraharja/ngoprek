// Latihan bergaya OSN, Bab 09, soal 1 -- pembahasan.
//
// Terjemahan langsung pseudocode pada soal, dipakai untuk memeriksa
// hasil penelusuran tangan.

#include <iostream>
using namespace std;

int main() {
    long long n;
    cin >> n;

    long long a = 0;
    long long b = 1;

    for (long long i = 1; i <= n; i++) {
        if (i % 3 == 0) a = a + i;
        else b = b * 2;
    }

    cout << a << "\n";
    cout << b << "\n";
    return 0;
}
