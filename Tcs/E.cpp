#include <bits/stdc++.h>
using namespace std;

int R, C, D, M;
char g[12][12];
int gid[128];
int gateR[26], gateC[26];

int dr[4] = {-1, 1, 0, 0};
int dc[4] = {0, 0, -1, 1};

struct St {
    int pr, pc, er, ec;
    int h;
    int mask;
};

typedef unsigned long long ull;

inline bool isGate(char ch) { return ch >= 'A' && ch <= 'Z' && ch != 'S' && ch != 'T'; }
inline bool isSwitch(char ch) { return ch >= 'a' && ch <= 'z'; }

ull enc(const St &s, int phase) {
    ull k = s.pr * 12 + s.pc;
    k = k * 144 + (s.er * 12 + s.ec);
    k = k * 2048 + s.h;
    k = k * (1ULL << 24) + s.mask;
    k = k * 8 + phase;
    return k;
}

bool trapActive(int t) {
    int x = (t - 1) % 6;
    return x == 2 || x == 3 || x == 4;
}

inline bool gateOpen(char ch, int mask) {
    int id = gid[ch - 'A' + 'a'];
    return id >= 0 && ((mask >> id) & 1);
}

int main() {
    scanf("%d %d %d %d", &R, &C, &D, &M);
    int sr = 0, sc = 0, tr = 0, tc = 0;
    memset(gid, -1, sizeof(gid));
    int cnt = 0;
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) {
            char ch;
            scanf(" %c", &ch);
            g[i][j] = ch;
            if (ch == 'S') { sr = i; sc = j; }
            if (ch == 'T') { tr = i; tc = j; }
            if (isSwitch(ch) && gid[(int)ch] < 0) gid[(int)ch] = cnt++;
        }
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) {
            char ch = g[i][j];
            if (isGate(ch)) {
                int id = gid[ch - 'A' + 'a'];
                if (id >= 0) { gateR[id] = i; gateC[id] = j; }
            }
        }

    unordered_set<ull> vis;
    vis.reserve(1 << 20);
    vector<St> cur, nxt;
    St init{sr, sc, sr, sc, 1, 0};
    cur.push_back(init);
    vis.insert(enc(init, 0));

    for (int t = 1; t <= M; t++) {
        nxt.clear();
        bool active = trapActive(t);
        int nphase = t % 6;
        for (const St &s : cur) {
            int digits = 0;
            {
                int x = s.h;
                while (x > 1) { x >>= 2; digits++; }
            }
            for (int d = 0; d < 4; d++) {
                int nr = s.pr + dr[d], nc = s.pc + dc[d];
                if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
                char ch = g[nr][nc];
                if (ch == '#') continue;
                if (isGate(ch) && !gateOpen(ch, s.mask)) continue;
                if (nr == s.er && nc == s.ec) continue;
                if (ch == '!' && active) continue;

                int mask = s.mask;
                if (isSwitch(ch)) {
                    int id = gid[(int)ch];
                    mask ^= (1 << id);
                    if (!((mask >> id) & 1) && s.er == gateR[id] && s.ec == gateC[id]) continue;
                }

                int er = s.er, ec = s.ec;
                if (digits == D) {
                    int ed = (s.h >> (2 * (D - 1))) & 3;
                    int xr = er + dr[ed], xc = ec + dc[ed];
                    if (xr < 0 || xr >= R || xc < 0 || xc >= C) continue;
                    char ech = g[xr][xc];
                    if (ech == '#') continue;
                    if (isGate(ech) && !gateOpen(ech, mask)) continue;
                    if (ech == '!' && active) continue;
                    if (xr == nr && xc == nc) continue;
                    if (isSwitch(ech)) {
                        int id = gid[(int)ech];
                        mask ^= (1 << id);
                        if (!((mask >> id) & 1) && nr == gateR[id] && nc == gateC[id]) continue;
                    }
                    er = xr; ec = xc;
                }

                if (nr == tr && nc == tc) {
                    printf("%d\n", t);
                    return 0;
                }

                int nh;
                if (digits == D)
                    nh = (1 << (2 * D)) | (((s.h << 2) | d) & ((1 << (2 * D)) - 1));
                else
                    nh = (s.h << 2) | d;

                St ns{nr, nc, er, ec, nh, mask};
                ull key = enc(ns, nphase);
                if (vis.insert(key).second) nxt.push_back(ns);
            }
        }
        cur.swap(nxt);
        if (cur.empty()) break;
    }
    printf("-1\n");
    return 0;
}