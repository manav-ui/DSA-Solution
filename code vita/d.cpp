#include <bits/stdc++.h>
using namespace std;

int main() {
    string target;
    int n;
    cin >> target >> n;
    vector<string> pieces(n);
    vector<int> costs(n);
    for (auto &s : pieces) cin >> s;
    for (auto &c : costs) cin >> c;

    int L = target.size();
    const long long INF = 1e15;

    vector<array<int, 26>> cnt(n);
    for (int p = 0; p < n; p++) {
        cnt[p].fill(0);
        for (char ch : pieces[p]) cnt[p][ch - 'a']++;
    }

    vector<long long> dpX(L + 1, INF), dpY(L + 1, INF);
    dpX[0] = 0;
    dpY[0] = 0;

    for (int i = 0; i < L; i++) {
        for (int p = 0; p < n; p++) {
            if (dpX[i] < INF) {
                array<int, 26> have = cnt[p];
                int j = i;
                while (j < L && have[target[j] - 'a'] > 0) {
                    have[target[j] - 'a']--;
                    j++;
                    dpX[j] = min(dpX[j], dpX[i] + costs[p]);
                }
            }
            if (dpY[i] < INF) {
                int j = i;
                for (char ch : pieces[p])
                    if (j < L && target[j] == ch) j++;
                for (int t = i + 1; t <= j; t++)
                    dpY[t] = min(dpY[t], dpY[i] + costs[p]);
            }
        }
    }

    if (dpX[L] >= INF || dpY[L] >= INF) {
        cout << 0 << endl;
        return 0;
    }
    cout << dpY[L] - dpX[L] << endl;
    return 0;
}