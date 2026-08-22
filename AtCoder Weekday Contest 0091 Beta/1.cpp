// 比赛还有15分钟时候加入比赛……666写了道题目

#include "bits/stdc++.h"
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> t(n);
    for (int i = 0; i < n; i++) {
        cin >> t[i];
    }
    int min = INT_MAX;
    int max = INT_MIN;
    int last = 0;
    bool first = true;
    for (int crr : t) {
        if (!first) {
            int itrv = crr - last;
            if (min > itrv) {
                min = itrv;
            }
            if  (max < itrv) {
                max = itrv;
            }
        }
        first = false;
        last = crr;
    }
    cout << min << " " << max << endl;
}