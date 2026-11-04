// PR Bab 08, soal 4 -- pembahasan.

#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;

    int di_dalam = 0;
    int terbanyak = 0;

    for (int i = 0; i < n; i++) {
        int naik, turun;
        cin >> naik >> turun;

        di_dalam -= turun;      // turun dulu
        di_dalam += naik;       // baru naik
        if (di_dalam > terbanyak) terbanyak = di_dalam;
    }

    cout << terbanyak << "\n";
    return 0;
}
