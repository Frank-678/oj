#include <bits/stdc++.h>
using namespace std;

/*
要求间隔两两不同，等价于要求三个块内位置的差值两两不同。
p1(x)=x
p2(x)=x
p3(x)=x+1 mod n  
p4(x) = x + 3 mod n

对于mod的部分数字，有以下与p2间隔：
4n - 1 / 3n + 1
5n - 3
而p2与p3间隔：
n-2
2n

可以发现，令n-2=0，n=2不满足题意，单独判断。
*/

void solve() {
    int n;
    cin >> n;

    if (n == 2) {
        cout << "1 2 1 2 2 1 1 2" << endl;
        return;
    }

    for (int x = 1; x <= n; x++) {
        cout << x << " ";
    }
    for (int x = 1; x <= n; x++) {
        cout << x << " ";
    }
    for (int x = 1; x <= n; x++) {
        if ((x + 1) % n == 0) {
            cout << n << " ";
        } else {
            cout << (x + 1) % n << " ";
        }
    }
    for (int x = 1; x <= n; x++) {
        if ((x + 3)  % n == 0) {
            cout << n << " ";
        } else {
            cout << (x + 3) % n << " ";
        }    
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