#include<bits/stdc++.h>
using namespace std;

// // Type aliases
// using ll = long long;
// using ull = unsigned long long;
// using ld = long double;
// using pii = pair<int, int>;
// using pll = pair<ll, ll>;
// using vi = vector<int>;
// using vll = vector<ll>;

// // Constants
// const int MOD = 1e9 + 7;
// const int MOD2 = 998244353;
// const int INF = INT_MAX;
// const ll LINF = LLONG_MAX / 4;

// // Macros
// #define pb push_back
// #define ff first
// #define ss second
// #define all(v) (v).begin(), (v).end()
// #define rall(v) (v).rbegin(), (v).rend()
// #define sz(v) ((int)(v).size())

// #define YES cout << "YES\n"
// #define NO cout << "NO\n"

// // Input and output
// template<typename T>
// void read(vector<T>& a){
//     for(auto &x : a) cin >> x;
// }

// template<typename T>
// void print(const vector<T>& a){
//     for(const auto &x : a) cout << x << " ";
//     cout << '\n';
// }

// // Mathematical functions
// ll gcd(ll a, ll b){
//     return std::gcd(a, b);
// }

// ll lcm(ll a, ll b){
//     if(a == 0 || b == 0) return 0;
//     return (a / gcd(a, b)) * b;
// }

// ll power(ll a, ll b, ll mod = MOD){
//     ll ans = 1 % mod;
//     a = (a % mod + mod) % mod;

//     while(b > 0){
//         if(b & 1)
//             ans = (__int128)ans * a % mod;

//         a = (__int128)a * a % mod;
//         b >>= 1;
//     }

//     return ans;
// }

// ll modInverse(ll a, ll mod = MOD){
//     return power(a, mod - 2, mod);
// }

// Solution
void solve(){
    int a, d, l , r, k;
    cin >> a >> d >> l >> r >> k;
    for(int i = 0; i < k; i++){
        if(a >= l && a <= r){
            a = r + 1;
        }

        if(i == k - 1){
            cout << a << '\n';
            return;
        }

        a += d;
    }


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