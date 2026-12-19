
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    string s;
    cin >> n >> s;

    vector<int> first(3, n);
    vector<int> last(3, -1);

    for (int i = 0; i < n; i++) {
        int c = s[i] - 'A';
        first[c] = min(first[c], i);
        last[c] = i;
    }

    vector<array<int, 3>> nxt(n + 1);
    nxt[n] = {n, n, n};

    for (int i = n - 1; i >= 0; i--) {
        nxt[i] = nxt[i + 1];
        nxt[i][s[i] - 'A'] = i;
    }

    int firstMax = max({first[0], first[1], first[2]});
    int lastMin = min({last[0], last[1], last[2]});

    long long ans = 0;

    for (int i = firstMax + 1; i <= n - 2; i++) {
        int L = max({
            nxt[i][0],
            nxt[i][1],
            nxt[i][2]
        }) + 1;

        int R = lastMin;

        if (L <= R) {
            ans += R - L + 1;
        }
    }

    cout << ans << '\n';
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}
