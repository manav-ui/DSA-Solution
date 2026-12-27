#include<bits/stdc++.h>
using namespace std;

class Fenwick {
public:
    vector<long long> bits;
    vector<long long> nums;
    int n;

    Fenwick(int n) {
        this->n = n;
        bits.resize(n+1, 0);
        nums.resize(n+1, 0);
    }

    void update(int x, long long k) {
        long long diff = k - nums[x];
        nums[x] = k;

        while(x <= n) {
            bits[x] += diff;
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
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    Fenwick f(n);

    for(int i = 1; i <= n; i++) {
        cin >> f.nums[i];

        f.bits[i] += f.nums[i];

        int j = i + (i & -i);

        if(j <= n) {
            f.bits[j] += f.bits[i];
        }
    }

    while(q--) {
        int type, x, y;
        cin >> type >> x >> y;

        if(type == 1) {
            f.update(x, y);
        } else {
            cout << f.query(y) - f.query(x-1) << '\n';
        }
    }

    return 0;
}