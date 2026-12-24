#include<bits/stdc++.h>
using namespace std;
void solve(){
    int t;
    cin >> t;
    while(t--){
        int n; cin >> n;
        string s ;
        cin >> s;
        int ans = 0; char prev = '0';
        for(auto it : s){
            if(it == '1'){
                if(prev == '0'){
                    ans++;
                }else{
                    ans += 2;
                }
                prev = '1';
            }else{
                prev = '0';
            }
        }
        cout << ans << endl;
    }
}

int main(){
    solve();
    return 0;
}