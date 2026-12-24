#include<bits/stdc++.h>
using namespace std;
void solve(){
    int t;
     cin >> t;
    while(t--){
        string s;
        cin >> s;
        int sz = s.size();
        if(s[sz-1] == 'L'){
            cout << -1 << endl;
        }else{
            long long  ans = 3; 
            for(int i = sz - 2; i >= 0; i--){
                if(s[i] == 'L'){
                    ans += 1;
                }else{
                    ans = 2*ans + 1;
                }
            }
            cout << ans << endl;
        }
    }
}

int main(){
    solve();
    return 0;
}