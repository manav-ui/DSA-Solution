//https://cses.fi/problemset/task/1647/?utm_source=chatgpt.com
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
        int x , y;
        cin >> x >> y;
        cout << seg.query(0, 0, n - 1, x - 1, y - 1) << endl;
    }

    return 0;
}