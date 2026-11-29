// Broken Profile DP: number of ways to tile an n x m grid (with optional blocked cells) by 1x2
// dominoes, cell by cell over a bitmask profile of the short side.
// Use when: "count domino / 2x1 tilings" (CSES 2181 Counting Tilings), "fill the board except the
// '#' cells", one side <= ~12 and the other up to ~1000. Template for other profile DPs: change
// the three transitions marked EDIT.
// Usage: ll ways = count_domino_tilings(n, m);               // empty n x m board, mod 1e9+7
//        ll ways = count_domino_tilings(grid, mod);          // grid[i][j] == '#' is blocked
// Handles: blocked cells, odd area (0), n or m = 0 (1 way), automatic transpose to the short side.
// Time: O(n * m * 2^min(n, m)), memory O(2^min(n, m))
// Indexing: grid is 0-based, grid[row][col]
// Note: min(n, m) <= ~14 (2^w states). Answer is mod `mod`.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll count_domino_tilings(vector<string> grid, ll mod = 1000000007) {
    int n = grid.size(), m = n ? grid[0].size() : 0;
    if (n == 0 || m == 0) return 1 % mod;
    if (m > n) {   // profile runs over the shorter side
        vector<string> t(m, string(n, '.'));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) t[j][i] = grid[i][j];
        grid = t, swap(n, m);
    }
    auto blocked = [&](int i, int j) { return grid[i][j] == '#'; };
    // bit j of the mask: cell j of the "frontier" is already covered
    // (cells (i, j'..) for j' >= current j, cells (i + 1, j') for j' < current j)
    vector<ll> dp(1 << m, 0), nd(1 << m);
    dp[0] = 1;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            fill(nd.begin(), nd.end(), 0);
            for (int mask = 0; mask < (1 << m); mask++) {
                if (!dp[mask]) continue;
                ll v = dp[mask];
                auto add = [&](int nm) { nd[nm] = (nd[nm] + v) % mod; };
                bool covered = mask >> j & 1;
                if (blocked(i, j)) {                       // EDIT: blocked cell
                    if (!covered) add(mask);
                } else if (covered) {                      // EDIT: already filled from above / left
                    add(mask & ~(1 << j));
                } else {                                   // EDIT: place a piece here
                    if (i + 1 < n && !blocked(i + 1, j)) add(mask | (1 << j));   // vertical
                    if (j + 1 < m && !(mask >> (j + 1) & 1) && !blocked(i, j + 1))
                        add(mask | (1 << (j + 1)));                              // horizontal
                }
            }
            swap(dp, nd);
        }
    return dp[0];
}

ll count_domino_tilings(int n, int m, ll mod = 1000000007) {
    return count_domino_tilings(vector<string>(n, string(m, '.')), mod);
}
