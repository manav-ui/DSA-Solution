// https://cses.fi/problemset/task/1144/?utm_source=chatgpt.com
#include<bits/stdc++.h>
using namespace std;

class Fenwick{
public:
    int n;
    vector<int> bits;

    Fenwick(int n){
        this->n = n;
        bits.resize(n+1, 0);
    }

    void build(){
        for(int i = 1; i <= n; i++){
            int j = i + (i & -i);

            if(j <= n){
                bits[j] += bits[i];
            }
        }
    }

    void update(int x, int val){
        while(x <= n){
            bits[x] += val;
            x += x & -x;
        }
    }

    int query(int x){
        int sum = 0;

        while(x > 0){
            sum += bits[x];
            x -= x & -x;
        }

        return sum;
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> nums(n+1);
    vector<int> coord;

    for(int i = 1; i <= n; i++){
        cin >> nums[i];
        coord.push_back(nums[i]);
    }

    vector<tuple<char, int, int>> queries(q);

    for(auto &[type, a, b] : queries){
        cin >> type >> a >> b;

        if(type == '!'){
            coord.push_back(b);
        }
    }

    sort(coord.begin(), coord.end());

    coord.erase(unique(coord.begin(), coord.end()), coord.end());

    auto getIndex = [&](int x){
        return int(lower_bound(coord.begin(), coord.end(), x) - coord.begin()) + 1;
    };

    Fenwick f(coord.size());

    for(int i = 1; i <= n; i++){
        f.bits[getIndex(nums[i])]++;
    }

    f.build();

    for(auto [type, a, b] : queries){
        if(type == '!'){
            f.update(getIndex(nums[a]), -1);

            nums[a] = b;

            f.update(getIndex(nums[a]), 1);
        }
        else{
            int l = lower_bound(coord.begin(), coord.end(), a)
                    - coord.begin();

            int r = upper_bound(coord.begin(), coord.end(), b)
                    - coord.begin();

            cout << f.query(r) - f.query(l) << '\n';
        }
    }

    return 0;
}