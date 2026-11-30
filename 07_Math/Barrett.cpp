// Use when:
//   - TLE from millions of `% m` with m read from input (matrix power, DP, Miller-Rabin)
//   - m up to 2^32: Barrett;  any 64-bit x: Fast_Mod;  odd m up to 2^62: Montgomery
// Note: Barrett: a, b < m < 2^32.
// Note: Montgomery needs m ODD and < 2^62; mul() takes to()-converted values, pow() plain ones:
//       mg.from(mg.mul(mg.to(a), mg.to(b))) == a * b % m.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Barrett { // AtCoder Library internal barrett
    using ull = unsigned long long;
    unsigned m;
    ull im;
    explicit Barrett(unsigned m) : m(m), im((ull)(-1) / m + 1) {}
    unsigned umod() const { return m; } // the modulus
    // a * b mod m, a, b < m
    unsigned mul(unsigned a, unsigned b) const { return reduce((ull)a * b); }
    unsigned reduce(ull z) const { // z mod m, exact for z < m^2
        if (m == 1) return 0;
        ull x = (ull)(((unsigned __int128)z * im) >> 64);
        ull y = x * m;
        return (unsigned)(z - y + (z < y ? m : 0));
    }
};

struct Fast_Mod { // KACTL FastMod: x mod b for any 64-bit x
    using ull = unsigned long long;
    ull b, m;
    explicit Fast_Mod(ull b) : b(b), m(~0ULL / b) {}
    ull reduce(ull a) const { // a mod b
        ull q = (ull)(((unsigned __int128)m * a) >> 64);
        ull r = a - q * b;
        return r >= b ? r - b : r;
    }
};

struct Montgomery {
    using ull = unsigned long long;
    using u128 = unsigned __int128;
    ull m, inv, r2; // inv = -m^-1 mod 2^64, r2 = 2^128 mod m
    explicit Montgomery(ull m) : m(m) {
        inv = 1;
        for (int i = 0; i < 6; i++) inv *= 2 - m * inv; // inv = m^-1 mod 2^64
        inv = -inv;
        r2 = (ull)(-(u128)m % m); // 2^128 mod m
    }
    ull redc(u128 t) const { // t * 2^-64 mod m, t < m * 2^64
        ull q = (ull)t * inv;
        ull res = (ull)((t + (u128)q * m) >> 64);
        return res >= m ? res - m : res;
    }
    // to: plain -> Montgomery form; from: back to plain; mul: product of two to() values
    ull to(ull a) const { return redc((u128)(a % m) * r2); }
    ull from(ull a) const { return redc(a); }
    ull mul(ull a, ull b) const { return redc((u128)a * b); }
    ull pow(ull a, ull e) const { // plain in, plain out
        ull r = to(1), x = to(a);
        for (; e > 0; e >>= 1, x = mul(x, x))
            if (e & 1) r = mul(r, x);
        return from(r);
    }
};
