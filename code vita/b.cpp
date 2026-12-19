#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

const int digitMasks[10] = {
    0b1110111,
    0b0010010,
    0b1011101,
    0b1011011,
    0b0111010,
    0b1101011,
    0b1101111,
    0b1010010,
    0b1111111,
    0b1111011
};

bool checkSingleSegmentFlip(int valA, int valB) {
    int xorVal = digitMasks[valA] ^ digitMasks[valB];
    return xorVal && ((xorVal & (xorVal - 1)) == 0);
}

bool verifyOneToggleRule(const string& orig, const string& cand) {
    int togglesCount = 0;
    for (int idx = 0; idx < 5; ++idx) {
        if (idx == 2) continue;
        int numA = orig[idx] - '0';
        int numB = cand[idx] - '0';
        if (numA != numB) {
            if (!checkSingleSegmentFlip(numA, numB)) return false;
            togglesCount++;
        }
    }
    return togglesCount == 1;
}

int computeMovementExpense(int hStart, int mStart, int hTarget, int mTarget, int rateH, int rateM) {
    int hDiff = abs(hStart - hTarget);
    int shortHourSteps = min(hDiff, 12 - hDiff);
    int expenseHour = shortHourSteps * 5 * rateH;

    int mDiff = abs(mStart - mTarget);
    int shortMinSteps = min(mDiff, 60 - mDiff);
    int expenseMin = shortMinSteps * rateM;

    return expenseHour + expenseMin;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string startClock;
    if (!(cin >> startClock)) return 0;

    int rateH, rateM;
    cin >> rateH >> rateM;

    int startHour = stoi(startClock.substr(0, 2));
    int startMin = stoi(startClock.substr(3, 2));

    string optimalTime = "";
    int minimalCost = 1e9;

    for (int hourVal = 1; hourVal <= 12; ++hourVal) {
        for (int minVal = 0; minVal < 60; ++minVal) {
            string candTime = (hourVal < 10 ? "0" : "") + to_string(hourVal) + ":" + (minVal < 10 ? "0" : "") + to_string(minVal);

            if (verifyOneToggleRule(startClock, candTime)) {
                int currentCost = computeMovementExpense(startHour, startMin, hourVal, minVal, rateH, rateM);
                if (currentCost < minimalCost) {
                    minimalCost = currentCost;
                    optimalTime = candTime;
                }
            }
        }
    }

    if (minimalCost == 1e9) {
        cout << "No closest valid time possible\n";
    } else {
        cout << optimalTime << "\n";
    }

    return 0;
}