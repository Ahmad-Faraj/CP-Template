// MO Online: forced-online range queries - precompute one window state per pair of blocks, then
//            answer [l, r] by adding only the two partial tails; point updates touch every state.
// Use when: Mo-style statistic (distinct count, mode, mex, sum of cnt^2) but queries are ONLINE
//           ("l = (l' + last) mod n") so offline Mo is not allowed; optional point updates.
// Usage: struct S {                              // your window, holding a reference to the data
//            vector<ll> &a; vector<int> cnt; ll cur = 0;
//            S(vector<ll> &a, int mx) : a(a), cnt(mx + 1) {}
//            void add(int i) { if (cnt[a[i]]++ == 0) cur++; }
//            void remove(int i) { if (--cnt[a[i]] == 0) cur--; }
//            ll get() { return cur; }
//        };
//        MO_Online<S> mo(n, B, S(a, mx));        // B = block size, ~ n^(2/3) with updates
//        ll ans = mo.query(l, r);
//        mo.update(i, [&] { a[i] = v; });       // remove(i) from states, assign, add(i) back
// Handles: queries inside one block (scratch state), l == r, updates between queries.
// Time: build O(n^2 / B) adds + C^2 / 2 copies of S | query O(B) | update O((n / B)^2)
// Indexing: 0-based, ranges inclusive [l, r]
// Note: keeps C (C + 1) / 2 copies of S, C = ceil(n / B): pick B so they fit in memory
//       (n = 1e5, B = 4500 -> 276 copies). add / remove must be exact inverses. S needs only a
//       copy constructor (a reference member is fine).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <class S> struct MO_Online {
    int n, B, C;
    vector<S> st; // st[id(i, j)] = window over blocks i..j
    S scratch;

    int id(int i, int j) { return i * C - i * (i - 1) / 2 + (j - i); } // pairs i <= j, in order
    int bl(int i) { return i * B; }
    int br(int j) { return min(n, (j + 1) * B) - 1; }

    MO_Online(int n, int B, const S &proto) : n(n), B(B), C((n + B - 1) / B), scratch(proto) {
        st.reserve(C * (C + 1) / 2);
        for (int i = 0; i < C; i++)
            for (int j = i; j < C; j++) { // st.size() == id(i, j) here
                if (j == i) st.push_back(proto);
                else st.push_back(st.back());
                for (int p = bl(j); p <= br(j); p++) st.back().add(p);
            }
    }

    ll query(int l, int r) {
        int L = (l + B - 1) / B, R = (r + 1) / B - 1; // full blocks L..R
        if (L > R) {
            for (int p = l; p <= r; p++) scratch.add(p);
            ll res = scratch.get();
            for (int p = l; p <= r; p++) scratch.remove(p);
            return res;
        }
        S &s = st[id(L, R)];
        for (int p = l; p < bl(L); p++) s.add(p);
        for (int p = br(R) + 1; p <= r; p++) s.add(p);
        ll res = s.get();
        for (int p = l; p < bl(L); p++) s.remove(p);
        for (int p = br(R) + 1; p <= r; p++) s.remove(p);
        return res;
    }

    template <class F> void update(int pos, F assign) {
        int b = pos / B;
        for (int i = 0; i <= b; i++)
            for (int j = b; j < C; j++) st[id(i, j)].remove(pos);
        assign();
        for (int i = 0; i <= b; i++)
            for (int j = b; j < C; j++) st[id(i, j)].add(pos);
    }
};
