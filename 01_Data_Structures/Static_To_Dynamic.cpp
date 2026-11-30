// Use when: a build-once structure (sorted array, Aho-Corasick, hull) but items are inserted
//           between queries, and the answer over all items = sum / min / count over the answers
//           of separate groups. Inserts only.
// Usage: S(const vector<T> &) builds a group, S() = empty; Static_To_Dynamic<T, S> d; d.insert(x);
//        d.for_each([&](const S &s) { ans += ...; });  // visits <= log n groups
// Time: every item is rebuilt O(log n) times: total O(build(n) log n)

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
