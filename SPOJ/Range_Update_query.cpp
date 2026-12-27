//https://cses.fi/problemset/task/1651/?utm_source=chatgpt.com

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
class Segment{
    public:
    vector<ll> tree;
    vector<ll> num ;
    int n;
    Segment(int n ){
        tree.resize(4*n);
        num.resize(n);
        this -> n = n;
    }

    void build(int node, int left , int right ){
        if(left == right ){
            tree[node] = num[left];
            return ;
        }
        int mid = left +(right - left ) /2;
        build(2*node , left, mid);
        build(2*node + 1, mid + 1, right);
    }

    void update(int node , int left ,int right , int x, int y , int val ){
        if(left > y || right < x) return ;
        if(left >= x && right <= y){
            tree[node] += val;
            return ;
        }

        int mid = left +(right - left)/ 2;
        update(2*node, left, mid , x, y, val);
        update(2*node+1, mid + 1, right , x, y, val);

    }
    ll query(int node , int left , int right , int index){
        if(left == right ) return tree[node];

        ll sum = 0;
        sum += tree[node];

        int mid = left + (right - left) /2;
        if(index <= mid ){
            return sum +=query(2*node, left, mid, index) ;
        }else{
            return sum +=query(2*node + 1,  mid + 1, right, index) ;
        }
    }
};

int main(){
    int n , q;
    cin >> n >> q;
    Segment s(n);
    for(int i= 0; i < n; i++){
        cin>> s.num[i] ;
    }
    s.build(1, 0 , n-1);
    for(int i = 0; i < q; i++){
        int a;
        cin>> a;
        if(a==1){
            int x, y, val;
            cin >> x>> y >> val;
            s.update(1 , 0, n-1, x - 1, y -1, val);

        }else{
            int u;
            cin >> u;

            cout << s.query(1, 0, n-1, u - 1) << endl;
        }
    }
    return 0;
}




///  using fenwick Tree + difference array

/*
#include<bits/stdc++.h>
using namespace std;

class Fenwick {
public:
    vector<long long> bit;
    int n;

    Fenwick(int n) {
        this->n = n;
        bit.resize(n+1, 0);
    }

    void update(int i, long long val) {
        while(i <= n) {
            bit[i] += val;
            i += (i & -i);
        }
    }

    long long query(int i) {
        long long sum = 0;

        while(i > 0) {
            sum += bit[i];
            i -= (i & -i);
        }

        return sum;
    }

    void rangeUpdate(int l, int r, long long val) {
        update(l, val);
        update(r+1, -val);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    Fenwick f(n);

    long long prev = 0;

    for(int i = 1; i <= n; i++) {
        long long x;
        cin >> x;

        f.bit[i] += x - prev;

        int j = i + (i & -i);

        if(j <= n) {
            f.bit[j] += f.bit[i];
        }

        prev = x;
    }

    while(q--) {
        int type;
        cin >> type;

        if(type == 1) {
            int l, r;
            long long u;
            cin >> l >> r >> u;

            f.rangeUpdate(l, r, u);
        }
        else {
            int k;
            cin >> k;

            cout << f.query(k) << '\n';
        }
    }

    return 0;
} */