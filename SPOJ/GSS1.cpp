#include<bits/stdc++.h>
using namespace std;

struct Node{
    int sum, pref, suf, seg;
};

class Segment{
public:
    vector<Node> tree;
    vector<int> num;

    Segment(int n){
        tree.resize(4*n);
        num.resize(n);
    }

    Node merge(Node a, Node b){
        Node res;

        res.sum = a.sum + b.sum;
        res.pref = max(a.pref, a.sum + b.pref);
        res.suf = max(b.suf, b.sum + a.suf);
        res.seg = max({a.seg, b.seg, a.suf + b.pref});

        return res;
    }

    void build(int node, int left, int right){
        if(left == right){
            int x = num[left];
            tree[node] = {x, x, x, x};
            return;
        }

        int mid = left + (right-left)/2;

        build(2*node+1, left, mid);
        build(2*node+2, mid+1, right);

        tree[node] = merge(tree[2*node+1], tree[2*node+2]);
    }

    Node query(int node, int left, int right, int x, int y){
        if(left >= x && right <= y){
            return tree[node];
        }

        int mid = left + (right-left)/2;

        if(y <= mid){
            return query(2*node+1, left, mid, x, y);
        }

        if(x > mid){
            return query(2*node+2, mid+1, right, x, y);
        }

        Node a = query(2*node+1, left, mid, x, y);
        Node b = query(2*node+2, mid+1, right, x, y);

        return merge(a, b);
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    Segment s(n);

    for(int i = 0; i < n; i++){
        cin >> s.num[i];
    }

    s.build(0, 0, n-1);

    int q;
    cin >> q;

    while(q--){
        int x, y;
        cin >> x >> y;

        cout << s.query(0, 0, n-1, x-1, y-1).seg << '\n';
    }

    return 0;
}