#include <bits/stdc++.h>
using namespace std;

static string trimLine(string s) {
    size_t b = s.find_first_not_of(" \t\r\n");
    if (b == string::npos) return "";
    size_t e = s.find_last_not_of(" \t\r\n");
    return s.substr(b, e - b + 1);
}

struct Graph {
    vector<vector<pair<int, int> > > adj;
    map<pair<int, int>, int> spotTree;
    map<int, int> hub;
    map<int, vector<int> > copies;

    int fresh() {
        adj.push_back(vector<pair<int, int> >());
        return (int)adj.size() - 1;
    }

    int node(int spot, int tree) {
        pair<int, int> key(spot, tree);
        map<pair<int, int>, int>::iterator f = spotTree.find(key);
        if (f != spotTree.end()) return f->second;

        int id = fresh();
        spotTree[key] = id;
        copies[spot].push_back(id);

        if (!hub.count(spot)) hub[spot] = fresh();
        int h = hub[spot];
        adj[id].push_back(make_pair(h, 1));
        adj[h].push_back(make_pair(id, 0));
        return id;
    }

    void link(int lower, int upper) {
        adj[lower].push_back(make_pair(upper, 1));
        adj[upper].push_back(make_pair(lower, 0));
    }
};

int main() {
    string first;
    getline(cin, first);

    vector<string> rows;
    string raw;
    while (getline(cin, raw)) {
        raw = trimLine(raw);
        if (!raw.empty()) rows.push_back(raw);
    }
    if (rows.empty()) return 0;

    int start, goal;
    {
        istringstream q(rows.back());
        q >> start >> goal;
    }
    rows.pop_back();

    Graph g;
    int treeNo = 0;
    for (size_t r = 0; r < rows.size(); r++) {
        string lower = rows[r];
        for (size_t k = 0; k < lower.size(); k++)
            lower[k] = (char)tolower((unsigned char)lower[k]);
        if (lower == "break") {
            treeNo++;
            continue;
        }
        istringstream in(rows[r]);
        int p;
        if (!(in >> p)) continue;
        int pn = g.node(p, treeNo);
        int c;
        while (in >> c) {
            int cn = g.node(c, treeNo);
            g.link(pn, cn);
        }
    }

    if (!g.copies.count(start)) {
        cout << (start == goal ? 0 : -1) << endl;
        return 0;
    }

    int total = (int)g.adj.size();
    const int BIG = INT_MAX / 2;
    vector<int> best(total, BIG);
    priority_queue<pair<int, int>, vector<pair<int, int> >, greater<pair<int, int> > > heap;

    int s = g.copies[start][0];
    best[s] = 0;
    heap.push(make_pair(0, s));

    while (!heap.empty()) {
        pair<int, int> cur = heap.top();
        heap.pop();
        if (cur.first > best[cur.second]) continue;
        const vector<pair<int, int> > &out = g.adj[cur.second];
        for (size_t i = 0; i < out.size(); i++) {
            int nd = cur.first + out[i].second;
            if (nd < best[out[i].first]) {
                best[out[i].first] = nd;
                heap.push(make_pair(nd, out[i].first));
            }
        }
    }

    int answer = BIG;
    if (g.copies.count(goal)) {
        const vector<int> &c = g.copies[goal];
        for (size_t i = 0; i < c.size(); i++) answer = min(answer, best[c[i]]);
    }

    if (answer >= BIG) cout << -1 << endl;
    else cout << answer << endl;
    return 0;
}