#include <bits/stdc++.h>
using namespace std;

using ll = long long;

class SegmentTree {
public:
    int n;
    vector<ll> tree, lazy;

    SegmentTree(vector<int>& a) {
        n = a.size();
        tree.resize(4 * n, 0);
        lazy.resize(4 * n, 0);

        build(1, 0, n - 1, a);
    }

    void build(int node, int start, int end, vector<int>& a) {
        if (start == end) {
            tree[node] = a[start];
            return;
        }

        int mid = (start + end) / 2;

        build(2 * node, start, mid, a);
        build(2 * node + 1, mid + 1, end, a);

        tree[node] = tree[2 * node] + tree[2 * node + 1];
    }

    void push(int node, int start, int end) {
        if (lazy[node] != 0) {
            tree[node] += (end - start + 1) * lazy[node];

            if (start != end) {
                lazy[2 * node] += lazy[node];
                lazy[2 * node + 1] += lazy[node];
            }

            lazy[node] = 0;
        }
    }

    void update(int node, int start, int end,
                int l, int r, ll val) {

        push(node, start, end);

        if (start > r || end < l)
            return;

        if (start >= l && end <= r) {
            lazy[node] += val;
            push(node, start, end);
            return;
        }

        int mid = (start + end) / 2;

        update(2 * node, start, mid, l, r, val);
        update(2 * node + 1, mid + 1, end, l, r, val);

        tree[node] = tree[2 * node] + tree[2 * node + 1];
    }

    ll query(int node, int start, int end, int l, int r) {

        push(node, start, end);

        if (start > r || end < l)
            return 0;

        if (start >= l && end <= r)
            return tree[node];

        int mid = (start + end) / 2;

        return query(2 * node, start, mid, l, r)
             + query(2 * node + 1, mid + 1, end, l, r);
    }

    void update(int l, int r, ll val) {
        update(1, 0, n - 1, l, r, val);
    }

    ll query(int l, int r) {
        return query(1, 0, n - 1, l, r);
    }
};

int main() {
    vector<int> a = {1, 2, 3, 4, 5};

    SegmentTree st(a);

    cout << st.query(0, 4) << endl;

    st.update(1, 3, 10);

    cout << st.query(0, 4) << endl;
    cout << st.query(1, 3) << endl;

    return 0;
}