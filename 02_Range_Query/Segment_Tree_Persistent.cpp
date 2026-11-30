// Use when:
//   - "what was sum a[l..r] after the k-th update"
//   - k-th smallest in a[l..r]: version i = counts of the values in a[1..i], use version r minus
//     version l - 1
//   - "count of values <= x in a[l..r]", online
// Note: PST<ll> t(1, n) = position range. Version 0 = all zeros, build(a) adds version 1;
//       update ASSIGNS a[i] = v.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <typename T = ll> struct PST {
    struct Node {
        T val;
        Node *left, *right;
        Node(T v = 0) : val(v), left(this), right(this) {}
        Node(T v, Node *l, Node *r) : val(v), left(l), right(r) {}
    };

    vector<Node *> roots = {new Node()};
    ll Lx, Rx;

    PST(ll lx = -1e9, ll rx = 1e9) : Lx(lx), Rx(rx) {}

    Node *build(const vector<T> &nums, ll l, ll r) {
        if (l == r) return new Node(l - 1 < (ll)nums.size() ? nums[l - 1] : T(0));
        ll mx = l + (r - l) / 2;
        Node *L = build(nums, l, mx), *R = build(nums, mx + 1, r);
        return new Node(L->val + R->val, L, R);
    }

    // adds a new version holding nums (nums[0] at position 1)
    void build(const vector<T> &nums) { roots.push_back(build(nums, Lx, Rx)); }

    Node *update(Node *root, ll idx, T val, ll lx, ll rx) {
        if (idx < lx || idx > rx) return root;
        if (lx == rx) return new Node(val);
        ll mx = lx + (rx - lx) / 2;
        Node *L = update(root->left, idx, val, lx, mx);
        Node *R = update(root->right, idx, val, mx + 1, rx);
        return new Node(L->val + R->val, L, R);
    }

    // new version = newest version with a[idx] = val
    void update(ll idx, T val) { roots.push_back(update(roots.back(), idx, val, Lx, Rx)); }

    // replaces version `version` in place instead of adding a new one
    void update_version(ll idx, T val, int version) {
        roots[version] = update(roots[version], idx, val, Lx, Rx);
    }

    T query(Node *root, ll l, ll r, ll lx, ll rx) {
        if (lx > r || l > rx) return 0;
        if (lx >= l && rx <= r) return root->val;
        ll mx = lx + (rx - lx) / 2;
        return query(root->left, l, r, lx, mx) + query(root->right, l, r, mx + 1, rx);
    }

    // returns a[l] + ... + a[r] in that version
    T query(ll l, ll r, int version) { return query(roots[version], l, r, Lx, Rx); }

    void copy(int version) { roots.push_back(roots[version]); } // clone a version as the newest

    T get(int version, ll idx) { return query(idx, idx, version); } // returns a[idx] in version
};
