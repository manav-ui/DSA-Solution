#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, k;
    cin >> n >> m >> k;

    vector<long long> a(n);

    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    sort(a.begin(), a.end());

    long long ans = 0;

    for (int i = 0; i < k; i++) {
        ans += a[i];
    }

    ans += 1LL * (m - k) * a[0];

    cout << ans << endl;
}