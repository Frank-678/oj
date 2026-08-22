#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 找到 这样的a， 满足 1.是 12*k + n %12 2. isPalindrome
vector<int> min_pal {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 22, 11};

void solve() {
    ll n;
    cin >> n;
    bool yes  = false;
    for (int a : min_pal) {
        if ((n - a) >= 0 && (n - a) % 12 == 0) {
            cout << a << " " << n - a << endl;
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