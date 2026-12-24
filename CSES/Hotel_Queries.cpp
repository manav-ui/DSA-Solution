
#include<bits/stdc++.h>
using namespace std;

class Segment {
public:
    vector<int> tree;
    vector<int> hotel;

    Segment(int n) {
        tree.resize(4 * n, 0);
        hotel.resize(n);
    }

    void build(int node, int left, int right) {
        if(left == right) {
            tree[node] = hotel[left];
            return;
        }

        int mid = left + (right - left) / 2;

        build(2 * node + 1, left, mid);
        build(2 * node + 2, mid + 1, right);

        tree[node] = max(tree[2 * node + 1],
                         tree[2 * node + 2]);
    }

    int query(int node, int left, int right, int val) {
        if(tree[node] < val)
            return -1;

        if(left == right) {
            tree[node] -= val;
            return left;
        }

        int mid = left + (right - left) / 2;
        int ans;

        if(tree[2 * node + 1] >= val) {
            ans = query(2 * node + 1, left, mid, val);
        }
        else {
            ans = query(2 * node + 2, mid + 1, right, val);
        }

        tree[node] = max(tree[2 * node + 1],
                         tree[2 * node + 2]);

        return ans;
    }
};

void solve() {
    int n, m;
    cin >> n >> m;

    Segment seg(n);

    for(int i = 0; i < n; i++) {
        cin >> seg.hotel[i];
    }

    seg.build(0, 0, n - 1);

    while(m--) {
        int val;
        cin >> val;

        cout << seg.query(0, 0, n - 1, val) + 1 << " ";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}
