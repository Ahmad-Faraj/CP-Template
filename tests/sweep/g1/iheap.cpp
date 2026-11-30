#include "pre.h"
#include "../../../01_Data_Structures/Indexed_Heap.cpp"
#include "post.h"
template <class Cmp> void t1() {
    for (int it = 0; it < 3000; it++, cs_++) {
        int n = rnd(1, 8); Indexed_Heap<ll, Cmp> h(n); map<int, ll> b; Cmp cmp;
        for (int s = 0; s < 40; s++) {
            int op = rnd(0, 3), id = rnd(0, n - 1);
            if (op <= 1) { ll k = rnd(-3, 3); h.push(id, k); b[id] = k; }
            else if (op == 2) { h.erase(id); b.erase(id); }
            else if (!b.empty()) { int t = h.top(); ll tk = h.top_key();
                for (auto [i, k] : b) CHECK(!cmp(k, tk)); CHECK(b.count(t) && b[t] == tk);
                h.pop(); b.erase(t); }
            CHECK(h.size() == (int)b.size()); CHECK(h.empty() == b.empty());
            for (int i = 0; i < n; i++) { CHECK(h.contains(i) == (bool)b.count(i)); if (b.count(i)) CHECK(h.key(i) == b[i]); }
        }
    }
}
template <class Cmp> void t2() {
    for (int it = 0; it < 2000; it++, cs_++) {
        PB_Heap<ll, Cmp> q, q2; multiset<ll> b, b2; vector<pair<typename PB_Heap<ll, Cmp>::point_iterator, ll>> its;
        for (int s = 0; s < 40; s++) {
            int op = rnd(0, 5);
            if (op <= 1) { ll x = rnd(-3, 3); its.push_back({q.push(x), x}); b.insert(x); }
            else if (op == 2 && !its.empty()) { int i = rnd(0, its.size() - 1); ll y = rnd(-3, 3);
                q.modify(its[i].first, y); b.erase(b.find(its[i].second)); b.insert(y); its[i].second = y; }
            else if (op == 3 && !its.empty()) { int i = rnd(0, its.size() - 1);
                q.erase(its[i].first); b.erase(b.find(its[i].second)); its.erase(its.begin() + i); }
            else if (op == 4 && !b.empty()) { ll t = q.top(); ll exp = is_same_v<Cmp, less<ll>> ? *b.rbegin() : *b.begin();
                CHECK(t == exp); // pop invalidates the popped iterator: drop one with that value
                q.pop(); b.erase(b.find(t)); its.clear(); // iterators to the popped one unknown -> forget all
            }
            else if (op == 5) { ll x = rnd(-3, 3); q2.push(x); b2.insert(x); if (rnd(0, 2) == 0) { q.join(q2); b.insert(b2.begin(), b2.end()); b2.clear(); CHECK(q2.empty()); } }
            CHECK(q.size() == b.size());
        }
    }
}
signed main() { t1<less<ll>>(); t1<greater<ll>>(); t2<less<ll>>(); t2<greater<ll>>();
    { Indexed_Heap<ll> h(0); CHECK(h.empty()); }
    puts("OK"); }
