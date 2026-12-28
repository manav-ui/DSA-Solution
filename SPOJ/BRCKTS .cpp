// https://www.spoj.com/problems/BRCKTS/
#include<bits/stdc++.h>
using namespace std;

struct Node{
    int open, close;
};

class SegmentTree{
public:
    int n;
    string s;
    vector<Node> tree;

    SegmentTree(int n, string s){
        this->n = n;
        this->s = s;
        tree.resize(4*n, {0, 0});
    }

    Node merge(Node a, Node b){
        int matched = min(a.open, b.close);

        return {
            a.open + b.open - matched,
            a.close + b.close - matched
        };
    }

    void build(int node, int l, int r){
        if(l == r){
            if(s[l] == '('){
                tree[node] = {1, 0};
            }
            else{
                tree[node] = {0, 1};
            }
            return;
        }

        int mid = l + (r-l)/2;

        build(2*node, l, mid);
        build(2*node+1, mid+1, r);

        tree[node] = merge(tree[2*node], tree[2*node+1]);
    }

    void update(int node, int l, int r, int idx){
        if(l == r){
            swap(tree[node].open, tree[node].close);
            return;
        }

        int mid = l + (r-l)/2;

        if(idx <= mid){
            update(2*node, l, mid, idx);
        }
        else{
            update(2*node+1, mid+1, r, idx);
        }

        tree[node] = merge(tree[2*node], tree[2*node+1]);
    }

    bool check(){
        return tree[1].open == 0 && tree[1].close == 0;
    }
};

void solve(int t){
    int n;
    cin >> n;

    string s;
    cin >> s;

    SegmentTree st(n, s);

    st.build(1, 0, n-1);

    int m;
    cin >> m;

    cout << "Test " << t << ":\n";

    while(m--){
        int k;
        cin >> k;

        if(k == 0){
            cout << (st.check() ? "YES" : "NO") << '\n';
        }
        else{
            st.update(1, 0, n-1, k-1);
        }
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    for(int t = 1; t <= 10; t++){
        solve(t);
    }

    return 0;
}