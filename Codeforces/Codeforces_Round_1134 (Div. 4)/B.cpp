#include<bits/stdc++.h> 
using namespace std;
void solve(){
    int t ;
    cin >> t;
    while(t--){
        string s;
        int n ;
        cin >> n;
        cin >> s;
        int count = 0;
        for(int i = 1; i < s.size(); i++){
            if(s[i] == s[i-1]){
                count++;
            }
        }
        if(s[0] == 'B') count++;
        cout << count<<'\n';
    }
}

int main(){
    solve();
    return 0;

}