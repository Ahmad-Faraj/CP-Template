// Use when:
//   - min number of adjacent swaps to sort the array
//   - pairs out of order between two rankings (relabel the first one as 1..n)

#include <bits/stdc++.h>
#pragma push_macro("int") // pb_ds breaks under #define int long long
#undef int
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#pragma pop_macro("int")
using namespace std;
using ll = long long;

// returns #pairs i < j with a[i] > a[j] (equal values do not count), O(n log n)
template <class T> ll count_inversions(const vector<T> &a) {
    __gnu_pbds::tree<pair<T, int>, __gnu_pbds::null_type, less<pair<T, int>>,
                     __gnu_pbds::rb_tree_tag, __gnu_pbds::tree_order_statistics_node_update> se;
    ll ans = 0;
    for (int i = (int)a.size() - 1; i >= 0; i--) {
        ans += se.order_of_key({a[i], -1});
        se.insert({a[i], i});
    }
    return ans;
}
