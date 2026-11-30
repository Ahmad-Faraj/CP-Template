// Use when:
//   - "max of a[i] xor x for l <= i <= r"
//   - "count i in [l, r] with a[i] xor x < k", k-th smallest value of a range
// Usage: t.push(a[i]) for i = 1..n; the range l..r is passed as (l - 1, r)
// Note: max_xor / min_xor / kth need a non-empty range. Values must be < 2^B.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <int B = 30> struct Persistent_Trie {
    vector<array<int, 2>> ch;
    vector<int> cnt, roots;

    Persistent_Trie() : ch(1, {0, 0}), cnt(1, 0), roots(1, 0) {} // node 0 = empty trie

    int insert(int ver, ll x) { // returns the new version id
        int prev = roots[ver], cur = clone(prev), root = cur;
        cnt[cur]++;
        for (int i = B - 1; i >= 0; i--) {
            int b = (x >> i) & 1;
            int nxt = clone(ch[prev][b]);
            ch[cur][b] = nxt;
            cnt[nxt]++;
            prev = ch[prev][b], cur = nxt;
        }
        roots.push_back(root);
        return (int)(roots.size()) - 1;
    }
    // appends x after the latest version; returns the new version
    int push(ll x) { return insert((int)(roots.size()) - 1, x); }

    // returns max of v ^ x over values v in (vl, vr]
    ll max_xor(int vl, int vr, ll x) { return walk(vl, vr, x, true); }
    // returns min of v ^ x over values v in (vl, vr]
    ll min_xor(int vl, int vr, ll x) { return walk(vl, vr, x, false); }

    int count_less(int vl, int vr, ll x, ll k) { // #values v in (vl, vr] with (v ^ x) < k
        int a = roots[vl], b = roots[vr], res = 0;
        if (k >> B) return cnt[b] - cnt[a]; // every value is below k
        for (int i = B - 1; i >= 0; i--) {
            int xb = (x >> i) & 1, kb = (k >> i) & 1;
            if (kb) res += cnt[ch[b][xb]] - cnt[ch[a][xb]];
            int go = xb ^ kb;
            a = ch[a][go], b = ch[b][go];
            if (cnt[b] - cnt[a] == 0) break;
        }
        return res;
    }

    ll kth(int vl, int vr, int k) { // k-th smallest value in (vl, vr], 1-based
        int a = roots[vl], b = roots[vr];
        ll res = 0;
        for (int i = B - 1; i >= 0; i--) {
            int c = cnt[ch[b][0]] - cnt[ch[a][0]];
            if (k <= c) a = ch[a][0], b = ch[b][0];
            else k -= c, res |= 1LL << i, a = ch[a][1], b = ch[b][1];
        }
        return res;
    }

  private:
    int clone(int x) {
        ch.push_back(ch[x]), cnt.push_back(cnt[x]);
        return (int)(cnt.size()) - 1;
    }
    ll walk(int vl, int vr, ll x, bool want_max) {
        int a = roots[vl], b = roots[vr];
        ll res = 0;
        for (int i = B - 1; i >= 0; i--) {
            int g = ((x >> i) & 1) ^ (want_max ? 1 : 0); // preferred child
            if (cnt[ch[b][g]] - cnt[ch[a][g]] > 0) {
                if (want_max) res |= 1LL << i;
                a = ch[a][g], b = ch[b][g];
            } else {
                if (!want_max) res |= 1LL << i;
                a = ch[a][g ^ 1], b = ch[b][g ^ 1];
            }
        }
        return res;
    }
};
