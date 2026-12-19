
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int N;
    cin >> N;

    vector<int> X(N);
    for (auto &it : X) {
        cin >> it;
    }

    vector<int> ans(N, INT_MAX);

    // Left to right
    int prev = -1;

    for (int i = 1; i < N; i++) {
        if (X[i] != X[i - 1]) {
            prev = i - 1;
        }

        if (prev != -1) {
            ans[i] = min(ans[i], i - prev);
        }
    }

    // Right to left
    int nxt = -1;

    for (int i = N - 2; i >= 0; i--) {
        if (X[i] != X[i + 1]) {
            nxt = i + 1;
        }

        if (nxt != -1) {
            ans[i] = min(ans[i], nxt - i);
        }
    }

    for (int i = 0; i < N; i++) {
        cout << ans[i] << " ";
    }

    cout << '\n';
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}
