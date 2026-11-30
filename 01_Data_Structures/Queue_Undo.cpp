// What: a queue of updates on a structure that can only undo its LAST update (like DSU_Rollback):
//       pop() still removes the OLDEST update.
// Use when:
//   - two pointers over edges: "for each l, the largest r such that edges l..r keep the graph
//     bipartite" (CF 1386C)
//   - a sliding window where adding is easy and undo-last is easy, but removing the oldest is not
// Usage: Queue_Undo<D, U> q{D(n)};  // braces; write the adapter D as in the comment below
// Note: undo must be strict last-in first-out (DSU WITHOUT path compression).
// Time: O(log n) applies per operation on average

#include <bits/stdc++.h>
using namespace std;

// Adapter D: apply(u) does an update, undo() reverts the last one. Example with DSU_Rollback.cpp:
//   struct D { DSU dsu; D(int n) : dsu(n) {}
//       void apply(const pair<int, int> &e) { dsu.join(e.first, e.second); }
//       void undo() { dsu.rollback(1); } };
//   Queue_Undo<D, pair<int, int>> q{D(n)};  q.ds.dsu.get_sets()
template <class DS, class U> struct Queue_Undo {
    DS ds;
    vector<pair<U, bool>> stk; // (update, is_A); A = "old" side, the top-most A is the oldest
    int cnt_a = 0;

    Queue_Undo(DS d) : ds(std::move(d)) {}

    int size() { return (int)stk.size(); } // returns the number of updates in the queue
    bool empty() { return stk.empty(); } // returns whether the queue is empty

    void push(const U &u) { push_raw(u, false); } // applies u and adds it as the newest update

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
