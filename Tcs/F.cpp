
#include <bits/stdc++.h>
using namespace std;

using ull = unsigned long long;

int rows, cols, period, straightCost, turnCost, mudCost;
int endRow, endCol, foodCount;

vector<string> board;

int foodIndex[8][8], poisonIndex[8][8];

int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

struct State {
    int length;
    int x[8], y[8];
    int keys, collected, poison, forced, direction, phase;
};

struct Node {
    long long energy;
    int moves;
    State current;

    bool operator>(const Node& other) const {
        if (energy != other.energy)
            return energy > other.energy;
        return moves > other.moves;
    }
};

int getDirection(int x1, int y1, int x2, int y2) {
    if (x1 - x2 == -1) return 0;
    if (x1 - x2 == 1) return 1;
    if (y1 - y2 == -1) return 2;
    return 3;
}

ull hashState(const State& s) {
    ull hash = 0;

    hash = hash * 8 + s.x[0];
    hash = hash * 8 + s.y[0];
    hash = hash * 8 + s.length;

    for (int i = 1; i < s.length; i++) {
        int dir = getDirection(
            s.x[i - 1], s.y[i - 1],
            s.x[i], s.y[i]
        );
        hash = hash * 4 + dir;
    }

    hash = hash * 8 + s.keys;
    hash = hash * 8 + s.collected;
    hash = hash * 4 + s.poison;
    hash = hash * 4 + s.forced;
    hash = hash * 4 + s.direction;
    hash = hash * 4 + s.phase;

    return hash;
}

bool validPosition(int x, int y) {
    return x >= 0 && x < rows && y >= 0 && y < cols;
}

bool canMove(const State& s, int dir, int nx, int ny, bool growing) {
    if (dir == (s.direction ^ 1)) return false;

    if (s.forced > 0 && dir != s.direction)
        return false;

    if (!validPosition(nx, ny))
        return false;

    char cell = board[nx][ny];

    if (cell == '#')
        return false;

    if (cell >= 'A' && cell <= 'C') {
        if (!(s.keys & (1 << (cell - 'A'))))
            return false;
    }

    int nextPhase = (s.phase + 1) % period;

    if (cell >= '0' && cell <= '3') {
        if (cell - '0' == nextPhase)
            return false;
    }

    for (int i = 0; i < s.length; i++) {
        if (s.x[i] == nx && s.y[i] == ny) {
            if (i == s.length - 1 && !growing)
                continue;

            return false;
        }
    }

    return true;
}

void moveSnake(const State& oldState, State& newState,
               int nx, int ny, int dir, bool growing) {

    newState.keys = oldState.keys;
    newState.collected = oldState.collected;
    newState.poison = oldState.poison;

    newState.forced = max(0, oldState.forced - 1);
    newState.direction = dir;
    newState.phase = (oldState.phase + 1) % period;

    newState.length = growing
        ? oldState.length + 1
        : oldState.length;

    newState.x[0] = nx;
    newState.y[0] = ny;

    for (int i = 1; i < newState.length; i++) {
        newState.x[i] = oldState.x[i - 1];
        newState.y[i] = oldState.y[i - 1];
    }
}

void applyEffects(State& s, char cell, int x, int y,
                  bool hasFood, bool hasPoison) {

    if (cell >= 'a' && cell <= 'c')
        s.keys |= (1 << (cell - 'a'));

    if (hasFood)
        s.collected |= (1 << foodIndex[x][y]);

    if (hasPoison) {
        s.poison |= (1 << poisonIndex[x][y]);

        if (s.length > 2)
            s.length--;

        s.forced = 2;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> rows >> cols >> period;
    cin >> straightCost >> turnCost >> mudCost;

    board.resize(rows);

    for (int i = 0; i < rows; i++)
        cin >> board[i];

    int initialLength;
    cin >> initialLength;

    State initial{};
    initial.length = initialLength;

    for (int i = 0; i < initialLength; i++) {
        cin >> initial.x[i] >> initial.y[i];
        initial.x[i]--;
        initial.y[i]--;
    }

    int foodTotal = 0, poisonTotal = 0;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            foodIndex[i][j] = -1;
            poisonIndex[i][j] = -1;

            if (board[i][j] == 'f')
                foodIndex[i][j] = foodTotal++;

            if (board[i][j] == 'p')
                poisonIndex[i][j] = poisonTotal++;

            if (board[i][j] == 'E') {
                endRow = i;
                endCol = j;
            }
        }
    }

    foodCount = foodTotal;
    int targetMask = (1 << foodCount) - 1;

    initial.direction = getDirection(
        initial.x[0], initial.y[0],
        initial.x[1], initial.y[1]
    );

    initial.keys = 0;
    initial.collected = 0;
    initial.poison = 0;
    initial.forced = 0;
    initial.phase = 0;

    unordered_map<ull, pair<long long, int>> distance;
    distance.reserve(1 << 20);

    priority_queue<Node, vector<Node>, greater<Node>> pq;

    distance[hashState(initial)] = {0, 0};
    pq.push({0, 0, initial});

    while (!pq.empty()) {
        Node top = pq.top();
        pq.pop();

        State s = top.current;

        ull currentHash = hashState(s);

        auto it = distance.find(currentHash);

        if (it->second.first != top.energy ||
            it->second.second != top.moves)
            continue;

        if (s.collected == targetMask &&
            s.x[0] == endRow && s.y[0] == endCol) {

            cout << top.energy << " " << top.moves << '\n';
            return 0;
        }

        for (int dir = 0; dir < 4; dir++) {
            int nx = s.x[0] + dx[dir];
            int ny = s.y[0] + dy[dir];

            if (!validPosition(nx, ny))
                continue;

            char cell = board[nx][ny];

            bool hasFood = cell == 'f' &&
                !(s.collected & (1 << foodIndex[nx][ny]));

            bool hasPoison = cell == 'p' &&
                !(s.poison & (1 << poisonIndex[nx][ny]));

            if (!canMove(s, dir, nx, ny, hasFood))
                continue;

            State next{};
            moveSnake(s, next, nx, ny, dir, hasFood);

            applyEffects(next, cell, nx, ny,
                         hasFood, hasPoison);

            long long extraCost =
                (dir == s.direction) ? straightCost : turnCost;

            if (cell == '~')
                extraCost += mudCost;

            long long newEnergy = top.energy + extraCost;
            int newMoves = top.moves + 1;

            ull nextHash = hashState(next);

            auto found = distance.find(nextHash);

            pair<long long, int> candidate = {
                newEnergy, newMoves
            };

            if (found == distance.end() ||
                candidate < found->second) {

                distance[nextHash] = candidate;

                pq.push({
                    newEnergy,
                    newMoves,
                    next
                });
            }
        }
    }

    cout << "-1\n";

    return 0;
}
