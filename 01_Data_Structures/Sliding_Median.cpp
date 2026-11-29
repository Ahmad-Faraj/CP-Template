// Sliding Median: multiset with insert, erase, median and the cost sum |x - median| (two
//                 balanced multisets + their sums).
// Use when: "median of every window of size k" (CSES Sliding Median), "min cost to make all
//           elements of the window equal" (CSES Sliding Cost), running median of a stream,
//           "move every point to one meeting place, minimise total distance".
// Usage: Sliding_Median s; s.insert(x); s.erase(x); s.median(); s.cost(); s.size();
//        s.sum_low(); s.sum_high();                 // sums of the lower / upper halves
//        auto m = sliding_medians(a, k);            // median of every window a[i..i+k-1]
//        auto c = sliding_costs(a, k);              // sum |a[j] - median| per window
// Handles: duplicates, negatives, erase of one copy only (returns false if x is absent).
// Time: insert, erase O(log n) | median, cost O(1)
// Indexing: windows are 0-based: result[i] is for a[i..i+k-1]
// Note: median() is the LOWER median ((size+1)/2-th smallest); cost() uses it (any median gives
//       the same cost). median() on an empty set is undefined.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Sliding_Median {
    multiset<ll> lo, hi; // lo holds the smaller half, |lo| = |hi| or |hi| + 1
    ll slo = 0, shi = 0;

    void insert(ll x) {
        if (lo.empty() || x <= *lo.rbegin()) lo.insert(x), slo += x;
        else hi.insert(x), shi += x;
        fix();
    }
    bool erase(ll x) {
        auto it = lo.find(x);
        if (it != lo.end()) lo.erase(it), slo -= x;
        else {
            it = hi.find(x);
            if (it == hi.end()) return false;
            hi.erase(it), shi -= x;
        }
        fix();
        return true;
    }
    ll median() const { return *lo.rbegin(); }
    ll cost() const { // sum over elements of |x - median|
        if (lo.empty()) return 0;
        ll m = median();
        return m * (ll)lo.size() - slo + shi - m * (ll)hi.size();
    }
    int size() const { return (int)(lo.size() + hi.size()); }
    ll sum_low() const { return slo; }
    ll sum_high() const { return shi; }

  private:
    void fix() {
        while (lo.size() > hi.size() + 1) {
            auto it = prev(lo.end());
            slo -= *it, shi += *it, hi.insert(*it), lo.erase(it);
        }
        while (hi.size() > lo.size()) {
            auto it = hi.begin();
            shi -= *it, slo += *it, lo.insert(*it), hi.erase(it);
        }
    }
};

vector<ll> sliding_medians(const vector<ll> &a, int k) {
    Sliding_Median s;
    vector<ll> res;
    for (int i = 0; i < (int)a.size(); i++) {
        s.insert(a[i]);
        if (i >= k) s.erase(a[i - k]);
        if (i >= k - 1) res.push_back(s.median());
    }
    return res;
}

vector<ll> sliding_costs(const vector<ll> &a, int k) {
    Sliding_Median s;
    vector<ll> res;
    for (int i = 0; i < (int)a.size(); i++) {
        s.insert(a[i]);
        if (i >= k) s.erase(a[i - k]);
        if (i >= k - 1) res.push_back(s.cost());
    }
    return res;
}
