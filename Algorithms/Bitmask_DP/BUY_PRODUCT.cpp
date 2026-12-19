// You are given the prices of \(k\) products over \(n\) days.
// You need to buy each product exactly once. However, you are allowed to buy at most one product per day.
// Your task is to find the minimum possible total price required to buy all \(k\) products.

//INPUT:
// (k): Number of products.
// (n): Number of days.
// price[x][d]: Price of product (x) on day (d).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int k, n;
    cin >> k >> n;

    vector<vector<int>> price(k, vector<int>(n));

    for (int i = 0; i < k; i++) {
        for (int j = 0; j < n; j++) {
            cin >> price[i][j];
        }
    }

    const int INF = 1e9;

    vector<vector<int>> dp(1 << k, vector<int>(n, INF));

    // Base case: buying nothing costs 0
    dp[0][0] = 0;

    // Buy one product on day 0
    for (int x = 0; x < k; x++) {
        dp[1 << x][0] = price[x][0];
    }

    // DP transitions
    for (int d = 1; d < n; d++) {
        for (int mask = 0; mask < (1 << k); mask++) {

            // Don't buy anything today
            dp[mask][d] = dp[mask][d - 1];

            // Buy product x today
            for (int x = 0; x < k; x++) {

                if (mask & (1 << x)) {

                    int prevMask = mask ^ (1 << x);

                    dp[mask][d] = min(
                        dp[mask][d],
                        dp[prevMask][d - 1] + price[x][d]
                    );
                }
            }
        }
    }

    cout << dp[(1 << k) - 1][n - 1] << '\n';

    return 0;
}