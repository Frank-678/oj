#include <bits/stdc++.h>
using namespace std;

bool cmp(int i1, int i2) {
    return (i1 > i2);
}

bool slv(vector<int> b, int x, int y, int rmn) {
    if (rmn == 0) {
        return true;
    }
    int next = b[x] % b[y];
    for (int i = y + 1; i < b.size(); i++) {
        if (b[i] == next) {
            if (slv(b, y, i, rmn - 1)) {
                return true;
            }
        }
    }
    return false;
}

void solve() {
    int n;
    cin >> n;
    vector<int> b(n);
    for (int i = 0; i < n; i++) {
        cin >> b[i];
    }
    sort(b.begin(),b.end(),cmp);
    bool yes = false;
    for (int x = 0; x < n - 1; x++) {
        for (int y = x + 1; y < n; y++) {
            if (slv(b, x, y, n - 2)) {
                cout << b[x] << " " << b[y] << endl;
                yes = true;
                break;
            } 
        }
        if (yes) break;
    }
    if (!yes) {
        cout << "-1" << endl;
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