#include<bits/stdc++.h>
using namespace std;
void solve(){
    int n;
    string s;
    cin >> n >> s;
    long long total = 1LL*n*(n+1) / 2;
    long long lose = 0;
    vector<long long> freq(3,0);
    int blocks = 1;
    for(int i = 0; i < n; i++){
        if(i > 0 && s[i] != s[i-1]){
            blocks++;

        }
        int rem = blocks % 3;
        lose += freq[(rem+2) %3];
        freq[rem]++;
    }
    cout << total - lose << '\n';
}

int main(){
    int t;
    cin >> t;
    while(t--){  
    solve();    
    }
    return 0;
}