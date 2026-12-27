#include<bits/stdc++.h>
using namespace std;

class Fenwick {
public:
    vector<long long> bits;
    int n;

    Fenwick(int n) {
        this->n = n;
        bits.resize(n+1, 0);
    }

    void update(int x, long long k) {
        while(x <= n) {
            bits[x] += k;
            x += x & -x;
        }
    }

    long long query(int x) {
        long long sum = 0;

        while(x > 0) {
            sum += bits[x];
            x -= x & -x;
        }

        return sum;
    }

    void rangeUpdate(int l, int r, long long val) {
        update(l, val);
        update(r+1, -val);
    }
};

void solve() {
    int n, u;
    cin >> n >> u;

    Fenwick f(n);

    while(u--) {
        int l, r, val;
        cin >> l >> r >> val;

        f.rangeUpdate(l+1, r+1, val);
    }

    int q;
    cin >> q;

    while(q--) {
        int idx;
        cin >> idx;

        cout << f.query(idx+1) << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while(t--) {
        solve();
    }

    return 0;
}
