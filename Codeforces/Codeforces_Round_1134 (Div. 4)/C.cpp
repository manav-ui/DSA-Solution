
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;

    vector<int> h(n);

    for (auto &x : h) {
        cin >> x;
    }

    sort(h.begin(), h.end());

    vector<int> left, middle, right;

    for (int i = 0; i < n;) {

        int j = i;

        while (j < n && h[j] == h[i]) {
            j++;
        }

        int freq = j - i;

        left.push_back(h[i]);
        
        if (freq >= 2) {
            right.push_back(h[i]);
        }

        for (int k = 2; k < freq; k++) {
            middle.push_back(h[i]);
        }

        i = j;
    }

    reverse(right.begin(), right.end());

    int ans = left.size() + right.size();

    cout << ans << "\n";

    for (int x : left) cout << x << " ";
    for (int x : middle) cout << x << " ";
    for (int x : right) cout << x << " ";

    cout << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        solve();
    }

    return 0;
}
