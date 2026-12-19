#include <bits/stdc++.h>
using namespace std;

int R, C;
vector<string> g;
bool in[100][100];

bool horiz(char ch) { return ch == '-' || ch == '+'; }
bool vert(char ch) { return ch == '|' || ch == '+'; }

int main() {
    cin >> R >> C;
    g.resize(R);
    for (int i = 0; i < R; i++) cin >> g[i];

    for (int r1 = 0; r1 < R; r1++) {
        for (int c1 = 0; c1 < C; c1++) {
            if (g[r1][c1] != '+') continue;
            for (int c2 = c1 + 1; c2 < C && horiz(g[r1][c2]); c2++) {
                if (g[r1][c2] != '+') continue;
                for (int r2 = r1 + 1; r2 < R; r2++) {
                    if (!vert(g[r2][c1]) || !vert(g[r2][c2])) break;
                    if (g[r2][c1] != '+' || g[r2][c2] != '+') continue;
                    bool ok = true;
                    for (int c = c1; c <= c2 && ok; c++)
                        if (!horiz(g[r2][c])) ok = false;
                    if (!ok) continue;
                    for (int r = r1 + 1; r < r2; r++)
                        for (int c = c1 + 1; c < c2; c++)
                            in[r][c] = true;
                }
            }
        }
    }

    int ans = 0;
    for (int r = 0; r + 2 < R; r++) {
        for (int c = 1; c + 1 < C; c++) {
            if (g[r][c] != 'O') continue;
            if (g[r + 1][c - 1] != '/' || g[r + 1][c] != '|' || g[r + 1][c + 1] != '\\') continue;
            if (g[r + 2][c - 1] != '/' || g[r + 2][c + 1] != '\\') continue;
            if (in[r][c] && in[r + 1][c - 1] && in[r + 1][c] && in[r + 1][c + 1] &&
                in[r + 2][c - 1] && in[r + 2][c + 1])
                ans++;
        }
    }
    printf("%d\n", ans);
    return 0;
}