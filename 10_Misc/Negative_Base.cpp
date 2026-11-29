// Negative Base: write integers in base -b (b >= 2, e.g. negabinary base -2) and back; add,
// negate and subtract numbers given as long base -b digit strings.
// Use when: "represent n in base -2", "sum of (-2)^i over chosen i equals n", "add two
// negabinary numbers of length 1e5", any number system with a negative radix (no sign needed).
// Usage: string s = to_neg_base(n, 2);        // base -2: to_neg_base(6, 2) = "11010"
//        ll n = from_neg_base(s, 2);
//        string c = neg_base_add(a, b, 2); neg_base_negate(a, 2); neg_base_sub(a, b, 2);
// Handles: 0 ("0"), negative n (no '-' needed), the full ll range, leading zeros on input,
//          digit strings far longer than ll (add / negate / sub work digit by digit).
// Time: O(number of digits)
// Indexing: strings are most significant digit first; digits 0-9 then A-Z (b <= 36)
// Note: from_neg_base overflows if the value does not fit in ll.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

string to_neg_base(ll n, int b) { // base -b
    if (n == 0) return "0";
    string s;
    while (n != 0) {
        ll r = n % (-b);
        n /= -b;
        if (r < 0) r += b, n++;
        s += (char)(r < 10 ? '0' + r : 'A' + r - 10);
    }
    reverse(s.begin(), s.end());
    return s;
}
ll from_neg_base(const string &s, int b) {
    __int128 n = 0; // intermediate values can leave the ll range
    for (char c : s) {
        int d = isdigit(c) ? c - '0' : toupper(c) - 'A' + 10;
        n = n * (-b) + d;
    }
    return (ll)n;
}

// digits least significant first, any integer values -> canonical base -b string
string neg_base_normalize(vector<ll> d, int b) {
    ll carry = 0;
    for (size_t i = 0; i < d.size() || carry != 0; i++) {
        if (i == d.size()) d.push_back(0);
        ll v = d[i] + carry, r = ((v % b) + b) % b;
        d[i] = r;
        carry = (v - r) / (-b); // v = r + (-b) * carry
    }
    while (d.size() > 1 && d.back() == 0) d.pop_back();
    if (d.empty()) d.push_back(0);
    string s;
    for (int i = (int)d.size() - 1; i >= 0; i--)
        s += (char)(d[i] < 10 ? '0' + d[i] : 'A' + d[i] - 10);
    return s;
}
vector<ll> neg_base_digits(const string &s) { // least significant first
    vector<ll> d;
    for (int i = (int)s.size() - 1; i >= 0; i--)
        d.push_back(isdigit(s[i]) ? s[i] - '0' : toupper(s[i]) - 'A' + 10);
    return d;
}
string neg_base_add(const string &a, const string &c, int b) {
    vector<ll> x = neg_base_digits(a), y = neg_base_digits(c);
    if (x.size() < y.size()) swap(x, y);
    for (size_t i = 0; i < y.size(); i++) x[i] += y[i];
    return neg_base_normalize(x, b);
}
string neg_base_negate(const string &a, int b) {
    vector<ll> x = neg_base_digits(a);
    for (auto &v : x) v = -v;
    return neg_base_normalize(x, b);
}
string neg_base_sub(const string &a, const string &c, int b) {
    return neg_base_add(a, neg_base_negate(c, b), b);
}
