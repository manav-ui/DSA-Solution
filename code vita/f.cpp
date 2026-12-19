#include <bits/stdc++.h>
using namespace std;

typedef pair<long long,long long> P;

vector<vector<int>> adj;
vector<char> vis;
long long cnt = 0;

void go(int u, int start, int depth) {
    for (int v : adj[u]) {
        if (v == start) {
            if (depth >= 2) cnt++;
        } else if (!vis[v]) {
            vis[v] = 1;
            go(v, start, depth + 1);
            vis[v] = 0;
        }
    }
}

int main() {
    int n;
    cin >> n;
    vector<array<long long,4>> seg(n);
    map<P,int> id;
    vector<P> pts;
    auto getId = [&](P p) {
        auto it = id.find(p);
        if (it != id.end()) return it->second;
        int k = pts.size();
        id[p] = k;
        pts.push_back(p);
        return k;
    };
    for (auto &s : seg) {
        cin >> s[0] >> s[1] >> s[2] >> s[3];
        getId({s[0], s[1]});
        getId({s[2], s[3]});
    }
    long long hx, hy;
    cin >> hx >> hy;
    int house = getId({hx, hy});

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            long long x1 = seg[i][0], y1 = seg[i][1], x2 = seg[i][2], y2 = seg[i][3];
            long long x3 = seg[j][0], y3 = seg[j][1], x4 = seg[j][2], y4 = seg[j][3];
            long long d = (x2 - x1) * (y4 - y3) - (y2 - y1) * (x4 - x3);
            if (d == 0) continue;
            long long tn = (x3 - x1) * (y4 - y3) - (y3 - y1) * (x4 - x3);
            long long un = (x3 - x1) * (y2 - y1) - (y3 - y1) * (x2 - x1);
            if (d < 0) { d = -d; tn = -tn; un = -un; }
            if (tn < 0 || tn > d || un < 0 || un > d) continue;
            long long ox = tn * (x2 - x1);
            long long oy = tn * (y2 - y1);
            if (ox % d != 0 || oy % d != 0) continue;
            getId({x1 + ox / d, y1 + oy / d});
        }
    }

    int m = pts.size();
    set<pair<int,int>> edges;
    for (auto &s : seg) {
        long long ax = s[0], ay = s[1], bx = s[2], by = s[3];
        if (ax == bx && ay == by) continue;
        vector<pair<long long,int>> on;
        for (int i = 0; i < m; i++) {
            long long px = pts[i].first, py = pts[i].second;
            long long cr = (bx - ax) * (py - ay) - (by - ay) * (px - ax);
            if (cr != 0) continue;
            if (px < min(ax, bx) || px > max(ax, bx)) continue;
            if (py < min(ay, by) || py > max(ay, by)) continue;
            long long d = (px - ax) * (px - ax) + (py - ay) * (py - ay);
            on.push_back({d, i});
        }
        sort(on.begin(), on.end());
        for (size_t i = 0; i + 1 < on.size(); i++) {
            int u = on[i].second, v = on[i + 1].second;
            if (u == v) continue;
            edges.insert({min(u, v), max(u, v)});
        }
    }

    adj.assign(m, {});
    for (auto &e : edges) {
        adj[e.first].push_back(e.second);
        adj[e.second].push_back(e.first);
    }

    vis.assign(m, 0);
    vis[house] = 1;
    go(house, house, 0);

    cout << cnt / 2 << endl;
    return 0;
}