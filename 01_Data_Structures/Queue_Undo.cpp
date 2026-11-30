// Use when: sliding window over updates you can add and undo but not delete oldest-first:
//           "for each l, the largest r such that edges l..r keep the graph bipartite" (CF 1386C).
// Usage: struct D { DSU dsu; D(int n) : dsu(n) {}
//            void apply(const pair<int, int> &e) { dsu.join(e.first, e.second); }
//            void undo() { dsu.rollback(1); } };       // DSU from DSU_Rollback.cpp
//        Queue_Undo<D, pair<int, int>> q{D(n)};        // braces; q.push(e); q.pop(); q.ds
// Time: O(log n) applies per operation on average
// Note: undo must be strict last-in first-out (DSU WITHOUT path compression).

#include <bits/stdc++.h>
using namespace std;

template <class DS, class U> struct Queue_Undo {
    DS ds;
    vector<pair<U, bool>> stk; // (update, is_A); A = "old" side, the top-most A is the oldest
    int cnt_a = 0;

    Queue_Undo(DS d) : ds(std::move(d)) {}

    int size() { return (int)stk.size(); }
    bool empty() { return stk.empty(); }

    void push(const U &u) { push_raw(u, false); }

    void pop() { // remove the oldest update; queue must be non-empty
        assert(!stk.empty());
        if (cnt_a == 0) { // flip everything: re-apply in reverse so the oldest ends on top
            vector<U> all;
            while (!stk.empty()) all.push_back(stk.back().first), stk.pop_back(), ds.undo();
            for (auto &u : all) push_raw(u, true); // newest first -> oldest last (on top)
            cnt_a = (int)all.size();
        }
        vector<U> a, b; // popped top-first
        do {
            auto [u, isa] = stk.back();
            stk.pop_back(), ds.undo();
            (isa ? a : b).push_back(u);
        } while (a.size() < b.size() && (int)a.size() < cnt_a);
        for (int i = (int)b.size() - 1; i >= 0; i--) push_raw(b[i], false);
        for (int i = (int)a.size() - 1; i >= 1; i--) push_raw(a[i], true); // a[0] = oldest: drop
        cnt_a--;
    }

  private:
    void push_raw(const U &u, bool isa) { ds.apply(u), stk.push_back({u, isa}); }
};
