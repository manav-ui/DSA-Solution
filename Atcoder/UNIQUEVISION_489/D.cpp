#include<bits/stdc++.h>
using namespace std;

void solve(){
    int n;
    cin >> n;

    vector<int> a(n+1);
    vector<int> indegree(n+1, 0);

    for(int i = 1; i <= n; i++){
        cin >> a[i];
        indegree[a[i]]++;
    }

    queue<int> q;

    for(int i = 1; i <= n; i++){
        if(indegree[i] == 0){
            q.push(i);
        }
    }

    int ans = n;

    while(!q.empty()){
        int node = q.front();
        q.pop();

        ans--;

        indegree[a[node]]--;

        if(indegree[a[node]] == 0){
            q.push(a[node]);
        }
    }

    cout << ans << '\n';
}

int main(){
    solve();
    return 0;
}