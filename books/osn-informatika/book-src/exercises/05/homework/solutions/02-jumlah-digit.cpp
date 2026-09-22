// PR Bab 05, soal 2 -- pembahasan.

#include <iostream>
using namespace std;

int main() {
    long long n;
    cin >> n;

    int jumlah = 0;
    while (n > 0) {
        jumlah += n % 10;
        n /= 10;
    }

    cout << jumlah << "\n";
    return 0;
}
