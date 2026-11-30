// Use when:
//   - $dp_i = \min_{j<i} dp_j + b_j a_i$ with slopes and queries in any order
//   - add a segment y = m x + c on [l, r], min at x (Library Checker Segment Add Get Min)
//   - many linear functions of time t: which one is lowest at time t
// Note: integer x in [L, R], default [-1e9, 1e9]. No line yet: query = INF = 2e18.
//       Max: add {-m, -c}, negate. Keep |m x + c| < 2e18.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct LiChaoTree {
    static constexpr ll INF = 2e18;
    struct Line {
        ll m, c;
        ll eval(ll x) const { return m * x + c; }   // returns m x + c
    };
    struct node {
        Line line;
        node *left = nullptr, *right = nullptr;
        node(Line line) : line(line) {}
        // internal: node covers [l, r], insert nw on [L, R]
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
        ll query(ll x, ll l, ll r) {   // internal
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
    void add_line(Line line) { root->add_segment(line, L, R, L, R); }   // on all of [L, R]
    // line only on x in [l, r] (inclusive), O(log^2)
    void add_segment(Line line, ll l, ll r) { root->add_segment(line, L, R, l, r); }
    ll query(ll x) { return root->query(x, L, R); }   // returns min at x, INF if none
};
