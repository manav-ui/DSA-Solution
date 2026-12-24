#include<bits/stdc++.h>
using namespace std;

void solve(){
    int n;
    cin >> n;

    vector<int> fv(n+1);

    for(int i = 1; i <= n; i++){
        cin >> fv[i];
    }

    int last = 0;
    int best = INT_MAX;
    int gh = 0;

    for(int i = 1; i <= n; i++){
        int end = max(i, last + fv[i]);

        best = min(best, end);

        if(best == i){
            gh++;
            last = i;
            best = INT_MAX;
        }
    }

    cout << gh << '\n';
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while(t--){
        solve();
    }

    return 0;
}