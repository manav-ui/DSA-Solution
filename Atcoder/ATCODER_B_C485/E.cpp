#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, m;
    if (!(cin >> n >> m)) return;

    vector<vector<pair<int, int>>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v, c;
        cin >> u >> v >> c;
        adj[u].push_back({v, c});
    }

    // Track up to 2 distinct colors used to reach each node
    vector<int> c1(n + 1, 0), c2(n + 1, 0);
    queue<tuple<int, int, int>> q;

    q.push({1, -1, 0});
    c1[1] = -1;

    while (!q.empty()) {
        auto [u, last, d] = q.front();
        q.pop();

        if (u == n) {
            cout << d << '\n';
            return;
        }

        for (auto [v, c] : adj[u]) {
            if (c == last) continue;

            if (c1[v] == 0) {
                c1[v] = c;
                q.push({v, c, d + 1});
            } else if (c1[v] != c && c2[v] == 0) {
                c2[v] = c;
                q.push({v, c, d + 1});
            }
        }
    }

    cout << -1 << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}