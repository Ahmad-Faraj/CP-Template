// Use when:
//   - "after how many updates / days / added edges does query i first hold" (POI Meteors)
//   - "first edge index after which u and v are connected", for many pairs
//   - binary search per query, but one simulation of the events costs O(E)
// Usage: parallel_binary_search(Q, E, reset(), apply(t), check(i) -> bool); events are 1..E
// Note: check must stay true once true. ans[i] in [0, E] (0 = true before any event),
//       -1 = never. reset() must undo every apply().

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
