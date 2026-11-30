// Use when: a range question a segment tree cannot merge but a block of sqrt n can summarize.
// Usage: SqrtDecomp sd(a); sd.update(i, v); sd.query(l, r); · 0-based [l, r]
// Time: update O(1) | query O(sqrt n)

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct SqrtDecomp {
    int n, SQ;
    vector<ll> arr, blk; // blk[b] = sum of arr over block b = [b * SQ, (b + 1) * SQ)

    SqrtDecomp(const vector<ll> &a) : n((int)a.size()), arr(a) {
        SQ = (int)sqrt(n) + 1;
        blk.assign(n / SQ + 1, 0);
        for (int i = 0; i < n; i++) blk[i / SQ] += arr[i];
    }

    void update(int idx, ll val) { // arr[idx] = val
        blk[idx / SQ] += val - arr[idx];
        arr[idx] = val;
    }

    ll query(int l, int r) { // sum of arr[l .. r], 0 if l > r
        ll ret = 0;
        while (l <= r) {
            if (l % SQ == 0 && l + SQ - 1 <= r) ret += blk[l / SQ], l += SQ;
            else ret += arr[l++];
        }
        return ret;
    }
};
