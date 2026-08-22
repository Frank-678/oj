#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, k, m;
    cin >> n >> k >> m;

    if (k > m) { // guarantee positive number m - k + 1
        cout << "NO" << endl;
        return;
    } 
    cout << "YES" << endl;
    for (int i = 1; i <= n; i++) {
        if (i == k) {
            cout << m - k + 1;
        } else {
            cout << 1;
        }
        cout << " ";
    }
    cout << endl;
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