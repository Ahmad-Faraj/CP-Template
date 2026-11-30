#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "04_Graphs/Edge_Coloring_Bipartite.cpp"
signed main() {
    mt19937 rng(1);
    int cases = 0;
    for (int it = 0; it < 20000; it++) {
        int nl = rng() % 6 + 1, nr = rng() % 6 + 1, m = rng() % 15;
        if (it % 50 == 0) m = 0;
        Edge_Coloring_Bipartite ec(nl, nr);
        vector<pair<int,int>> E;
        for (int i = 0; i < m; i++) {
            int l = rng() % nl + 1, r = rng() % nr + 1;
            if (it % 7 == 0) l = 1; // star / heavy multi
            E.push_back({l, r}); ec.add_edge(l, r);
        }
        int D = ec.solve();
        map<int,int> dl, dr; int mx = 0;
        for (auto [l, r] : E) mx = max({mx, ++dl[l], ++dr[r]});
        assert(D == mx);
        set<pair<int,int>> usedL, usedR;
        for (int i = 0; i < m; i++) {
            int c = ec.color[i];
            assert(c >= 0 && c < D);
            assert(usedL.insert({E[i].first, c}).second);
            assert(usedR.insert({E[i].second, c}).second);
        }
        cases++;
    }
    printf("ok %lld\n", cases);
}
