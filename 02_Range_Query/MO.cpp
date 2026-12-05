// Use when:
//   - offline queries on subarrays, no updates, and the answer is easy to fix when one element
//     enters or leaves: distinct count, pairs of equal values, sum of cnt^2 * v (CF 86D)
//   - n, q up to ~2e5 and nothing faster is obvious
// Usage: edit add() / remove(); the default answer is sum over v of cnt[v]^2 * v · 0-based
// Note: values index cnt directly, so they must be in [0, max_val] - compress first.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct MO {
    struct Query {
        int l, r, idx;
    };

    int n;
    vector<ll> a, cnt;
    vector<Query> qs;
    ll cur = 0;

    MO(const vector<ll> &v, int max_val) : n((int)v.size()), a(v), cnt(max_val + 1, 0) {}

    void add(int i) { // bring a[i] into the window
        cur -= cnt[a[i]] * cnt[a[i]] * a[i];
        cnt[a[i]]++;
        cur += cnt[a[i]] * cnt[a[i]] * a[i];
    }

    void remove(int i) { // drop a[i] from the window
        cur -= cnt[a[i]] * cnt[a[i]] * a[i];
        cnt[a[i]]--;
        cur += cnt[a[i]] * cnt[a[i]] * a[i];
    }

    void add_query(int l, int r) { qs.push_back({l, r, (int)qs.size()}); } // ask about a[l..r]

    vector<ll> run() { // returns answers in the order add_query() was called
        fill(cnt.begin(), cnt.end(), 0);
        cur = 0;
        vector<ll> ans(qs.size());
        int block = max<int>(1, (int)(n / sqrt((double)qs.size() + 1)));
        sort(qs.begin(), qs.end(), [&](const Query &x, const Query &y) {
            if (x.l / block != y.l / block) return x.l / block < y.l / block;
            return (x.l / block) & 1 ? x.r > y.r : x.r < y.r;
        });
        int l = 0, r = -1;
        for (auto &q : qs) {
            while (r < q.r) add(++r);
            while (l > q.l) add(--l);
            while (r > q.r) remove(r--);
            while (l < q.l) remove(l++);
            ans[q.idx] = cur;
        }
        return ans;
    }
};
