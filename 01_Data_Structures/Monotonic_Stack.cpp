// Use when:
//   - largest rectangle in a histogram (CSES 1142)
//   - "nearest smaller value to the left" (CSES 1645), "next greater element"
//   - count subarrays where a[i] is the min: (i - L[i]) * (R[i] - i)
// Note: -1 / n when none. Strict: equal values do not count. Counting with duplicates: one
//       strict side only.

#include <bits/stdc++.h>
using namespace std;

template <typename T> vector<int> prev_smaller(const vector<T> &a) { // nearest j < i, a[j] < a[i]
    int n = (int)a.size();
    vector<int> res(n), s;
    for (int i = 0; i < n; i++) {
        while (!s.empty() && a[s.back()] >= a[i]) s.pop_back();
        res[i] = s.empty() ? -1 : s.back();
        s.push_back(i);
    }
    return res;
}

template <typename T> vector<int> next_smaller(const vector<T> &a) { // nearest j > i, a[j] < a[i]
    int n = (int)a.size();
    vector<int> res(n), s;
    for (int i = n - 1; i >= 0; i--) {
        while (!s.empty() && a[s.back()] >= a[i]) s.pop_back();
        res[i] = s.empty() ? n : s.back();
        s.push_back(i);
    }
    return res;
}

template <typename T> vector<int> prev_greater(const vector<T> &a) { // nearest j < i, a[j] > a[i]
    int n = (int)a.size();
    vector<int> res(n), s;
    for (int i = 0; i < n; i++) {
        while (!s.empty() && a[s.back()] <= a[i]) s.pop_back();
        res[i] = s.empty() ? -1 : s.back();
        s.push_back(i);
    }
    return res;
}

template <typename T> vector<int> next_greater(const vector<T> &a) { // nearest j > i, a[j] > a[i]
    int n = (int)a.size();
    vector<int> res(n), s;
    for (int i = n - 1; i >= 0; i--) {
        while (!s.empty() && a[s.back()] <= a[i]) s.pop_back();
        res[i] = s.empty() ? n : s.back();
        s.push_back(i);
    }
    return res;
}
