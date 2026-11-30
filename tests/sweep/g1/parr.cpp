#include "pre.h"
#include "../../../01_Data_Structures/Persistent_Array.cpp"
#include "post.h"
signed main() {
    for (cs_ = 0; cs_ < 4000; cs_++) {
        int n = rnd(1, 9); vector<ll> a(n); for (auto &x : a) x = rnd(-3, 3);
        Persistent_Array<ll> pa = rnd(0, 1) ? Persistent_Array<ll>(a) : Persistent_Array<ll>(n, (a.assign(n, 7), 7));
        if (rnd(0, 1)) pa.reserve(100);
        vector<vector<ll>> V{a};
        for (int s = 0; s < 30; s++) {
            int ver = rnd(0, V.size() - 1), op = rnd(0, 2);
            if (op == 0) { int i = rnd(0, n - 1); ll x = rnd(-1000000000000000000LL, 1000000000000000000LL); int nv = pa.set(ver, i, x); CHECK(nv == (int)V.size()); auto b = V[ver]; b[i] = x; V.push_back(b); }
            else if (op == 1) { int nv = pa.copy(ver); CHECK(nv == (int)V.size()); V.push_back(V[ver]); }
            CHECK(pa.versions() == (int)V.size());
            for (int v = 0; v < (int)V.size(); v++) for (int i = 0; i < n; i++) CHECK(pa.get(v, i) == V[v][i]);
        }
    }
    { Persistent_Array<string> ps(vector<string>{"a"}); int v = ps.set(0, 0, "b"); CHECK(ps.get(0, 0) == "a" && ps.get(v, 0) == "b"); }
    puts("OK");
}
