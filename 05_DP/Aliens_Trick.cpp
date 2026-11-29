// Aliens Trick (WQS binary search): min cost using exactly k items, given a solver for the
// penalized problem "each item costs an extra lambda, no limit on the count".
// Use when: "choose exactly / at most k segments / groups / items", answer(k) is convex in k,
// and dropping the k-limit makes the DP one dimension smaller (IOI 2016 Aliens, CF 958E2).
// Usage: auto f = [&](ll lambda) -> pair<ll, ll> { /* min of cost + lambda * cnt */
//            return {best_value, cnt_of_that_best}; };
//        ll ans = aliens_trick(k, lo, hi, f);          // exactly k
//        ll ans = aliens_trick(k, 0, hi, f);           // at most k (lo = 0)
// Handles: ties between counts (needs f to break ties as below), the "at most k" variant.
// Time: O(log(hi - lo)) calls of f
// Indexing: none
// Note: f must return, among all optimal solutions for this lambda, the SMALLEST count (compare
//       pairs (value, cnt) lexicographically in the DP). lambda range: lo = -(max marginal gain),
//       hi = max marginal cost (e.g. +-1e12 for costs up to 1e12); f(hi).second must be <= k.
//       Maximize instead: negate all costs and negate the answer. Integer costs only.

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
