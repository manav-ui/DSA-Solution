
#include <bits/stdc++.h>
using namespace std;

#define ll long long
const ll MOD = 1000000007;

void solve() {
    int n;
    cin >> n;

    vector<ll> a(n);
    for(int i = 0; i < n; i++) {
        cin >> a[i];
    }

    vector<int> dp(n, 1);
    vector<ll> cnt(n, 1);

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < i; j++) {

            if(a[j] < a[i]) {

                if(dp[j] + 1 > dp[i]) {
                    dp[i] = dp[j] + 1;
                    cnt[i] = cnt[j];
                }
                else if(dp[j] + 1 == dp[i]) {
                    cnt[i] = (cnt[i] + cnt[j]) % MOD;
                }
            }
        }
    }

    int lis = 0;
    ll ways = 0;

    for(int i = 0; i < n; i++) {
        if(dp[i] > lis) {
            lis = dp[i];
            ways = cnt[i];
        }
        else if(dp[i] == lis) {
            ways = (ways + cnt[i]) % MOD;
        }
    }

    cout << lis << " " << ways << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}
