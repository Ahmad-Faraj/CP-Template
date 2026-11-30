// Use when:
//   - $dp_i = \min_{j<i} dp_j + b_j a_i$ with b[j] decreasing as j grows (CF 319C)
//   - slopes added in decreasing order (slopes in any order: use Li_Chao_Tree)
// Note: add(m, b) needs non-increasing m; query(x) non-decreasing x, else query_bs(x).
//       Query on an empty hull is undefined.
// Note: max: add the slopes in INCREASING order as add(-m, -b), negate the answer.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct CHT {
    vector<ll> m, b;
    int ptr = 0;

    // returns true if line l2 is never the minimum (internal)
    bool bad(int l1, int l2, int l3) {
        return (__int128)(b[l3] - b[l1]) * (m[l1] - m[l2]) <=
               (__int128)(b[l2] - b[l1]) * (m[l1] - m[l3]);
    }

    void add(ll _m, ll _b) {   // adds y = _m x + _b, _m <= every earlier slope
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

    ll f(int i, ll x) { return m[i] * x + b[i]; }   // returns line i at x

    ll query(ll x) {   // returns min y at x, x >= every earlier query x
        while (ptr < (int)m.size() - 1 && f(ptr + 1, x) < f(ptr, x)) ptr++;
        return f(ptr, x);
    }

    ll bs(int l, int r, ll x) {   // returns min over lines l..r at x (binary search)
        int mid = (l + r) / 2;
        if (mid + 1 < (int)m.size() && f(mid + 1, x) < f(mid, x)) return bs(mid + 1, r, x);
        if (mid - 1 >= 0 && f(mid - 1, x) < f(mid, x)) return bs(l, mid - 1, x);
        return f(mid, x);
    }

    ll query_bs(ll x) { return bs(0, m.size() - 1, x); }   // min y at x, any x order, O(log n)
};
