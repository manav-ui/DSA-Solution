
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

string s;
ll memo[20][11][2][2];
bool vis[20][11][2][2];

ll dp(int pos, int prev, int tight, int started) {
    if (pos == (int)s.size()) {
        return 1;
    }

    if (vis[pos][prev][tight][started]) {
        return memo[pos][prev][tight][started];
    }

    vis[pos][prev][tight][started] = true;

    ll ans = 0;
    int limit = tight ? s[pos] - '0' : 9;

    for (int digit = 0; digit <= limit; digit++) {
        int newTight = tight && (digit == limit);

        if (!started && digit == 0) {
            ans += dp(pos + 1, 10, newTight, 0);
        } else {
            if (started && digit == prev) {
                continue;
            }

            ans += dp(pos + 1, digit, newTight, 1);
        }
    }

    return memo[pos][prev][tight][started] = ans;
}

ll solve(ll n) {
    if (n < 0) return 0;

    s = to_string(n);
    memset(vis, 0, sizeof(vis));

    return dp(0, 10, 1, 0);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll a, b;
    cin >> a >> b;

    cout << solve(b) - solve(a - 1) << '\n';
    return 0;
}
 