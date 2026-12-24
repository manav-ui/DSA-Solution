
#include<bits/stdc++.h>
using namespace std;

class Segment {
public:
    vector<int> tree;
    vector<int> a;

    Segment(int n) {
        tree.resize(4 * n, 0);
        a.resize(n);
    }

    void build(int node, int left, int right) {
        if(left == right) {
            tree[node] = a[left];
            return;
        }

        int mid = left + (right - left) / 2;

        build(2 * node + 1, left, mid);
        build(2 * node + 2, mid + 1, right);

        tree[node] = max(tree[2 * node + 1],
                         tree[2 * node + 2]);
    }

    void update(int node, int left, int right, int idx, int val) {
        if(left == right) {
            tree[node] = val;
            return;
        }

        int mid = left + (right - left) / 2;

        if(idx <= mid)
            update(2 * node + 1, left, mid, idx, val);
        else
            update(2 * node + 2, mid + 1, right, idx, val);

        tree[node] = max(tree[2 * node + 1],
                         tree[2 * node + 2]);
    }

    int query(int node, int left, int right, int val) {
        if(tree[node] < val)
            return -1;

        if(left == right)
            return left;

        int mid = left + (right - left) / 2;

        if(tree[2 * node + 1] >= val)
            return query(2 * node + 1, left, mid, val);

        return query(2 * node + 2, mid + 1, right, val);
    }
};

void solve() {
    int n, m;
    cin >> n >> m;

    Segment seg(n);

    for(int i = 0; i < n; i++) {
        cin >> seg.a[i];
    }

    seg.build(0, 0, n - 1);

    while(m--) {
        int type;
        cin >> type;

        if(type == 1) {
            int idx, val;
            cin >> idx >> val;

            seg.update(0, 0, n - 1, idx, val);
        }
        else {
            int val;
            cin >> val;

            cout << seg.query(0, 0, n - 1, val) << '\n';
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}
