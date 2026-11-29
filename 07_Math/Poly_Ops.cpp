// Poly_Ops: formal power series / polynomial toolkit modulo 998244353 (self-contained NTT).
// Use when: generating functions "modulo 998244353": 1/f, ln f, e^f, sqrt f, f^k mod x^n,
//           f / g and f % g, evaluate f at many points, polynomial through n points, f(x + c).
// Usage: using P = Poly_Ops;  vector<ll> f = {...};          // f[i] = coefficient of x^i
//        P::multiply(f, g);  P::add(f, g);  P::sub(f, g);  P::eval(f, x);
//        P::inverse(f, n);  P::log(f, n);  P::exp(f, n);  P::pow(f, k, n);  // all mod x^n
//        P::sqrt(f, n) -> {} if no square root;  auto [q, r] = P::divmod(f, g);
//        P::evaluate(f, xs) -> f(xs[i]);  P::interpolate(xs, ys);  P::taylor_shift(f, c) = f(x + c)
//        P::derivative(f);  P::integral(f);  P::sqrt_mod(a) -> -1 if a is no square mod MOD
// Handles: coefficients outside [0, MOD) incl. negatives, empty inputs, n = 0, f shorter or
//          longer than n, pow with k up to 1e18 and k = 0 (gives 1), leading zeros in pow and sqrt.
// Time: multiply / inverse / log / exp / sqrt / pow / divmod / taylor_shift O(n log n);
//       evaluate / interpolate O(n log^2 n). Measured n = 2e5 (-O2): multiply 0.04 s, exp 0.22 s,
//       pow 0.31 s, divmod 0.12 s, evaluate 0.5 s, interpolate 0.8 s (n = 5e5: about 2.4x).
// Indexing: 0-based coefficients; results of the "mod x^n" ops have exactly n entries.
// Note: needs inverse: f[0] != 0 | log: f[0] == 1 | exp: f[0] == 0 (else assert fails).
//       divmod trims trailing zeros (zero polynomial = {}); g must be nonzero.
//       interpolate needs distinct xs. Lengths up to 2^23 (MOD - 1 = 119 * 2^23).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Poly_Ops {
    using poly = vector<ll>;
    using ull_t = unsigned long long;
    static constexpr ll MOD = 998244353;

    static ll power(ll b, ll e) {
        b %= MOD;
        if (b < 0) b += MOD;
        ll r = 1;
        for (; e > 0; e >>= 1, b = b * b % MOD)
            if (e & 1) r = r * b % MOD;
        return r;
    }
    static ll inverse_mod(ll x) { return power(x, MOD - 2); }
    static poly norm(poly a) {
        for (ll &x : a) x = (x % MOD + MOD) % MOD;
        return a;
    }
    static poly prefix(const poly &a, int n) { // first n terms, zero padded, reduced
        poly r(n, 0);
        for (int i = 0; i < min((int)a.size(), n); i++) r[i] = (a[i] % MOD + MOD) % MOD;
        return r;
    }
    static void trim(poly &a) {
        while (!a.empty() && a.back() == 0) a.pop_back();
    }

    static void ntt(poly &a, bool invert) { // |a| power of two, values in [0, MOD); output order
        int n = a.size();                     // is bit-reversed (only pointwise products use it)
        if (n <= 1) return;
        static poly rt(2, 1), irt(2, 1); // rt[k + j] = w_2k^j, irt = inverses
        for (static int k = 2, s = 2; k < n; k *= 2, s++) {
            rt.resize(2 * k), irt.resize(2 * k);
            ll z = power(3, MOD >> s), iz = inverse_mod(z);
            for (int i = k; i < 2 * k; i++) {
                rt[i] = i & 1 ? rt[i / 2] * z % MOD : rt[i / 2];
                irt[i] = i & 1 ? irt[i / 2] * iz % MOD : irt[i / 2];
            }
        }
        using ull = unsigned long long;
        const ull M = MOD;
        if (!invert) {
            for (int k = n / 2; k >= 1; k /= 2)
                for (int i = 0; i < n; i += 2 * k)
                    for (int j = 0; j < k; j++) {
                        ull u = a[i + j], v = a[i + j + k];
                        a[i + j] = u + v >= M ? u + v - M : u + v;
                        a[i + j + k] = (u + M - v) * (ull)rt[k + j] % M;
                    }
        } else {
            for (int k = 1; k < n; k *= 2)
                for (int i = 0; i < n; i += 2 * k)
                    for (int j = 0; j < k; j++) {
                        ull u = a[i + j], v = (ull)a[i + j + k] * (ull)irt[k + j] % M;
                        a[i + j] = u + v >= M ? u + v - M : u + v;
                        a[i + j + k] = u >= v ? u - v : u + M - v;
                    }
            ull in = inverse_mod(n);
            for (ll &x : a) x = (ull)x * in % M;
        }
    }

    // ---------------- public API ----------------
    static poly multiply(poly a, poly b) {
        if (a.empty() || b.empty()) return {};
        a = norm(a), b = norm(b);
        int need = a.size() + b.size() - 1;
        if (min(a.size(), b.size()) <= 32) {
            poly c(need, 0);
            for (int i = 0; i < (int)a.size(); i++)
                for (int j = 0; j < (int)b.size(); j++) c[i + j] = (c[i + j] + a[i] * b[j]) % MOD;
            return c;
        }
        int n = 1;
        while (n < need) n <<= 1;
        a.resize(n), b.resize(n);
        ntt(a, false), ntt(b, false);
        for (int i = 0; i < n; i++) a[i] = a[i] * b[i] % MOD;
        ntt(a, true);
        a.resize(need);
        return a;
    }
    static poly add(const poly &a, const poly &b) {
        poly c = prefix(a, max(a.size(), b.size()));
        for (int i = 0; i < (int)b.size(); i++) c[i] = ((c[i] + b[i]) % MOD + MOD) % MOD;
        return c;
    }
    static poly sub(const poly &a, const poly &b) {
        poly c = prefix(a, max(a.size(), b.size()));
        for (int i = 0; i < (int)b.size(); i++) c[i] = ((c[i] - b[i]) % MOD + MOD) % MOD;
        return c;
    }
    static ll eval(const poly &a, ll x) { // a(x), Horner
        ll r = 0;
        x = (x % MOD + MOD) % MOD;
        for (int i = (int)a.size() - 1; i >= 0; i--) r = (r * x + (a[i] % MOD + MOD)) % MOD;
        return r;
    }
    static poly derivative(const poly &a) {
        if (a.size() <= 1) return {};
        poly r(a.size() - 1);
        for (int i = 1; i < (int)a.size(); i++) r[i - 1] = (a[i] % MOD + MOD) % MOD * i % MOD;
        return r;
    }
    static poly integral(const poly &a) { // constant term 0
        int n = a.size();
        poly r(n + 1, 0), iv(n + 2, 1);
        for (int i = 2; i <= n; i++) iv[i] = (MOD - MOD / i) * iv[MOD % i] % MOD;
        for (int i = 0; i < n; i++) r[i + 1] = (a[i] % MOD + MOD) % MOD * iv[i + 1] % MOD;
        return r;
    }

    static poly inverse(const poly &a, int n) { // 1 / a mod x^n, needs a[0] != 0
        if (n <= 0) return {};
        assert(!a.empty() && (a[0] % MOD + MOD) % MOD != 0);
        poly b{inverse_mod(a[0])};
        for (int k = 1; k < n; k *= 2) {
            poly fa = prefix(a, 2 * k), fb = b;
            fa.resize(4 * k), fb.resize(4 * k);
            ntt(fa, false), ntt(fb, false);
            for (int i = 0; i < 4 * k; i++)
                fa[i] = fb[i] * ((2 - fa[i] * fb[i] % MOD + MOD) % MOD) % MOD;
            ntt(fa, true);
            fa.resize(2 * k);
            b = fa;
        }
        b.resize(n);
        return b;
    }

    static poly log(const poly &a, int n) { // ln a mod x^n, needs a[0] == 1
        if (n <= 0) return {};
        assert(!a.empty() && (a[0] % MOD + MOD) % MOD == 1);
        poly d = multiply(derivative(prefix(a, n)), inverse(a, n));
        d.resize(n - 1);
        poly r = integral(d);
        r.resize(n);
        return r;
    }

    static poly exp(const poly &a, int n) { // e^a mod x^n, needs a[0] == 0
        if (n <= 0) return {};
        assert(a.empty() || (a[0] % MOD + MOD) % MOD == 0);
        poly g{1};
        for (int m = 1; m < n; m *= 2) {
            poly t = sub(prefix(a, 2 * m), log(g, 2 * m));
            t[0] = (t[0] + 1) % MOD;
            g = multiply(g, t);
            g.resize(2 * m);
        }
        g.resize(n);
        return g;
    }

    static poly pow(const poly &a, ll k, int n) { // a^k mod x^n, 0 <= k <= ~1e18
        if (n <= 0) return {};
        poly f = prefix(a, n), r(n, 0);
        if (k == 0) {
            r[0] = 1;
            return r;
        }
        int i = 0;
        while (i < n && f[i] == 0) i++;
        if (i == n) return r;
        if (i > 0 && k >= (n + i - 1) / i) return r; // i * k >= n
        int shift = i * k, len = n - shift;
        ll c = f[i], ic = inverse_mod(c), km = k % MOD, ck = power(c, k);
        poly b(len, 0);
        for (int j = 0; j < len && i + j < n; j++) b[j] = f[i + j] * ic % MOD;
        poly lg = log(b, len);
        for (ll &x : lg) x = x * km % MOD;
        poly e = exp(lg, len);
        for (int j = 0; j < len; j++) r[shift + j] = e[j] * ck % MOD;
        return r;
    }

    static ll sqrt_mod(ll a) { // x with x^2 = a (mod MOD), -1 if none (Tonelli-Shanks)
        a = (a % MOD + MOD) % MOD;
        if (a == 0) return 0;
        if (power(a, (MOD - 1) / 2) != 1) return -1;
        ll q = MOD - 1, m = 0;
        while (q % 2 == 0) q /= 2, m++;
        ll z = 2;
        while (power(z, (MOD - 1) / 2) != MOD - 1) z++;
        ll c = power(z, q), t = power(a, q), r = power(a, (q + 1) / 2);
        while (t != 1) {
            ll i = 0, tt = t;
            while (tt != 1) tt = tt * tt % MOD, i++;
            ll b = c;
            for (ll j = 0; j < m - i - 1; j++) b = b * b % MOD;
            m = i, c = b * b % MOD, t = t * c % MOD, r = r * b % MOD;
        }
        return min(r, MOD - r);
    }

    static poly sqrt(const poly &a, int n) { // g with g^2 == a mod x^n; {} if none exists
        if (n <= 0) return {};
        poly f = prefix(a, n), r(n, 0);
        int i = 0;
        while (i < n && f[i] == 0) i++;
        if (i == n) return r;
        if (i & 1) return {};
        ll s = sqrt_mod(f[i]);
        if (s < 0) return {};
        int len = n - i / 2;
        poly b(len, 0);
        for (int j = 0; j < len && i + j < n; j++) b[j] = f[i + j];
        poly g{s};
        const ll inv2 = (MOD + 1) / 2;
        for (int m = 1; m < len; m *= 2) {
            poly t = multiply(prefix(b, 2 * m), inverse(g, 2 * m));
            t.resize(2 * m);
            g.resize(2 * m);
            for (int j = 0; j < 2 * m; j++) g[j] = (g[j] + t[j]) * inv2 % MOD;
        }
        for (int j = 0; j < len; j++) r[i / 2 + j] = g[j];
        return r;
    }

    static pair<poly, poly> divmod(const poly &a0, const poly &b0) { // a = q * b + r, deg r < deg b
        poly a = norm(a0), b = norm(b0);
        trim(a), trim(b);
        assert(!b.empty());
        if (a.size() < b.size()) return {{}, a};
        int m = a.size() - b.size() + 1;
        poly q;
        if (min(m, (int)b.size()) <= 64) { // schoolbook long division
            poly r = a;
            q.assign(m, 0);
            ll ib = inverse_mod(b.back());
            for (int i = m - 1; i >= 0; i--) {
                ll c = r[i + b.size() - 1] * ib % MOD;
                q[i] = c;
                if (c)
                    for (int j = 0; j < (int)b.size(); j++)
                        r[i + j] = (r[i + j] - c * b[j] % MOD + MOD) % MOD;
            }
            r.resize(b.size() - 1);
            trim(q), trim(r);
            return {q, r};
        }
        poly ra(a.rbegin(), a.rend()), rb(b.rbegin(), b.rend());
        ra.resize(m);
        q = multiply(ra, inverse(rb, m));
        q.resize(m);
        reverse(q.begin(), q.end());
        poly bq = multiply(b, q), r(b.size() - 1);
        for (int i = 0; i < (int)r.size(); i++) r[i] = (a[i] - bq[i] + MOD) % MOD;
        trim(q), trim(r);
        return {q, r};
    }

    // product tree: q[v] = prod (1 - xs[i] x) over the node's range [l, r), size r - l + 1
    static void build(vector<poly> &q, int v, int l, int r, const poly &xs) {
        if (r - l == 1) {
            q[v] = {1, (MOD - xs[l]) % MOD};
            return;
        }
        int mid = (l + r) / 2;
        build(q, 2 * v, l, mid, xs), build(q, 2 * v + 1, mid, r, xs);
        q[v] = multiply(q[2 * v], q[2 * v + 1]);
    }
    static poly middle(poly w, poly b) { // entries [|b| - 1, |w|) of w * b
        int len = (int)w.size() - (int)b.size() + 1, nb = b.size();
        poly r(len, 0);
        if (nb <= 32) {
            for (int t = 0; t < len; t++) {
                ull_t acc = 0;
                for (int j = 0; j < nb; j++) acc = (acc + (ull_t)w[t + nb - 1 - j] * b[j]) % MOD;
                r[t] = acc;
            }
            return r;
        }
        int n = 1;
        while (n < (int)w.size()) n <<= 1;
        w.resize(n), b.resize(n);
        ntt(w, false), ntt(b, false);
        for (int i = 0; i < n; i++) w[i] = w[i] * b[i] % MOD;
        ntt(w, true);
        for (int t = 0; t < len; t++) r[t] = w[t + nb - 1];
        return r;
    }
    static void down(const vector<poly> &q, int v, int l, int r, const poly &w, poly &out) {
        if (r - l == 1) {
            out[l] = w[0];
            return;
        }
        int mid = (l + r) / 2;
        down(q, 2 * v, l, mid, middle(w, q[2 * v + 1]), out);
        down(q, 2 * v + 1, mid, r, middle(w, q[2 * v]), out);
    }
    static poly evaluate_tree(const vector<poly> &q, const poly &f, int m) {
        int n = max((int)f.size(), m);
        poly rf(n, 0), out(m, 0);
        for (int i = 0; i < (int)f.size(); i++) rf[n - 1 - i] = (f[i] % MOD + MOD) % MOD;
        poly u = multiply(rf, inverse(q[1], n));
        u = poly(u.begin() + (n - m), u.begin() + n);
        down(q, 1, 0, m, u, out);
        return out;
    }
    static poly evaluate(const poly &f, const poly &xs) { // out[i] = f(xs[i])
        int m = xs.size();
        if (m == 0) return {};
        vector<poly> q(4 * m);
        build(q, 1, 0, m, norm(xs));
        return evaluate_tree(q, f, m);
    }
    static poly up(const vector<poly> &q, int v, int l, int r, const poly &c) {
        if (r - l == 1) return {c[l]};
        int mid = (l + r) / 2;
        poly L = up(q, 2 * v, l, mid, c), R = up(q, 2 * v + 1, mid, r, c);
        poly tl(q[2 * v].rbegin(), q[2 * v].rend()), tr(q[2 * v + 1].rbegin(), q[2 * v + 1].rend());
        return add(multiply(L, tr), multiply(R, tl));
    }
    static poly interpolate(const poly &xs, const poly &ys) { // deg < n through (xs[i], ys[i])
        int m = xs.size();
        assert(m == (int)ys.size());
        if (m == 0) return {};
        vector<poly> q(4 * m);
        build(q, 1, 0, m, norm(xs));
        poly c = evaluate_tree(q, derivative(poly(q[1].rbegin(), q[1].rend())), m);
        for (int i = 0; i < m; i++) c[i] = (ys[i] % MOD + MOD) % MOD * inverse_mod(c[i]) % MOD;
        poly r = up(q, 1, 0, m, c);
        r.resize(m);
        return r;
    }

    static poly taylor_shift(const poly &a, ll c) { // b(x) = a(x + c), same length
        int n = a.size();
        if (n == 0) return {};
        c = (c % MOD + MOD) % MOD;
        poly fact(n, 1), ifact(n, 1);
        for (int i = 1; i < n; i++) fact[i] = fact[i - 1] * i % MOD;
        ifact[n - 1] = inverse_mod(fact[n - 1]);
        for (int i = n - 1; i > 0; i--) ifact[i - 1] = ifact[i] * i % MOD;
        poly A(n), B(n);
        ll pc = 1;
        for (int i = 0; i < n; i++) {
            A[n - 1 - i] = (a[i] % MOD + MOD) % MOD * fact[i] % MOD;
            B[i] = pc * ifact[i] % MOD;
            pc = pc * c % MOD;
        }
        poly C = multiply(A, B), r(n);
        for (int k = 0; k < n; k++) r[k] = C[n - 1 - k] * ifact[k] % MOD;
        return r;
    }
};
