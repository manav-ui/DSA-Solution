#include<bits/stdc++.h>
using namespace std;
void solve(){
    int N , M;
    cin >> N >> M;
    vector<string> a(N);
    for(int i = 0; i < N; i++){
        cin >> a[i];
    }

    for(int i = 0; i < N; i++){
        bool flag = true;

        for(int j = 0; j < M; j++){
            if(a[i][j] == 'o'){
                flag = false;
                break;
            }
        }

        if(flag){
            cout << "Faucet " << i+1 << '\n';
            return ;
        }
    }
    for (int j = 0; j < M; j++) {
        bool flag = true;

        for (int i = 0; i < N; i++) {
            if (a[i][j] == 'o') {
                flag = false;
                break;
            }
        }

        if (flag) {
            cout << "Drain " << j + 1 << '\n';
            return;
        }
    }
}

int main(){
    solve();
    return 0;
}