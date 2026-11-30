// Use when: match two sides by preference lists so no pair both prefer each other
// Usage: sm(n, m); sm.pref_p[i] / sm.pref_r[j] = lists, best first; sm.solve();
//        sm.match_p[i], sm.match_r[j] (0 = single) · 1-based; unlisted pairs never match
// Note: proposers get their best stable partner, receivers their worst. Memory n * m ints.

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
