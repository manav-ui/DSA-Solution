#include<bits/stdc++.h>
using namespace std;

class Fenwick{
public:
    int n;
    vector<int> bits;

    Fenwick(int n){
        this->n = n;
        bits.resize(n+1, 0);
    }

    void update(int x, int val){
        while(x <= n){
            bits[x] += val;
            x += x & -x;
        }
    }

    int query(int x){
        int sum = 0;

        while(x > 0){
            sum += bits[x];
            x -= x & -x;
        }

        return sum;
    }
};

void solve(){
    int n;
    cin >> n;

    vector<int> nums(n);

    for(int i = 0; i < n; i++){
        cin >> nums[i];
    }

    vector<int> coord = nums;

    sort(coord.begin(), coord.end());

    coord.erase(unique(coord.begin(), coord.end()), coord.end());

    Fenwick f(coord.size());

    long long ans = 0;

    for(int i = n-1; i >= 0; i--){
        int x = lower_bound(coord.begin(), coord.end(), nums[i])
                - coord.begin() + 1;

        ans += f.query(x-1);

        f.update(x, 1);
    }

    cout << ans << '\n';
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