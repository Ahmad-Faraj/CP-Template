#include "pre.h"
#include "../../../01_Data_Structures/Persistent_Treap.cpp"
#include "post.h"
signed main() {
    for (cs_ = 0; cs_ < 4000; cs_++) {
        Persistent_Treap<ll> pt; int n = rnd(0, 6); vector<ll> a(n); for (auto &x : a) x = rnd(-3, 3);
        vector<vector<ll>> V{a}; vector<int> R{pt.build(a)};
        for (int s = 0; s < 25; s++) {
            int i = rnd(0, V.size() - 1); auto &v = V[i]; int len = v.size(); int op = rnd(0, 5);
            vector<ll> b = v; int nr;
            if (op == 0) { int p = rnd(0, len); ll x = rnd(-3, 3); nr = pt.insert(R[i], p, x); b.insert(b.begin() + p, x); }
            else if (op == 1) { int l = rnd(0, len), r = rnd(l, len); nr = pt.erase(R[i], l, r); b.erase(b.begin() + l, b.begin() + r); }
            else if (op == 2) { int l = rnd(0, len), r = rnd(l, len), p = rnd(0, len); nr = pt.paste(R[i], l, r, p); vector<ll> piece(v.begin() + l, v.begin() + r); b.insert(b.begin() + p, piece.begin(), piece.end()); }
            else if (op == 3) { int k = rnd(0, len); auto [x, y] = pt.split(R[i], k); CHECK(pt.size(x) == k);
                CHECK(pt.to_vector(x) == vector<ll>(v.begin(), v.begin() + k)); CHECK(pt.to_vector(y) == vector<ll>(v.begin() + k, v.end())); nr = pt.merge(x, y); }
            else if (op == 4) { nr = pt.rebuild(R[i]); }
            else { int j = rnd(0, V.size() - 1); nr = pt.merge(R[i], R[j]); b.insert(b.end(), V[j].begin(), V[j].end()); }
            if (b.size() > 200) continue;
            V.push_back(b); R.push_back(nr);
            for (int k = 0; k < (int)V.size(); k++) { auto &w = V[k]; CHECK(pt.size(R[k]) == (int)w.size()); CHECK(pt.to_vector(R[k]) == w);
                for (int t = 0; t < 3; t++) { int l = rnd(0, w.size()), r = rnd(l, w.size()); ll sm = 0; for (int q = l; q < r; q++) sm += w[q]; CHECK(pt.sum(R[k], l, r) == sm); }
                if (!w.empty()) { int q = rnd(0, w.size() - 1); CHECK(pt.get(R[k], q) == w[q]); } }
        }
    }
    puts("OK");
}
