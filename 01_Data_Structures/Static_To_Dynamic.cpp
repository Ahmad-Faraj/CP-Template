// Static To Dynamic: turns any structure that is built once from a list of items (and then only
//                    queried) into one that also supports inserts, using log n binary groups.
// Use when: the structure is static (sorted array, Aho-Corasick, convex hull, suffix array,
//           KD tree, ...) but items arrive online between queries; the answer is decomposable
//           (count / sum / min / OR over the groups). Deletions: keep a second instance holding
//           the deleted items and subtract (counts) when the answer allows it.
// Usage: struct S {                                   // your static structure
//            vector<ll> v;
//            S() {}
//            S(const vector<ll> &items) : v(items) { sort(v.begin(), v.end()); }
//            ll count_le(ll x) const { return upper_bound(v.begin(), v.end(), x) - v.begin(); }
//        };
//        Static_To_Dynamic<ll, S> d;  d.insert(x);  d.size();
//        ll ans = 0; d.for_each([&](const S &s) { ans += s.count_le(x); });
// Handles: any item type T, any query (you combine the per-group answers in the lambda).
// Time: each item is rebuilt O(log n) times: total O(build(n) log n) | a query visits <= log n
//       groups
// Indexing: none
// Note: S needs S() and S(const vector<T> &). Group g holds exactly 2^g items or is empty.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <class T, class S> struct Static_To_Dynamic {
    vector<vector<T>> items; // items[g]: the items of group g (size 0 or 2^g)
    vector<S> ds;
    int cnt = 0;

    void insert(const T &x) {
        vector<T> carry{x};
        int g = 0;
        while (g < (int)items.size() && !items[g].empty()) {
            carry.insert(carry.end(), items[g].begin(), items[g].end());
            items[g].clear(), ds[g] = S();
            g++;
        }
        if (g == (int)items.size()) items.emplace_back(), ds.emplace_back();
        items[g] = move(carry);
        ds[g] = S(items[g]);
        cnt++;
    }
    int size() const { return cnt; }
    template <class F> void for_each(F f) const { // f(const S &) for every non-empty group
        for (int g = 0; g < (int)items.size(); g++)
            if (!items[g].empty()) f(ds[g]);
    }
    template <class F> void for_each(F f) { // f(S &) if your query is not const
        for (int g = 0; g < (int)items.size(); g++)
            if (!items[g].empty()) f(ds[g]);
    }
};
