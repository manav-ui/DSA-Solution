#include<bits/stdc++.h>
using namespace std;

void solve(){
    int n, q;
    cin >> n >> q;

    vector<int> l(n), r(n);

    for(int i = 0; i < n; i++){
        cin >> l[i] >> r[i];
    }

    sort(l.begin(), l.end());
    sort(r.begin(), r.end());

    while(q--){
        int s, e;
        cin >> s >> e;

        int left = upper_bound(r.begin(), r.end(), s) - r.begin();
        int right = l.end() - lower_bound(l.begin(), l.end(), e);

        cout << left + right << '\n';
    }
}

int main(){
    solve();
    return 0;
}