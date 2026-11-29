// Example: 2_SAT - Library Checker "2-SAT" (https://judge.yosupo.jp/problem/two_sat)
// Task: N variables, M clauses (a OR b) in DIMACS form; print a satisfying assignment or UNSAT.
// Uses: Two_SAT s(n), addOR(a, af, b, bf), ok(), res[]
// Verified: Library Checker two_sat official data, all 18 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../04_Graphs/2_SAT.cpp"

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
    string p, cnf;
    int n, m;
    cin >> p >> cnf >> n >> m;
    Two_SAT s(n);
    for (int i = 0; i < m; i++) {
        int a, b, zero;
        cin >> a >> b >> zero;
        // literal k > 0 asks x_k = true, k < 0 asks x_|k| = false; variables are 0-based
        s.addOR(abs(a) - 1, a > 0, abs(b) - 1, b > 0);
    }
    if (!s.ok()) {
        cout << "s UNSATISFIABLE" << endl;
        return;
    }
    cout << "s SATISFIABLE" << endl << "v";
    for (int i = 0; i < n; i++) cout << ' ' << (s.res[i] ? i + 1 : -(i + 1));
    cout << " 0" << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
