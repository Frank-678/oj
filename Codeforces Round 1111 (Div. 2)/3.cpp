#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;

    vector<int> a(n), b(n);

    for (int &x : a) cin >> x;
    for (int &x : b) cin >> x;

    int diff = 0;
    int down = 0;   // 1 -> 0
    int same0 = 0;  // 0 -> 0
    int same1 = 0;  // 1 -> 1

    for (int i = 0; i < n; i++) {
        if (a[i] != b[i]) {
            diff++;

            if (a[i] == 1) {
                down++;
            }
        } else if (a[i] == 0) {
            same0++;
        } else {
            same1++;
        }
    }

    if (diff == 0) {
        cout << 0 << '\n';
    } else if (down % 2 == 1) {
        cout << 1 << '\n';
    } else if (down > 0) {
        cout << 2 << '\n';
    } else if (same0 > 0 && same1 > 0) {
        cout << 2 << '\n';
    } else {
        cout << -1 << '\n';
    }
}

int main(void) {
    ios::sync_with_stdio(false); 
    cin.tie(nullptr);  
             
    int t;
    cin >> t;
    for (int i = 0; i < t; i++) {
        solve();
    }

    return 0;
}