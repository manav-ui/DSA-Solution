#include <bits/stdc++.h>
using namespace std;

using ll = long long;

ll memo[20][4][2][2]; // idx, non_zero, tight, started
string s;

ll dfs(int idx, int non_zero, bool tight, bool started) {
    if (non_zero > 3) return 0;

    if (idx == (int)s.size()) {
        return started ? 1 : 0;
    }

    if (memo[idx][non_zero][tight][started] != -1)
        return memo[idx][non_zero][tight][started];

    int limit = tight ? s[idx] - '0' : 9;

    ll total = 0;

    for (int d = 0; d <= limit; d++) {
        int next_non_zero = non_zero + ((started || d != 0) && d != 0 ? 1 : 0); // wait, non_zero increases if d != 0
        // simpler: int next_non_zero = non_zero + (d != 0 ? 1 : 0);
        // Does leading zero count as non-zero? No, d != 0 checks if it's non-zero. But leading zeros have d == 0 anyway!
        // So d != 0 correctly identifies non-zero digits regardless of leading zeros, because leading zeros are d = 0.
        
        bool next_tight = tight && (d == s[idx] - '0');
        bool next_started = started || (d != 0);

        total += dfs(idx + 1, next_non_zero, next_tight, next_started);
    }

    return memo[idx][non_zero][tight][started] = total;
}

ll count_classy(ll n) {
    if (n <= 0) return 0;

    s = to_string(n);
    memset(memo, -1, sizeof(memo));

    return dfs(0, 0, true, false);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        ll l, r;
        cin >> l >> r;

        cout << count_classy(r) - count_classy(l - 1) << '\n';
    }
}