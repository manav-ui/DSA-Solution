//https://cses.fi/problemset/task/1649/?utm_source=chatgpt.com
#include<bits/stdc++.h>
using namespace std;
class Segment{
    public :
    vector<int> tree;
    vector<int> num;
    Segment(int n){
        tree.resize(4*n, 0);
        num.resize(n, 0);
    }

    void build(int node , int left, int right){
        if(left == right ){
            tree[node] = num[left];
            return;
        }
        int mid = left + (right - left) / 2;
        build(2*node + 1, left ,  mid );
        build(2*node + 2,   mid + 1, right);

        tree[node] = min(tree[2*node + 1], tree[2*node + 2]);
    }

    int query(int node, int left , int right , int x , int y){
        if(x > right || y < left) return INT_MAX;
        if(left >= x && right <= y) return tree[node];
        int mid = left + (right - left) /2;
        int a = query(2*node + 1, left, mid, x, y);
        int b = query(2*node + 2, mid+1, right, x, y);
        return min(a, b);
    }
    void update(int node, int left , int right , int val ,int k ){
        if(left == right) {
            tree[node] = val;
            return;
        }
        int mid = left + (right - left) / 2;
        if(k <= mid){
            update(2*node+1, left , mid, val, k);
        }else{
            update(2*node+2,  mid+1, right, val, k);
        }
        tree[node] = min(tree[2*node + 1] , tree[2*node + 2]);
    }
};

int main(){
    int n , m;
    cin >> n >> m;
    Segment seg(n);
    for(int i = 0; i < n; i++){
        cin >> seg.num[i];
    }
    seg.build(0, 0, n - 1);
    for(int i = 0; i < m ; i++){
        int x, l , r;
        cin>> x >> l >> r;
        if(x == 1) {
            seg.update(0, 0, n-1, r, l - 1);
        }else{
            cout << seg.query(0, 0, n - 1, l - 1, r - 1) << endl;
        }
        
    }

    return 0;
}