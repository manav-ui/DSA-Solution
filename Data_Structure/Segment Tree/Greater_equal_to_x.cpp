
#include <bits/stdc++.h>
using namespace std;

vector<int> arr;
vector<int> tree;

// Build maximum segment tree
void build(int node, int l, int r) {
    if (l == r) {
        tree[node] = arr[l];
        return;
    }

    int mid = (l + r) / 2;

    build(2 * node, l, mid);
    build(2 * node + 1, mid + 1, r);

    tree[node] = max(
        tree[2 * node],
        tree[2 * node + 1]
    );
}

// Point update
void update(int node, int l, int r,
            int idx, int val) {

    if (l == r) {
        arr[idx] = val;
        tree[node] = val;
        return;
    }

    int mid = (l + r) / 2;

    if (idx <= mid) {
        update(2 * node, l, mid, idx, val);
    } else {
        update(2 * node + 1, mid + 1, r,
               idx, val);
    }

    tree[node] = max(
        tree[2 * node],
        tree[2 * node + 1]
    );
}

// Find first element >= x
int first_above(int node, int l, int r, int x) {

    // No valid element in this segment
    if (tree[node] < x) {
        return -1;
    }

    // Found the answer
    if (l == r) {
        return l;
    }

    int mid = (l + r) / 2;

    // Check whether left child contains
    // a valid element
    if (tree[2 * node] >= x) {
        return first_above(
            2 * node, l, mid, x
        );
    }

    // Otherwise search right child
    return first_above(
        2 * node + 1, mid + 1, r, x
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
        int type;
        cin >> type;

        if (type == 1) {
            int idx, val;
            cin >> idx >> val;

            update(1, 0, n - 1, idx, val);
        } else {
            int x;
            cin >> x;

            cout << first_above(
                1, 0, n - 1, x
            ) << '\n';
        }
    }

    return 0;
}
