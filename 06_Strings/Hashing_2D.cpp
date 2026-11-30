// Use when:
//   - find a small pattern grid inside a big grid
//   - is this sub-rectangle equal to that one; largest repeated square (binary search on size)
// Note: get_hash is 1-based inclusive (the grid itself is 0-based).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Hash_2D {
    static constexpr ll MOD = (1LL << 61) - 1;
    inline static ll PX = 0, PY = 0; // random bases, shared by every grid
    int n = 0, m = 0;
    vector<ll> PWX, PWY;
    vector<vector<ll>> hs;

    // arithmetic mod 2^61 - 1
    static ll add(ll a, ll b) { return (a += b) >= MOD ? a - MOD : a; }
    static ll sub(ll a, ll b) { return (a -= b) < 0 ? a + MOD : a; }
    static ll mul(ll a, ll b) { return (ll)((__int128)a * b % MOD); }

    Hash_2D() {}
    template <typename T> Hash_2D(const T &s) : n((int)s.size()), m((int)s[0].size()) {
        if (!PX) {
            mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
            PX = 1000000 + rng() % (MOD - 2000000);
            PY = 1000000 + rng() % (MOD - 2000000);
        }
        PWX.assign(n + 1, 1), PWY.assign(m + 1, 1);
        hs.assign(n + 1, vector<ll>(m + 1, 0));
        for (int i = 0; i < n; i++) PWX[i + 1] = mul(PWX[i], PX);
        for (int i = 0; i < m; i++) PWY[i + 1] = mul(PWY[i], PY);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) hs[i + 1][j + 1] = (((ll)s[i][j]) % MOD + MOD) % MOD;
        for (int i = 0; i <= n; i++)
            for (int j = 0; j < m; j++) hs[i][j + 1] = add(hs[i][j + 1], mul(hs[i][j], PY));
        for (int i = 0; i < n; i++)
            for (int j = 0; j <= m; j++) hs[i + 1][j] = add(hs[i + 1][j], mul(hs[i][j], PX));
    }

    ll get_hash() const { return get_hash(1, 1, n, m); } // the whole grid

    ll get_hash(int x1, int y1, int x2, int y2) const { // rows [x1, x2] x columns [y1, y2]
        assert(1 <= x1 && x1 <= x2 && x2 <= n);
        assert(1 <= y1 && y1 <= y2 && y2 <= m);
        x1--, y1--;
        int dx = x2 - x1, dy = y2 - y1;
        ll term1 = sub(hs[x2][y2], mul(hs[x2][y1], PWY[dy]));
        ll term2 = sub(hs[x1][y2], mul(hs[x1][y1], PWY[dy]));
        return sub(term1, mul(term2, PWX[dx]));
    }
};
