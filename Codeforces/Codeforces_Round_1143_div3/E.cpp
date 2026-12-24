#include<bits/stdc++.h>
using namespace std;

using ll = long long;

void solve(){
    int n;
    cin >> n;

    map<pair<int, ll>, ll> mp;

    int parity = 0;
    ll sum = 0;
    ll tw = 0;

    mp[{0, 0}] = 1;

    for(int i = 0; i < n; i++){
        char ch;
        cin >> ch;

        if(ch == 'S'){
            parity ^= 1;
        }
        else{
            ll gk;
            cin >> gk;

            if(parity == 0){
                sum += gk;
            }
            else{
                sum -= gk;
            }
        }

        tw += mp[{parity, sum}];
        mp[{parity, sum}]++;
    }

    cout << tw << '\n';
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