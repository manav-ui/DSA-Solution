#include<bits/stdc++.h>
using namespace std;

using ll = long long;

class SegmentTree{
public:
    int n;
    vector<ll> tree, lazy;

    SegmentTree(int n){
        this->n = n;
        tree.resize(4*n, 0);
        lazy.resize(4*n, 0);
    }

    void apply(int node, int l, int r, ll val){
        tree[node] += (r-l+1)*val;
        lazy[node] += val;
    }

    void push(int node, int l, int r){
        if(lazy[node] == 0 || l == r) return;

        int mid = l + (r-l)/2;

        apply(2*node, l, mid, lazy[node]);
        apply(2*node+1, mid+1, r, lazy[node]);

        lazy[node] = 0;
    }

    void update(int node, int l, int r,
                int ql, int qr, ll val){

        if(r < ql || l > qr) return;

        if(ql <= l && r <= qr){
            apply(node, l, r, val);
            return;
        }

        push(node, l, r);

        int mid = l + (r-l)/2;

        update(2*node, l, mid, ql, qr, val);
        update(2*node+1, mid+1, r, ql, qr, val);

        tree[node] = tree[2*node] + tree[2*node+1];
    }

    ll query(int node, int l, int r, int ql, int qr){

        if(r < ql || l > qr) return 0;

        if(ql <= l && r <= qr){
            return tree[node];
        }

        push(node, l, r);

        int mid = l + (r-l)/2;

        return query(2*node, l, mid, ql, qr) + query(2*node+1, mid+1, r, ql, qr);
    }
};

void solve(){
    int n, q;
    cin >> n >> q;

    SegmentTree st(n);

    while(q--){
        int type, l, r;
        cin >> type >> l >> r;

        l--;
        r--;

        if(type == 0){
            ll val;
            cin >> val;

            st.update(1, 0, n-1, l, r, val);
        }
        else{
            cout << st.query(1, 0, n-1, l, r) << '\n';
        }
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while(t--){
        solve();
    }

    return 0;
}