
#include<bits/stdc++.h>
using namespace std;

class Segment {
public:

    struct Node {
        long long sum;
        int left, right;
    };

    int n;
    vector<long long> num;
    vector<Node> tree;
    vector<int> roots;

    Segment(vector<long long>& a) {
        num = a;
        n = a.size();

        roots.push_back(build(0, n-1));
    }

    int newNode(long long sum, int left = -1,
                              int right = -1) {

        tree.push_back({sum, left, right});

        return (int)tree.size()-1;
    }

    int build(int left, int right) {

        if(left == right) {
            return newNode(num[left]);
        }

        int mid = left + (right-left)/2;

        int a = build(left, mid);
        int b = build(mid+1, right);

        return newNode(tree[a].sum + tree[b].sum,
                       a, b);
    }

    int update(int node, int left, int right,
               int idx, long long val) {

        if(left == right) {
            return newNode(val);
        }

        int mid = left + (right-left)/2;

        int a = tree[node].left;
        int b = tree[node].right;

        if(idx <= mid) {
            a = update(a, left, mid, idx, val);
        }
        else {
            b = update(b, mid+1, right, idx, val);
        }

        return newNode(tree[a].sum + tree[b].sum,
                       a, b);
    }

    long long query(int node, int left, int right,
                    int x, int y) {

        if(x > right || y < left)
            return 0;

        if(left >= x && right <= y)
            return tree[node].sum;

        int mid = left + (right-left)/2;

        long long a = query(tree[node].left,
                            left, mid, x, y);

        long long b = query(tree[node].right,
                            mid+1, right, x, y);

        return a+b;
    }

    void update(int version, int idx, long long val) {

        int root = update(roots[version],
                          0, n-1, idx, val);

        roots.push_back(root);
    }

    long long query(int version, int x, int y) {

        return query(roots[version],
                     0, n-1, x, y);
    }
};

int main() {

    int n, q;
    cin >> n >> q;

    vector<long long> a(n);

    for(int i = 0; i < n; i++) {
        cin >> a[i];
    }

    Segment seg(a);

    while(q--) {

        int type;
        cin >> type;

        if(type == 1) {

            int version, idx;
            long long val;

            cin >> version >> idx >> val;

            seg.update(version, idx, val);
        }
        else {

            int version, l, r;

            cin >> version >> l >> r;

            cout << seg.query(version, l, r)
                 << '\n';
        }
    }

    return 0;
}
