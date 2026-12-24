
#include <bits/stdc++.h>
using namespace std;

vector<int> arr;
vector<int> tree;

// Build sum segment tree
void build(int node, int l, int r) {
    if (l == r) {
        tree[node] = arr[l];
        return;
    }

    int mid = (l + r) / 2;

    build(2 * node, l, mid);
    build(2 * node + 1, mid + 1, r);

    tree[node] = tree[2 * node]
               + tree[2 * node + 1];
}

// Toggle an element: 0 -> 1 or 1 -> 0
void update(int node, int l, int r, int idx) {
    if (l == r) {
        arr[idx] ^= 1;
        tree[node] = arr[idx];
        return;
    }

    int mid = (l + r) / 2;

    if (idx <= mid) {
        update(2 * node, l, mid, idx);
    } else {
        update(2 * node + 1, mid + 1, r, idx);
    }

    tree[node] = tree[2 * node]
               + tree[2 * node + 1];
}

// Find index of kth one (zero-based)
int find_kth(int node, int l, int r, int k) {

    if (l == r) {
        return l;
    }

    int mid = (l + r) / 2;

    int leftSum = tree[2 * node];

    if (k < leftSum) {
        return find_kth(
            2 * node, l, mid, k
        );
    }

    return find_kth(
        2 * node + 1,
        mid + 1,
        r,
        k - leftSum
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

    while (m--) {
        int type, x;
        cin >> type >> x;

        if (type == 1) {
            update(1, 0, n - 1, x);
        } else {
            if (x < 0 || x >= tree[1]) {
                cout << -1 << '\n';
            } else {
                cout << find_kth(
                    1, 0, n - 1, x
                ) << '\n';
            }
        }
    }

    return 0;
}
