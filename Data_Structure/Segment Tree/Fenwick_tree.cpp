#include<bits/stdc++.h>
using namespace std;

class Fenwick {
public:
    vector<long long> bit;
    int n;

    Fenwick(int n) {
        this->n = n;
        bit.resize(n+1, 0);
    }

    void update(int i, long long val) {
        while(i <= n) {
            bit[i] += val;
            i += (i & -i);
        }
    }

    long long query(int i) {
        long long sum = 0;

        while(i > 0) {
            sum += bit[i];
            i -= (i & -i);
        }

        return sum;
    }

    long long rangeQuery(int l, int r) {
        return query(r) - query(l-1);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<long long> a(n+1);

    Fenwick f(n);

    // for(int i = 1; i <= n; i++) {  build fenwick
    //     cin >> a[i];
    //     f.update(i, a[i]);
    // }
    for(int i = 1; i <= n; i++) {
    cin >> a[i];

    f.bit[i] += a[i];

    int j = i + (i & -i);

    if(j <= n) {
        f.bit[j] += f.bit[i];
    }
}
    while(q--) {
        int type;
        cin >> type;

        if(type == 1) {
            int i;
            long long x;

            cin >> i >> x;

            f.update(i, x-a[i]);

            a[i] = x;
        }
        else {
            int l, r;
            cin >> l >> r;

            cout << f.rangeQuery(l, r) << '\n';
        }
    }

    return 0;
}