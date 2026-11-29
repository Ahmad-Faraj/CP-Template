// Parallel Binary Search: binary search for every query at once over one shared timeline of
// events, replaying the events O(log E) times instead of once per query.
// Use when: "for each query, the first moment (after how many updates / edges / days) when its
//           condition holds", condition monotone in time, and one structure answers check(i)
//           for the current time: POI Meteors, "first time u and v are connected", "k-th
//           smallest on a path with updates", "earliest day each city collects x".
// Usage: vector<int> ans = parallel_binary_search(Q, E,
//            [&]() { /* reset the structure to time 0 (no events applied) */ },
//            [&](int t) { /* apply event t, t = 1..E, called in increasing order */ },
//            [&](int i) -> bool { return /* does query i hold right now */; });
//        ans[i] = smallest t in [0, E] such that query i holds after events 1..t, or -1 (never)
// Handles: queries already true at t = 0, queries never true (-1), Q = 0, E = 0.
// Time: O(log(E + 1)) rounds, each = reset + E applies + Q checks
// Indexing: queries 0..Q-1, events 1..E; answer t = number of events applied
// Note: check must be monotone (false ... false true ... true). apply is only called forwards
//       after reset, so the structure needs no undo.

#include <bits/stdc++.h>
using namespace std;

template <typename Reset, typename Apply, typename Check>
vector<int> parallel_binary_search(int Q, int E, Reset reset, Apply apply, Check check) {
    vector<int> lo(Q, 0), hi(Q, E + 1); // answer in [lo, hi]; hi = E + 1 means never
    vector<vector<int>> at(E + 1);
    while (true) {
        bool any = false;
        for (int i = 0; i < Q; i++)
            if (lo[i] < hi[i]) at[(lo[i] + hi[i]) / 2].push_back(i), any = true;
        if (!any) break;
        reset();
        for (int t = 0; t <= E; t++) {
            if (t > 0) apply(t);
            for (int i : at[t]) {
                if (check(i)) hi[i] = t;
                else lo[i] = t + 1;
            }
            at[t].clear();
        }
    }
    for (int i = 0; i < Q; i++)
        if (hi[i] == E + 1) hi[i] = -1;
    return hi;
}
