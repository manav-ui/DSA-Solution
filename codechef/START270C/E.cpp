#include<bits/stdc++.h>
using namespace std;
void solve(){
    int n, k;
    cin >> n >> k;
    if(n <= 18 && k > (1LL << (n-1)) - 1){
        cout << -1 << endl;
        return ;
    }
    vector<int> a(n);
    iota(a.begin(), a.end(), 1);
    for(int i = 1; i <= k; i++){
        int x = __builtin_ctz(i) + 2;
        int val = a[x-1];
        for(int j = x-1; j > 0 ; j--){
            a[j] = a[j-1];
        }
        a[0] = val;
    }
    for(auto it : a) cout << it << " ";
    cout << endl;
}

int main(){
    int t;
    cin >> t;
    while(t--){  
    solve();    
    }
    return 0;
}