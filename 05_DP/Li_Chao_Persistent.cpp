// Use when: min of lines y = m x + c along a root path of a tree (CHT on a tree, Harbingers), or
// queries / inserts on old versions.
// Usage: Li_Chao_Persistent t(L, R); int v = t.add_line(t.latest(), {m, c}); t.query(v, x);
//        version 0 = empty (query gives INF); max: insert {-m, -c}, negate
// Note: ~log2(R - L) + 2 nodes per insert (1e5 lines: ~75 MB), t.reserve(...). |m x + c| < 2e18.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Li_Chao_Persistent {
    static constexpr ll INF = 2e18;
    struct Line {
        ll m, c;
        ll eval(ll x) const { return m * x + c; }
    };
    struct Node {
        Line line;
        int l = 0, r = 0;
    };

    ll L, R;
    vector<Node> t;
    vector<int> roots;

    Li_Chao_Persistent(ll L = -1e9, ll R = 1e9) : L(L), R(R), t{Node{{0, INF}}}, roots{0} {}

    int latest() const { return (int)roots.size() - 1; }
    int count() const { return (int)roots.size(); }

    int upd(int pre, Line nw, ll l, ll r) {
        ll m = l + (r - l) / 2;
        int id = t.size();
        t.push_back(t[pre]);
        bool lef = nw.eval(l) < t[id].line.eval(l);
        bool mid = nw.eval(m) < t[id].line.eval(m);
        if (mid) swap(t[id].line, nw);
        if (l == r) return id;
        if (lef != mid) {
            int c = t[pre].l ? upd(t[pre].l, nw, l, m) : new_leaf(nw);
            t[id].l = c;
        } else {
            int c = t[pre].r ? upd(t[pre].r, nw, m + 1, r) : new_leaf(nw);
            t[id].r = c;
        }
        return id;
    }
    int new_leaf(Line ln) {
        t.push_back(Node{ln});
        return (int)t.size() - 1;
    }

    int add_line(int ver, Line ln) { // new version = version ver + ln; returns its id
        int root = upd(roots[ver], ln, L, R);
        roots.push_back(root);
        return latest();
    }

    ll query(int ver, ll x) const { // min over the lines of version ver at x; INF if none
        ll ans = INF, l = L, r = R;
        for (int cur = roots[ver]; cur;) {
            ans = min(ans, t[cur].line.eval(x));
            ll m = l + (r - l) / 2;
            if (x <= m) cur = t[cur].l, r = m;
            else cur = t[cur].r, l = m + 1;
        }
        return ans;
    }
};
