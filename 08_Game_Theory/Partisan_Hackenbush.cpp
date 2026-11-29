// Partisan Hackenbush: value (a dyadic surreal number) of Blue-Red Hackenbush on rooted trees /
//           stalks; the sign says who wins.
// Use when: "Chef deletes black edges, Ksen deletes white edges, parts cut from the root vanish",
//           two players own different edges, sums of such games, "who wins if X moves first".
// Usage: Partisan_Hackenbush h(n);  h.add_edge(u, v, c);   // c = 0 Blue (Left), 1 Red (Right)
//        Partisan_Hackenbush::Surreal v = h.value(root);  // tree hanging from the ground node
//        auto s = Partisan_Hackenbush::stalk({0, 0, 1});  // colours from the ground upward
//        v += s;  v.sign();   // > 0 Blue wins always, < 0 Red wins always, 0 second player wins
//        v.to_double();       // approximate value, e.g. stalk {0, 0, 1} = 1.5
// Handles: several trees (sum their values, or hang them all on one ground node), n = 1,
//          deep paths (iterative DFS), huge denominators (exact, no overflow).
// Time: O(n log^2 n) (small-to-large on the binary digits)
// Indexing: 1-based nodes; value(root) treats root as the ground
// Note: trees only (no cycles). Green (shared) edges are not supported: use Hackenbush.cpp
//       for all-green graphs.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Partisan_Hackenbush {
    // value = ip + sum over k in frac of 2^(k + w) (all those exponents are negative)
    struct Surreal {
        ll ip = 0, w = 0;
        map<ll, ll> frac;
        Surreal(ll v = 0) : ip(v) {}
        void add_bit(ll x) {
            frac[x]++;
            auto it = frac.find(x);
            while (it != frac.end() && it->second != 1) {
                if (it->second > 1) {
                    frac[it->first + 1] += it->second >> 1;
                    it->second &= 1;
                }
                auto cur = it++;
                if (!cur->second) frac.erase(cur);
            }
        }
        void divide(ll x) { // value /= 2^x
            for (ll i = 0; i < x; i++) {
                if (!ip) break;
                if (ip & 1) add_bit(i - w);
                ip >>= 1;
            }
            w -= x;
        }
        Surreal &operator+=(const Surreal &o) {
            ip += o.ip;
            for (auto [k, c] : o.frac)
                if (c) add_bit(k + o.w - w);
            while (!frac.empty() && frac.rbegin()->first + w >= 0) {
                if (frac.rbegin()->second) ip += 1LL << (frac.rbegin()->first + w);
                frac.erase(prev(frac.end()));
            }
            return *this;
        }
        void blue_edge_below() { // x -> (x + p) / 2^(p-1), smallest p >= 1 with x + p > 1
            ll p = max(1LL, 1 - ip);
            if (frac.empty() && p + ip == 1) p++;
            ip += p;
            divide(p - 1);
        }
        void red_edge_below() { // x -> (x - p) / 2^(p-1), smallest p >= 1 with x - p < -1
            ll p = max(1LL, 1 + ip);
            if (ip - p == -1) p++;
            ip -= p;
            divide(p - 1);
        }
        int sign() const { return ip > 0 ? 1 : ip < 0 ? -1 : frac.empty() ? 0 : 1; }
        long double to_double() const {
            long double r = ip;
            for (auto [k, c] : frac)
                if (c) r += ldexpl(1.0L, (int)(k + w));
            return r;
        }
    };

    int n;
    vector<vector<pair<int, int>>> adj;
    Partisan_Hackenbush(int n) : n(n), adj(n + 1) {}
    void add_edge(int u, int v, int c) { adj[u].push_back({v, c}), adj[v].push_back({u, c}); }

    Surreal value(int root = 1) {
        vector<int> par(n + 1, 0), pc(n + 1, 0), order, id(n + 1);
        vector<char> seen(n + 1, 0);
        vector<Surreal> val(n + 1);
        iota(id.begin(), id.end(), 0);
        vector<int> st = {root};
        seen[root] = 1;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            order.push_back(u);
            for (auto [v, c] : adj[u])
                if (!seen[v]) seen[v] = 1, par[v] = u, pc[v] = c, st.push_back(v);
        }
        for (int k = (int)order.size() - 1; k >= 1; k--) {
            int v = order[k], u = par[v];
            Surreal &x = val[id[v]];
            if (pc[v] == 0) x.blue_edge_below();
            else x.red_edge_below();
            if (val[id[v]].frac.size() > val[id[u]].frac.size()) swap(id[u], id[v]);
            val[id[u]] += val[id[v]];
            val[id[v]] = Surreal();
        }
        return val[id[root]];
    }

    static Surreal stalk(const vector<int> &colours) { // colours[0] touches the ground
        Surreal x;
        for (int i = (int)colours.size() - 1; i >= 0; i--) {
            if (colours[i] == 0) x.blue_edge_below();
            else x.red_edge_below();
        }
        return x;
    }
};
