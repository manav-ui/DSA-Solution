#include<bits/stdc++.h>
using namespace std;

void solve(){
    int t;
    cin >> t;

    while(t--){
        int n;
        cin >> n;

        vector<long long> a(n);
        for(int i = 0; i < n; i++){
            cin >> a[i];
        }

        long long inf = LLONG_MAX / 4;
        vector<vector<long long>> dp(n, vector<long long>(2, inf));

        dp[0][0] = 0;
        dp[1][0] = abs(a[0] - a[1]);
        dp[1][1] = abs(a[0] - a[1]);

        for(int i = 2; i < n; i++){
            dp[i][0] = min(
                dp[i-1][0] + abs(a[i-1] - a[i]),
                dp[i-1][1] + abs(a[i-2] - a[i])
            );

            long long cost = abs(a[i] - a[i-1]);

            dp[i][1] = dp[i-2][0] + abs(a[i-2] - a[i]) + cost;

            if(i >= 3){
                dp[i][1] = min(
                    dp[i][1],
                    dp[i-2][1] + abs(a[i-3] - a[i]) + cost
                );
            }
        }

        long long ans = min(dp[n-1][0], dp[n-1][1]);
        cout << ans << endl;
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}