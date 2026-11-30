// Use when: min of lines y = m x + c added and queried in any order, or a line only valid on
// [l, r] (Library Checker Segment Add Get Min).
// Usage: LiChaoTree t(L, R) (integer x, default [-1e9, 1e9]); add_line({m, c}); query(x)
//        add_segment({m, c}, l, r) inclusive, O(log^2); query = INF if no line; max: negate
// Note: keep |m x + c| < 2e18 on [L, R].

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct LiChaoTree {
    static constexpr ll INF = 2e18;
    struct Line {
        ll m, c;
        ll eval(ll x) const { return m * x + c; }
    };
    struct node {
        Line line;
        node *left = nullptr, *right = nullptr;
        node(Line line) : line(line) {}
        void add_segment(Line nw, ll l, ll r, ll L, ll R) {
            if (l > r || r < L || l > R) return;
            ll m = (l + 1 == r ? l : (l + r) / 2);
            if (l >= L && r <= R) {
                bool lef = nw.eval(l) < line.eval(l);
                bool mid = nw.eval(m) < line.eval(m);
                if (mid) swap(line, nw);
                if (l == r) return;
                if (lef != mid) {
                    if (left == nullptr) left = new node(nw);
                    else left->add_segment(nw, l, m, L, R);
                } else {
                    if (right == nullptr) right = new node(nw);
                    else right->add_segment(nw, m + 1, r, L, R);
                }
                return;
            }
            if (max(l, L) <= min(m, R)) {
                if (left == nullptr) left = new node({0, INF});
                left->add_segment(nw, l, m, L, R);
            }
            if (max(m + 1, L) <= min(r, R)) {
                if (right == nullptr) right = new node({0, INF});
                right->add_segment(nw, m + 1, r, L, R);
            }
        }
        ll query(ll x, ll l, ll r) {
            ll ans = line.eval(x);
            if (l == r) return ans;
            ll m = (l + 1 == r ? l : (l + r) / 2);
            if (x <= m && left != nullptr) ans = min(ans, left->query(x, l, m));
            if (x > m && right != nullptr) ans = min(ans, right->query(x, m + 1, r));
            return ans;
        }
    };

    ll L, R;
    node *root;
    LiChaoTree(ll L = -1e9, ll R = 1e9) : L(L), R(R), root(new node({0, INF})) {}
    void add_line(Line line) { root->add_segment(line, L, R, L, R); }
    void add_segment(Line line, ll l, ll r) { root->add_segment(line, L, R, l, r); }
    ll query(ll x) { return root->query(x, L, R); }
};
