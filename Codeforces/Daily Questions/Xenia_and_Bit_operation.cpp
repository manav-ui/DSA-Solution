#include<bits/stdc++.h>
using namespace std;

class Segment{
public:
    int n;
    vector<int> tree;
    vector<int> num;

    Segment(int n){
        this->n = n;
        tree.resize(2*n, 0);
        num.resize(n);
    }

    void build(int node, int left, int right, bool isOr){
        if(left == right){
            tree[node] = num[left];
            return;
        }

        int mid = left + (right-left)/2;

        build(2*node, left, mid, !isOr);
        build(2*node+1, mid+1, right, !isOr);

        if(isOr){
            tree[node] = tree[2*node] | tree[2*node+1];
        }
        else{
            tree[node] = tree[2*node] ^ tree[2*node+1];
        }
    }

    void update(int node, int left, int right,
                int idx, int val, bool isOr){

        if(left == right){
            tree[node] = val;
            return;
        }

        int mid = left + (right-left)/2;

        if(idx <= mid){
            update(2*node, left, mid, idx, val, !isOr);
        }
        else{
            update(2*node+1, mid+1, right, idx, val, !isOr);
        }

        if(isOr){
            tree[node] = tree[2*node] | tree[2*node+1];
        }
        else{
            tree[node] = tree[2*node] ^ tree[2*node+1];
        }
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    int sz = 1 << n;

    Segment s(sz);

    for(int i = 0; i < sz; i++){
        cin >> s.num[i];
    }

    bool isOr = n % 2;

    s.build(1, 0, sz-1, isOr);

    while(q--){
        int p, b;
        cin >> p >> b;

        s.update(1, 0, sz-1, p-1, b, isOr);

        cout << s.tree[1] << '\n';
    }

    return 0;
}