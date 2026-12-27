#include<bits/stdc++.h>
using namespace std;
class Segment{
    public: 
        int n ; 
        vector<long long> tree;
        vector<int> nums;
        Segment(int n ){
            this -> n = n;
            tree.resize(4*n, 0);
            nums.resize(n);
        }

        void build(int node , int left , int right){
            if(left == right ){
                tree[node] = 1;
                return ;
            }

            int mid = left + (right - left) / 2;
            build(2*node, left, mid);
            build(2*node+1, mid + 1, right);
            tree[node] = tree[2*node] + tree[2*node + 1];
            return ;
        }

        long long query(int node, int left, int right , int index){
            if(left == right ){
                tree[node] = 0;
                return nums[left];
            }
            int left_node = tree[2*node];
            int right_node = tree[2*node + 1];
            int mid = left + (right - left) / 2;
            int ans ;
            if(left_node >= index){
                ans =   query(2*node, left, mid, index);

            }else{
                ans= query(2*node + 1, mid + 1, right , index - left_node);
            }
            tree[node] = tree[2*node] + tree[2*node + 1] ;
            return ans;
        }
};
int main(){
    int  n ;
    cin >> n;
    Segment s(n);
    for(int i = 0; i < n; i++){
        cin >> s.nums[i];
    }
    s.build(1, 0, n-1);

    for(int i = 0; i < n; i++){
        int x ;
        cin >> x;
        cout << s.query(1, 0, n - 1, x) << " ";
    }
    return 0;
}

// #include<bits/stdc++.h>
// using namespace std;

// class Fenwick {
// public:
//     int n, step;
//     vector<int> bits, nums;

//     Fenwick(int n) {
//         this->n = n;
//         bits.resize(n+1, 0);
//         nums.resize(n+1, 0);

//         step = 1;
//         while(step*2 <= n) {
//             step *= 2;
//         }
//     }

//     void build() {
//         for(int i = 1; i <= n; i++) {
//             bits[i] = i & -i;
//         }
//     }

//     void update(int x, int val) {
//         while(x <= n) {
//             bits[x] += val;
//             x += x & -x;
//         }
//     }

//     int findKth(int k) {
//         int idx = 0;

//         for(int jump = step; jump > 0; jump >>= 1) {
//             int next = idx + jump;

//             if(next <= n && bits[next] < k) {
//                 idx = next;
//                 k -= bits[next];
//             }
//         }

//         return idx + 1;
//     }
// };

// int main() {
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);

//     int n;
//     cin >> n;

//     Fenwick f(n);

//     for(int i = 1; i <= n; i++) {
//         cin >> f.nums[i];
//     }

//     f.build();

//     for(int i = 0; i < n; i++) {
//         int k;
//         cin >> k;

//         int idx = f.findKth(k);

//         cout << f.nums[idx] << " ";

//         f.update(idx, -1);
//     }

//     return 0;
// }