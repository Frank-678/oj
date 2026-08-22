#include <bits/stdc++.h>
using namespace std;
int n , m;
int solve1(vector<int> a, vector<int> b) {
    int move = 0;

    for (int i = n - 2; i >= 0; --i) {
        

        if ((b[i] != (a[i]!=a[i+1]))) {
            move++;

                a[i] = 1 - a[i];

            
        }
    }
    return move;
}

int solve2(vector<int> a, vector<int> b) {
    int move = 1;
    a[n-1]^=1;// note that ~ will turn reverse all the 64 bits
    for (int i = n - 2; i >= 0; --i) {
        

        if ((b[i] != (a[i]!=a[i+1]))) {
            move++;

                a[i] = 1 - a[i];

            
        }
    }
    return move;
}

int main(void) {
    ios::sync_with_stdio(false); 
    cin.tie(nullptr);           
    cin >> n >> m;
    vector<int> a(n); vector<int> b(n - 1);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    for (int i = 0; i < n - 1; i++) {
        cin >> b[i];
    }
    cout << ((solve1(a,b)>solve2(a,b))? solve2(a,b) :solve1(a,b)) << endl;

    return 0;
}

/*
0 0 - 0
1 0 - 1
1 1 - 0
0 1 - 1
!= - 1
== - 0
*/