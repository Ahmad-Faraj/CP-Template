// Use when: exact p/q answers, ratios as map keys, comparing ratios without doubles.
// Usage: Fraction a(1, 3), b(2); + - * / < ==; c.num, c.den (reduced, den > 0); cout << c
// Note: the reduced value must fit in ll (silent wrap). Den 0 is not checked.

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
