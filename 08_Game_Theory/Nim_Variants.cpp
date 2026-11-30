// Use when:
//   - Nim, or Nim where taking the last stone loses
//   - coins on stairs, a move pushes coins one step down (staircase)
//   - take from up to k piles at once: moore_nim_k(piles, k); one pile, take 1..k: bachet
//   - take from a pile or split it in two: lasker_nim
//   - an unknown game on numbers: brute force small Grundy values and look for a period
// Usage: staircase_nim(a): a[0] = ground
//        g = grundy_table(N, [&](int x, const vector<int> &g) { return opts; }); find_period(g)
// Note: find_period misses tables with g[i + p] = g[i] + c, c != 0 (e.g. Lasker).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// normal Nim: take any positive amount from one pile; the last to move wins
bool nim(const vector<ll> &piles) {
    ll x = 0;
    for (ll p : piles) x ^= p;
    return x != 0;
}

// misere Nim: the one who takes the last stone loses
bool misere_nim(const vector<ll> &piles) {
    bool big = false;
    ll x = 0, ones = 0;
    for (ll p : piles) x ^= p, big |= p > 1, ones += p == 1;
    return big ? x != 0 : ones % 2 == 0;
}

// staircase Nim: move >= 1 coins from step i to step i - 1; only odd steps matter
bool staircase_nim(const vector<ll> &a) {
    ll x = 0;
    for (int i = 1; i < (int)a.size(); i += 2) x ^= a[i];
    return x != 0;
}

// Moore's Nim_k: remove from 1..k piles in one move (any amounts). k = 1 is plain Nim.
bool moore_nim_k(const vector<ll> &piles, ll k) {
    for (int b = 0; b < 62; b++) {
        ll cnt = 0;
        for (ll p : piles) cnt += (p >> b) & 1;
        if (cnt % (k + 1)) return true;
    }
    return false;
}

// Bachet: one pile of n, remove 1..k each move
ll bachet_grundy(ll n, ll k) { return n % (k + 1); }
bool bachet(ll n, ll k) { return n % (k + 1) != 0; }

// Lasker's Nim: remove any positive amount from one pile, or split a pile into two non-empty piles
ll lasker_grundy(ll n) {
    if (n == 0) return 0;
    ll r = n % 4;
    if (r == 3) return n + 1;
    if (r == 0) return n - 1;
    return n;
}
bool lasker_nim(const vector<ll> &piles) {
    ll x = 0;
    for (ll p : piles) x ^= lasker_grundy(p);
    return x != 0;
}

// g[x] for x in [0, N): options(x, g) returns the Grundy values of every position reachable
// from x (only g[0..x-1] are filled when it is called, so moves must go to smaller states)
template <class F> vector<int> grundy_table(int N, F options) {
    vector<int> g(N, 0);
    for (int x = 0; x < N; x++) {
        vector<int> o = options(x, g);
        sort(o.begin(), o.end());
        o.erase(unique(o.begin(), o.end()), o.end());
        int m = 0;
        while (m < (int)o.size() && o[m] == m) m++;
        g[x] = m;
    }
    return g;
}

// (pre, per) with g[i] == g[i + per] for every i >= pre, the tail seen at least twice;
// smallest pre first, then smallest per. A short table can fake a pattern: use N >= 1000.
pair<int, int> find_period(const vector<int> &g) {
    int n = g.size();
    pair<int, int> best = {-1, -1};
    for (int per = 1; 2 * per <= n; per++) {
        int pre = n - per; // walk back while g[i] == g[i + per]
        while (pre > 0 && g[pre - 1] == g[pre - 1 + per]) pre--;
        if (n - pre >= 2 * per && (best.first < 0 || pre < best.first)) best = {pre, per};
    }
    return best;
}
