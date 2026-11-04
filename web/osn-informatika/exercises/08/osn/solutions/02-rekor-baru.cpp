// Latihan bergaya OSN, Bab 08, soal 2 -- pembahasan.
//
// Yang perlu diingat hanya catatan terbaik sejauh ini, bukan seluruh data.

#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;

    long long terbaik = 0;
    int rekor = 0;

    for (int i = 0; i < n; i++) {
        long long t;
        cin >> t;
        if (i == 0 || t < terbaik) {
            rekor++;
            terbaik = t;
        }
    }

    cout << rekor << "\n";
    return 0;
}
