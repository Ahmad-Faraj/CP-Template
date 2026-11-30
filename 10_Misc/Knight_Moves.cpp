// Use when:
//   - min knight moves between two squares, coordinates up to 1e9 and no border
//   - min knight moves on a small board, or from one square to every square
// Note: bfs is 0-based, -1 = unreachable.
// Note: infinite() is wrong near a border (corner to its diagonal neighbour: 4 real, 2 infinite).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Knight_Moves {
    static ll infinite(ll x1, ll y1, ll x2, ll y2) { // returns min moves, no border
        ll x = llabs(x1 - x2), y = llabs(y1 - y2);
        if (x < y) swap(x, y);
        if (x == 1 && y == 0) return 3;
        if (x == 2 && y == 2) return 4;
        ll cnt = max({(x + 1) / 2, (y + 1) / 2, (x + y + 2) / 3});
        if ((cnt & 1) != ((x + y) & 1)) cnt++;
        return cnt;
    }

    // returns d[i][j] = min moves from (r, c), -1 if unreachable; grid '#' = blocked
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
