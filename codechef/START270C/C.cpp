#include <bits/stdc++.h>
using namespace std;

void solve(){
    int n;
    string s;
    cin >> n >> s;

    vector<bool> broken(26, true);

    for(int i = 0; i < n;){
        int j = i;

        while(j < n && s[j] == s[i]){
            j++;
        }

        int len = j - i;

        if(len % 2 != 0){
            broken[s[i] - 'a'] = false;
        }

        i = j;
    }

    for(int i = 0; i < 26; i++){
        if(broken[i]){
            cout << char('a' + i);
        }
    }

    cout << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while(t--){
        solve();
    }

    return 0;
}