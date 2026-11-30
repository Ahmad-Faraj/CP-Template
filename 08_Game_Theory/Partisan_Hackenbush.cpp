// What: the exact value of Red-Blue Hackenbush on trees: > 0 Blue wins, < 0 Red wins,
//       0 the second player wins.
// Use when:
//   - edge cutting on rooted trees, each player may cut only edges of their colour
//     ("Chef deletes black edges, Ksen white")
//   - a sum of such trees: add their values
// Usage: h.add_edge(u, v, c): c = 0 Blue, 1 Red; v.sign() decides · 1-based
// Note: trees only (no cycles).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Partisan_Hackenbush {
    // value = ip + sum over k in frac of 2^(k + w) (all those exponents are negative)
    struct Surreal {
        ll ip = 0, w = 0;
        map<ll, ll> frac;
        Surreal(ll v = 0) : ip(v) {}
        void add_bit(ll x) { // internal: value += 2^(x + w)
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
        Surreal &operator+=(const Surreal &o) { // sum of games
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
        // returns 1 Blue wins, -1 Red wins, 0 second player wins
        int sign() const { return ip > 0 ? 1 : ip < 0 ? -1 : frac.empty() ? 0 : 1; }
        long double to_double() const { // returns the value as a number
            long double r = ip;
            for (auto [k, c] : frac)
                if (c) r += ldexpl(1.0L, (int)(k + w));
            return r;
        }
    };

    int n;
    vector<vector<pair<int, int>>> adj;
    Partisan_Hackenbush(int n) : n(n), adj(n + 1) {}
    // c = 0 Blue, 1 Red
    void add_edge(int u, int v, int c) { adj[u].push_back({v, c}), adj[v].push_back({u, c}); }

    Surreal value(int root = 1) { // returns the value of the tree hanging from root (the ground)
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
