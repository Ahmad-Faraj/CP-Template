#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "flb_orig.cpp"
struct Ed { int u, v, lo, hi; };
int n; vector<Ed> E;
// brute: returns (feasible circ, minval, maxval) for s,t (s<0 -> circulation)
void brute(int s, int t, bool &any, int &mn, int &mx) {
    any = false; mn = LLONG_MAX; mx = LLONG_MIN;
    int m = E.size(); vector<int> f(m);
    function<void(int)> rec = [&](int i) {
        if (i == m) {
            vector<int> ex(n + 1, 0);
            for (int j = 0; j < m; j++) ex[E[j].u] -= f[j], ex[E[j].v] += f[j];
            for (int v = 0; v <= n; v++) if (v != s && v != t && ex[v]) return;
            if (s >= 0 && ex[s] + ex[t] != 0) return;
            int val = s >= 0 ? -ex[s] : 0;
            any = true; mn = min(mn, val); mx = max(mx, val);
            return;
        }
        for (f[i] = E[i].lo; f[i] <= E[i].hi; f[i]++) rec(i + 1);
    };
    rec(0);
}
void check(Flow_Lower_Bounds &F, int s, int t, int val) {
    int m = E.size(); vector<int> ex(n + 1, 0);
    for (int j = 0; j < m; j++) {
        int f = F.flow_of(j);
        assert(f >= E[j].lo && f <= E[j].hi);
        ex[E[j].u] -= f, ex[E[j].v] += f;
    }
    for (int v = 0; v <= n; v++) if (v != s && v != t) assert(ex[v] == 0);
    if (s >= 0) assert(-ex[s] == val && ex[t] == val);
}
signed main() {
    mt19937 rng(2); int cases = 0;
    for (int it = 0; it < 60000; it++) {
        n = rng() % 4 + 1; int m = rng() % 6;
        E.clear();
        for (int i = 0; i < m; i++) {
            int u = rng() % (n + 1), v = rng() % (n + 1);
            int lo = rng() % 3, hi = lo + rng() % 3;
            if (rng() % 3 == 0) lo = 0;
            E.push_back({u, v, lo, hi});
        }
        Flow_Lower_Bounds F(n);
        for (int i = 0; i < m; i++) F.add_edge(E[i].u, E[i].v, E[i].lo, E[i].hi, i);
        bool any; int mn, mx;
        brute(-1, -1, any, mn, mx);
        bool ok = F.feasible();
        assert(ok == any);
        if (ok) check(F, -1, -1, 0);
        int s = rng() % (n + 1), t = rng() % (n + 1);
        if (s == t) continue;
        { bool a2; int mn2, mx2; brute(s, t, a2, mn2, mx2); if (a2 && mn2 < 0) continue; }
        brute(s, t, any, mn, mx);
        int order = rng() % 2;
        for (int rep = 0; rep < 2; rep++) {
            if ((rep ^ order) == 0) {
                int r = F.max_flow(s, t);
                if (!any) assert(r == -1); else { if (r != mx) { printf("max %lld vs %lld\n", r, mx); return 1; } check(F, s, t, r); }
            } else {
                int r = F.min_flow(s, t);
                if (!any) assert(r == -1); else { if (r != mn) { printf("min %lld vs %lld it %lld\n", r, mn, it); for (auto e:E) printf("%lld %lld %lld %lld\n",e.u,e.v,e.lo,e.hi); printf("s %lld t %lld\n",s,t); return 1; } check(F, s, t, r); }
            }
        }
        cases++;
    }
    printf("ok %lld\n", cases);
}
