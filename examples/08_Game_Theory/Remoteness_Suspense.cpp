// Example: Remoteness_Suspense - HDU 3595 "GG and MM" (https://acm.hdu.edu.cn/showproblem.php?pid=3595)
// Task: n Euclid games (p, q): a move subtracts a positive multiple of the smaller pile from the
//       larger. Each turn the player moves in EVERY unfinished game; who makes the last move wins.
// Uses: Remoteness_Suspense g(states), g.add_move(u, v), g.suspense(u) (ends when ALL end:
//       mover wins iff the max suspense is odd).
// Verified: PENDING hdu 3595
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../08_Game_Theory/Remoteness_Suspense.cpp"

void fast_io() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
}

int32_t id_of[1001][1001]; // state (a, b) with a <= b -> node id, -1 = not reached

void solve(int n) {
    vector<pair<int, int>> start(n), st, todo;
    for (auto &[a, b] : start) {
        cin >> a >> b;
        if (a > b) swap(a, b);
        if (id_of[a][b] < 0) id_of[a][b] = st.size(), st.push_back({a, b}), todo.push_back({a, b});
    }
    while (!todo.empty()) { // collect every reachable state
        auto [a, b] = todo.back();
        todo.pop_back();
        if (a == 0) continue; // a == 0 ends that game
        for (int r = b - a; r >= 0; r -= a) {
            int x = min(a, r), y = max(a, r);
            if (id_of[x][y] < 0) id_of[x][y] = st.size(), st.push_back({x, y}), todo.push_back({x, y});
        }
    }
    Remoteness_Suspense g(st.size());
    for (int v = 0; v < (int)st.size(); v++) {
        auto [a, b] = st[v];
        if (a == 0) continue;
        for (int r = b - a; r >= 0; r -= a) g.add_move(v, id_of[min(a, r)][max(a, r)]);
    }
    int mx = 0;
    for (auto &[a, b] : start) mx = max(mx, (int)g.suspense(id_of[a][b]));
    cout << (mx % 2 ? "MM" : "GG") << endl;
    for (auto &[a, b] : st) id_of[a][b] = -1;
}

signed main() {
    fast_io();
    memset(id_of, -1, sizeof id_of);
    int n; // tests until end of input
    while (cin >> n) solve(n);
    return 0;
}
