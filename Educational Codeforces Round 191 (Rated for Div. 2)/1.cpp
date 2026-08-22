#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, x, y, z;
    cin >> n >> x >> y >> z;
    int l1 = 0, l2 = 0;
    int tm = 0;
    while (l1 < n && l2 < n) {
        l1 += (x + y);
        if (x * z >= n) {
            l2 = -1;
        } else {
            if (tm >= z) { // tm毕竟是已逝时间故>=
                if (l2 == 0) {
                    l2 = x * z;
                }
                l2 += (x + 10 * y);
            }
        }
        tm++;
    }
    cout << tm << endl;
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