#include "pre.h"
#include "../../../02_Range_Query/Segment_Tree_Merging.cpp"
#include "post.h"
signed main() {
    for (cs_ = 0; cs_ < 4000; cs_++) {
        int V = rnd(1, 8), K = rnd(1, 5); Segment_Tree_Merging st(V, rnd(0, 1) ? 0 : 100);
        vector<int> root(K, 0); vector<map<int, int>> b(K); vector<bool> alive(K, true);
        for (int s = 0; s < 30; s++) {
            int i = rnd(0, K - 1); if (!alive[i]) continue; int op = rnd(0, 2);
            if (op <= 1) { int v = rnd(1, V); int d = (b[i][v] > 0 && rnd(0, 2) == 0) ? -1 : rnd(1, 2); root[i] = st.update(root[i], v, d); b[i][v] += d; if (!b[i][v]) b[i].erase(v); }
            else { int j = rnd(0, K - 1); if (j == i || !alive[j]) continue; root[i] = st.merge(root[i], root[j]); for (auto [v, c] : b[j]) b[i][v] += c; b[j].clear(); alive[j] = false; }
            for (int k = 0; k < K; k++) if (alive[k]) {
                auto &m = b[k]; int sz = 0, best = 0; ll bs = 0; for (auto [v, c] : m) { sz += c; if (c > best) best = c, bs = v; else if (c == best) bs += v; }
                CHECK(st.size(root[k]) == sz); CHECK(st.distinct(root[k]) == (int)m.size()); CHECK(st.max_frequency(root[k]) == best); CHECK(st.frequent_sum(root[k]) == bs);
                int l = rnd(1, V), r = rnd(1, V); if (l > r && rnd(0, 4)) swap(l, r); int c = 0; for (auto [v, x] : m) if (l <= v && v <= r) c += x; CHECK(st.count(root[k], l, r) == c);
                vector<int> all; for (auto [v, x] : m) for (int t = 0; t < x; t++) all.push_back(v);
                for (int kk = 0; kk <= sz + 1; kk++) CHECK(st.kth(root[k], kk) == (kk >= 1 && kk <= sz ? all[kk - 1] : -1));
            }
        }
    }
    { Segment_Tree_Merging st(1000000000); int r = st.update(0, 1000000000, 1); r = st.update(r, 1, 1); CHECK(st.kth(r, 2) == 1000000000); }
    puts("OK");
}
