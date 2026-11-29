// Queue Undo: turns any structure with apply(u) + undo-last into a QUEUE - push a new update,
//             pop the OLDEST one - with O(log n) amortized re-applies per operation.
// Use when: two pointers / sliding window over updates that are easy to add and roll back but
//           not to delete in FIFO order: "for each l, the largest r such that edges l..r keep
//           the graph bipartite / a forest" (CF 1386C), sliding-window DSU / knapsack / basis.
// Usage: struct D {                           // your rollback structure, any updates U
//            DSU dsu; D(int n) : dsu(n) {}      // DSU from DSU_Rollback.cpp (1-based)
//            void apply(const pair<int, int> &e) { dsu.join(e.first, e.second); }
//            void undo() { dsu.rollback(1); }   // undo exactly the latest apply
//        };
//        Queue_Undo<D, pair<int, int>> q{D(n)}; // braces, not ()
//        q.push({u, v});  q.pop();  q.ds.dsu.same(a, b);  q.size();  q.empty();
// Handles: any interleaving of push / pop, pop right after the queue was rebuilt, size 1.
// Time: push O(1) applies | pop O(log n) applies + undos amortized (times the DS cost)
// Indexing: FIFO order of push
// Note: ds must undo in strict LIFO order (DSU by size / rank WITHOUT path compression). Read
//       queries from q.ds directly; it always holds exactly the updates currently in the queue.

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
