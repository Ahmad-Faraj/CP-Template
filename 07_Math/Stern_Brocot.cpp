// Stern Brocot: continued fractions and convergents of p / q, the closest fraction to p / q with
// denominator <= N, and binary search over fractions for a monotone predicate.
// Use when: "closest fraction with denominator at most N", "smallest fraction a/b with b <= N
// such that ...", "fraction strictly between two fractions with the smallest denominator",
// continued-fraction expansions, Stern-Brocot tree paths (the expansion is the run lengths).
// Usage: Stern_Brocot::continued_fraction(p, q);  // [a0; a1, ...], a0 = floor(p / q)
//        Stern_Brocot::convergents(a);            // vector<Frac> of [a0; a1..ak] for every k
//        Stern_Brocot::best_approx(p, q, N);      // Frac closest to p/q, 1 <= den <= N
//        Stern_Brocot::search([&](Frac f) { return f.p * 3 >= f.q; }, N, true); // {1, 3}
//        // search: smallest f in [0, 1] (true) or [0, N] (false) with f.p, f.q <= N and
//        // pred(f) true; pred must be false...false true...true. Returns {-1, -1} if none.
// Handles: p = 0, negative p (floor), p >= q, exact hits (den(p/q) <= N returns p/q reduced).
// Time: all O(log max(p, q, N)) predicate calls / steps
// Indexing: none
// Note: q > 0, N >= 1. best_approx needs |p|, q, N <= 1e18 (compares with __int128). In search
//       pred sees f.p, f.q up to N, so its own products must not overflow.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Stern_Brocot {
    struct Frac {
        ll p, q;
    };

    static ll floor_div(ll a, ll b) { return a / b - ((a % b != 0) && ((a < 0) != (b < 0))); }

    static vector<ll> continued_fraction(ll p, ll q) {
        vector<ll> a;
        while (q) {
            ll t = floor_div(p, q);
            a.push_back(t);
            p -= t * q;
            swap(p, q);
        }
        return a;
    }

    static vector<Frac> convergents(const vector<ll> &a) {
        vector<Frac> res;
        ll h0 = 0, k0 = 1, h1 = 1, k1 = 0;
        for (ll x : a) {
            ll h = x * h1 + h0, k = x * k1 + k0;
            res.push_back({h, k});
            h0 = h1, k0 = k1, h1 = h, k1 = k;
        }
        return res;
    }

    static Frac best_approx(ll p, ll q, ll N) {
        ll h0 = 0, k0 = 1, h1 = 1, k1 = 0;
        for (ll x : continued_fraction(p, q)) {
            ll h = x * h1 + h0, k = x * k1 + k0;
            if (k > N) {
                ll t = (N - k0) / k1;
                if (t == 0) return {h1, k1};
                Frac a{h1, k1}, b{t * h1 + h0, t * k1 + k0};
                __int128 da = (__int128)a.p * q - (__int128)p * a.q;
                __int128 db = (__int128)b.p * q - (__int128)p * b.q;
                if (da < 0) da = -da;
                if (db < 0) db = -db;
                return da * b.q <= db * a.q ? a : b; // tie: smaller denominator
            }
            h0 = h1, k0 = k1, h1 = h, k1 = k;
        }
        return {h1, k1};
    }

    template <class F> static Frac search(F pred, ll N, bool upto_one = true) {
        bool dir = 1, A = 1, B = 1;
        Frac lo{0, 1}, hi{1, upto_one ? 1 : 0};
        if (pred(lo)) return lo;
        if (upto_one ? !pred(hi) : !pred(Frac{N, 1})) return {-1, -1};
        while (A || B) {
            ll adv = 0, step = 1; // move hi if dir, else lo
            for (int si = 0; step; (step *= 2) >>= si) {
                adv += step;
                Frac mid{lo.p * adv + hi.p, lo.q * adv + hi.q};
                if (abs(mid.p) > N || mid.q > N || dir == !pred(mid)) {
                    adv -= step;
                    si = 2;
                }
            }
            hi.p += lo.p * adv;
            hi.q += lo.q * adv;
            dir = !dir;
            swap(lo, hi);
            A = B;
            B = !!adv;
        }
        return dir ? hi : lo;
    }
};
