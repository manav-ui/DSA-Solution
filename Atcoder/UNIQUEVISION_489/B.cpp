#include<bits/stdc++.h>
using namespace std;

void solve(){
    int n , m;
    cin >> n >> m;
    set<pair<int, int>>  s;
    int count = 0;
    for(int i = 0; i < m  ; i++){
        int x,y;
        cin >> x>>y;
        pair<int,int> a ;
        if(x < y){
            a = {x, y};
        }else{
            a = {y,x};
        }
        if(s.find(a) == s.end()){
            count++;
        }
        s.insert(a);
    }
    cout << count;
}

int main(){
    solve();
    return 0;
} 