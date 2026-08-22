#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    int sum = 0;

    for (int i = 0; i < n; i++) {
        cin >> a[i];
        sum += a[i];
    }

    if (!sum || sum % 4 == 0) {
        cout << "YES" << endl;
    } else {
        cout << "NO" << endl;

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
