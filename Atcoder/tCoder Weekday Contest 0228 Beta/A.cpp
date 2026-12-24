#include<bits/stdc++.h>
using namespace std;
void solve(){
    int n ;
    string s;
    cin >> n >> s;
    int ans = 0;
    for(int i = 0; i < n ; i++){
        if(s[i] == 'o') ans++;
        else ans--;
    }
    cout << ans;

}

int main(){
    solve();
    return 0;
}