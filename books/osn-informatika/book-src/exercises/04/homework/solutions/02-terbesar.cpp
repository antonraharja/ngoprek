// PR Bab 04, soal 2 -- pembahasan.

#include <iostream>
using namespace std;

int main() {
    int a, b, c;
    cin >> a >> b >> c;

    int besar = a;
    if (b > besar) besar = b;
    if (c > besar) besar = c;

    cout << besar << "\n";
    return 0;
}
