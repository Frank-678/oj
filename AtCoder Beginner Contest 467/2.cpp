#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    int lost = 0;
    for (int i = 0; i< n; ++i) {
        int a, b; string s;
        cin >> a >> b >> s;
        if (s == "keep") {
            lost += (b - a);
        }
    }
    cout << lost << endl;
}

int main(void) {
    ios::sync_with_stdio(false); 
    cin.tie(nullptr);           

    solve();

    return 0;
}