// Use when:
//   - median of every window of size k (CSES 1076)
//   - min cost to make each window's values equal (CSES 1077)
//   - running median of a multiset with insert / erase (struct Sliding_Median)
// Note: result [i] is for a[i..i+k-1]. median() is the LOWER median.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Sliding_Median {
    multiset<ll> lo, hi; // lo holds the smaller half, |lo| = |hi| or |hi| + 1
    ll slo = 0, shi = 0;

    void insert(ll x) { // adds one copy of x
        if (lo.empty() || x <= *lo.rbegin()) lo.insert(x), slo += x;
        else hi.insert(x), shi += x;
        fix();
    }
    bool erase(ll x) { // removes one copy of x; false if absent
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
    ll median() const { return *lo.rbegin(); } // returns the lower median; needs a non-empty set
    ll cost() const { // sum over elements of |x - median|
        if (lo.empty()) return 0;
        ll m = median();
        return m * (ll)lo.size() - slo + shi - m * (ll)hi.size();
    }
    int size() const { return (int)(lo.size() + hi.size()); } // returns the number of elements
    ll sum_low() const { return slo; } // returns the sum of the smaller half (median included)
    ll sum_high() const { return shi; } // returns the sum of the larger half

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
