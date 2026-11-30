// Use when:
//   - rank of a value, k-th element of a changing set
//   - "how many earlier elements are smaller / larger" (count inversions online)
// Usage: *s.find_by_order(k) = k-th smallest (0-based); s.order_of_key(x) = #elements < x
// Note: ordered_multiset: find / erase(value) fail and lower / upper_bound are swapped;
//       erase one copy with multiset_erase(m, x).

#include <bits/stdc++.h>
#pragma push_macro("int") // pb_ds breaks under #define int long long
#undef int
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#pragma pop_macro("int")
using namespace std;

template <class T>
using ordered_set = __gnu_pbds::tree<T, __gnu_pbds::null_type, less<T>, __gnu_pbds::rb_tree_tag,
                                     __gnu_pbds::tree_order_statistics_node_update>;
template <class T>
using ordered_multiset = __gnu_pbds::tree<T, __gnu_pbds::null_type, less_equal<T>,
                                          __gnu_pbds::rb_tree_tag,
                                          __gnu_pbds::tree_order_statistics_node_update>;

// removes one copy of x if present; returns whether something was erased
template <class S, class T> bool multiset_erase(S &s, const T &x) {
    auto it = s.find_by_order(s.order_of_key(x));
    if (it == s.end() || *it != x) return false;
    s.erase(it);
    return true;
}
