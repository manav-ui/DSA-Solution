//https://www.spoj.com/problems/KQUERY/
#include<bits/stdc++.h>
using namespace std;

class Segment{
    public:

        vector<vector<int>> tree;
        vector<int> num;
        int n ;

        Segment(int n){
            this -> n  = n;
            tree.resize(4*n);
            num.resize(n);
        }

        void build(int node, int left, int right ){
            if(left == right ){
                tree[node].push_back(num[left]) ;
                return ;
            }
            int mid = left + (right - left) / 2;
            build(2*node, left, mid);
            build(2*node + 1, mid+1, right) ;
            
            merge(tree[2*node].begin(),
              tree[2*node].end(),
              tree[2*node+1].begin(),
              tree[2*node+1].end(),
              back_inserter(tree[node]));
        }

        int find(int node, int left , int right , int x, int y,  int val){
            if(left > y || right < x) return 0;
            if(left >= x && right <= y){
                int a = upper_bound(tree[node].begin(), tree[node].end(), val) - tree[node].begin();
                return tree[node].size() - a;
            }

            int mid = left + (right - left) / 2;
            int a = find(2*node, left, mid, x, y, val);
            int b = find(2*node + 1,  mid + 1, right, x, y, val);

            return a + b;
        }

        int query(int x, int y , int val){
            return find(1, 0, n - 1 , x, y, val);
        }
};

int main(){
    int n ;
    cin >> n;
    Segment s(n);
    for(int i = 0; i < n; i++){
        cin >> s.num[i] ;
    }
    s.build(1, 0, n-1);

    int q; 
    cin >> q;
    for(int i = 0; i < q; i++){
        int x, y, k;
        cin >> x >> y>> k;
        cout << s.query(x-1, y-1, k) << endl;
    }
}