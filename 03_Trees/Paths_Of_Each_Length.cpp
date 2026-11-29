// Paths Of Each Length: number of (unordered) paths with exactly k edges, for every k, in a tree.
// Use when: "for every k count pairs at distance k", "number of pairs with dist in [L, R]",
//           "expected / sum of f(dist(u, v))" over all pairs, n up to 2e5.
// Usage: Paths_Of_Each_Length T(n); T.add_edge(u, v); vector<ll> c = T.solve();
//        c[k] = number of pairs {u, v}, u != v, with dist(u, v) = k, for 1 <= k <= n - 1;
//        c[0] = n (single nodes). sum over k >= 1 of c[k] = n (n - 1) / 2.
// Handles: n = 1 (c = {1}), path / star trees (iterative), unweighted edges only.
// Time: O(n log^2 n) (centroid decomposition + FFT squaring per centroid)
// Indexing: 1-based nodes; c is 0-based by length
// Note: forest: pairs in different trees are not counted. Self-contained double FFT (exact here:
//       every coefficient <= n^2).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Paths_Of_Each_Length {
    int n;
    vector<vector<int>> adj;
    Paths_Of_Each_Length(int n) : n(n), adj(n + 1) {}
    void add_edge(int u, int v) { adj[u].push_back(v), adj[v].push_back(u); }

    static void dft(vector<complex<double>> &a) {
        int m = a.size(), L = __builtin_ctz(m);
        static vector<complex<long double>> R(2, 1);
        static vector<complex<double>> rt(2, 1);
        for (static int k = 2; k < m; k *= 2) {
            R.resize(m), rt.resize(m);
            auto x = polar(1.0L, acosl(-1) / k);
            for (int i = k; i < 2 * k; i++) rt[i] = R[i] = i & 1 ? R[i / 2] * x : R[i / 2];
        }
        vector<int> rev(m);
        for (int i = 0; i < m; i++) rev[i] = (rev[i / 2] | (i & 1) << L) / 2;
        for (int i = 0; i < m; i++)
            if (i < rev[i]) swap(a[i], a[rev[i]]);
        for (int k = 1; k < m; k *= 2)
            for (int i = 0; i < m; i += 2 * k)
                for (int j = 0; j < k; j++) {
                    auto x = (double *)&rt[j + k], y = (double *)&a[i + j + k];
                    complex<double> z(x[0] * y[0] - x[1] * y[1], x[0] * y[1] + x[1] * y[0]);
                    a[i + j + k] = a[i + j] - z, a[i + j] += z;
                }
    }

    static vector<ll> square(const vector<ll> &a) { // a * a
        int s = a.size(), need = 2 * s - 1;
        vector<ll> r(need, 0);
        if (s <= 64) {
            for (int i = 0; i < s; i++)
                for (int j = 0; j < s; j++) r[i + j] += a[i] * a[j];
            return r;
        }
        int m = 1;
        while (m < need) m <<= 1;
        vector<complex<double>> f(m);
        for (int i = 0; i < s; i++) f[i] = (double)a[i];
        dft(f);
        for (auto &x : f) x = x * x;
        reverse(f.begin() + 1, f.end());
        dft(f);
        for (int i = 0; i < need; i++) r[i] = llround(f[i].real() / m);
        return r;
    }

    vector<ll> solve() {
        vector<ll> ans(n > 1 ? n : 1, 0);
        vector<int> done(n + 1, 0), sz(n + 1), par(n + 1), dep(n + 1), comp;
        // collect the nodes of the current component reachable from s (not done), with depths
        auto collect = [&](int s, int p, int d0) {
            comp.clear(), comp.push_back(s), par[s] = p, dep[s] = d0;
            for (int i = 0; i < (int)comp.size(); i++) {
                int u = comp[i];
                for (int v : adj[u])
                    if (v != par[u] && !done[v]) par[v] = u, dep[v] = dep[u] + 1, comp.push_back(v);
            }
        };
        auto add_sq = [&](int sign) {
            int mx = 0;
            for (int u : comp) mx = max(mx, dep[u]);
            vector<ll> c(mx + 1, 0);
            for (int u : comp) c[dep[u]]++;
            auto r = square(c);
            for (int k = 0; k < (int)r.size() && k < (int)ans.size(); k++) ans[k] += sign * r[k];
        };
        vector<int> st;
        for (int s = 1; s <= n; s++)
            if (!done[s]) st.push_back(s);
        while (!st.empty()) {
            int s = st.back();
            st.pop_back();
            if (done[s]) continue;
            collect(s, 0, 0);
            int tot = comp.size(), cen = s;
            for (int i = tot - 1; i >= 0; i--) {
                int u = comp[i], big = 0;
                sz[u] = 1;
                for (int v : adj[u])
                    if (v != par[u] && !done[v]) sz[u] += sz[v], big = max(big, sz[v]);
                if (max(big, tot - sz[u]) * 2 <= tot) cen = u;
            }
            collect(cen, 0, 0), add_sq(1);
            done[cen] = 1;
            for (int v : adj[cen])
                if (!done[v]) collect(v, cen, 1), add_sq(-1), st.push_back(v);
        }
        for (int k = 1; k < (int)ans.size(); k++) ans[k] /= 2;
        if (n >= 1) ans[0] = n;
        return ans;
    }
};
