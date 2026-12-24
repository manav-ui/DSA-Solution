#include<bits/stdc++.h>
using namespace std;
void solve(){
    int t;
     cin >> t;
    while(t--){
        int n , k;
        cin >> n >> k;
        string s; cin >> s;
        vector<int> pref(n + 1, 0);
        int lastL = -1;
        for(int i = 0; i < n; i++){
            pref[i+1] = pref[i] + (s[i] == 'o') ;
            if(s[i] == 'l'){
                lastL = i;
            }
        }
        int ans = 0;
        for(int i = 1; i < n - 1; i ++){
            int costW = (s[i] != 'w') ;
            int costL = (lastL <= i);
            int rem = k - costW - costL;
            if(rem < 0) continue;
            int cnto = min(i , pref[i] + rem);
            if(cnto >= 1){
                ans = max(ans, cnto +2);

            }
        }
        cout << ans << endl;
    }
}

int main(){
    solve();
    return 0;
}