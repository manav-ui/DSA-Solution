//https://www.spoj.com/problems/KGSS/
#include<bits/stdc++.h>
using namespace std;

struct Node{
    int mx1, mx2;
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

        if(a.mx1 >= b.mx1){
            res.mx1 = a.mx1;
            res.mx2 = max(a.mx2, b.mx1);
        }
        else{
            res.mx1 = b.mx1;
            res.mx2 = max(b.mx2, a.mx1);
        }

        return res;
    }

    void build(int node, int left, int right){
        if(left == right){
            tree[node] = {num[left], -1};
            return;
        }

        int mid = left + (right-left)/2;

        build(2*node+1, left, mid);
        build(2*node+2, mid+1, right);

        tree[node] = merge(tree[2*node+1],
                           tree[2*node+2]);
    }

    void update(int node, int left, int right,
                int idx, int val){

        if(left == right){
            tree[node] = {val, -1};
            return;
        }

        int mid = left + (right-left)/2;

        if(idx <= mid){
            update(2*node+1, left, mid, idx, val);
        }
        else{
            update(2*node+2, mid+1, right, idx, val);
        }

        tree[node] = merge(tree[2*node+1],
                           tree[2*node+2]);
    }

    Node query(int node, int left, int right,
               int x, int y){

        if(x > right || y < left){
            return {-1, -1};
        }

        if(left >= x && right <= y){
            return tree[node];
        }

        int mid = left + (right-left)/2;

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
        char type;
        int x, y;

        cin >> type >> x >> y;

        if(type == 'U'){
            s.update(0, 0, n-1, x-1, y);
        }
        else{
            Node ans = s.query(0, 0, n-1, x-1, y-1);

            cout << ans.mx1 + ans.mx2 << '\n';
        }
    }

    return 0;
}