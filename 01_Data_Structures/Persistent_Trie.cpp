// Persistent Trie: binary trie that keeps every version, so a range [l, r] of an array is
// "version r minus version l-1" (counts subtract, like a persistent segment tree).
// Use when: "max of a[i] xor x for l <= i <= r", "max xor of a subarray ending in [l, r]"
//           (insert prefix xors), "count i in [l, r] with a[i] xor x < k", k-th smallest in range.
// Usage: Persistent_Trie<30> t;                 // version 0 = empty; values in [0, 2^B)
//        for (i = 1..n) t.push(a[i]);           // version i = a[1..i]
//        t.max_xor(l - 1, r, x); t.min_xor(l - 1, r, x);
//        t.count_less(l - 1, r, x, k);          // #i in [l, r] with (a[i] ^ x) < k
//        t.kth(l - 1, r, k);                    // k-th smallest a[i] in [l, r], k 1-based
//        int v = t.insert(ver, x);              // branch: new version = version ver + {x}
// Handles: duplicates, branching versions, values up to 2^B - 1 (B <= 62).
// Time: every operation O(B); memory (B + 1) nodes per insert
// Indexing: versions are 0, 1, 2, ... in creation order; queries use (vl, vr] with vl a
//           "prefix" of vr (vl = l - 1, vr = r for arrays)
// Note: max_xor / min_xor / kth need the range non-empty (k <= r - l + 1).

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
    int push(ll x) { return insert((int)(roots.size()) - 1, x); }

    ll max_xor(int vl, int vr, ll x) { return walk(vl, vr, x, true); }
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
