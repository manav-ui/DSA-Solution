#include<bits/stdc++.h>
using namespace std;
void solve(){
    int t;
     cin >> t;
    while(t--){
        int n ; 
        cin >> n;
        vector<int> a(n);
        for(auto &it : a) cin >> it;
        int ans = max(a[0], a[n-1]) - 1;
        for(int i = 1; i < n-1; i++){
            ans = max(ans , a[i] - 2);
        }
        cout<< ans<< endl;
    }
}

int main(){
    solve();
    return 0;
}