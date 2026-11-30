// Use when: for each query, the first time t (after how many updates / edges / days) its
//           condition holds, and once true it stays true (POI Meteors).
// Usage: auto ans = parallel_binary_search(Q, E, reset(), apply(t), check(i) -> bool);
//        ans[i] = smallest t in [0, E] true after events 1..t, or -1 · events 1..E
// Time: O(log E) rounds of reset + E applies + Q checks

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
