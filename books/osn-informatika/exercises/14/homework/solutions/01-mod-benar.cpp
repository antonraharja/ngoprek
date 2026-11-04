// PR Bab 14, soal 1 -- pembahasan.

#include <iostream>
using namespace std;

int main() {
    long long a, m;
    cin >> a >> m;

    cout << ((a % m) + m) % m << "\n";
    return 0;
}
