#include<bits/stdc++.h>
using namespace std;

class Segment {
public:
    vector<long long> query;
    vector<int> nums;

    Segment(int n, vector<int> nums) {
        query.resize(4 * n, 0);
        this->nums = nums;
    }

    void construct_tree(int node, int low, int high) {
        if(low == high) {
            query[node] = nums[low];
            return;
        }

        int mid = low + (high - low) / 2;

        construct_tree(2 * node, low, mid);
        construct_tree(2 * node + 1, mid + 1, high);

        query[node] = query[2 * node] + query[2 * node + 1];
    }

    void update(int node, int low, int high, int indx, int value) {
        if(low == high) {
            nums[indx] = value;
            query[node] = value;
            return;
        }

        int mid = low + (high - low) / 2;

        if(indx <= mid) {
            update(2 * node, low, mid, indx, value);
        }
        else {
            update(2 * node + 1, mid + 1, high, indx, value);
        }

        query[node] = query[2 * node] + query[2 * node + 1];
    }

    long long range(int node, int low, int high, int left, int right) {
        if(high < left || low > right) {
            return 0;
        }

        if(low >= left && high <= right) {
            return query[node];
        }

        int mid = low + (high - low) / 2;

        long long l = range(2 * node, low, mid, left, right);
        long long r = range(2 * node + 1, mid + 1, high, left, right);

        return l + r;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> nums(n);

    for(int i = 0; i < n; i++) {
        cin >> nums[i];
    }

    Segment seg(n, nums);

    seg.construct_tree(1, 0, n - 1);

    while(m--) {
        int type, x, y;
        cin >> type >> x >> y;

        if(type == 1) {
            seg.update(1, 0, n - 1, x, y);
        }
        else {
            cout << seg.range(1, 0, n - 1, x, y - 1) << '\n';
        }
    }

    return 0;
}