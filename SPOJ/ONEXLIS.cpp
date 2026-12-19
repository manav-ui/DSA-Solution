// https://www.spoj.com/problems/ONEXLIS/
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;

    vector<int> a(n);
    for(int i = 0; i < n; i++) {
        cin >> a[i];
    }

    vector<int> dp0(n, 1), dp1(n, 0);

    int ans = 0;

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < i; j++) {

            if(a[j] <= a[i]) {
                dp0[i] = max(dp0[i], dp0[j] + 1);

                if(dp1[j] > 0) {
                    dp1[i] = max(dp1[i], dp1[j] + 1);
                }
            }
            else {
                dp1[i] = max(dp1[i], dp0[j] + 1);
            }
        }

        ans = max(ans, dp1[i]);
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while(t--) solve();

    return 0;
}