// Example: MEX - Codeforces 1406A "Subset Mex" (https://codeforces.com/problemset/problem/1406/A)
// Task: split the multiset a into A and B to maximise mex(A) + mex(B).
// Uses: mex(A) + mex(B), A = first copy of each value, B = the second copies.
// Verified: Codeforces AC https://codeforces.com/problemset/submission/1406/399158957
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../01_Data_Structures/MEX.cpp"

void fast_io() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
}

void solve() {
    int n;
    cin >> n;
    vector<int> cnt(101, 0), A, B;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        if (cnt[x]++ == 0) A.push_back(x);
        else B.push_back(x);
    }
    cout << mex(A) + mex(B) << endl;
}

signed main() {
    fast_io();
    int t = 1;
    cin >> t;
    while (t--) solve();
    return 0;
}
