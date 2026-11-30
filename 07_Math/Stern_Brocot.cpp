// Use when: closest fraction to p / q with denominator <= N, smallest fraction with den <= N
//           that passes a false...false true...true test, continued fraction of p / q.
// Usage: Stern_Brocot::best_approx(p, q, N);  continued_fraction(p, q);  convergents(a)
//        search(pred, N, true) = smallest f in [0, 1] (false: [0, N]), f.p, f.q <= N; {-1, -1}
// Note: best_approx needs |p|, q, N <= 1e18; pred must not overflow on f.p, f.q up to N.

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
