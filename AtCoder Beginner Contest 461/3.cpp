#include <bits/stdc++.h>
using namespace std;
int vmax = INT_MIN;

bool cmp(vector<pair<int, int> > p1, vector<pair<int, int> > p2) {
    return (p1.second > p2.second);
}

void solve() {
    int n, k, m;
    cin >> n >> k >> m;
    vector<pair<int, int> > gem(n);
    for (int i = 0; i < n; i++) {
        cin >> gem[i].first;
        cin >> gem[i].second;
    }
    sort(gem.begin(), gem.end(), cmp);
    
}

int main(void) {
    ios::sync_with_stdio(false); 
    cin.tie(nullptr);           

    solve();

    return 0;
}