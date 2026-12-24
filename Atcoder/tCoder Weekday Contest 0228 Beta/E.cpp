#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Segment {
    int c, l, r;
};

struct Event {
    int x, type, l, r;
};

class Fenwick {
public:
    int n;
    vector<int> bit;

    Fenwick(int n) {
        this->n = n;
        bit.resize(n + 1, 0);
    }

    void update(int i, int val) {
        for (; i <= n; i += i & -i) {
            bit[i] += val;
        }
    }

    int query(int i) {
        int ans = 0;

        for (; i > 0; i -= i & -i) {
            ans += bit[i];
        }

        return ans;
    }

    int rangeQuery(int l, int r) {
        return query(r) - query(l - 1);
    }
};

vector<Segment> mergeSegments(vector<Segment>& a) {

    sort(a.begin(), a.end(), [](Segment& a, Segment& b) {
        if (a.c != b.c)
            return a.c < b.c;

        return a.l < b.l;
    });

    vector<Segment> res;

    for (auto s : a) {
        if (!res.empty() &&
            res.back().c == s.c &&
            s.l <= res.back().r + 1) {

            res.back().r = max(res.back().r, s.r);
        }
        else {
            res.push_back(s);
        }
    }

    return res;
}

void solve() {
    int n;
    cin >> n;

    vector<Segment> H, V;

    for (int i = 0; i < n; i++) {
        int t, c, l, r;
        cin >> t >> c >> l >> r;

        if (t == 1)
            H.push_back({c, l, r});
        else
            V.push_back({c, l, r});
    }

    H = mergeSegments(H);
    V = mergeSegments(V);

    ll ans = 0;

    vector<int> coords;
    vector<Event> events;

    for (auto [c, l, r] : H) {
        ans += 1LL * r - l + 1;

        coords.push_back(c);

        events.push_back({l, 0, c, c});
        events.push_back({r + 1, 1, c, c});
    }

    for (auto [c, l, r] : V) {
        ans += 1LL * r - l + 1;

        events.push_back({c, 2, l, r});
    }

    sort(coords.begin(), coords.end());

    coords.erase(
        unique(coords.begin(), coords.end()),
        coords.end()
    );

    sort(events.begin(), events.end(),
        [](Event& a, Event& b) {
            if (a.x != b.x)
                return a.x < b.x;

            return a.type < b.type;
        }
    );

    Fenwick ft(coords.size());

    for (auto [x, type, l, r] : events) {

        if (type == 0 || type == 1) {

            int idx = lower_bound(
                coords.begin(), coords.end(), l
            ) - coords.begin() + 1;

            if (type == 0)
                ft.update(idx, 1);
            else
                ft.update(idx, -1);
        }
        else {

            int left = lower_bound(
                coords.begin(), coords.end(), l
            ) - coords.begin() + 1;

            int right = upper_bound(
                coords.begin(), coords.end(), r
            ) - coords.begin();

            if (left <= right) {
                ans -= ft.rangeQuery(left, right);
            }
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