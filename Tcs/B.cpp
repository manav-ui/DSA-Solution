#include <bits/stdc++.h>

using namespace std;

int B, P, M;
vector<int> leave, enter;

inline int pos(int b, int t) {
    return b * (M + 1) + t;
}

void readSchedules() {
    leave.assign((B + 1) * (M + 1), 0);
    enter.assign((B + 1) * (M + 1), 0);

    for (int p = 0; p < P; p++) {
        int prevBuilding = 0;
        for (int period = 1; period <= M; period++) {
            int cur;
            cin >> cur;
            if (cur == 0) continue;
            if (prevBuilding != 0 && prevBuilding != cur) {
                int t = period - 1;
                leave[pos(prevBuilding, t)]++;
                enter[pos(cur, t)]++;
            }
            prevBuilding = cur;
        }
    }
}

long long countUmbrellas() {
    long long total = 0;
    for (int b = 1; b <= B; b++) {
        int gone = 0, came = 0, best = 0;
        for (int t = 1; t < M; t++) {
            gone += leave[pos(b, t)];
            best = max(best, gone - came);
            came += enter[pos(b, t)];
        }
        total += best;
    }
    return total;
}

void solve() {
    cin >> B >> P >> M;
    readSchedules();
    cout << countUmbrellas() << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    solve();
    return 0;
}