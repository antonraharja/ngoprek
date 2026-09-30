// PR Bab 14, soal 4 -- pembahasan.

#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cin >> s;

    long long jumlah = 0;
    for (int i = 0; i < (int)s.size(); i++) jumlah += s[i] - '0';

    if (jumlah % 9 == 0) cout << "YA\n";
    else cout << "TIDAK\n";

    return 0;
}
