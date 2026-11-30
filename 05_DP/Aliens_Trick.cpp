// Use when: "exactly / at most k groups", ans(k+1) - ans(k) >= ans(k) - ans(k-1), and without the
// k-limit the DP loses a dimension (IOI 2016 Aliens).
// Usage: ll ans = aliens_trick(k, lo, hi, f);   // exactly k; lo = 0 gives at most k
//        f(lambda) = {min of cost + lambda * cnt, the SMALLEST cnt among optimal solutions}
//        lo / hi = -/+ the max gain of one more item (e.g. +-1e12); needs f(hi).second <= k
// Note: maximize: negate costs and the answer. Integer costs only.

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
