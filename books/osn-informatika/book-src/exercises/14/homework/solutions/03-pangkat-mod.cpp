// PR Bab 14, soal 3 -- pembahasan.

#include <iostream>
using namespace std;

long long pangkat_mod(long long a, long long b, long long m) {
    long long hasil = 1;
    a %= m;
    while (b > 0) {
        if (b % 2 == 1) hasil = hasil * a % m;
        a = a * a % m;
        b /= 2;
    }
    return hasil % m;
}

int main() {
    long long a, b, m;
    cin >> a >> b >> m;
    cout << pangkat_mod(a, b, m) << "\n";
    return 0;
}
