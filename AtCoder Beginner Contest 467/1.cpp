#include <bits/stdc++.h>
using namespace std;

void solve() {
    int h,  w;
    cin >> h >> w;
    float bmi = (float) (w) / (h / 100.0) / (h / 100.0);
    if (bmi >= 25) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
}

int main(void) {
    ios::sync_with_stdio(false); 
    cin.tie(nullptr);           

    solve();

    return 0;
}