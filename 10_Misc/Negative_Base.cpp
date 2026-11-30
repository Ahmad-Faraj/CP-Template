// Use when:
//   - "write n in base -2" (every integer, also negative, gets digits 0/1 and no sign)
//   - add or subtract long base -b numbers given as strings
// Note: strings are most significant digit first, 2 <= b <= 36.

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
ll from_neg_base(const string &s, int b) { // returns the value of base -b string s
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
string neg_base_add(const string &a, const string &c, int b) { // returns a + c in base -b
    vector<ll> x = neg_base_digits(a), y = neg_base_digits(c);
    if (x.size() < y.size()) swap(x, y);
    for (size_t i = 0; i < y.size(); i++) x[i] += y[i];
    return neg_base_normalize(x, b);
}
string neg_base_negate(const string &a, int b) { // returns -a in base -b
    vector<ll> x = neg_base_digits(a);
    for (auto &v : x) v = -v;
    return neg_base_normalize(x, b);
}
string neg_base_sub(const string &a, const string &c, int b) { // returns a - c in base -b
    return neg_base_add(a, neg_base_negate(c, b), b);
}
