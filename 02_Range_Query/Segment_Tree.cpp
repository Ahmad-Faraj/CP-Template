// Use when:
//   - "set a[i] = v" mixed with "sum / min / max / gcd of a[l..r]"
//   - xor / product mod p / any other way to join two neighbouring pieces: edit merge()
// Usage: st.init(n) before st.build(a)
// Note: 1-based, a[0] goes to position 1. To change the operation, edit Node, merge() and
//       Default together, with merge(Default, x) = x (0 for sum, +INF for min).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct SegTree {
    struct Node {
        ll val;
        Node(ll _val = 0) { val = _val; }
        Node operator=(ll _val) {
            val = _val;
            return *this;
        }
    };

    int size;
    vector<Node> tree;
    Node Default;

    void init(int n) { // n positions, all Default
        size = 1;
        while (size < n) size *= 2;
        Default = 0;
        tree = vector<Node>(2 * size + 1, Default);
    }

    Node merge(Node &a, Node &b) {
        Node res = a.val + b.val;
        return res;
    }

    void build(const vector<ll> &nums, int idx, int lx, int rx) {
        if (lx == rx) {
            if (lx <= (int)nums.size()) tree[idx] = nums[lx - 1];
            return;
        }
        int mx = (lx + rx) / 2;
        build(nums, 2 * idx, lx, mx);
        build(nums, 2 * idx + 1, mx + 1, rx);
        tree[idx] = merge(tree[2 * idx], tree[2 * idx + 1]);
    }

    void build(const vector<ll> &nums) { build(nums, 1, 1, size); } // nums[0] -> position 1

    void update(int i, ll v, int idx, int lx, int rx) {
        if (lx == rx) {
            tree[idx] = v;
            return;
        }
        int mx = (lx + rx) / 2;
        if (i <= mx)
            update(i, v, 2 * idx, lx, mx);
        else
            update(i, v, 2 * idx + 1, mx + 1, rx);
        tree[idx] = merge(tree[2 * idx], tree[2 * idx + 1]);
    }

    void update(int i, ll v) { update(i, v, 1, 1, size); } // a[i] = v

    Node query(int l, int r, int idx, int lx, int rx) {
        if (lx > r || rx < l) return Default;
        if (lx >= l && rx <= r) return tree[idx];
        int mx = (lx + rx) / 2;
        auto left = query(l, r, 2 * idx, lx, mx);
        auto right = query(l, r, 2 * idx + 1, mx + 1, rx);
        return merge(left, right);
    }

    ll query(int l, int r) { return query(l, r, 1, 1, size).val; } // merge of a[l .. r]
};
