// Knight Moves: minimum number of knight moves, O(1) on an infinite board, BFS on a bounded one.
// Use when: "minimum knight moves from (x1, y1) to (x2, y2)", coordinates up to 1e18 with no
//           border (formula), or an n x m board with walls / borders (BFS from one source).
// Usage: ll d = Knight_Moves::infinite(x1, y1, x2, y2);          // unbounded board, any signs
//        auto dist = Knight_Moves::bfs(n, m, r, c);               // n x m board, -1 unreachable
//        auto dist = Knight_Moves::bfs(n, m, r, c, grid);         // grid[i][j] == '#' is blocked
// Handles: same square (0), the special cases (1,0) -> 3 and (2,2) -> 4, negative coordinates,
//          tiny boards (1 x n, 2 x 2: unreachable = -1), blocked source (all -1).
// Time: infinite O(1); bfs O(n m)
// Indexing: bfs is 0-based (r in [0, n), c in [0, m)); infinite takes any integer coordinates
// Note: infinite() is WRONG near a border (e.g. corner to the diagonal neighbour is 4 on a real
//       board, 2 on the infinite one): use bfs when the board is small or walls matter.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Knight_Moves {
    static ll infinite(ll x1, ll y1, ll x2, ll y2) {
        ll x = llabs(x1 - x2), y = llabs(y1 - y2);
        if (x < y) swap(x, y);
        if (x == 1 && y == 0) return 3;
        if (x == 2 && y == 2) return 4;
        ll cnt = max({(x + 1) / 2, (y + 1) / 2, (x + y + 2) / 3});
        if ((cnt & 1) != ((x + y) & 1)) cnt++;
        return cnt;
    }

    static vector<vector<int>> bfs(int n, int m, int r, int c, const vector<string> &grid = {}) {
        vector<vector<int>> d(n, vector<int>(m, -1));
        auto blocked = [&](int i, int j) { return !grid.empty() && grid[i][j] == '#'; };
        if (r < 0 || r >= n || c < 0 || c >= m || blocked(r, c)) return d;
        static const int dr[8] = {1, 2, 2, 1, -1, -2, -2, -1}, dc[8] = {2, 1, -1, -2, -2, -1, 1, 2};
        queue<pair<int, int>> q;
        d[r][c] = 0, q.push({r, c});
        while (!q.empty()) {
            auto [i, j] = q.front();
            q.pop();
            for (int k = 0; k < 8; k++) {
                int a = i + dr[k], b = j + dc[k];
                if (a < 0 || a >= n || b < 0 || b >= m || d[a][b] != -1 || blocked(a, b)) continue;
                d[a][b] = d[i][j] + 1, q.push({a, b});
            }
        }
        return d;
    }
};
