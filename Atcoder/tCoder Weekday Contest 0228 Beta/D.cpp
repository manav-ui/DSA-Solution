#include <bits/stdc++.h>
using namespace std;

class DSU {
public:
    vector<int> parent, sz;

    DSU(int n) {
        parent.resize(n + 1);
        sz.resize(n + 1, 1);

        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] == x)
            return x;

        return parent[x] = find(parent[x]);
    }

    void unite(int u, int v) {
        u = find(u);
        v = find(v);

        if (u == v) return;

        if (sz[u] < sz[v])
            swap(u, v);

        parent[v] = u;
        sz[u] += sz[v];
    }
};

void solve() {
    int n, m;
    cin >> n >> m;

    DSU dsu(n);

    vector<int> degree(n + 1, 0);
    vector<int> odd(n + 1, 0);
    vector<bool> hasEdge(n + 1, false);

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;

        degree[u]++;
        degree[v]++;

        dsu.unite(u, v);
    }

    for (int i = 1; i <= n; i++) {
        if (degree[i] == 0) continue;

        int root = dsu.find(i);

        hasEdge[root] = true;

        if (degree[i] % 2 == 1) {
            odd[root]++;
        }
    }

    long long ans = 0;

    for (int i = 1; i <= n; i++) {
        if (hasEdge[i]) {
            ans += max(1, odd[i] / 2);
        }
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}