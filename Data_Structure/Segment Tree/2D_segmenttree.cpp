
#include<bits/stdc++.h>
using namespace std;

class Segment {
public:
    int n, m;
    vector<vector<long long>> tree, num;

    Segment(vector<vector<long long>>& a) {
        num = a;
        n = a.size();
        m = a[0].size();

        tree.resize(4*n, vector<long long>(4*m, 0));

        build_x(1, 0, n-1);
    }

    void build_y(int vx, int vy, int left,
                 int right, int row) {

        if(left == right) {
            tree[vx][vy] = num[row][left];
            return;
        }

        int mid = left + (right-left)/2;

        build_y(vx, 2*vy, left, mid, row);
        build_y(vx, 2*vy+1, mid+1, right, row);

        tree[vx][vy] = tree[vx][2*vy]
                     + tree[vx][2*vy+1];
    }

    void build_x(int node, int left, int right) {

        if(left == right) {
            build_y(node, 1, 0, m-1, left);
            return;
        }

        int mid = left + (right-left)/2;

        build_x(2*node, left, mid);
        build_x(2*node+1, mid+1, right);

        for(int i = 1; i < 4*m; i++) {
            tree[node][i] = tree[2*node][i]
                          + tree[2*node+1][i];
        }
    }

    long long query_y(int vx, int vy, int left,
                      int right, int y1, int y2) {

        if(y1 > right || y2 < left)
            return 0;

        if(left >= y1 && right <= y2)
            return tree[vx][vy];

        int mid = left + (right-left)/2;

        long long a = query_y(vx, 2*vy, left,
                              mid, y1, y2);

        long long b = query_y(vx, 2*vy+1, mid+1,
                              right, y1, y2);

        return a+b;
    }

    long long query_x(int node, int left, int right,
                      int x1, int x2, int y1, int y2) {

        if(x1 > right || x2 < left)
            return 0;

        if(left >= x1 && right <= x2)
            return query_y(node, 1, 0, m-1, y1, y2);

        int mid = left + (right-left)/2;

        long long a = query_x(2*node, left, mid,
                              x1, x2, y1, y2);

        long long b = query_x(2*node+1, mid+1, right,
                              x1, x2, y1, y2);

        return a+b;
    }

    void update_y(int vx, int vy, int left,
                  int right, int y, long long diff) {

        tree[vx][vy] += diff;

        if(left == right)
            return;

        int mid = left + (right-left)/2;

        if(y <= mid)
            update_y(vx, 2*vy, left, mid, y, diff);
        else
            update_y(vx, 2*vy+1, mid+1, right, y, diff);
    }

    void update_x(int node, int left, int right,
                  int x, int y, long long diff) {

        update_y(node, 1, 0, m-1, y, diff);

        if(left == right)
            return;

        int mid = left + (right-left)/2;

        if(x <= mid)
            update_x(2*node, left, mid, x, y, diff);
        else
            update_x(2*node+1, mid+1, right, x, y, diff);
    }

    long long query(int x1, int y1, int x2, int y2) {
        return query_x(1, 0, n-1, x1, x2, y1, y2);
    }

    void update(int x, int y, long long val) {

        long long diff = val - num[x][y];

        num[x][y] = val;

        update_x(1, 0, n-1, x, y, diff);
    }
};

int main() {
    int n, m, q;
    cin >> n >> m >> q;

    vector<vector<long long>> a(n, vector<long long>(m));

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < m; j++) {
            cin >> a[i][j];
        }
    }

    Segment seg(a);

    while(q--) {
        int type;
        cin >> type;

        if(type == 1) {
            int x, y;
            long long val;

            cin >> x >> y >> val;

            seg.update(x, y, val);
        }
        else {
            int x1, y1, x2, y2;

            cin >> x1 >> y1 >> x2 >> y2;

            cout << seg.query(x1, y1, x2, y2) << '\n';
        }
    }

    return 0;
}
