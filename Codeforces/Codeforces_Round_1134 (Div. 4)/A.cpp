#include <bits/stdc++.h>
using namespace std;

void solve() {
    int t;
    cin >> t;

    while (t--) {
        int a, b, c;
        cin >> a >> b >> c;

        int sum = a + b + c;

        if (sum % 3 != 0) {
            cout << "NO\n";
            continue;
        }

        int avg = sum / 3;

        if (a == avg && b == avg && c == avg) {
            cout << "NO\n";
            continue;
        }

        if ((a == avg || b == avg || c == avg) &&
            (a == avg - 1 || b == avg - 1 || c == avg - 1)) {
            cout << "YES\n";
        } 
        else {
            cout << "NO\n";
        }
    }
}

int main() {
    solve();
    return 0;
}