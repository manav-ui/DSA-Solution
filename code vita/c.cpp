#include <bits/stdc++.h>

using namespace std;

int boardSize, tileSize, gridDim;
vector<array<vector<string>, 4>> allSheets;
vector<int> distanceTable;
vector<int> remainingSheets;
int startSheetIdx = -1, endSheetIdx = -1, minimumCost = INT_MAX;
int endSpotMap[4], startSpotMap[4];
int rowDir[] = {-1, 0, 1, 0};
int colDir[] = {0, 1, 0, -1};

inline int getCachedDist(int sheetId, int rotation, int cellA, int cellB) {
    size_t offset = (((size_t)sheetId * 4 + rotation) * tileSize * tileSize + cellA) * tileSize * tileSize + cellB;
    return distanceTable[offset];
}

vector<string> rotateMatrix(const vector<string> &matrix) {
    vector<string> rotated(tileSize, string(tileSize, 'L'));
    for (int r = 0; r < tileSize; r++) {
        for (int c = 0; c < tileSize; c++) {
            rotated[r][c] = matrix[tileSize - 1 - c][r];
        }
    }
    return rotated;
}

bool isValidTrackCell(char cell) {
    return cell == 'T' || cell == 'S' || cell == 'D';
}

void explorePlacements(int currX, int currY, int sheetId, int rotation, int entryCell, int currentCost, unsigned long long usedSheetsMask, unsigned long long visitedGridMask) {
    const vector<string> &currentGrid = allSheets[sheetId][rotation];
    
    for (int r = 0; r < tileSize; r++) {
        for (int c = 0; c < tileSize; c++) {
            if (!isValidTrackCell(currentGrid[r][c])) continue;
            
            int internalDist = getCachedDist(sheetId, rotation, entryCell, r * tileSize + c);
            if (internalDist < 0) continue;
            
            int accumulatedCost = currentCost + internalDist;
            
            for (int d = 0; d < 4; d++) {
                bool onBorder = (d == 0 && r == 0) || (d == 1 && c == tileSize - 1) ||
                                (d == 2 && r == tileSize - 1) || (d == 3 && c == 0);
                if (!onBorder) continue;
                
                int nextX = currX + rowDir[d];
                int nextY = currY + colDir[d];
                
                if (nextX < 0 || nextY < 0 || nextX >= gridDim || nextY >= gridDim) continue;
                if ((visitedGridMask >> (nextX * gridDim + nextY)) & 1ULL) continue;
                
                int manhattanBound = (gridDim - 1 - nextX) + (gridDim - 1 - nextY);
                if (accumulatedCost + 1 + manhattanBound >= minimumCost) continue;
                
                int exitRow, exitCol;
                if (d == 0) { exitRow = tileSize - 1; exitCol = c; }
                else if (d == 1) { exitRow = r; exitCol = 0; }
                else if (d == 2) { exitRow = 0; exitCol = c; }
                else { exitRow = r; exitCol = tileSize - 1; }
                
                int exitCellIdx = exitRow * tileSize + exitCol;
                
                if (nextX == gridDim - 1 && nextY == gridDim - 1) {
                    for (int rot = 0; rot < 4; rot++) {
                        if (!isValidTrackCell(allSheets[endSheetIdx][rot][exitRow][exitCol])) continue;
                        int finalDist = getCachedDist(endSheetIdx, rot, exitCellIdx, endSpotMap[rot]);
                        if (finalDist < 0) continue;
                        minimumCost = min(minimumCost, accumulatedCost + 1 + finalDist);
                    }
                } else {
                    for (size_t i = 0; i < remainingSheets.size(); i++) {
                        if ((usedSheetsMask >> i) & 1ULL) continue;
                        int nextSheetId = remainingSheets[i];
                        
                        for (int rot = 0; rot < 4; rot++) {
                            if (!isValidTrackCell(allSheets[nextSheetId][rot][exitRow][exitCol])) continue;
                            explorePlacements(nextX, nextY, nextSheetId, rot, exitCellIdx, accumulatedCost + 1,
                                              usedSheetsMask | (1ULL << i), visitedGridMask | (1ULL << (nextX * gridDim + nextY)));
                        }
                    }
                }
            }
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    if (!(cin >> boardSize >> tileSize)) return 0;
    gridDim = boardSize / tileSize;

    vector<string> rawMap(boardSize);
    for (int i = 0; i < boardSize; i++) {
        cin >> rawMap[i];
    }

    for (int gr = 0; gr < gridDim; gr++) {
        for (int gc = 0; gc < gridDim; gc++) {
            array<vector<string>, 4> rotations;
            vector<string> baseSlice(tileSize);
            for (int r = 0; r < tileSize; r++) {
                baseSlice[r] = rawMap[gr * tileSize + r].substr(gc * tileSize, tileSize);
            }
            rotations[0] = baseSlice;
            for (int r = 1; r < 4; r++) {
                rotations[r] = rotateMatrix(rotations[r - 1]);
            }
            allSheets.push_back(rotations);
        }
    }

    int totalSheets = allSheets.size();
    for (int s = 0; s < totalSheets; s++) {
        for (int r = 0; r < tileSize; r++) {
            for (int c = 0; c < tileSize; c++) {
                if (allSheets[s][0][r][c] == 'S') startSheetIdx = s;
                if (allSheets[s][0][r][c] == 'D') endSheetIdx = s;
            }
        }
    }

    for (int s = 0; s < totalSheets; s++) {
        if (s != startSheetIdx && s != endSheetIdx) {
            remainingSheets.push_back(s);
        }
    }

    int sliceArea = tileSize * tileSize;
    distanceTable.assign((size_t)totalSheets * 4 * sliceArea * sliceArea, -1);

    for (int s = 0; s < totalSheets; s++) {
        for (int r = 0; r < 4; r++) {
            const vector<string> &gridMat = allSheets[s][r];
            for (int a = 0; a < sliceArea; a++) {
                int ai = a / tileSize, aj = a % tileSize;
                if (!isValidTrackCell(gridMat[ai][aj])) continue;

                size_t tableOffset = (((size_t)s * 4 + r) * sliceArea + a) * sliceArea;
                queue<int> q;
                distanceTable[tableOffset + a] = 0;
                q.push(a);

                while (!q.empty()) {
                    int curr = q.front();
                    q.pop();
                    int ui = curr / tileSize, uj = curr % tileSize;

                    for (int d = 0; d < 4; d++) {
                        int ni = ui + rowDir[d];
                        int nj = uj + colDir[d];
                        if (ni < 0 || nj < 0 || ni >= tileSize || nj >= tileSize) continue;
                        if (!isValidTrackCell(gridMat[ni][nj])) continue;

                        int neighborIdx = ni * tileSize + nj;
                        if (distanceTable[tableOffset + neighborIdx] >= 0) continue;

                        distanceTable[tableOffset + neighborIdx] = distanceTable[tableOffset + curr] + 1;
                        q.push(neighborIdx);
                    }
                }
            }
        }
    }

    for (int r = 0; r < 4; r++) {
        for (int i = 0; i < tileSize; i++) {
            for (int j = 0; j < tileSize; j++) {
                if (allSheets[endSheetIdx][r][i][j] == 'D') endSpotMap[r] = i * tileSize + j;
                if (allSheets[startSheetIdx][r][i][j] == 'S') startSpotMap[r] = i * tileSize + j;
            }
        }
    }

    for (int r = 0; r < 4; r++) {
        explorePlacements(0, 0, startSheetIdx, r, startSpotMap[r], 0, 0ULL, 1ULL);
    }

    if (minimumCost == INT_MAX) {
        cout << -1 << "\n";
    } else {
        cout << minimumCost << "\n";
    }

    return 0;
}