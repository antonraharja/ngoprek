// PR Bab 07, soal 2 -- pembahasan.

#include <iostream>
using namespace std;

const int MAKS = 100005;
int a[MAKS];

int main() {
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) cin >> a[i];

    for (int i = n - 1; i >= 0; i--) {
        if (i < n - 1) cout << " ";
        cout << a[i];
    }
    cout << "\n";
    return 0;
}
