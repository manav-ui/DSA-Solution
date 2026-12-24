#include<bits/stdc++.h>
using namespace std;

using ll = long long;

void solve(){
    int n;
    cin >> n;

    vector<int> zp(n);
    map<ll, ll> mp;

    for(int i = 0; i < n; i++){
        cin >> zp[i];
        mp[zp[i]]++;
    }

    ll mz = 0;
    ll limit = (1LL << 30);

    while(!mp.empty()){
        auto it = mp.begin();

        ll x = it->first;
        ll cnt = it->second;

        mp.erase(it);

        if(x == limit){
            mz += cnt * (cnt - 1) / 2;
            break;
        }

        if(cnt == 1) continue;

        ll next = x + (x & -x);

        mz += cnt - 1;
        mp[next] += cnt - 1;
    }

    cout << mz << '\n';
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while(t--){
        solve();
    }

    return 0;
}