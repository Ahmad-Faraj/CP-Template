// Use when:
//   - "closest point to (x, y)", "k nearest points"
//   - "how many points (total weight) in [x1, x2] x [y1, y2]", inserts between queries
// Note: squared distances in ll: |x|, |y| <= ~1e9. No delete. Empty tree: {LLONG_MAX, -1}.
//       ids are 0, 1, ... in insert order.
// Time: rect O(sqrt n); nearest O(log^2 n) typical, O(sqrt n) worst

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct KD_Tree {
    struct Pt {
        ll x, y, w;
        int id;
    };
    struct Node {
        ll x0, x1, y0, y1, sum, cnt;
        int l, r;
        Pt p;
    };
    struct Static { // internal
        vector<Node> t;
        vector<Pt> v;
        int root = -1;
        int build(int lo, int hi, int d) {
            if (lo >= hi) return -1;
            int mid = (lo + hi) / 2;
            nth_element(v.begin() + lo, v.begin() + mid, v.begin() + hi,
                        [&](const Pt &a, const Pt &b) { return d ? a.y < b.y : a.x < b.x; });
            int u = (int)t.size(); // preorder layout: better cache use
            t.emplace_back();
            int l = build(lo, mid, d ^ 1), r = build(mid + 1, hi, d ^ 1);
            Pt p = v[mid];
            Node nd{p.x, p.x, p.y, p.y, p.w, 1, l, r, p};
            for (int c : {l, r})
                if (c != -1) {
                    nd.x0 = min(nd.x0, t[c].x0), nd.x1 = max(nd.x1, t[c].x1);
                    nd.y0 = min(nd.y0, t[c].y0), nd.y1 = max(nd.y1, t[c].y1);
                    nd.sum += t[c].sum, nd.cnt += t[c].cnt;
                }
            t[u] = nd;
            return u;
        }
        void make(vector<Pt> pts) {
            v = pts, t.clear(), t.reserve(v.size());
            root = build(0, (int)v.size(), 0);
        }
    };

    vector<Pt> pts;     // pts[id]
    vector<Static> lv;  // lv[k] holds 0 or 2^k points

    KD_Tree() {}
    KD_Tree(const vector<array<ll, 3>> &init) { // {x, y, w}: one static tree, ids 0..n-1
        for (auto &[x, y, w] : init) pts.push_back({x, y, w, (int)pts.size()});
        int k = 0;
        while ((1LL << k) < (ll)pts.size()) k++;
        lv.resize(k + 1);
        lv[k].make(pts);
    }

    int size() { return (int)pts.size(); } // returns the number of points

    int insert(ll x, ll y, ll w = 1) { // adds a point; returns its id
        Pt p{x, y, w, (int)pts.size()};
        pts.push_back(p);
        vector<Pt> carry{p};
        size_t k = 0;
        while (k < lv.size() && !lv[k].v.empty()) {
            carry.insert(carry.end(), lv[k].v.begin(), lv[k].v.end());
            lv[k].v.clear(), lv[k].t.clear(), lv[k].root = -1;
            k++;
        }
        if (k == lv.size()) lv.emplace_back();
        lv[k].make(carry);
        return p.id;
    }

    static ll sq(ll a) { return a * a; } // internal
    static ll box_dist(const Node &n, ll x, ll y) { // internal
        ll dx = x < n.x0 ? n.x0 - x : (x > n.x1 ? x - n.x1 : 0);
        ll dy = y < n.y0 ? n.y0 - y : (y > n.y1 ? y - n.y1 : 0);
        return dx * dx + dy * dy;
    }

    // k-nearest core: heap is a max-heap of (dist^2, id) holding at most k entries
    void knn(const vector<Node> &t, int u, ll x, ll y, int k, int skip,
             priority_queue<pair<ll, int>> &pq) {
        if (u == -1) return;
        if ((int)pq.size() == k && box_dist(t[u], x, y) > pq.top().first) return;
        const Pt &p = t[u].p;
        if (p.id != skip) {
            ll d = sq(p.x - x) + sq(p.y - y);
            if ((int)pq.size() < k) pq.push({d, p.id});
            else if (d < pq.top().first) pq.pop(), pq.push({d, p.id});
        }
        int a = t[u].l, b = t[u].r;
        ll da = a == -1 ? LLONG_MAX : box_dist(t[a], x, y);
        ll db = b == -1 ? LLONG_MAX : box_dist(t[b], x, y);
        if (db < da) swap(a, b);
        knn(t, a, x, y, k, skip, pq), knn(t, b, x, y, k, skip, pq);
    }

    // returns the k closest {dist^2, id}, closest first
    vector<pair<ll, int>> k_nearest(ll x, ll y, int k, int skip = -1) {
        priority_queue<pair<ll, int>> pq;
        if (k > 0)
            for (auto &s : lv) knn(s.t, s.root, x, y, k, skip, pq);
        vector<pair<ll, int>> res;
        while (!pq.empty()) res.push_back(pq.top()), pq.pop();
        reverse(res.begin(), res.end());
        return res;
    }

    pair<ll, int> nearest(ll x, ll y, int skip = -1) { // returns {dist^2, id} of the closest point
        auto r = k_nearest(x, y, 1, skip);
        return r.empty() ? pair<ll, int>{LLONG_MAX, -1} : r[0];
    }

    // internal
    void rect_rec(const vector<Node> &t, int u, ll x1, ll x2, ll y1, ll y2, pair<ll, ll> &res) {
        if (u == -1) return;
        const Node &n = t[u];
        if (n.x1 < x1 || n.x0 > x2 || n.y1 < y1 || n.y0 > y2) return;
        if (x1 <= n.x0 && n.x1 <= x2 && y1 <= n.y0 && n.y1 <= y2) {
            res.first += n.cnt, res.second += n.sum;
            return;
        }
        if (x1 <= n.p.x && n.p.x <= x2 && y1 <= n.p.y && n.p.y <= y2)
            res.first++, res.second += n.p.w;
        rect_rec(t, n.l, x1, x2, y1, y2, res), rect_rec(t, n.r, x1, x2, y1, y2, res);
    }
    pair<ll, ll> rect(ll x1, ll x2, ll y1, ll y2) { // (count, weight sum) in the closed box
        pair<ll, ll> res{0, 0};
        for (auto &s : lv) rect_rec(s.t, s.root, x1, x2, y1, y2, res);
        return res;
    }
};
