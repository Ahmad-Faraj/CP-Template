// MO Online: Mo-style queries that are forced online ("l = (l' + last) mod n").
// Use when: distinct count, mode, mex, sum of cnt^2 on [l, r], online, optional point updates.
// Usage: struct S { vector<ll> &a; vector<int> cnt; ll cur = 0;
//            S(vector<ll> &a, int mx) : a(a), cnt(mx + 1) {}
//            void add(int i); void remove(int i); ll get(); };   // remove must undo add
//        MO_Online<S> mo(n, B, S(a, mx)); mo.query(l, r); mo.update(i, [&] { a[i] = v; });
// Time: query O(B) | update O((n / B)^2) · Indexing: 0-based [l, r]
// Note: keeps C (C + 1) / 2 copies of S, C = n / B: n = 1e5, B = 4500 -> 276 copies.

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
