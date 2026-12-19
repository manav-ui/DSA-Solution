#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

int cap;
vector<int> ram;
vector<char> banned;

void locate(int pid, int &first, int &cnt) {
    first = -1;
    cnt = 0;
    for (int i = 0; i < cap; i++) {
        if (ram[i] == pid) {
            if (first == -1) first = i;
            cnt++;
        }
    }
}

void growProcess(int pid, int first, int cnt, int extra) {
    int tail = first + cnt;
    if (tail + extra > cap) return;
    for (int i = tail; i < tail + extra; i++) {
        if (ram[i] != 0) return;
    }
    for (int i = tail; i < tail + extra; i++) ram[i] = pid;
}

void createProcess(int pid, int need) {
    if (banned[pid]) return;

    int streak = 0, where = -1;
    for (int i = 0; i < cap; i++) {
        if (ram[i] == 0) {
            if (streak == 0) where = i;
            streak++;
            if (streak == need) break;
        } else {
            streak = 0;
            where = -1;
        }
    }

    if (streak == need && where != -1) {
        banned[pid] = 1;
        for (int i = where; i < where + need; i++) ram[i] = pid;
    }
}

void handleAlloc() {
    int pid, amt;
    cin >> pid >> amt;
    int first, cnt;
    locate(pid, first, cnt);
    if (first != -1) growProcess(pid, first, cnt, amt);
    else createProcess(pid, amt);
}

void handleFree() {
    int pid, amt;
    cin >> pid >> amt;
    int first, cnt;
    locate(pid, first, cnt);
    if (first == -1 || amt > cnt) return;
    for (int i = first + cnt - amt; i < first + cnt; i++) ram[i] = 0;
}

void squeeze() {
    int w = 0;
    for (int r = 0; r < cap; r++) {
        if (ram[r] != 0) ram[w++] = ram[r];
    }
    while (w < cap) ram[w++] = 0;
}

void summary() {
    int freeSum = 0, biggest = 0, pieces = 0, run = 0;
    for (int i = 0; i < cap; i++) {
        if (ram[i] == 0) {
            freeSum++;
            if (run == 0) pieces++;
            run++;
            biggest = max(biggest, run);
        } else {
            run = 0;
        }
    }
    cout << freeSum << " " << biggest << " " << pieces << "\n";
}

void solve() {
    int q;
    cin >> cap >> q;
    ram.assign(cap, 0);
    banned.assign(205, 0);

    while (q--) {
        string cmd;
        cin >> cmd;
        if (cmd == "ALLOCATE") handleAlloc();
        else if (cmd == "FREE") handleFree();
        else if (cmd == "COMPACT") squeeze();
        else if (cmd == "REPORT") summary();
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    solve();
    return 0;
}