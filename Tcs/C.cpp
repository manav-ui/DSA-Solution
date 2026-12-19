#include <bits/stdc++.h>

using namespace std;

const int INF = INT_MAX;

int steps, holes, cap;
vector<int> weight, xorCost;

void buildCost() {
    int total = 1 << holes;
    xorCost.assign(total, 0);
    for (int x = 0; x < total; x++) {
        int c = 0;
        for (int j = 0; j < holes; j++) {
            if (x >> j & 1) c += weight[j];
        }
        xorCost[x] = c;
    }
}

void solve() {
    cin >> steps >> holes >> cap;
    weight.resize(holes);
    for (int j = 0; j < holes; j++) cin >> weight[j];
    buildCost();

    int total = 1 << holes;
    vector<vector<int>> cur(total, vector<int>(cap + 1, INF));
    cur[0][cap] = 0;

    for (int s = 0; s < steps; s++) {
        char type;
        cin >> type;
        vector<vector<int>> nxt(total, vector<int>(cap + 1, INF));

        if (type == 'R') {
            int gain;
            cin >> gain;
            for (int m = 0; m < total; m++) {
                for (int b = 0; b <= cap; b++) {
                    if (cur[m][b] == INF) continue;
                    int nb = min(b + gain, cap);
                    nxt[m][nb] = min(nxt[m][nb], cur[m][b]);
                }
            }
        } else {
            int k;
            cin >> k;
            vector<int> maskList(k), needList(k);
            for (int i = 0; i < k; i++) cin >> maskList[i] >> needList[i];

            for (int m = 0; m < total; m++) {
                for (int b = 0; b <= cap; b++) {
                    if (cur[m][b] == INF) continue;
                    for (int i = 0; i < k; i++) {
                        if (b < needList[i]) continue;
                        int nm = maskList[i];
                        int nb = b - needList[i];
                        int cost = cur[m][b] + xorCost[m ^ nm];
                        if (cost < nxt[nm][nb]) nxt[nm][nb] = cost;
                    }
                }
            }
        }
        cur.swap(nxt);
    }

    int best = INF;
    for (int m = 0; m < total; m++) {
        for (int b = 0; b <= cap; b++) {
            best = min(best, cur[m][b]);
        }
    }

    if (best == INF) cout << -1 << "\n";
    else cout << best << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    solve();
    return 0;
}