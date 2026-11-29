// Fraction: exact rational number num / den, always reduced, den > 0, with + - * / and compare.
// Use when: answers "as an irreducible fraction p/q", exact slopes / ratios as map keys, comparing
//           ratios without floating-point error, Gaussian elimination over the rationals.
// Usage: Fraction a(1, 3), b(2), c = a + b * a / b - a;  a < b; a == b; c.num; c.den;
//        cout << c;  // prints "p/q" (or "p" when q = 1);  c.to_double();
//        map<Fraction, int> cnt;  // ordered, works as a key
// Handles: negative values (sign kept in num), zero (0/1), den < 0 on input, big intermediates
//          (products are done in __int128 and reduced before going back to long long).
// Time: O(log) per operation (gcd)
// Indexing: none
// Note: the REDUCED result must fit in long long, else it silently wraps. Den 0 is not checked
//       (Fraction(1, 0) stays 1/0; dividing by zero creates it).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Fraction {
    ll num = 0, den = 1;

    static __int128 gcd128(__int128 a, __int128 b) {
        if (a < 0) a = -a;
        if (b < 0) b = -b;
        while (b) a %= b, swap(a, b);
        return a;
    }
    static Fraction make(__int128 n, __int128 d) {
        if (d < 0) n = -n, d = -d;
        __int128 g = gcd128(n, d);
        if (g > 1) n /= g, d /= g;
        Fraction f;
        f.num = (ll)n, f.den = (ll)d;
        if (f.num == 0 && f.den != 0) f.den = 1;
        return f;
    }

    Fraction() {}
    Fraction(ll n, ll d = 1) { *this = make(n, d); }

    Fraction operator+(const Fraction &o) const {
        return make((__int128)num * o.den + (__int128)o.num * den, (__int128)den * o.den);
    }
    Fraction operator-(const Fraction &o) const {
        return make((__int128)num * o.den - (__int128)o.num * den, (__int128)den * o.den);
    }
    Fraction operator*(const Fraction &o) const {
        return make((__int128)num * o.num, (__int128)den * o.den);
    }
    Fraction operator/(const Fraction &o) const {
        return make((__int128)num * o.den, (__int128)den * o.num);
    }
    Fraction operator-() const { return make(-(__int128)num, den); }
    Fraction &operator+=(const Fraction &o) { return *this = *this + o; }
    Fraction &operator-=(const Fraction &o) { return *this = *this - o; }
    Fraction &operator*=(const Fraction &o) { return *this = *this * o; }
    Fraction &operator/=(const Fraction &o) { return *this = *this / o; }

    bool operator==(const Fraction &o) const { return num == o.num && den == o.den; }
    bool operator!=(const Fraction &o) const { return !(*this == o); }
    bool operator<(const Fraction &o) const {
        return (__int128)num * o.den < (__int128)o.num * den;
    }
    bool operator>(const Fraction &o) const { return o < *this; }
    bool operator<=(const Fraction &o) const { return !(o < *this); }
    bool operator>=(const Fraction &o) const { return !(*this < o); }

    double to_double() const { return (double)num / den; }
    friend ostream &operator<<(ostream &os, const Fraction &f) {
        if (f.den == 1) return os << f.num;
        return os << f.num << '/' << f.den;
    }
};
