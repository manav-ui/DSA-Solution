#include<bits/stdc++.h>
using namespace std;
void solve(){
    int t;
     cin >> t;
    while(t--){
        int n , s;
        cin >> n >> s;
        long long mini = 1LL * n * (n+ 1) /2;
        if(s < mini){
            cout << -1 << endl;
            continue ;
        }
        long long remain = s- mini ;
        long long q = remain / n;
        int r = remain %n;
        vector<long long> ans(n);
        for(int i = 0; i < n; i++){
            ans[i] = i+1+q;
        }
        for(int i = n - r ; i < n ;i++){
            ans[i]++;
        }

        for(auto it : ans) cout << it <<" " ;
        cout << endl;
    }
}

int main(){
    solve();
    return 0;
}