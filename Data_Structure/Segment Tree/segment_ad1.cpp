
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Node {
    ll sum;
    ll pref;
    ll suf;
    ll seg;
};

vector<ll> arr;
vector<Node> tree;

// Create a leaf node
Node make_node(ll v) {
    return {
        v,
        max(0LL, v),
        max(0LL, v),
        max(0LL, v)
    };
}

// Merge two children
Node merge(Node L, Node R) {
    Node ans;

    ans.sum = L.sum + R.sum;

    ans.pref = max(L.pref, L.sum + R.pref);

    ans.suf = max(R.suf, R.sum + L.suf);

    ans.seg = max({
        L.seg,
        R.seg,
        L.suf + R.pref
    });

    return ans;
}

// Build segment tree
void build(int node, int l, int r) {
    if (l == r) {
        tree[node] = make_node(arr[l]);
        return;
    }

    int mid = (l + r) / 2;

    build(2 * node, l, mid);
    build(2 * node + 1, mid + 1, r);

    tree[node] = merge(
        tree[2 * node],
        tree[2 * node + 1]
    );
}

// Point update
void update(int node, int l, int r,
            int idx, ll val) {

    if (l == r) {
        arr[idx] = val;
        tree[node] = make_node(val);
        return;
    }

    int mid = (l + r) / 2;

    if (idx <= mid) {
        update(2 * node, l, mid, idx, val);
    } else {
        update(2 * node + 1, mid + 1, r,
               idx, val);
    }

    tree[node] = merge(
        tree[2 * node],
        tree[2 * node + 1]
    );
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    arr.resize(n);
    tree.resize(4 * n);

    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    build(1, 0, n - 1);

    cout << tree[1].seg << '\n';

    while (m--) {
        int idx;
        ll val;

        cin >> idx >> val;

        update(1, 0, n - 1, idx, val);

        cout << tree[1].seg << '\n';
    }

    return 0;
}
