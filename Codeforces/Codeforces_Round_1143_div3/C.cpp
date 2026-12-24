#include<bits/stdc++.h>
using namespace std;

void solve(){
    int n;
    cin >> n ;
    vector<int> arr(n,0);
    for(int i = 0; i  < n; i++){
        cin >> arr[i];
    }

    for(int i = 0; i < n-1; i++){
        if(abs(arr[i] - arr[i+1]) > 1){
            cout << -1 << '\n';
            return ;
        }
    }
    int wv = 0;
    for(int i = 0; i < n; i++){
        bool left = (i == 0 || arr[i] <= arr[i-1]);
        bool right = (i == n -1 || arr[i] <= arr[i+1]);

        if(left && right) wv++;
    }
    cout << wv << '\n';
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;

    while(t--){
        solve();
    }

    return 0;
}