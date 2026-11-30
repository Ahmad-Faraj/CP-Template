// Use when: dp[i] = min_{j<i} dp[j] + b[j] * a[i] with b[j] decreasing (CF 319C).
// Usage: add(m, b) with non-increasing m; query(x) needs x non-decreasing, query_bs(x) any x
//        Max: add(-m, -b), negate the answer. Slopes in any order: Li_Chao_Tree.
// Note: query on an empty hull is undefined.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct CHT {
    vector<ll> m, b;
    int ptr = 0;

    bool bad(int l1, int l2, int l3) {
        return (__int128)(b[l3] - b[l1]) * (m[l1] - m[l2]) <=
               (__int128)(b[l2] - b[l1]) * (m[l1] - m[l3]);
    }

    void add(ll _m, ll _b) {
        if (!m.empty() && m.back() == _m) {
            if (b.back() <= _b) return;
            m.pop_back(), b.pop_back();
        }
        m.push_back(_m);
        b.push_back(_b);
        int s = m.size();
        while (s >= 3 && bad(s - 3, s - 2, s - 1)) {
            s--;
            m.erase(m.end() - 2);
            b.erase(b.end() - 2);
        }
        ptr = min(ptr, s - 1);
    }

    ll f(int i, ll x) { return m[i] * x + b[i]; }

    ll query(ll x) {
        while (ptr < (int)m.size() - 1 && f(ptr + 1, x) < f(ptr, x)) ptr++;
        return f(ptr, x);
    }

    ll bs(int l, int r, ll x) {
        int mid = (l + r) / 2;
        if (mid + 1 < (int)m.size() && f(mid + 1, x) < f(mid, x)) return bs(mid + 1, r, x);
        if (mid - 1 >= 0 && f(mid - 1, x) < f(mid, x)) return bs(l, mid - 1, x);
        return f(mid, x);
    }

    ll query_bs(ll x) { return bs(0, m.size() - 1, x); }
};
