#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, w;
    cin >> n >> w;

    string s, t;
    cin >> s >> t;

    int ans = 0;

    for (int i = 0; i < n; i++) {
        bool match = true;

        for (int j = 0; j < w; j++) {
            if (t[j] == '?') continue;

            if (s[(i + j) % n] != t[j]) {
                match = false;
                break;
            }
        }

        if (match) ans++;
    }

    cout << ans << endl;
}