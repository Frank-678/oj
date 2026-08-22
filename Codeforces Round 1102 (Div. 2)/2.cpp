#include <bits/stdc++.h>
using namespace std;
using ll = long long;

bool pal(ll a) {
    ll rvsd = 0;
    ll tmp = a;
    do {
        rvsd = rvsd * 10 + tmp % 10;
    } while (tmp > 0);
    return (a == rvsd);
}

bool slv(ll n, ll a, ll b) {
    return (b % 12 == 0) && pal(a);
}

void solve() {
    ll n;
    cin >> n;
    ll b = 0;
    bool yes = false;
    for (ll i = 0; i * 12 <= n; i++) {
        b = i * 12;
        if (slv(n, n - b, b)) {
            cout << n - b << " " << b << endl;
            yes = true;
            break;
        } 
    }
    if (!yes) {
        cout << -1 << endl;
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