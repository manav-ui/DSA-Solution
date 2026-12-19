//https://www.spoj.com/problems/DOSA/

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;

    vector<long long> lis;

    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;

        long long b = x - i;

        if (b < 1) continue;

        auto it = upper_bound(lis.begin(), lis.end(), b);

        if (it == lis.end()) {
            lis.push_back(b);
        } else {
            *it = b;
        }
    }

    cout << n - lis.size() << '\n';

    return 0;
}
