// Stable Marriage: Gale-Shapley stable matching of proposers and receivers by preference lists.
// Use when: "no pair would both rather be with each other than with their partners", "stable
//           matching", students / schools, men / women, residents / hospitals with capacity 1.
// Usage: Stable_Marriage sm(n, m);           // n proposers 1..n, m receivers 1..m
//        sm.pref_p[i] = {best receiver, ..., worst};   // receivers acceptable to proposer i
//        sm.pref_r[j] = {best proposer, ..., worst};   // proposers acceptable to receiver j
//        sm.solve();  sm.match_p[i] = receiver of i (0 = none);  sm.match_r[j] = proposer of j
// Handles: n != m, incomplete lists (only mutually listed pairs can match; some stay single).
// Time: O(sum of list sizes + n * m) (rank table)
// Indexing: 1-based on both sides
// Note: the result is proposer-optimal (best stable partner for every proposer, worst for every
//       receiver); swap the roles for the receiver-optimal one. Memory: n * m int32 ranks.

#include <bits/stdc++.h>
using namespace std;

struct Stable_Marriage {
    int n, m;
    vector<vector<int>> pref_p, pref_r;
    vector<int> match_p, match_r;
    Stable_Marriage(int n, int m) : n(n), m(m), pref_p(n + 1), pref_r(m + 1) {}

    void solve() {
        vector<vector<int32_t>> rk(m + 1, vector<int32_t>(n + 1, INT32_MAX));
        for (int j = 1; j <= m; j++)
            for (int k = 0; k < (int)pref_r[j].size(); k++) rk[j][pref_r[j][k]] = k;
        match_p.assign(n + 1, 0), match_r.assign(m + 1, 0);
        vector<int> nxt(n + 1, 0), fr;
        for (int i = n; i >= 1; i--) fr.push_back(i);
        while (!fr.empty()) {
            int i = fr.back();
            fr.pop_back();
            while (nxt[i] < (int)pref_p[i].size()) {
                int j = pref_p[i][nxt[i]++];
                if (rk[j][i] == INT32_MAX) continue;          // j does not accept i
                int cur = match_r[j];
                if (cur && rk[j][cur] < rk[j][i]) continue;    // j prefers her partner
                if (cur) match_p[cur] = 0, fr.push_back(cur);
                match_r[j] = i, match_p[i] = j;
                break;
            }
        }
    }
};
