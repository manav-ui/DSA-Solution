//https://codeforces.com/problemset/problem/1304/D
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;

    string s;
    cin >> s;

    vector<int> mn(n), mx(n);

    // Minimum LIS
    int cur = n;

    for(int i = 0; i < n;) {
        int j = i;

        while(j < n - 1 && s[j] == '<') {
            j++;
        }

        int len = j - i + 1;

        for(int k = 0; k < len; k++) {
            mn[i + k] = cur - len + 1 + k;
        }

        cur -= len;
        i = j + 1;
    }

    // Maximum LIS
    cur = 1;

    for(int i = 0; i < n;) {
        int j = i;

        while(j < n - 1 && s[j] == '>') {
            j++;
        }

        int len = j - i + 1;

        for(int k = 0; k < len; k++) {
            mx[i + k] = cur + len - 1 - k;
        }

        cur += len;
        i = j + 1;
    }

    for(int x : mn) cout << x << " ";
    cout << '\n';

    for(int x : mx) cout << x << " ";
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while(t--) {
        solve();
    }

    return 0;
}
