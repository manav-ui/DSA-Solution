#include<bits/stdc++.h>
using namespace std;
void solve(){
    int a, b;
    cin >> a >> b;
    if((a < 0 && b < 0) || a > 0 && b > 0){
        cout << "Yes" << endl;
    }else{
        cout << "No"<< endl;
    }
}

int main(){
    solve();
    return 0;
}