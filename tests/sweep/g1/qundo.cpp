#include "pre.h"
#include "../../../01_Data_Structures/Queue_Undo.cpp"
#include "post.h"
struct DSU { vector<int> p, s; vector<pair<int,int>> h; int comps;
    DSU(int n) : p(n + 1), s(n + 1, 1), comps(n) { iota(p.begin(), p.end(), 0); }
    int find(int x) { while (p[x] != x) x = p[x]; return x; }
    void join(int a, int b) { a = find(a), b = find(b); if (a == b) { h.push_back({-1, -1}); return; } if (s[a] < s[b]) swap(a, b); p[b] = a; s[a] += s[b]; comps--; h.push_back({a, b}); }
    void rollback() { auto [a, b] = h.back(); h.pop_back(); if (a < 0) return; p[b] = b; s[a] -= s[b]; comps++; }
    bool same(int a, int b) { return find(a) == find(b); } };
struct D { DSU dsu; D(int n) : dsu(n) {} void apply(const pair<int,int> &e) { dsu.join(e.first, e.second); } void undo() { dsu.rollback(); } };
struct Seq { vector<int> v; void apply(const int &x) { v.push_back(x); } void undo() { v.pop_back(); } };
signed main() {
    long long applies = 0;
    for (cs_ = 0; cs_ < 3000; cs_++) {
        int n = rnd(1, 6); Queue_Undo<D, pair<int,int>> q{D(n)}; deque<pair<int,int>> b;
        Queue_Undo<Seq, int> qs{Seq()}; deque<int> bs; int nxt = 0;
        int steps = rnd(1, 60);
        for (int s = 0; s < steps; s++) {
            if (b.empty() || rnd(0, 2)) { pair<int,int> e{rnd(1, n), rnd(1, n)}; q.push(e); b.push_back(e); qs.push(nxt); bs.push_back(nxt++); }
            else { q.pop(); b.pop_front(); qs.pop(); bs.pop_front(); }
            CHECK(q.size() == (int)b.size() && q.empty() == b.empty() && qs.size() == (int)bs.size());
            DSU br(n); for (auto [u, v] : b) br.join(u, v);
            CHECK(q.ds.dsu.comps == br.comps);
            for (int u = 1; u <= n; u++) for (int v = 1; v <= n; v++) CHECK(q.ds.dsu.same(u, v) == br.same(u, v));
            multiset<int> m1(qs.ds.v.begin(), qs.ds.v.end()), m2(bs.begin(), bs.end()); CHECK(m1 == m2);
        }
    }
    puts("OK");
}
