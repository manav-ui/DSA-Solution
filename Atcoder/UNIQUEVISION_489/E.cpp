#include<bits/stdc++.h>
using namespace std;

using ll = long long;

class Fenwick {
public:
    int n;
    vector<int> bit;

    Fenwick(int n) : n(n), bit(n+1, 0) {}

    void update(int i, int val){
        for(; i <= n; i += i & -i){
            bit[i] += val;
        }
    }

    int query(int i){
        int ans = 0;

        for(; i > 0; i -= i & -i){
            ans += bit[i];
        }

        return ans;
    }
};

void solve(){
    int n, m;
    cin >> n >> m;

    vector<pair<int,int>> intervals, queries;

    for(int i = 0; i < n; i++){
        int s, l;
        cin >> s >> l;

        int a = (s - 1 + l) % m;
        int b = a + m - l;

        intervals.push_back({a, b});
        intervals.push_back({a + m, b + m});

        queries.push_back({b, a + m});
    }

    sort(intervals.rbegin(), intervals.rend());
    sort(queries.rbegin(), queries.rend());

    Fenwick ft(3*m + 2);

    ll ans = 0;
    int j = 0;

    for(auto [l, r] : queries){

        while(j < 2*n && intervals[j].first >= l){
            ft.update(intervals[j].second + 1, 1);
            j++;
        }

        ans += ft.query(r + 1);
    }

    cout << ans / 2 << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}