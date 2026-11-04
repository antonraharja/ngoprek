// PR Bab 04, soal 3 -- pembahasan.

#include <iostream>
using namespace std;

int main() {
    int tahun;
    cin >> tahun;

    bool kabisat = (tahun % 400 == 0) || (tahun % 4 == 0 && tahun % 100 != 0);

    if (kabisat) cout << "KABISAT\n";
    else cout << "BUKAN\n";

    return 0;
}
