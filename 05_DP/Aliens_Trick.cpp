// What: the min total cost with exactly k groups, from a solver of the same problem without k.
// Use when:
//   - "split into exactly k segments / choose exactly k ..." and dp[i][k] is too slow
//   - the same DP without the k limit is fast (IOI 2016 Aliens)
// Usage: aliens_trick(k, lo, hi, f); f(c) = {min total with each group costing c more, #groups}
// Note: f must break ties by the SMALLEST group count. Integer costs only.
// Note: exactly k: lo = -BIG, hi = BIG, BIG > the most one extra group can save (e.g. 1e12).
//       lo = 0 gives the best with AT MOST k groups. Max: negate costs and the answer.
// Note: only works if each extra group saves no more than the previous one did.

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
