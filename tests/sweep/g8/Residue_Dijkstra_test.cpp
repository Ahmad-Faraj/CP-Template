#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "04_Graphs/Residue_Dijkstra.cpp"
mt19937 rng(9);
int rnd(int a, int b) { return uniform_int_distribution<int>(a, b)(rng); }
signed main() {
    for (int it = 0; it < 3000; it++) {
        int n = rnd(1, 4);
        vector<ll> c(n);
        for (auto &x : c) x = rnd(1, 30);
        Residue_Dijkstra R(c);
        int LIM = 3000;
        vector<char> ok(LIM + 1, 0);
        ok[0] = 1;
        for (int x = 1; x <= LIM; x++)
            for (ll y : c)
                if (y <= x && ok[x - y]) ok[x] = 1;
        ll cnt = 0, last = -1;
        for (int x = 0; x <= LIM; x++) {
            assert(R.reachable(x) == (bool)ok[x]);
            cnt += ok[x];
            assert(R.count(x) == cnt);
            if (!ok[x]) last = x;
        }
        ll g = 0;
        for (ll y : c) g = __gcd(g, y);
        ll lu = R.largest_unreachable();
        if (g > 1) assert(lu == Residue_Dijkstra::INF);
        else assert(lu == last);
        assert(!R.reachable(-1));
    }
    Residue_Dijkstra R({1000000, 999999});
    assert(R.reachable(1000000000000000000LL));
    assert(R.largest_unreachable() == 1000000LL * 999999 - 1000000 - 999999);
    puts("Residue_Dijkstra OK");
}
