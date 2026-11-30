// Use when: min cost with exactly k groups, ans(k+1) - ans(k) >= ans(k) - ans(k-1), and the DP
//           without the k limit is fast (IOI 2016 Aliens).
// Usage: aliens_trick(k, lo, hi, f); f(c) = your DP with no k limit where each group costs c more,
//        returns {best total, SMALLEST group count among best}. lo = 0 -> at most k groups;
//        lo / hi = -/+ max gain of one more group (e.g. +-1e12), f(hi) must use <= k groups
// Note: integer costs only. Maximize: negate costs and the answer.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <class F> ll aliens_trick(ll k, ll lo, ll hi, F f) {
    // smallest lambda in [lo, hi] whose optimal solution uses <= k items
    while (lo < hi) {
        ll mid = lo + (hi - lo) / 2;
        if (f(mid).second <= k) hi = mid;
        else lo = mid + 1;
    }
    auto [val, cnt] = f(lo);
    (void)cnt;
    return val - lo * k;
}
