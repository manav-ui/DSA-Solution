#include <bits/stdc++.h>
using namespace std;

struct Box {
    int x, y, area;
    long long val;
};

int main() {
    int W, H;
    cin >> W >> H;

    int L;
    cin >> L;

    vector<vector<char>> wallV(W + 1, vector<char>(H + 1, 0));
    vector<vector<char>> wallH(W + 1, vector<char>(H + 1, 0));

    for (int i = 0; i < L; i++) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        if (y1 == y2) {
            int lo = min(x1, x2), hi = max(x1, x2);
            for (int x = lo; x < hi; x++)
                if (x >= 0 && x < W && y1 >= 0 && y1 <= H) wallH[x][y1] = 1;
        } else {
            int lo = min(y1, y2), hi = max(y1, y2);
            for (int y = lo; y < hi; y++)
                if (y >= 0 && y < H && x1 >= 0 && x1 <= W) wallV[x1][y] = 1;
        }
    }

    int R;
    cin >> R;

    vector<vector<int>> comp(W, vector<int>(H, -1));
    vector<Box> boxes;
    int stepX[4] = {1, -1, 0, 0};
    int stepY[4] = {0, 0, 1, -1};

    for (int sx = 0; sx < W; sx++) {
        for (int sy = 0; sy < H; sy++) {
            if (comp[sx][sy] != -1) continue;
            int id = boxes.size();
            Box b{sx, sy, 0, 0};
            queue<pair<int, int>> q;
            q.push({sx, sy});
            comp[sx][sy] = id;
            while (!q.empty()) {
                auto [cx, cy] = q.front();
                q.pop();
                b.area++;
                b.x = min(b.x, cx);
                b.y = min(b.y, cy);
                for (int d = 0; d < 4; d++) {
                    int nx = cx + stepX[d], ny = cy + stepY[d];
                    if (nx < 0 || ny < 0 || nx >= W || ny >= H) continue;
                    if (comp[nx][ny] != -1) continue;
                    bool blocked;
                    if (d == 0) blocked = wallV[cx + 1][cy];
                    else if (d == 1) blocked = wallV[cx][cy];
                    else if (d == 2) blocked = wallH[cx][cy + 1];
                    else blocked = wallH[cx][cy];
                    if (blocked) continue;
                    comp[nx][ny] = id;
                    q.push({nx, ny});
                }
            }
            boxes.push_back(b);
        }
    }

    sort(boxes.begin(), boxes.end(), [](const Box &a, const Box &b) {
        if (a.y != b.y) return a.y < b.y;
        return a.x < b.x;
    });

    int B = boxes.size();
    for (int i = 0; i < B; i++) {
        string s;
        cin >> s;
        long long sum = 0;
        for (char c : s) sum += (unsigned char)c;
        boxes[i].val = sum;
    }

    sort(boxes.begin(), boxes.end(), [](const Box &a, const Box &b) {
        if (a.area != b.area) return a.area > b.area;
        if (a.x != b.x) return a.x < b.x;
        return a.y < b.y;
    });

    cout << boxes[R - 1].val << endl;
    return 0;
}