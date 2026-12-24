#include<bits/stdc++.h>
using namespace std;

void solve(){
    int n, m;
    cin >> n >> m;
    vector<pair<int,string>> a(n);
    for(int i = 0; i < n; i++){
        string s;
        cin >> s;
        int cnt = count(s.begin(), s.end(), '#');
        a[i] = {cnt, s};
    }
    sort(a.begin(), a.end());
    for(int i = 0; i < n-1; i++){
        for(int j = 0; j < m; j++){
            if(a[i].second[j] == '#' && a[i+1].second[j] == '.'){
                cout << "NO\n";
                return ;
            }
        }
    }
    cout << "YES\n";

}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;

    while(t--){
        solve();
    }

    return 0;
}