#include "pre.h"
#include "../../../01_Data_Structures/Persistent_Heap.cpp"
#include "post.h"
signed main() {
    for (cs_ = 0; cs_ < 4000; cs_++) {
        Persistent_Heap<ll> ph; vector<multiset<ll>> H{{}}; vector<int> id{0};
        for (int s = 0; s < 30; s++) {
            int i = rnd(0, H.size() - 1), op = rnd(0, 2);
            if (op == 0) { ll x = rnd(-3, 3); id.push_back(ph.push(id[i], x)); auto m = H[i]; m.insert(x); H.push_back(m); }
            else if (op == 1) { if (H[i].empty()) { CHECK(ph.empty(id[i])); continue; } CHECK(ph.top(id[i]) == *H[i].begin());
                id.push_back(ph.pop(id[i])); auto m = H[i]; m.erase(m.begin()); H.push_back(m); }
            else { int j = rnd(0, H.size() - 1); id.push_back(ph.meld(id[i], id[j])); auto m = H[i]; m.insert(H[j].begin(), H[j].end()); H.push_back(m); }
            for (int k = 0; k < (int)H.size(); k++) { CHECK(ph.size(id[k]) == (int)H[k].size()); CHECK(ph.empty(id[k]) == H[k].empty()); if (!H[k].empty()) CHECK(ph.top(id[k]) == *H[k].begin()); }
        }
        // full drain check of the last heap
        int h = id.back(); auto m = H.back(); while (!m.empty()) { CHECK(ph.top(h) == *m.begin()); m.erase(m.begin()); h = ph.pop(h); } CHECK(ph.empty(h));
    }
    { Persistent_Heap<pair<ll, int>> q; int h = q.push(0, {2, 1}); h = q.push(h, {1, 5}); CHECK(q.top(h).second == 5); }
    puts("OK");
}
